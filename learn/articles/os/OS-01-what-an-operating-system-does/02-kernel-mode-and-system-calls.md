---
id: OS-01.02
title: "Kernel mode and system calls"
level: L1
hard: false
prereqs: [OS-01.01]
cues: ["system call", "user mode and kernel mode", "privileged instruction", "trap", "why is a system call expensive", "syscall", "POSIX", "file descriptor", "open read write close", "permission denied", "segmentation fault", "buffering output", "strace", "context switch cost"]
---

> [!story] The bank counter
> In a bank, customers stand on one side of a thick counter and the vault is on the other. A customer cannot walk in and take her money, even though it is hers. She fills in a slip and passes it under the glass. The clerk checks her signature and her balance, goes to the vault, and hands back notes or a polite refusal. The counter is slower than helping herself would be. It is also the reason she finds her money still there next week.

The last lesson said programs must ask the operating system for anything involving shared resources. A promise to ask is not enough. A faulty or hostile program would not ask. The rule has to be enforced by something a program cannot argue with: the processor itself.

This lesson shows how the hardware makes the boundary real, what happens during a **system call**, and why programmers care how often they cross it.

### The picture: the counter and the slip

> [!picture] Two sides of a counter
> Every request crosses the same guarded opening.
>
> | At the bank | In the computer |
> |---|---|
> | the public side of the counter | **user mode** |
> | the vault side | **kernel mode** |
> | the slip under the glass | a **system call** with its arguments |
> | the slot in the counter | the **trap** instruction, the only way through |
> | checking the signature and balance | the kernel validating the request |
> | "insufficient funds" | an error code returned to the program |
>
> **Where the picture breaks.** The clerk is a separate person. In a computer the same processor core does both jobs: it changes its own mode, does the kernel's work, then changes back.

![A read request in user mode traps into kernel mode, where it is checked and carried out, then control returns to user mode with the result.](img/syscall.svg)

### Two modes in the hardware

A processor keeps a small piece of state that says which **mode** it is in.

- In **user mode**, ordinary instructions work: arithmetic, comparisons, jumps, reading and writing the program's own memory. A set of dangerous instructions is refused.
- In **kernel mode**, everything is allowed, including talking to devices and changing which memory each program may see.

The refused instructions are called **privileged**. Examples are stopping the processor, turning off interrupts, and changing the memory maps. If a user program tries one, the processor does not carry it out. It raises a fault and hands control to the kernel, which normally ends the program.

> [!why] Why the hardware must do this
> Suppose protection were only a convention that libraries follow. A program could write its own instructions and skip the library. Because the processor checks the mode on every privileged instruction, there is no way around it from inside user mode. The only route to more power is a door that the kernel itself set up, at an address the kernel chose.

### The system call, step by step

A program asks the kernel to read from a file. Here is what happens.

1. The program places a **number** that identifies the wanted service, plus the arguments, in agreed registers. Registers are the processor's small, fast storage slots.
2. It runs a special **trap** instruction.
3. The processor switches to kernel mode and jumps to a fixed entry point inside the kernel. The program does not get to choose where.
4. The kernel saves the program's state so it can be restored.
5. It **checks** everything: does this file number belong to this process? Is the destination buffer really inside this process's memory?
6. It does the work, or decides the program must wait.
7. It puts the result, or an error code, where the program will look for it.
8. It switches back to user mode and resumes the program at the next instruction.

The checking in step 5 matters more than it appears. A program could pass the address of kernel memory as its buffer, hoping the kernel will overwrite itself. A careful kernel refuses.

### A small family of calls

Unix-like systems build a great deal from a handful of calls. The standard that describes them is called **POSIX**.

| call | what it asks for |
|---|---|
| `open` | give me access to this named file |
| `read` | copy some bytes from it into my memory |
| `write` | copy some bytes from my memory into it |
| `close` | I am finished |
| `fork` | make a copy of this process |
| `exec` | replace this process's program with another |
| `wait` | pause until a child process ends |
| `mmap` | add a region to my address space |
| `exit` | end this process |

`open` returns a small whole number called a **file descriptor**. It is a ticket. The program shows the ticket in later calls, and the kernel looks up what it stands for. Every process starts with three tickets already open: 0 for input, 1 for output and 2 for error messages.

Windows provides the same services under different names, such as `CreateFile` and `ReadFile`.

#### Example: copying a file

The whole job fits in a few lines of pseudocode.

```pseudo
in  = open("photo.jpg", for reading)
out = open("copy.jpg", for writing, create if missing)
repeat
    n = read(in, buffer, 65536)
    if n = 0: stop            the end of the file
    write(out, buffer, n)
close(in)
close(out)
```

Notice that `read` says how many bytes it actually delivered. It may be fewer than requested, and zero means the file has ended. A robust program also checks `write`, which may accept only part of the data, and checks both `open` calls for failure.

### The price of crossing

A system call is not a normal function call. The processor must change mode, save state, validate arguments and later restore everything. A plain function call takes a few billionths of a second or less. A system call commonly takes hundreds of times longer, even when the work requested is tiny.

This has a practical consequence: **ask for much at once**.

#### Example: writing a million characters

| method | system calls | relative speed |
|---|--:|---|
| one `write` for every character | 1 000 000 | very slow |
| collect 4096 characters, then `write` | about 245 | fast |

The second method is called **buffering**. Language libraries do it for you: output is gathered in memory and sent in large pieces. It explains a puzzle that beginners meet. A program prints a message, then crashes, and the message never appears. It was still sitting in the buffer. **Flushing** the buffer forces the call to happen.

It also explains why competitive programmers turn off the synchronisation between C and C++ streams and avoid `endl` in long loops: `endl` flushes every time, so every line becomes a system call.

### Faults: the other way into the kernel

A program also enters the kernel without meaning to. Dividing an integer by zero, running a privileged instruction or touching memory that is not yours causes a **fault**. The processor switches to kernel mode exactly as for a system call, and the kernel decides what to do.

The best known case on Unix is the **segmentation fault**. The program used an address outside its own map. The kernel ends it. Nothing else on the machine is harmed, which is the whole point of the design.

Not every fault is an error. When a program touches memory that the OS has set aside but not yet filled, the kernel fills it and lets the instruction run again. The program never knows.

### Watching the calls

You can see system calls on a real machine. On Linux the tool `strace` prints each one as a program runs:

```bash
strace -c ls
```

With `-c` it counts them. Listing a folder takes dozens or hundreds of calls: loading libraries, opening the folder, reading its entries, writing the text. It is a quick way to discover what a mysterious program is doing.

### Permissions

When the kernel receives `open`, it also asks who is asking. Each process carries the identity of a user. Each file records who owns it and what the owner, a group and everyone else may do: read, write or execute. A request that the rules forbid returns an error such as "permission denied".

The administrator account, called `root` on Unix, passes these checks. This is why running everyday programs as root is dangerous: a mistake then has nothing to stop it.

### Libraries stand in front of the calls

You rarely write a system call yourself. A language library offers friendlier functions and makes the calls for you. The function `printf` formats text, collects it in a buffer and eventually calls `write`. The function `malloc` hands out small blocks from a large region, and asks the kernel for more only when that region is used up.

This layer matters for speed and for portability. A program written against the library runs on Linux and Windows, because each system's library translates the same function into its own calls. It also means that the number of system calls a program makes can be far smaller than the number of input and output statements in its source.

#### Example: two programs that print the same thing

The first writes each of 10 000 lines and flushes after every line. The second writes the same lines and lets the library decide when to send them. Their output is identical. The first enters the kernel 10 000 times, while the second may enter it a few dozen times. To a person watching the screen both look instant. In a loop of ten million lines, only one of them finishes in reasonable time.

When output is sent to a terminal, many libraries flush at each new line so that a person sees progress. When output is redirected to a file, they wait for the buffer to fill. A program can therefore behave differently in the two cases, which is worth remembering while debugging.

### What the kernel remembers for you

For every process the kernel keeps a record: its id, its owner, its memory map, its open file descriptors, its current folder and its state. A system call changes or reads this record. That is why closing a file matters, and why a child process made by `fork` starts with copies of the parent's open files. The record disappears when the process ends and has been collected.

### Common mistakes

> [!watch] Ignoring the return value
> Every call can fail: the file is missing, the disk is full, permission is refused. A program that does not check carries on with nonsense.

> [!watch] Assuming read fills the whole buffer
> It returns the number of bytes actually delivered. Over a network that is often less than you asked for. Loop until you have what you need.

> [!watch] Forgetting to close
> Each open file descriptor uses a slot, and there is a limit. A long-running server that never closes files eventually cannot open any.

> [!watch] Printing inside a hot loop with a flush each time
> Each flush is a system call. Collect the output and write it once.

> [!watch] Believing user mode protects you from yourself
> It protects other programs and the kernel. Your own program can still delete your own files, because you are allowed to.

### Check yourself

<details class="answer">
<summary>What stops a user program from jumping to any address in the kernel?</summary>

The trap instruction goes to a fixed entry point chosen by the kernel. A normal jump cannot enter kernel memory, which is not accessible in user mode.
</details>

<details class="answer">
<summary>Which mode is the processor in while your loop adds numbers?</summary>

User mode.
</details>

<details class="answer">
<summary>Why does the kernel check that your buffer address is inside your own memory?</summary>

Otherwise you could ask it to read a file into kernel memory or into another program, using its greater power on your behalf.
</details>

<details class="answer">
<summary>A program prints "starting" and then crashes, but nothing appears. Why might that be?</summary>

The text was still in an output buffer and was never written with a system call. Flush after important messages.
</details>

<details class="answer">
<summary>What does read return at the end of a file?</summary>

Zero bytes. An error is reported differently, with a negative result.
</details>

<details class="answer">
<summary>Is a segmentation fault caused by the program or by the operating system?</summary>

By the program, which used an address it may not use. The hardware detects it and the operating system ends the program.
</details>

### Change one thing

Take the copying example and change the buffer from 65 536 bytes to 1 byte. Predict the effect. The result is the same file, but the program now makes two system calls for every byte: millions for a single photo. It can easily run hundreds of times slower.

Nothing about the logic changed. Only the number of trips across the counter did, which is often the first thing to look at when a program that reads or writes a lot is slow.
