---
id: OS-01.04
title: "Interrupts, booting and sharing the machine"
level: L1
hard: false
prereqs: [OS-01.03]
cues: ["interrupt", "timer interrupt", "time slice", "context switch", "multitasking", "concurrency versus parallelism", "booting", "boot loader", "firmware BIOS UEFI", "polling versus interrupts", "how does the computer start", "process states", "blocked process", "responsive system"]
---

> [!story] The chess master
> A chess master plays thirty opponents at once. She walks down the row, makes a move at one board in a few seconds, and steps to the next. Each opponent sees her return regularly and feels he is playing her. She is never at two boards at the same time. And when someone raises a hand to say the clock has stopped, she finishes her move, deals with it, and returns to where she was.

A processor core is the chess master. It follows one stream of instructions at a time, yet your computer plays music, downloads a file and lets you type, all apparently at once. Two mechanisms make this work: switching rapidly between processes, and being **interrupted** when something happens.

This lesson explains both, and then goes back to the very beginning: how the operating system gets into memory when you press the power button.

### The picture: a row of boards

> [!picture] One player, many games
> The switch is fast and the position of each game is remembered.
>
> | At the chess event | In the computer |
> |---|---|
> | the master | one processor core |
> | a board | a process |
> | the position left on a board | the saved **state** of a process |
> | walking to the next board | a **context switch** |
> | a time limit per visit | the **time slice** |
> | the bell that rings for the time limit | the **timer interrupt** |
> | a raised hand | a device **interrupt** |
>
> **Where the picture breaks.** The master remembers each game herself. The kernel must copy every register of the departing process to memory and load those of the next, and that copying costs time.

![A timeline in short slices: editor, music and download take turns, with a brief kernel step after each timer interrupt.](img/timeslices.svg)

### What an interrupt is

An **interrupt** is a signal that makes the processor stop what it is doing, save its place, and run a piece of kernel code called a **handler**. When the handler finishes, the processor usually resumes the interrupted work as if nothing had happened.

Interrupts come from hardware: a key was pressed, a network packet arrived, the disk finished a request, or a timer ran out.

The alternative would be **polling**: asking every device again and again, "anything for me yet?". Polling wastes the processor when nothing is happening. With interrupts, the processor does useful work and is told when to look.

> [!why] Why the timer matters most
> Suppose a program contains `while true:` with nothing inside. It never makes a system call and never faults. Without help the kernel would never get the processor back, and the machine would appear frozen. The timer interrupt arrives regardless of what the program wants. It is the guarantee that the kernel regains control many times a second.

### Time slices and context switches

The kernel gives each ready process a short turn, typically a few thousandths of a second. At the end of the turn the timer fires. The kernel then:

1. saves the registers and program counter of the running process;
2. decides which process should run next;
3. restores that process's saved state and memory map;
4. returns to user mode, in the new process.

This is a **context switch**. It takes only microseconds, but it is pure overhead, and it also disturbs the processor's caches, so the next process starts a little slowly. Slices that are too short waste time switching. Slices that are too long make the machine feel sluggish. Choosing who runs next is **scheduling**, which has its own topic.

### The states of a process

At any moment a process is in one of a few states.

| state | meaning | what moves it on |
|---|---|---|
| **ready** | could run, waiting for a core | the scheduler picks it |
| **running** | on a core now | slice ends, or it must wait |
| **blocked** | waiting for something, such as input or the disk | the event happens |
| **finished** | done, waiting to be cleaned up | its parent collects the exit code |

The important state is **blocked**. A process reading a file cannot continue until the data arrives, so the kernel gives the core to someone else. The disk later raises an interrupt, and the kernel moves the waiting process back to ready.

#### Example: one core, two tasks

A download waits for the network for 90 ms, then processes data for 10 ms, repeatedly. A calculation needs the processor all the time.

Run one after the other, 100 download rounds take 10 seconds, of which 9 are spent waiting. Run together, the calculation uses the 90 ms gaps. The download is barely slowed, and the calculation gets about 90 per cent of the processor. Sharing did not make the processor faster. It stopped the processor standing idle.

### Concurrency and parallelism

These two words are often mixed up.

- **Concurrency**: several tasks are in progress during the same period. One core can do this by switching.
- **Parallelism**: several tasks are executing at the same instant. This needs several cores.

A single chess master gives concurrent games. Four masters give parallel ones. Modern computers do both: a few cores, each switching among many processes.

Concurrency brings a new kind of bug. If two tasks share data and a switch can happen between any two instructions, the result may depend on timing. This is called a **race condition**, and it is the subject of the synchronisation topic.

### Booting

At power-on, memory is empty. Something has to load the operating system, and it cannot be the operating system. The solution is a chain of small programs, each loading a larger one.

![Booting in five stages: firmware, boot loader, kernel, first process, login.](img/boot.svg)

1. **Firmware** stored on the motherboard runs first. On modern PCs it is called UEFI; older machines called it BIOS. It tests the basic hardware and looks for something to start.
2. A **boot loader** on the disk is loaded. It finds the kernel, perhaps offering a menu if several systems are installed.
3. The **kernel** starts. It sets up memory management, interrupt handlers and drivers, and mounts the main file system.
4. The kernel starts the **first process**. On many Linux systems it is called `systemd`; it starts the background services.
5. A login screen or shell appears. Every program you run from now on is a descendant of that first process.

The word "boot" comes from the old phrase about pulling yourself up by your bootstraps.

With **secure boot**, each stage checks a digital signature on the next before running it, so that tampered code is refused. It is an early example of using mathematics to decide what to trust.

#### Example: why one frozen program does not freeze the machine

A program enters an endless loop. The timer interrupts it at the end of every slice, and the scheduler gives other processes their turns. Your editor still responds. You open a task manager, which asks the kernel to end the looping process. Every step relies on the kernel getting control back without the faulty program's cooperation.

Older systems that relied on programs to hand back the processor voluntarily, called **cooperative multitasking**, froze completely in this situation.

### Threads inside a process

A process can contain several **threads**. Each thread has its own stack and its own program counter, and all of them share the process's code, data and heap. The scheduler hands cores to threads, so one program can use several cores at once, or keep its window responsive while another thread loads a file.

Sharing memory makes threads cheap to create and quick to communicate. It also means one thread can change a value while another is halfway through using it. Separate processes are safer and more expensive; threads are faster and need care. Browsers often combine them: one process per site for safety, several threads within each for speed.

#### Example: the frozen window

A program downloads a large file when you press a button, using the same thread that draws the window. Until the download ends, the window cannot redraw or respond, and the system may report that it is not responding. The operating system is working perfectly: the thread is blocked, so nothing in that program can run.

Moving the download to a second thread solves it. The first thread stays ready to handle clicks while the second is blocked on the network. When the download finishes, the second thread sends a message to the first, which updates the screen. Nearly every interactive program follows this pattern.

### Priorities and fairness

Not all turns are equal. A scheduler usually favours processes that have been waiting for input, because a person is waiting for them, and gives long calculations the time left over. On Unix you can lower a job's priority with `nice`, asking it to give way to others. Too much favouritism causes **starvation**, where a low priority task never runs, so practical schedulers slowly raise the priority of anything that has waited a long time.

The kernel itself is not immune to these concerns. Interrupt handlers are kept very short, because while one runs, other work is held up. A handler typically records what happened and leaves the longer processing to be scheduled like any other task.

### Sleeping and waking

A computer that has nothing to do does not spin. When every process is blocked, the scheduler runs a special idle task that halts the core until the next interrupt. A halted core uses far less power, which is why a phone lasts through the night. It also means a badly written program that polls in a loop can drain a battery while appearing to do nothing at all.

### Common mistakes

> [!watch] Believing many programs literally run at once on one core
> They take turns. The speed of switching creates the appearance.

> [!watch] Thinking more threads always means more speed
> Beyond the number of cores, extra busy threads only add switching.

> [!watch] Waiting by looping
> A loop that checks a flag again and again burns a core. Ask the system to wake you when the event happens.

> [!watch] Assuming a step cannot be interrupted
> Even `count = count + 1` is several instructions, and a switch can fall in the middle.

> [!watch] Confusing blocked with ready
> A blocked process cannot use the processor even if it is free. Giving it a higher priority does not make the disk faster.

### Check yourself

<details class="answer">
<summary>What guarantees that the kernel regains control from a program that never asks for anything?</summary>

The timer interrupt.
</details>

<details class="answer">
<summary>What is saved in a context switch?</summary>

The process's registers, including the program counter and stack pointer, and the information needed to restore its memory map.
</details>

<details class="answer">
<summary>A process is waiting for the user to type. Which state is it in?</summary>

Blocked. It uses no processor time until a key arrives.
</details>

<details class="answer">
<summary>Can one core provide parallelism?</summary>

Not between separate instruction streams in the sense used here. It provides concurrency by switching.
</details>

<details class="answer">
<summary>Why is polling wasteful for a keyboard?</summary>

A person types a few characters a second while a processor can check billions of times. Almost every check would find nothing.
</details>

<details class="answer">
<summary>Why does booting use several stages?</summary>

The firmware is small and general. Each stage knows just enough to find and load a larger and more specific one.
</details>

### Change one thing

In the download example, give the machine two cores instead of one. Predict the gain. The calculation can now use a whole core, so it rises from about 90 per cent of a core to 100. The download hardly changes, because it spends its time waiting for the network.

Adding hardware helps only where the work was waiting for that hardware. Finding out what a task is really waiting for is the first step in making anything faster. Measure before you buy or rewrite, because the slow part is often not the part that looks busy.
