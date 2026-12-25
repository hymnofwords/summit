---
id: OS-02.04
title: "Multiprocess vs multithread vs event-driven design"
level: L3
hard: false
prereqs: ["OS-02.03"]
cues: ["multiprocess vs multithread", "thread pool", "event loop", "epoll", "kqueue", "io_uring", "C10K problem", "fault isolation", "hybrid architecture"]
---

> [!story] Three ways to run a busy restaurant
> **Multiprocess** gives every waiter their own private kitchen—if one starts a fire, nobody else gets burned, yet building 100 kitchens wastes space. **Thread-per-request** puts 100 waiters in one kitchen—fast sharing, yet waiters spend half their time bumping elbows at the stove (**lock contention & context switching**). **Event loop** hires 1 nimble waiter per core who takes an order, drops it at the kitchen window, and immediately serves the next table without ever standing idle staring at a frying pan!

When building a real system—a web server, browser, database, or compiler—choosing the right concurrency architecture shapes reliability, memory usage, and throughput.

### Comparing the four classic server architectures

| Model | Concurrency Unit | Memory / Conn | Isolation | CPU Parallelism | Bottleneck / Risk |
|---|---|---:|---|---|---|
| **Multiprocess** (prefork) | Separate OS process | High (MiB+) | **Strongest** | Full | Memory cost, IPC overhead |
| **Thread-per-connection** | OS thread | Medium–High (stack + kernel) | Low | Full | Context switches, locks, stack RAM at >10k conns |
| **Thread pool** | Fixed $K$ worker threads + work queue | Low (bounded!) | Low | Full | Queueing delay if all $K$ threads block on slow I/O |
| **Event loop (`epoll`/`kqueue`)** | Single/few threads multiplexing non-blocking FDs | **Tiny** (KiB) | Low | 1 core/loop (scale with $N$ loops) | One accidental blocking/CPU op freezes whole loop! |

### Sizing a thread pool

A **thread pool** eliminates repeated thread creation/teardown overhead and caps memory/context-switch thrashing:
- **CPU-bound tasks** (video encoding, compression, sorting): size pool to **`num_cores`** (or `num_cores + 1`). Adding 100 threads on 8 cores only wastes time context-switching and thrashing caches!
- **I/O-bound tasks** (HTTP calls, SQL queries): size higher because threads spend most of their time sleeping—rough starting rule:
  $$N_{\text{threads}} \approx N_{\text{cores}} \times \left(1 + \frac{T_{\text{wait}}}{T_{\text{compute}}}\right)$$
  (or better yet, switch to **non-blocking `async` I/O** so a handful of threads handle 100,000+ idle sockets!).

### How modern event loops beat the C10K problem

Older `select()`/`poll()` syscalls scanned an array of *all* 10,000 file descriptors on every wakeup—$O(N)$ per event! Modern kernel APIs (**Linux `epoll`**, **macOS/BSD `kqueue`**, **Windows IOCP**) keep the watched set inside the kernel and return *only* the ready descriptors—**$O(\text{ready})$**!

Even newer, **Linux `io_uring`** uses lockless **submission/completion ring buffers** shared between user space and kernel (just like NVMe DMA queues in [[ARC-07.02]]!), enabling asynchronous file **and** network I/O with near-zero syscalls!

### Real-world hybrids get the best of every world

Most legendary production systems combine models:
- **Nginx**: **multiprocess** (1 worker process per core—strong isolation, zero shared-lock contention) where *each* worker runs an **`epoll` event loop** handling tens of thousands of connections!
- **Chromium / Firefox**: **multiprocess** for security/crash isolation (tabs, GPU, network, extensions in sandboxed processes), with **multiple threads + event loops** inside each process.
- **Node.js / libuv**: single JS **event loop** for network I/O, backed by a small **thread pool** for blocking disk/DNS calls.
- **PostgreSQL**: **multiprocess** (with shared-memory buffer pool) for fault isolation; **MySQL / SQLite-servers**: mostly **multithreaded**.

### Common mistakes

> [!watch] Using `cpu_count * 10` threads for CPU-bound matrix/hash work
> Extra runnable threads past core count cannot invent extra ALUs; they only inflate scheduler latency, TLB/cache misses, and memory use.

> [!watch] Running a 500 ms synchronous regex or image resize on a Node.js / `asyncio` event loop
> While that single callback hogs the loop, every other user's HTTP request times out! Offload CPU-heavy work to a separate worker thread pool or process pool.

### Check yourself

<details class="answer">
<summary>A service receives 50,000 mostly-idle WebSocket connections on an 8-core server. Which model uses the least memory and scales best?</summary>

An **event loop** (or **8 event-loop worker processes/threads**, one per core, using `epoll`/`kqueue`/`io_uring`). It needs only a few KiB per connection instead of dedicating 50,000 OS thread stacks!
</details>

<details class="answer">
<summary>Using the sizing formula, roughly how many threads saturate an 8-core CPU if each request spends 10 ms computing and 90 ms waiting on an external database (blocking I/O)?</summary>

$8 \times (1 + 90 / 10) = 8 \times 10 = \mathbf{80}$ threads (subject to tuning and database connection limits).
</details>
