---
id: NET-09.03
title: "Non-blocking I/O, event loops and epoll"
level: L2
hard: true
prereqs: ["NET-09.01", "OS-01"]
cues: ["non-blocking socket", "EAGAIN", "C10K", "select", "poll", "epoll", "kqueue", "edge-triggered", "level-triggered", "reactor"]
---

How does a single server handle **10,000+ concurrent connections** (the classic **C10K problem**, Dan Kegel 1999) when most sockets sit idle waiting for the next client message?

### Why thread-per-connection hits a wall

Spawning one OS thread per connection works cleanly for a few hundred clients, yet each thread consumes megabytes of virtual stack memory, triggers expensive kernel context switches, and thrashes CPU caches under lock contention. At 50,000 idle WebSocket connections, thread overhead dwarfs the actual work.

### Non-blocking I/O and readiness multiplexing

Marking a socket **`O_NONBLOCK`** makes `recv()`/`send()`/`accept()` return immediately: if no bytes are ready, the kernel returns **`EAGAIN` / `EWOULDBLOCK`** instead of parking the thread. Rather than spinning in a CPU-burning loop, a single event loop asks the kernel: *"Sleep until at least one of these $N$ sockets becomes readable or writable."*

- **`select()` / `poll()`:** Pass the *entire* list of $N$ fds across the user–kernel boundary on **every call**, scanning all $N$ entries linearly — **$O(N)$ per wakeup** (`select()` also caps fds at `FD_SETSIZE`, usually 1024).
- **`epoll` (Linux) / `kqueue` (BSD, macOS):** Register each fd **once** inside a kernel red-black tree (`epoll_ctl`). Ready sockets append themselves to an internal **ready list** via interrupt/callback, so **`epoll_wait()` returns only active fds in $O(\text{ready})$ time!**

### Level-triggered vs edge-triggered

| Mode | When `epoll_wait` notifies | Developer requirement |
|---|---|---|
| **Level-triggered (LT, default)** | Fires *repeatedly* as long as data remains buffered | Safer; partial read simply fires again next loop |
| **Edge-triggered (ET, `EPOLLET`)** | Fires **once** when state *transitions* empty → readable | **Must loop `recv()`/`accept()` until `EAGAIN`**, or remaining bytes hang forever! |

```python
import selectors, socket

sel = selectors.DefaultSelector()  # picks epoll on Linux, kqueue on macOS

def on_accept(srv):
    conn, _ = srv.accept()
    conn.setblocking(False)
    sel.register(conn, selectors.EVENT_READ, on_read)

def on_read(conn):
    data = conn.recv(4096)
    if data:
        conn.sendall(data)  # production code queues partial writes on EVENT_WRITE!
    else:
        sel.unregister(conn)
        conn.close()

def run_reactor(port=9000):
    srv = socket.socket()
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    srv.bind(("127.0.0.1", port))
    srv.listen(128)
    srv.setblocking(False)
    sel.register(srv, selectors.EVENT_READ, on_accept)
    while True:
        for key, _ in sel.select():
            key.data(key.fileobj)
```

> [!watch] Never block the event loop!
> Because one thread serves thousands of sockets, **a single slow disk read, CPU-heavy loop, or synchronous DB driver** stalls *every* client simultaneously. Offload blocking work to bounded worker thread pools or use async-native drivers (`io_uring` on modern Linux handles disk + network asynchronously together).

<details class="answer">
<summary>Check: Under edge-triggered `epoll` (`EPOLLET`), 8 KB arrives on a socket and your handler calls `recv(4096)` only once before returning to `epoll_wait`. What happens to the remaining 4 KB?</summary>

The remaining 4 KB sits stranded in the kernel buffer — `epoll_wait` will **not** wake up again until *new* data arrives from the peer to cause another state transition! In ET mode you must loop `recv()` until it returns `EAGAIN`.
</details>
