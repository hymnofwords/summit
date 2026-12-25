---
id: OS-02.01
title: "The process abstraction, PCB and lifecycle"
level: L2
hard: false
prereqs: ["OS-01.03"]
cues: ["process", "PCB", "process control block", "task_struct", "process states", "ready running blocked", "zombie process", "orphan process", "context switch", "address space layout"]
---

> [!story] The paused chess games in a library
> A single grandmaster plays 30 opponents at once (**one CPU core, 30 processes**). She looks at Board 7, plays a move, notes down the board state and clock time, walks to Board 8, and picks up right where she left off. Nothing on Board 7 changes while she is away. The **Process Control Block (PCB)** is that clipboard sheet holding everything needed to resume any game seamlessly.

A **program** is a passive file sitting on disk (ELF/PE/Mach-O bytes). A **process** is an active, living instance of that program—complete with its own private virtual memory, CPU register snapshot, execution state, and OS resources.

![Single-threaded process address space (Text, Data/BSS, Heap, Stack) compared with a multi-threaded process sharing heap, data, and text across separate thread stacks.](img/overview.svg)

### Memory layout of a process

Every process sees the illusion of owning one contiguous virtual address space:

```text
High addresses
  +---------------------------+
  | Kernel space (mapped,     |  (inaccessible from user mode!)
  | ring-0 only)              |
  +---------------------------+
  | Stack  (grows DOWN v)     |  local vars, return addresses, argv/envp
  |            ...            |
  |        (unmapped)         |
  |            ...            |
  | Heap   (grows UP ^)       |  malloc / new dynamic allocations
  +---------------------------+
  | .bss                      |  zero-initialised globals
  | .data                     |  initialised globals/statics
  | .rodata                   |  read-only string literals/constants
  | .text                     |  executable machine instructions (R+X)
  +---------------------------+
Low addresses (0x0 unmapped guard page to catch NULL dereferences!)
```

### The Process Control Block (PCB)

Inside the kernel (called `task_struct` on Linux), each process is represented by a **PCB** containing:
- **Identifiers**: PID (process ID), PPID (parent PID), UID/GID (user/group ownership).
- **Scheduling state**: `ready`, `running`, `blocked`, priority, accumulated CPU time.
- **CPU context**: saved general-purpose registers, `PC`, `sp`, status flags.
- **Memory management**: pointer to the top-level **page table** (e.g., `CR3` register value on x86-64), memory segment descriptors.
- **I/O & IPC state**: open **file descriptor table**, current working directory, signal handlers/pending signals, controlling terminal.

### Process state transitions

```text
  [NEW] ---> [READY] <---(preempted / time slice expired)--- [RUNNING] ---> [TERMINATED / ZOMBIE]
                ^                                                |
                |                                                | (wait for I/O, sleep, lock)
                +---(I/O complete / event fired)--- [BLOCKED] <--+
```

- **Ready**: runnable and waiting in the scheduler's queue for a CPU core.
- **Running**: actively executing instructions on a core right now.
- **Blocked (Waiting / Sleeping)**: cannot run even if a core is free—waiting for disk I/O, network data, a timer, or a mutex.
- **Zombie (`Z` / `<defunct>`)**: execution has finished, memory and open files are freed, **yet the PCB slot stays** solely to hold the process's **exit code** until its parent calls `wait()`!
- **Orphan**: a still-running child whose parent died first. Unix reparents orphans immediately to **PID 1** (`init` / `systemd` / subreaper), which periodically reaps them so zombies never leak forever.

### What actually happens during a context switch?

A **context switch** transfers a CPU core from Process A to Process B:
1. Trap/interrupt enters kernel mode on A's kernel stack; hardware/kernel saves A's user registers into A's PCB.
2. Scheduler chooses Process B from the ready queue.
3. Kernel switches **page-table base register** (`CR3` / `TTBR0`) to B's address space and switches to B's kernel stack.
4. Kernel restores B's saved registers and executes `iretq`/`eret` to resume B in user mode.

**Direct cost** is ~1–5 microseconds. **Indirect cost** is often much larger: B's cold working set replaces A's hot **L1/L2/L3 cache lines**, **branch-predictor state**, and **TLB entries** (mitigated somewhat by ASID/PCID tags, [[OS-06.03]]).

### Common mistakes

> [!watch] Confusing a *zombie* with a *running* process eating RAM/CPU
> You cannot `kill -9` a zombie—it is **already dead**! Its memory is gone; only a tiny kernel PCB entry remains waiting for its parent to reap it (or for its parent to exit so PID 1 reaps it).

> [!watch] Confusing a mode switch with a full context switch
> Making a `syscall` (`read`) switches from user mode to kernel mode and back **within the same process**—much cheaper than switching to a *different* process (no page-table swap!).

### Check yourself

<details class="answer">
<summary>Why is address `0x0` intentionally left unmapped in almost every OS process address space?</summary>

So any accidental `NULL` pointer dereference immediately triggers a hardware **page fault** (`SIGSEGV`) instead of silently reading or corrupting valid code or data!
</details>

<details class="answer">
<summary>A process calls `read()` on a disk file not in cache. Trace its state transitions until the instruction after `read()` runs.</summary>

`RUNNING` → (syscall traps, I/O issued) → `BLOCKED` → (disk DMA completes, IRQ fires, driver wakes process) → `READY` → (scheduler dispatches it) → `RUNNING`.
</details>
