## The 60-second version

A **socket** is the OS file-descriptor abstraction connecting your program to the kernel's TCP/UDP stack ([[OS-01]]). Correct network software respects the brutal realities of byte streams, partial I/O, slow peers, and silent drops.

- **Socket lifecycle:** A TCP server runs `socket → setsockopt(SO_REUSEADDR) → bind → listen → accept` (spawning a *new* fd per client); a client runs `socket → connect`. Kernel queues separate incomplete `SYN`s from completed `accept` connections ([[NET-09.01]]).
- **Framing and endianness:** `send()` and `recv()` **may transfer fewer bytes than requested** and never preserve message boundaries. Always loop until done, frame messages with a **length prefix** or delimiter, and encode multi-byte integers in **network byte order (big-endian)** ([[NET-09.02]]).
- **Concurrency:** Thread-per-connection hits memory/context-switch limits at scale. Event loops use non-blocking sockets with **`epoll`** (Linux) or **`kqueue`** (BSD/macOS) for $O(1)$ readiness notifications across tens of thousands of sockets (**C10K**) ([[NET-09.03]]).
- **Resilience:** Never make an unbounded network call. Set **connect + read + write timeouts**, retry safely with **exponential backoff + full jitter**, attach **idempotency keys** to mutations, bound queues for **backpressure**, and watch **Nagle + delayed ACK** stalls ([[NET-09.04]]).
- **Debugging:** `ss -tulnp` / `ss -ti` show socket states and queues; `tcpdump` captures wire packets via BPF filters; `curl -w` breaks down DNS, TCP, TLS, and TTFB timings ([[NET-09.05]]).

## Use this when

**A parser intermittently crashes with truncated JSON.** You treated one `recv()` as one full message instead of looping on a framed length prefix ([[NET-09.02]]).

**Server restart fails with `EADDRINUSE`.** Set `SO_REUSEADDR` before `bind()` so leftover `TIME_WAIT` sockets do not block restart ([[NET-09.01]]).

**Small RPC requests show mysterious 40 ms or 200 ms pauses.** You hit **Nagle's algorithm + delayed ACK** interaction — set `TCP_NODELAY` or combine header+body into one `writev` ([[NET-09.04]]).

**One slow downstream service hangs your entire web server.** Missing timeouts and unbounded thread pools/queues cascade into total exhaustion ([[NET-09.04]]).

**Not this topic:** TCP state machine theory and RTT math live in [[NET-05]]; distributed retry storms and partial failure live in [[DIS-03]].

### One door and many conversations

A server listens on port 8000. Two students connect at once. If the server accepts the first connection, who is left listening for the second?

Accepting returns a new connected socket. The original socket stays available for future arrivals. Both connected sockets can use local port 8000 because the operating system also knows the remote address and port for each conversation. Draw one waiting line and a separate pair of streams for each student.

## When you're stuck on a problem like this

Follow the standard systems debugging loop from socket state to wire bytes.

1. **Check listening sockets and queues:** `ss -ltnp` reveals the bind address (`127.0.0.1` vs `0.0.0.0`!), `Recv-Q` (pending accepts), and `Send-Q` (backlog limit) ([[NET-09.01]], [[NET-09.05]]).
2. **Isolate latency by stage:** Run `curl -w` to separate DNS lookup, TCP connect, TLS handshake, and server processing (TTFB) ([[NET-09.05]]).
3. **Capture the wire:** Use `tcpdump -nn -i any port 8080` to verify whether packets actually leave, return `RST`, or stall mid-handshake ([[NET-09.05]]).
4. **Verify framing loops and `EAGAIN`:** Ensure non-blocking code handles partial reads/writes and drains completely under edge-triggered `epoll` (`EPOLLET`) ([[NET-09.02]], [[NET-09.03]]).

### Three small cases

**A Docker app listens on port 8080 yet refuses connections from the host.** It bound to `127.0.0.1` (container loopback only) instead of `0.0.0.0` / `::`.

**A microservice works fine in tests with 10 clients, then stalls under 5,000 idle WebSockets.** `ulimit -n` file descriptor limit (default 1024) exhausted, or `select()` hit its 1024-fd `FD_SETSIZE` ceiling. Raise `nofile` limits and use `epoll`/`kqueue`.

**Retrying a failing database causes a 10× traffic spike right as it recovers.** Synchronized clients retried simultaneously on fixed intervals. Add **full jitter** and a retry budget / circuit breaker.

### Multiplexing APIs compared

| Syscall | OS | Complexity per poll | Max fds | Trigger modes |
|---|---|---|---|---|
| `select` | POSIX | $O(N)$ | `FD_SETSIZE` (often 1024) | Level |
| `poll` | POSIX | $O(N)$ | Memory-limited | Level |
| **`epoll`** | Linux | **$O(\text{ready})$** | Memory-limited | Level + Edge |
| **`kqueue`** | BSD/macOS | **$O(\text{ready})$** | Memory-limited | Level + Edge |
| **`io_uring`** | Linux 5.1+ | Completion-based | Memory-limited | Async submission |

## Cheat card

- **Server syscall order:** `socket() → setsockopt(SO_REUSEADDR) → bind() → listen() → accept() → recv()/send() → close()`.
- **TCP byte-order helpers:** `htons`/`ntohs` (16-bit), `htonl`/`ntohl` (32-bit) — network byte order is **big-endian** (`!` in Python `struct`).
- **Common errnos:** `EADDRINUSE`, `ECONNREFUSED`, `ECONNRESET`, `ETIMEDOUT`, `EPIPE`, `EAGAIN`/`EWOULDBLOCK`, `EMFILE` (out of fds).
- **Full-jitter backoff:** `sleep = random(0, min(cap, base * 2^attempt))`.
- **Disable Nagle:** `sock.setsockopt(IPPROTO_TCP, TCP_NODELAY, 1)`.
- **Quick `ss` flags:** `ss -tulnp` (listening sockets + processes), `ss -ti` (TCP cwnd/rtt/retrans), `ss -s` (summary counts).
