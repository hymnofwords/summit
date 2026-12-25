---
id: OS-02.02
title: "Creating and controlling processes: fork, exec, signals and IPC"
level: L2
hard: false
prereqs: ["OS-02.01"]
cues: ["fork", "exec", "execve", "wait", "waitpid", "copy on write", "COW", "POSIX spawn", "signals", "SIGTERM SIGKILL", "IPC", "pipe", "shared memory", "Unix shell redirection"]
---

> [!story] Photocopy the desk, rewire the phone, then swap the binder
> Why does Unix use two separate calls (`fork()` then `exec()`) to launch a program instead of one `CreateProcess()` call like Windows? Because that pause *in between* is where Unix shells perform magic: the child inherits the parent's open files, swaps `stdout` to point at a file or pipe, adjusts environment variables or permissions, and **then** loads the new program—with zero extra API complexity!

Unix process creation and **Inter-Process Communication (IPC)** are remarkably small, orthogonal primitives that compose cleanly.

### `fork()`, `exec()`, and `wait()`

1. **`fork()`**: creates a nearly exact clone of the calling process.
   - Returns **`0`** to the **child**.
   - Returns the **child's PID (`> 0`)** to the **parent**.
   - Returns `-1` on failure.
   - Both processes share open file descriptions (and even share the same file offset!), environment, and memory contents—yet live in **separate address spaces**.
2. **`execve(path, argv, envp)`**: does **not** create a new process! It **replaces** the calling process's `.text`, `.data`, `.bss`, heap, and stack with a brand-new program image from disk, keeping the **same PID** and open file descriptors (unless marked `FD_CLOEXEC`). On success, `exec` **never returns**.
3. **`waitpid(pid, &status, flags)`**: suspends the parent until the child terminates, retrieves its exit code, and frees the child's zombie PCB entry.

```pseudo
pid = fork()
if pid == 0:
    // Child: redirect stdout (fd 1) to "out.txt" BEFORE exec!
    fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC)
    dup2(fd, 1)
    close(fd)
    execve("/bin/ls", ["ls", "-l"], env)
    exit(127)                 // only reached if exec failed!
else:
    waitpid(pid, &status, 0)  // Parent waits and reaps zombie
```

### Copy-on-Write (COW): making `fork()` cheap

Historically, copying all 4 GiB of a parent's RAM during `fork()`—only for the child to throw it away 10 microseconds later via `exec()`—would be catastrophically wasteful.

Modern kernels use **Copy-on-Write (COW)**:
1. `fork()` copies only the parent's **page tables** (not the physical data frames!).
2. Every writable page in **both** parent and child is marked **read-only** with a kernel `COW` flag.
3. As long as both only *read*, they share the exact same physical RAM frames.
4. The instant *either* tries to **write** a page, the hardware raises a protection page fault: the kernel allocates **one** new physical frame, copies that single 4 KiB page, maps it writable for the writer, and resumes!

*(Note: `posix_spawn` and Linux `clone(CLONE_VM)` / `vfork` avoid even duplicating huge page tables on multi-gigabyte processes.)*

### Signals: asynchronous software interrupts

**Signals** deliver tiny notifications to a process:
- `SIGINT` (`2`): Ctrl+C from terminal (catchable/ignorable).
- `SIGTERM` (`15`): polite shutdown request (catchable—lets apps flush buffers).
- `SIGKILL` (`9`): immediate kernel termination (**cannot be caught, blocked, or ignored!**).
- `SIGSEGV` (`11`): invalid memory access.
- `SIGCHLD` (`17`): notifies parent that a child changed state/exited.

> [!watch] Calling non-async-signal-safe functions inside a signal handler
> Signals interrupt execution at arbitrary lines—even mid-`malloc()` holding the allocator lock! Calling `printf()` or `malloc()` inside a signal handler risks instant deadlock. Set a `volatile sig_atomic_t` flag and handle work in the main loop!

### Classic Inter-Process Communication (IPC)

Because processes cannot read each other's memory directly, they exchange data through kernel-brokered channels:

| IPC Mechanism | How it works | Scope | Speed | Notes |
|---|---|---|---|---|
| **Anonymous pipe (`\|`)** | Unidirectional kernel ring buffer | Related processes (inherited via `fork`) | High | `ls \| grep txt`; reader blocks when empty, writer when full |
| **Named pipe (FIFO)** | Pipe with a filesystem path | Unrelated local processes | High | No data hits disk |
| **Unix domain socket** | Bidirectional stream/datagram socket | Local machine | Very high | Supports passing **file descriptors**! |
| **Message queue** | Framed discrete messages with priority | Local processes | Medium | Preserves message boundaries |
| **Shared memory (`shm`/`mmap`)** | Maps the **same physical RAM frames** into multiple address spaces | Local processes | **Fastest** (zero kernel copy!) | Caller **must** add synchronisation (locks/atomics)! |
| **TCP/UDP socket** | Network stack | Local or across internet | Lower | [[NET-05]], [[NET-09]] |

### Common mistakes

> [!watch] Running `fork(); fork(); fork();` expecting 3 children
> Each `fork()` doubles the number of live processes! Three sequential unconditional `fork()` calls yield $2^3 = \mathbf{8}$ total processes (1 original + 7 descendants).

> [!watch] Forgetting to close the unused pipe end
> A pipe reader only sees **EOF** once **every** writer file descriptor referring to the write end is closed—including the parent's own unused copy! Leaving it open hangs readers forever.

### Check yourself

<details class="answer">
<summary>How many total processes exist after executing `fork(); if (fork() == 0) fork();`?</summary>

Start: 1 (`P0`).
- First `fork()`: 2 processes (`P0`, `P1`).
- Second `fork()` runs in both: produces 4 processes (`P0`, `P0c`, `P1`, `P1c`).
- Only the two children where the 2nd `fork()` returned `0` (`P0c`, `P1c`) run the 3rd `fork()`, adding 2 more.
Total: **6 processes**.
</details>

<details class="answer">
<summary>Why is `shared memory` faster than pipes for passing 100 MB images between two processes, yet trickier to use?</summary>

Pipes copy bytes twice (`user -> kernel buffer -> user`), whereas shared memory lets both processes read/write the same physical RAM pages directly (zero copies). However, pipes handle blocking and ordering automatically, while shared memory requires explicit mutexes/atomics to prevent data races.
</details>
