---
id: OS-02.03
title: "Threads and shared-memory execution"
level: L3
hard: false
prereqs: ["OS-02.02"]
cues: ["thread", "TCB", "thread control block", "shared vs private", "kernel thread", "user thread", "1:1 M:1 M:N threading", "green thread", "coroutine", "fiber", "thread-local storage"]
---

> [!story] Four cooks sharing one kitchen shelf
> Running four **processes** is hiring four cooks, each in a separate apartment building with identical pantries—safe, yet passing a bowl of flour means calling a courier (IPC). Running four **threads** puts all four cooks in **one kitchen**: they share the recipe binder, fridge, and pantry (**code, globals, heap, open files**), while each cook keeps their own cutting board and mental bookmark (**private stack, registers, `PC`**).

A **thread** is the smallest unit of CPU scheduling. One process starts with one main thread and can spawn additional threads sharing its exact virtual address space.

### Shared vs private state inside a process

```text
  Single Process Address Space
  +----------------------------------------------------------+
  | SHARED across all threads:                               |
  |   .text (code)  |  .rodata  |  .data/.bss  |  Heap       |
  |   Open file descriptors | Current dir | Signal handlers  |
  +----------------------------------------------------------+
  | PRIVATE per thread (each has its own TCB):               |
  |   [Thread 1: regs, PC, sp, Stack 1, TLS 1, signal mask]  |
  |   [Thread 2: regs, PC, sp, Stack 2, TLS 2, signal mask]  |
  |   [Thread 3: regs, PC, sp, Stack 3, TLS 3, signal mask]  |
  +----------------------------------------------------------+
```

Because **no page-table switch** happens when switching between two threads of the same process, thread context switches skip TLB flushes and share hot code/heap lines in L1/L2 caches—making them far lighter than process switches!

**The catch**: every shared variable becomes a potential **data race**! Two threads running `counter++` simultaneously can read the same value and lose updates unless protected by locks or atomics ([[OS-04]]).

### Threading models: `1:1`, `M:1`, and `M:N`

How do application-level threads map onto OS kernel-scheduled execution contexts?

| Model | Mapping | Pros | Cons | Real Examples |
|---|---|---|---|---|
| **1:1 (Kernel threads)** | 1 user thread = 1 OS kernel thread | True multicore parallelism; one blocking syscall does **not** freeze siblings | Higher memory (stack) & kernel syscall cost (~1–5 µs switch) | **Linux `pthread`/NPTL**, Windows threads, Java platform threads, Rust `std::thread` |
| **M:1 (Pure user threads / classic fibers)** | Many user threads on 1 OS thread | Tiny footprint, blazing nanosecond switch (no syscall!) | **Zero multicore parallelism**; one blocking syscall freezes **all** threads! | Early Java "green threads", Python single-threaded `asyncio` (non-blocking I/O required) |
| **M:N (Hybrid / green threads + work stealing)** | Many lightweight tasks multiplexed across $N$ OS worker threads ($\approx$ CPU cores) | Millions of cheap tasks **+ full multicore parallelism**! | Complex runtime scheduler; blocking FFI/syscalls must be isolated | **Go goroutines**, **Erlang/BEAM**, **Java Virtual Threads**, **Rust Tokio**, **.NET async** |

Why did **Go** and **Erlang** succeed with `M:N` where older OSes (Solaris M:N) struggled? Modern runtimes carefully use **non-blocking OS I/O (`epoll` / `kqueue` / `io_uring` / IOCP)** so tasks yield cooperatively on network waits instead of blocking kernel worker threads!

### Coroutines / `async-await` vs OS threads

- **OS threads (preemptive)**: the kernel timer can yank a thread off a core at **any** machine instruction. Great for CPU-bound work; requires careful locking everywhere.
- **Coroutines / `async` tasks (cooperative)**: tasks only suspend at explicit `await` points (I/O, timers, channels). Tiny memory footprint (~hundreds of bytes to a few KiB vs ~1–8 MiB reserved stack per OS thread), supporting **100,000–1,000,000+ concurrent connections** on a single machine!

### Thread-Local Storage (TLS)

Sometimes each thread needs its own private copy of a global-looking variable—such as `errno` (last error code), a random number generator state, or a per-thread memory allocator cache. **Thread-Local Storage (`thread_local`, `__thread`)** gives each thread a dedicated offset accessed via a dedicated CPU segment/base register (`fs` on x86-64, `tp` on RISC-V, `TPIDR_EL0` on ARM)—zero locks required!

### Common mistakes

> [!watch] Assuming pointers to stack locals are safe to pass to a newly spawned thread
> If the spawning function returns before the child thread reads the pointer, the child dereferences popped garbage memory! Always pass heap-allocated or safely scoped data.

> [!watch] Thinking Python threads run CPU-bound bytecode across multiple cores (classic CPython)
> Historically, CPython's **GIL (Global Interpreter Lock)** allowed only one thread to execute Python bytecode at a time (making threads useful for I/O, not CPU-bound Python—requiring `multiprocessing` or C extensions; newer free-threaded Python 3.13+ builds are lifting this limit).

### Check yourself

<details class="answer">
<summary>In an `M:1` pure user-level threading library, Thread A calls a synchronous blocking `read()` on a slow socket while Thread B is ready to compute. What happens?</summary>

The OS kernel only knows about the **one** kernel thread—it puts that entire thread into `BLOCKED` state! **Both Thread A and Thread B freeze** until the socket responds.
</details>

<details class="answer">
<summary>If Thread 1 of a process divides by zero or corrupts heap metadata, what happens to Thread 2 in the same process?</summary>

The signal/abort kills the **entire process**, terminating Thread 2 as well—because threads share a single fault domain and address space!
</details>
