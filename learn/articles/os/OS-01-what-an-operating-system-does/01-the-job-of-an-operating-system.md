---
id: OS-01.01
title: "The job of an operating system"
level: L0
hard: false
prereqs: []
cues: ["what is an operating system", "why do we need an OS", "kernel", "Linux Windows macOS", "resource manager", "abstraction of hardware", "device driver", "shell", "file abstraction", "process abstraction", "what does the kernel do", "operating system services", "isolation between programs"]
---

> [!story] The only kitchen in the building
> Forty cooks share one kitchen with four burners, one oven and one refrigerator. With no one in charge, two cooks reach for the same pan, someone leaves the oven on, and a third eats another's lunch. So the building hires a kitchen manager. She does not cook. She decides who gets which burner and for how long, keeps each cook's ingredients on a separate shelf, and locks the knife drawer until someone signs for it. A cook no longer needs to know how the gas line works. He asks for a burner, and one appears.

A computer has the same problem as the kitchen. There is one set of hardware: a few processor cores, a fixed amount of memory, a disk, a screen, a network card. There are dozens of programs that all want to use it at once. Something has to stand between them.

That something is the **operating system**, usually shortened to OS. Linux, Windows, macOS, Android and iOS are all operating systems. This lesson explains what they actually do, why programs are not allowed to touch the hardware themselves, and what the words kernel, driver and shell mean.

### The picture: the kitchen manager

> [!picture] One manager between many cooks and one kitchen
> The manager shares out scarce equipment and hides its awkward details.
>
> | In the kitchen | In the computer |
> |---|---|
> | the burners | the processor cores |
> | the shelves | memory |
> | the pantry | disk storage |
> | a cook | a running program, called a **process** |
> | the manager | the **kernel**, the core of the OS |
> | "I need a burner" | a **system call** |
> | the manual for one odd appliance | a **device driver** |
> | a locked knife drawer | protection: not every program may do everything |
>
> **Where the picture breaks.** A human manager watches the cooks all the time. The kernel usually does not run while your program runs. It gets control back only when the program asks for something, or when a hardware signal interrupts it.

![Four layers: applications, libraries and shell, the operating system kernel, and the hardware, with the system call boundary drawn above the kernel.](img/layers.svg)

### Two jobs: hide and share

Nearly everything an OS does falls under one of two headings.

**Hiding the hardware.** A disk does not know what a file is. It stores numbered blocks of bytes, and every model is driven slightly differently. Nobody wants to write a word processor that must know which block on which disk holds paragraph three. The OS presents a **file**: a named thing you can open, read and write. Behind that simple face it does the messy work.

**Sharing the hardware.** One processor core can run only one instruction stream at a time. The OS switches between programs so quickly that they all appear to run together. It gives each program its own slice of memory, so that one program's mistake cannot overwrite another's data.

| the raw hardware | what the OS shows programs instead |
|---|---|
| a processor core that runs one thing | as many **processes** and **threads** as you like |
| one block of physical memory | a private **address space** for every process |
| numbered disk blocks | **files** and **folders** |
| a network card that sends frames | **sockets**: two ends of a conversation |
| a screen that is a grid of pixels | **windows** and drawing calls |

Each right-hand entry is an **abstraction**: a simpler thing that stands for a complicated one. Good abstractions are the reason a program written ten years ago can run on a disk that did not exist then.

> [!why] Why a program may not touch the hardware
> If any program could write anywhere on the disk, one faulty game could erase the system. If any program could read any memory, a web page could read your banking password. Protection only works if there is one gatekeeper that every request must pass through. That gatekeeper must be something programs cannot switch off, which is why the processor itself enforces it. The next lesson shows how.

### The kernel and everything around it

The word "operating system" is used for two different things, and it helps to separate them.

The **kernel** is the part that runs with full control of the machine. It decides who runs, manages memory, handles files and devices, and enforces the rules. It is loaded when the computer starts and stays in memory.

Around the kernel come the **system programs**: libraries, a command **shell** or a graphical desktop, tools to copy files, services that run in the background. They feel like part of the system, but they are ordinary programs that ask the kernel for things like any other.

When people say "Linux" they often mean a kernel together with a great many tools around it. Android uses the Linux kernel with completely different surroundings.

#### Example: what really happens when you save a document

You press Save in an editor. Here is who does what.

1. The **editor** turns your text into bytes. This is its own work; no help is needed.
2. A **library** provides a convenient function such as "write this to a file".
3. That function makes a **system call**, a request to the kernel.
4. The **kernel** checks that you may write to that folder. It finds or creates the file and decides where the bytes will go.
5. A **device driver**, part of the kernel's world, speaks the particular language of your disk.
6. The disk stores the bytes and signals that it has finished.

The editor knew nothing about disks. It asked for a file, and the layers below turned that wish into electrical activity.

### Device drivers

A **driver** is the piece of software that knows one kind of device. There are drivers for disks, keyboards, graphics cards, printers and thousands more. To the rest of the system a driver offers a standard set of operations. To the device it speaks whatever the manufacturer designed.

This arrangement keeps the kernel manageable. Adding support for a new printer means adding a driver, not rewriting the file system. It also explains a familiar kind of trouble: a driver runs with great power, so a badly written one can crash the whole machine.

### The shell

The **shell** is the program that takes your commands and asks the kernel to carry them out. A text shell reads lines such as this:

```bash
ls -l photos
```

The shell finds a program called `ls`, asks the kernel to start it, gives it the words `-l` and `photos`, and waits for it to finish. A graphical desktop does the same job when you double-click an icon. Neither is special to the kernel.

### Designs differ

Operating system builders disagree about how much to put inside the kernel.

| design | what runs with full power | strength | cost |
|---|---|---|---|
| **monolithic** (Linux) | file systems, drivers, networking, all in one | fast, since parts call each other directly | one bad driver can bring everything down |
| **microkernel** (seL4, QNX) | only scheduling, memory and messaging | a crashed service can be restarted | more messages between parts |
| **hybrid** (Windows, macOS) | a mixture | practical compromise | complexity |

Neither extreme has won. Small embedded devices may have almost no operating system at all: a single program runs in a loop and talks to the hardware itself. That is sensible when there is only one job and nobody else to protect.

### What the OS is not

It is not the thing that makes a processor run instructions; the processor does that by itself. It is not the programming language, although languages rely on its services. And it is not the desktop's appearance, which can be replaced while the kernel stays the same.

A good test: if a program could do the job on its own without asking anyone's permission, it is probably not an operating system job. Sorting a list in memory needs no help. Sending that list to another computer does.

### The same idea in other places

Once you see the pattern of hide and share, you find it everywhere. A web browser runs many sites at once and keeps them from reading each other's data, so it behaves like a small operating system for pages. A database shares one disk among many users and hides where the rows are. A cloud provider shares a building full of machines among thousands of customers who never see the hardware.

Each of these borrows its ideas from operating systems: scheduling, permissions, isolation and clean interfaces. That is why the subject repays study even if you never write a line of kernel code.

#### Example: choosing what belongs where

Suppose you are writing a chat program. Drawing the message bubbles is your program's own work. Keeping the message history means asking for files. Sending a message means asking for a socket. Playing a sound when one arrives means asking for the audio device, because another program may be using it.

Three of those four need the operating system, and in each case the reason is the same. The resource is shared, so someone must decide who gets it.

### A short history of why it looks this way

The first computers had no operating system. One person booked the whole machine, loaded a program by hand, watched it run and went home. The expensive hardware sat idle between users, and that waste drove every later step.

**Batch systems** queued jobs so that the next one started as soon as the last ended. **Multiprogramming** kept several jobs in memory and switched to another whenever one waited for a slow device. **Time sharing** gave each person at a terminal a tiny turn so often that all of them felt they had the machine. Personal computers then brought windows and drivers for thousands of devices, and networks and phones added permissions for applications that nobody fully trusts.

Each idea was invented to solve a shortage or a danger, and each is still inside the system you use today.

### Common mistakes

> [!watch] Thinking the OS is the desktop
> The icons and windows are programs running on top. Servers often run with no desktop at all, and the OS is entirely present.

> [!watch] Thinking the kernel runs all the time
> While your loop adds numbers, only your loop is running on that core. The kernel returns when you ask for a service or an interrupt arrives.

> [!watch] Believing a library call is always a system call
> Computing a square root or comparing two strings stays inside your program. Only requests that need the kernel cross the boundary.

> [!watch] Assuming all programs are trusted equally
> The OS tracks who started each program and what it may do. A program run by an ordinary user cannot read another user's private files.

> [!watch] Confusing memory with storage
> Memory holds running programs and is cleared when power goes. The disk holds files and keeps them. The OS manages both, in very different ways.

### Check yourself

<details class="answer">
<summary>Name the two broad jobs of an operating system.</summary>

To hide awkward hardware behind simple abstractions, and to share the hardware safely between programs.
</details>

<details class="answer">
<summary>Is the shell part of the kernel?</summary>

No. It is an ordinary program that asks the kernel to start other programs.
</details>

<details class="answer">
<summary>Which abstraction stands for numbered disk blocks?</summary>

The file, organised into folders.
</details>

<details class="answer">
<summary>A program wants to add one million numbers that are already in memory. Does it need the kernel?</summary>

Not for the adding. It runs entirely in the program. It needs the kernel to get the memory in the first place and to print the result.
</details>

<details class="answer">
<summary>Why can a faulty driver crash the whole computer, while a faulty game usually cannot?</summary>

The driver runs inside the kernel with full power. The game runs in a restricted mode, so the kernel can stop it and carry on.
</details>

<details class="answer">
<summary>Give one situation where having no operating system is reasonable.</summary>

A tiny device with one job, such as a simple thermostat, where one program controls all the hardware and there is nothing to share.
</details>

### Change one thing

Imagine a computer that runs only a single program, forever, written by you. Which of the two jobs disappears? Sharing does: there is nobody to share with and nobody to protect. Hiding remains useful, because you would still rather write "save this file" than drive the disk yourself.

That is exactly why small devices often use a library in place of an operating system. They keep the convenience and drop the referee.
