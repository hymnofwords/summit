## The 60-second version

An operating system stands between programs and hardware. It does two jobs. It **hides** awkward devices behind simple things such as files and processes. It **shares** the processor, memory and devices so that programs cannot damage one another.

- The **kernel** is the part with full control. Everything else, including the desktop and the shell, asks it for services ([[OS-01.01]]).
- The processor has two modes. Programs run in **user mode** and reach the kernel only through **system calls** ([[OS-01.02]]).
- A **process** is a program in execution, with its own code, data, **heap** and **stack** ([[OS-01.03]]).
- A **timer interrupt** lets the kernel switch processes many times a second, so one core seems to run many programs ([[OS-01.04]]).
- At power-on, firmware loads a boot loader, which loads the kernel, which starts the first process ([[OS-01.04]]).

When a program misbehaves, ask which boundary it is crossing: its own memory, a request to the kernel, or the shared use of the processor.

## Use this when

**A program crashes with a memory error** such as a segmentation fault or stack overflow. The layout of a process explains both ([[OS-01.03]]).

**Output disappears or arrives late.** Buffering and system calls are involved ([[OS-01.02]]).

**A program is slow while reading or writing.** Count the trips into the kernel ([[OS-01.02]]).

**A machine stutters or one task starves another.** Think about time slices, blocked processes and cores ([[OS-01.04]]).

**You are told "permission denied".** The kernel checked who you are against what the file allows ([[OS-01.02]]).

**You are choosing between threads and processes.** Processes give safety through separation. Threads give speed through shared memory, at the price of care ([[OS-01.04]]).

**A program behaves differently when its output goes to a file.** Buffering rules change with the destination ([[OS-01.02]]).

**Not this topic:** the details of processes and threads, scheduling rules, locks, paging and file systems each have their own topic in Operating Systems. The bits themselves are explained in [[ARC-01]].

This topic is the map. The later ones are the detailed tour of each region on it, one at a time.

### What happens when you press Save?

Imagine two editors trying to save a file in the same folder. One succeeds and the other gets a permission error. How can the disk know which editor to trust?

The operating system checks the request using the identity and permissions attached to the running program. It can reject the request before sending anything to the disk. For an allowed write it can hold the bytes in memory until storage catches up. Permission to write and durable storage are two separate milestones.

## When you're stuck on a problem like this

1. **Is it one process or several?** Variables are private to a process. Sharing needs an explicit mechanism ([[OS-01.03]]).
2. **Did the crash happen on a particular line?** An address outside your own memory means a bad pointer or index. A very deep call chain means stack overflow ([[OS-01.03]]).
3. **Did a call fail quietly?** Check the return value of every file or network operation ([[OS-01.02]]).
4. **Is the processor busy or waiting?** High use means computing. Low use with slowness means waiting for disk, network or a lock ([[OS-01.04]]).
5. **Is memory growing without limit?** Look for data that is kept and never released ([[OS-01.03]]).
6. **Does the fault appear only sometimes?** Suspect timing: two tasks touching the same data ([[OS-01.04]]).
7. **Watch it.** A tool that lists system calls, or the system's task monitor, usually shows what the program is really doing ([[OS-01.02]]).

### Three small cases

**A script reports success although half its work failed.** Each command returned an exit code that nobody checked, so the last success hid the earlier failure. Stop at the first non-zero code.

**A service slows down over several days and recovers when restarted.** Something accumulates: memory that is never freed, or files that are never closed. A restart is a cure only until it fills again.

**A program that worked with small input crashes with large input.** A large local array or a deep recursion has outgrown the stack. Move the data to the heap, or replace recursion with a loop.

Each case is solved by asking what the operating system is keeping for the program, and when it gets it back.

## Cheat card

| word | meaning |
|---|---|
| kernel | the core of the OS, running with full power |
| user mode | restricted mode in which programs run |
| system call | the only way a program asks the kernel for a service |
| driver | software that operates one kind of device |
| process | a running program with its own memory |
| stack | frames for active function calls; fixed maximum size |
| heap | memory requested and released while running |
| interrupt | a signal that makes the processor run a handler |
| context switch | saving one process and resuming another |
| blocked | waiting for an event; not using the processor |
| boot loader | the small program that loads the kernel |

**Rules of thumb.**

- A system call costs far more than a function call, so read and write in large pieces.
- Check every result that can fail.
- Large arrays do not belong on the stack.
- Waiting should be done by sleeping, not by looping.
- Concurrency is taking turns; parallelism is doing things at the same instant.

**Commands worth knowing on Linux.**

| command | shows |
|---|---|
| `ps` or `top` | the processes and what they use |
| `strace` | the system calls a program makes |
| `echo $?` | the exit code of the last command |
| `ulimit -s` | the stack size limit |

**Check you have it.** You should be able to explain why a program cannot read another program's memory, what happens between pressing a key and a letter appearing, and why an endless loop does not freeze the whole computer.

**A route through the topic.** Read the lessons in order. The first gives the purpose, the second the boundary that enforces it, the third what lives behind that boundary, and the fourth how many such things share one machine.

### What this topic leads to

Each idea here opens into a larger subject. How to choose which process runs next leads to **scheduling**. What goes wrong when threads share data leads to **synchronisation** and **deadlock**. How each process can have its own map of memory leads to **virtual memory** and **paging**. How bytes survive a power cut leads to **file systems**. How one machine pretends to be many leads to **virtual machines and containers**.

You will meet the same pattern in all of them: a scarce or awkward resource, a simpler picture offered to programs in place of it, and rules that the hardware helps to enforce.

### Following one keypress

It is worth tracing a single letter from your finger to the screen, because it uses every idea in this topic.

1. The keyboard sends a signal, and an **interrupt** makes a core stop what it was doing.
2. The keyboard **driver**, inside the kernel, reads which key it was.
3. The kernel finds the **process** that has the focus. That process was **blocked**, waiting for input, and now becomes ready.
4. The **scheduler** soon gives it a core, after restoring its saved state.
5. The program's **system call** returns with the character. Back in **user mode**, it updates its text in the **heap**.
6. It asks for the window to be redrawn, which crosses into the kernel again, and a graphics driver changes the pixels.

All of this happens in a few thousandths of a second, while other programs continue to take their turns. If any step is slow, you feel it as a sluggish keyboard, though the keyboard itself is rarely at fault.

### Questions people often ask

**Is Android an operating system?** Yes. It combines the Linux kernel with its own libraries, runtime and user interface.

**Why do computers need restarting after some updates?** Replacing the running kernel while everything depends on it is difficult, so most systems load the new one at the next boot.

**Does more memory make a computer faster?** Only if it was short of memory. When memory runs out, the system moves data to the disk and back, which is very slow. Once everything fits, extra memory changes little.

**Why can one program slow down everything else?** Protection stops it from damaging others, but it still competes for the same cores, memory and disk. A program that reads the disk without pause makes every other program wait longer for it.

**Can I write my own operating system?** Yes, and it is a classic learning project. A tiny one that boots, prints text and switches between two tasks can be built in a few thousand lines.
