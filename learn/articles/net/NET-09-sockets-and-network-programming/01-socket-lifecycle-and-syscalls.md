---
id: NET-09.01
title: "The POSIX socket lifecycle and syscalls"
level: L1
hard: false
prereqs: ["NET-05.03 (forward)", "OS-01"]
cues: ["POSIX sockets", "bind", "listen", "accept", "connect", "SO_REUSEADDR", "backlog", "SYN queue", "accept queue"]
---

On Unix-like systems and Windows (Winsock), applications speak TCP and UDP through the **Berkeley/POSIX sockets API**. Each socket is an integer **file descriptor** managed by the OS kernel ([[OS-01]]).

![Server versus client POSIX socket syscall sequence showing bind, listen, accept, connect, data exchange, and close](img/overview.svg)

### Server vs client call sequence

```text
Server                                       Client
socket(AF_INET, SOCK_STREAM)
setsockopt(SO_REUSEADDR, 1)
bind(0.0.0.0, 9000)
listen(backlog=128)
accept()  <--- blocks until handshake --->   socket()
  (returns NEW connected client fd!)         connect(server_ip, 9000)
recv() / send()  <==== byte stream ====>     send() / recv()
close(client_fd)                             close(fd)
```

Crucial mental model: **a TCP server has two kinds of sockets**. The *listening* socket only accepts new connections (`accept()`); every accepted client gets its own separate *connected* socket representing one unique 4-tuple `(src_ip, src_port, dst_ip, dst_port)`. Because all incoming connections arrive on the same listening port (say `9000`), a server can handle tens of thousands of simultaneous clients on port `9000` without ever running out of server port numbers — only the client chooses a fresh ephemeral port (or connects from a different IP).

By contrast, **UDP sockets (`SOCK_DGRAM`)** skip `listen()`, `accept()`, and the 3-way handshake altogether: a server creates one socket, calls `bind()`, and exchanges standalone datagrams with any peer via `recvfrom()` and `sendto()`.

### Inside `listen(backlog)`: the two kernel queues

When you call `listen(fd, backlog)`, the kernel creates **two queues**:
1. **SYN queue (incomplete):** Holds half-open connections in `SYN_RCVD` waiting for the client's final `ACK` (sized roughly by `net.ipv4.tcp_max_syn_backlog`). When flooded by spoofed `SYN` packets, Linux activates **SYN cookies** to avoid exhausting RAM.
2. **Accept queue (completed):** Holds fully `ESTABLISHED` connections waiting for your process to call `accept()`.

If your application is too slow calling `accept()`, the accept queue fills to `min(backlog, net.core.somaxconn)` (default `4096` on modern Linux, historically `128`!). Once full, the kernel silently drops or resets incoming `ACK`s — causing clients to stall waiting for SYN-ACK retransmits (observable via `ss -lnt`, where `Recv-Q` equals `Send-Q`).

### Common syscall errors every network engineer hits

| Error (`errno`) | Where it happens | Root cause | Practical fix |
|---|---|---|---|
| `EADDRINUSE` | `bind()` | Another active socket or `TIME_WAIT` holds the IP:port | Enable `SO_REUSEADDR` (and kill stale server process) |
| `ECONNREFUSED` | `connect()` | No process is listening on target IP:port (peer sent `RST`) | Verify server process, port, and firewall |
| `ECONNRESET` | `recv()` / `send()` | Peer crashed or sent `RST` unexpectedly mid-stream | Log and clean up connection state |
| `EPIPE` / `SIGPIPE` | `send()` | Writing to a socket whose peer already closed | Ignore `SIGPIPE` (or pass `MSG_NOSIGNAL`) and handle error return |
| `EMFILE` | `accept()` | Process hit open file-descriptor limit (`ulimit -n`) | Close leaked sockets; raise FD limit |

### Why `SO_REUSEADDR` is mandatory on servers

Suppose your server crashes or restarts while actively closing a client socket, leaving a `TIME_WAIT` entry bound to port `9000` for roughly **60 seconds** (`2 * MSL`). Without **`SO_REUSEADDR`**, calling `bind(0.0.0.0, 9000)` fails with **`EADDRINUSE`**. Setting `SO_REUSEADDR` permits re-binding a port occupied only by `TIME_WAIT` sockets (while still forbidding two active `LISTEN` sockets on the same IP:port unless `SO_REUSEPORT` is explicitly enabled to shard incoming traffic across worker processes).

### Production pitfalls: `getaddrinfo()` and address families

Hard-coding `AF_INET` and raw dotted-quad strings breaks as soon as a deployment moves to an IPv6-only Kubernetes pod or multi-homed host. Real clients and servers call **`getaddrinfo(host, port, hints)`**, which resolves DNS names and returns an ordered list of IPv6 and IPv4 candidate socket addresses (`AF_INET6` and `AF_INET`), letting the caller iterate until `connect()` succeeds. On Linux, binding a single `AF_INET6` wildcard socket (`::`) with `IPV6_V6ONLY = 0` (the default on most Linux kernels) accepts both IPv6 clients and IPv4 clients mapped as `::ffff:192.0.2.1` through one unified listening descriptor, avoiding duplicate accept loops while keeping firewall rules and observability clean.

### Minimal runnable Python TCP echo server

```python
import socket

def run_echo(host="127.0.0.1", port=9000):
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as srv:
        srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        srv.bind((host, port))
        srv.listen(128)
        while True:
            conn, addr = srv.accept()  # blocks until a client completes 3-way handshake
            with conn:
                while chunk := conn.recv(4096):
                    conn.sendall(chunk)  # loops until all bytes are queued

# run_echo()
```

Note **`sendall()`** vs **`send()`**: raw `send()` may queue only *part* of the buffer when the kernel send buffer is nearly full and return the count actually written. `sendall()` loops internally until every byte is handed off (or raises on error). Also notice `shutdown(SHUT_WR)` vs `close()`: `shutdown(SHUT_WR)` sends a TCP `FIN` while still letting you drain any remaining reply bytes from the peer (**half-close**), whereas `close()` decrements the FD reference count and releases the socket once it hits zero.

<details class="answer">
<summary>Check: What does `conn.recv(4096)` returning `b""` (0 bytes) mean on a blocking TCP socket?</summary>

It signals **clean EOF**: the peer sent a TCP `FIN` (closing its sending side) and no further bytes will ever arrive. (On a non-blocking socket with no data yet, the OS raises `BlockingIOError` / `EAGAIN` instead of returning 0 bytes.)
</details>
