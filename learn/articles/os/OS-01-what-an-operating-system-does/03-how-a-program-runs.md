---
id: OS-01.03
title: "How a program starts and runs"
level: L1
hard: false
prereqs: [OS-01.02]
cues: ["process", "program versus process", "how a program is loaded", "stack and heap", "address space", "stack overflow", "memory leak", "executable file", "loader", "dynamic library", "process id", "exit code", "environment variables", "command line arguments"]
---

> [!story] The recipe and the cooking
> A recipe lies on a shelf. It is paper with words on it, and it does nothing. When someone takes it down, sets out bowls, measures flour and begins step one, there is now a cooking session: it has a place on the counter, half-mixed ingredients, and a finger resting on the current line. Two people can cook from the same recipe at once, each with their own bowls, each at a different step. Burning one cake does not burn the other.

A **program** is the recipe: a file on disk full of instructions. A **process** is the cooking: that program being run, with its own memory and its own place in the instructions. Open the same calculator twice and you have one program and two processes.

This lesson follows a program from a file on disk to a running process, and shows how its memory is laid out. Knowing that layout explains stack overflows, memory leaks and several other things that otherwise look like magic.

### The picture: a workbench for each job

> [!picture] A private bench with fixed places
> Each running program gets a bench laid out the same way.
>
> | At the bench | In a process |
> |---|---|
> | the printed recipe, not to be written on | the **code** area |
> | the labels and tools that stay out all session | the **data** area: global variables |
> | a stack of notes, newest on top | the **stack**: function calls |
> | a shelf where you put things and take them when you like | the **heap**: memory requested while running |
> | your finger on the current line | the **program counter** |
> | your own bench, not your neighbour's | a private **address space** |
>
> **Where the picture breaks.** A real bench is small and physical. A process's address space is a map: most of it is not backed by any real memory until it is used.

![A process's memory from low to high addresses: code, data, the heap growing upwards, free space, and the stack growing downwards.](img/memory.svg)

### From file to process

When you start a program, the kernel does roughly this.

1. It reads the start of the **executable file**, which is a structured format: ELF on Linux, PE on Windows, Mach-O on Apple systems. It says where the instructions are, where the initial data is, and which instruction comes first.
2. It creates a new process with a number, the **process id**, and an empty address space.
3. It maps the code and data into that space. The file is not necessarily copied in full; pages are brought in when first touched.
4. It loads any **shared libraries** the program needs. Many programs use the same maths and input libraries, so one copy in physical memory serves them all.
5. It creates a stack and places the command line arguments and environment variables on it.
6. It sets the program counter to the entry point and lets the program run.

The part of the system that does steps 3 to 5 is called the **loader**.

### The stack

Every time a function is called, the program needs somewhere to remember three things: the arguments, the local variables, and where to return to. These are kept together in a **stack frame**, and frames are piled on top of each other. When a function returns, its frame is removed, and the one below is current again.

#### Example: watching the stack for factorial

```pseudo
fact(n):
    if n <= 1: return 1
    return n * fact(n - 1)
```

Calling `fact(3)` builds the stack like this.

| moment | frames on the stack, newest first |
|---|---|
| `fact(3)` begins | fact(3) |
| it calls `fact(2)` | fact(2), fact(3) |
| that calls `fact(1)` | fact(1), fact(2), fact(3) |
| `fact(1)` returns 1 | fact(2), fact(3) |
| `fact(2)` returns 2 | fact(3) |
| `fact(3)` returns 6 | empty |

Each frame keeps its own `n`. That is why recursion does not confuse the values.

The stack has a fixed maximum size, often a few megabytes. A recursion that never reaches its base case, or that goes millions deep, fills it. The result is a **stack overflow**, and the process is stopped.

> [!why] Why the stack is so fast
> Allocating on the stack means moving one marker, the stack pointer, by the size of the frame. Releasing means moving it back. There is no search for free space and nothing to tidy. The price is the strict order: the last thing added is the first removed, so nothing on the stack can outlive the function that made it.

### The heap

Some data must live longer than the function that created it, or its size is not known until the program runs. Such data goes on the **heap**. A program asks for a block, uses it, and gives it back.

In C++ this happens inside `vector` and `string`, or through `new` and `delete`. In Java and Python nearly all objects live on the heap, and a **garbage collector** frees the ones no longer reachable.

Two faults belong to the heap.

- A **memory leak**: the program stops using a block but never releases it. A short program gets away with it, because the OS reclaims everything at exit. A server that runs for months grows until it fails.
- **Use after free**: the program releases a block and then reads or writes it anyway. The block may already hold something else. Such bugs are both mysterious and dangerous to security.

#### Example: stack or heap?

A function needs a table of 10 000 000 integers. As a local array that is 40 MB on a stack of a few MB, and the program crashes on entry. As a `vector`, the small header sits on the stack and the 40 MB sits on the heap, which works. The same data, placed differently, decides whether the program runs.

### The other areas

The **code** area holds instructions and is normally read-only. A bug that tries to overwrite instructions is stopped at once.

The **data** area holds global and static variables. Those that start at zero occupy no space in the file; the loader only needs to know how many bytes to reserve.

### Arguments, environment and the exit code

A process receives a list of **arguments**, the words typed after the program name, and a set of **environment variables**, named settings such as the search path or the language.

When it ends, it returns an **exit code**, a small number. By convention zero means success and anything else means some kind of failure. Scripts depend on it:

```bash
compile main.cpp && run-tests
```

The second command runs only if the first exits with zero.

### Many processes, one memory

Each process sees addresses that start in the same places. Two processes can both have a variable at address `0x400000`, and they are different bytes. The hardware translates each process's addresses into different places in real memory. This is **virtual memory**, and it has its own topic. For now the important consequence is isolation: a wild pointer in one process cannot damage another.

### The end of a process

A process ends when it returns from its main function, calls `exit`, or is stopped because of a fault. The kernel then takes back its memory, closes its files and records the exit code for whoever started it. Nothing the process held in memory survives. Anything that must survive has to be written to storage first, and properly flushed.

### Starting one program from another

A shell starts a program in two steps on Unix-like systems. First it calls `fork`, which makes a near copy of itself. Then the copy calls `exec`, which replaces its program with the new one while keeping the process id and open files. The original shell calls `wait` until the child finishes, and reads its exit code.

The two-step design looks odd, and it is very useful. Between the two calls the child is still running shell code, so it can change its own surroundings before the new program begins.

#### Example: how redirection works

The command below saves a listing in a file.

```bash
ls > files.txt
```

The child closes its standard output, descriptor 1, and opens `files.txt`, which takes the lowest free number, 1. Then it calls `exec` for `ls`. The listing program writes to descriptor 1 as always and has no idea that the screen has been replaced by a file. A **pipe**, written `|`, works the same way: the output descriptor of one process is connected to the input descriptor of the next.

Windows uses a single call that creates a process already running the new program, with the redirections passed as options. The result for the user is the same.

### Seeing the layout in practice

On Linux the file `/proc/self/maps` lists the regions of the process that reads it: the program's code and data, each shared library, the heap and the stack, with their permissions. You will notice that code regions can be read and run but not written, and that data regions can be written but not run. Keeping these two apart stops many attacks, because bytes that arrive as input cannot be executed as instructions.

The addresses also change from run to run. The system places the regions at random offsets on purpose, so that an attacker cannot know in advance where anything will be.

### Libraries: copied in or shared

A program can take library code in two ways. **Static linking** copies the needed parts into the executable when it is built. The file is larger and runs anywhere the system calls match. **Dynamic linking** records only the library's name, and the loader attaches it at start. Files are smaller and a repaired library fixes every program at once, but a missing or mismatched library stops the program before its first instruction. Messages about a library that cannot be found come from this step.

### Common mistakes

> [!watch] Confusing a program with a process
> Deleting the program file does not stop the processes already running it, and two processes of one program do not share their variables.

> [!watch] Returning the address of a local variable
> The frame disappears when the function returns. The address now points at whatever is placed there next.

> [!watch] Declaring huge arrays inside a function
> They go on the small stack. Use a global array or a container that allocates on the heap.

> [!watch] Trusting that uninitialised memory is zero
> Local variables and fresh heap blocks may hold leftovers. Set values before reading them.

> [!watch] Ignoring exit codes in scripts
> A failed step followed by a successful one can make a broken job look fine. Stop on the first failure.

### Check yourself

<details class="answer">
<summary>You open the same editor twice. How many programs and processes are there?</summary>

One program and two processes, each with its own memory.
</details>

<details class="answer">
<summary>Where is a local variable stored, and where is a block obtained with new?</summary>

The local variable is in a stack frame. The block is on the heap.
</details>

<details class="answer">
<summary>Why does deep recursion crash when a loop doing the same work does not?</summary>

Every recursive call adds a frame, and the stack has a fixed limit. The loop reuses one frame.
</details>

<details class="answer">
<summary>A server's memory use grows every hour and never falls. What is the likely fault?</summary>

A memory leak: blocks or objects are being kept and never released.
</details>

<details class="answer">
<summary>What does an exit code of 0 mean?</summary>

By convention, success.
</details>

<details class="answer">
<summary>Can two processes read each other's global variables just by using the same address?</summary>

No. The same address in two processes is translated to different real memory.
</details>

### Change one thing

In the factorial table, change `fact(3)` to `fact(100000)`. Predict what happens first: wrong arithmetic or a crash? The product overflows long before the recursion ends, but the program keeps going, adding frames. With a small stack it crashes before it can return a single value.

Rewrite it as a loop and the stack problem vanishes, though the overflow remains. Two different limits, one in memory and one in the number type, can hide inside five lines of code.
