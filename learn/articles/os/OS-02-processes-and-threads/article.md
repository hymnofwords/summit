## The 60-second version

A **process** is a running program inside its own isolated box (private address space, file descriptors, PID). A **thread** is an independent line of execution *inside* that box, sharing memory with its sibling threads.

- **Process Control Block (PCB)** stores everything needed to pause and resume a process: registers, `PC`, `sp`, page-table pointer, state (`ready`, `running`, `blocked`), and open files ([[OS-02.01]]).
- **Context switching** saves one process's state and loads another's—plus flushes/tags TLB and pollutes CPU caches, making process switches costlier than thread switches ([[OS-02.01]], [[OS-02.03]]).
- **Unix spawns via `fork()` + `exec()`**: `fork()` clones the process lazily with **copy-on-write (COW)** pages; `exec()` replaces its image; `wait()` reaps exit status and clears **zombie** entries ([[OS-02.02]]).
- **Threads share heap/code/globals/files** and keep private **stack, registers, `PC`, and TLS**. Real parallelism requires kernel-scheduled threads (`1:1` or `M:N`), not pure user-space `M:1` threads ([[OS-02.03]]).
- **Design choice**: processes for **fault/security isolation** (browser tabs); threads for **shared-memory multicore speed**; event loops/`async` for **tens of thousands of I/O-bound connections** ([[OS-02.04]]).

## Use this when

**You see `<defunct>` zombie processes accumulating in `ps`.** The parent forgot to call `wait()`/`waitpid()` to reap finished children ([[OS-02.01]], [[OS-02.02]]).

**You are wondering how a Unix shell redirects output (`ls | grep foo`).** The shell splits `fork()` and `exec()` so it can rewire file descriptors (`dup2`) in the child between those two calls! ([[OS-02.02]]).

**You are architecting a web server, crawler, or GUI app.** Pick between multiprocess, thread pool, event loop, or a hybrid (like Nginx workers or browser sandboxes) ([[OS-02.04]]).

**Not this topic:** CPU scheduling policies live in [[OS-03]], and locks/synchronisation live in [[OS-04]].

### Two bookmarks in one book

Picture an editor with one thread taking keystrokes and another counting words. Each needs to remember where it paused. Which things should they share?

Both need access to the document. Each needs its own place in the code and its own stack of unfinished calls. Now imagine deleting a paragraph halfway through the count. A private stack keeps the counter's local variables separate, but the document can still change underneath it. A snapshot gives the counter a stable version to read.

## When you're stuck on a problem like this

1. **List what is shared vs private.** Threads share heap, globals, code, and file descriptors; they do **not** share stacks or CPU registers ([[OS-02.03]]).
2. **Trace `fork()` return values carefully!** `fork()` returns `0` inside the **child**, the child's `PID > 0` inside the **parent**, and `-1` on error. Calling `fork()` $k$ times unconditionally creates $2^k$ processes! ([[OS-02.02]]).
3. **Remember buffered I/O across `fork()`.** Unflushed `stdout` buffers get duplicated into *both* parent and child, printing the same line twice! Flush before `fork()` ([[OS-02.02]]).
4. **Never block the single thread of an event loop.** One synchronous disk read or heavy CPU loop stalls all 10,000 concurrent connections simultaneously ([[OS-02.04]]).

### Three small cases

**`fork()`ing a 16 GiB database process just to run `/bin/date` works without copying 16 GiB.** Copy-on-write shares the page frames read-only until `exec()` immediately swaps the address space—only page-table metadata is briefly duplicated! (And `posix_spawn`/`vfork` skip even that.)

**One crashing plugin kills the entire desktop browser.** Early browsers ran plugins as threads in one process; a single null-pointer dereference wiped every open tab. Modern browsers run each tab/site in a separate sandboxed **process**.

**An app spawns 20,000 OS threads and crashes with `OutOfMemory`.** Each OS thread reserves a default 1–8 MiB virtual stack plus kernel stack memory; use a bounded **thread pool** or **async coroutines / event loop** instead.

### Which lesson to open

- PCB, memory layout, states, zombies, context switching: [[OS-02.01]].
- `fork`/`exec`/`wait`, COW, signals, pipes, and IPC: [[OS-02.02]].
- Threads, TCB, 1:1 / M:1 / M:N models, coroutines: [[OS-02.03]].
- Multiprocess vs multithread vs thread pools vs event loops: [[OS-02.04]].

## Cheat card

| Property | Process | Thread (within same process) |
|---|---|---|
| Address space (code/heap/globals) | **Private** (isolated) | **Shared** |
| Open file descriptors / signals | **Private** | **Shared** (signal mask per thread) |
| Stack & CPU registers / `PC` | Private | **Private** |
| Switch cost | Higher (address space / TLB + caches) | Lower (same page table / TLB!) |
| Crash impact | Contained to one process | Can crash **whole process** |
| Communication | IPC (pipe, socket, shm) | Direct reads/writes (**needs locks!**) |

**One sentence:** Processes give you walls for safety; threads give you shared rooms for speed.
