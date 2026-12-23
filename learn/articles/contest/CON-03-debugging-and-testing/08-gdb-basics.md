---
id: CON-03.08
title: "gdb basics"
level: L1
hard: false
prereqs: [CON-03.04]
cues: ["gdb", "debugger", "breakpoint", "backtrace", "bt", "next", "step", "continue", "print", "info locals", "watch", "up and down", "-g -O0", "segmentation fault", "core dump", "valgrind", "stack frame", "run a program under a debugger"]
---

### The crash that points nowhere

A program prints `start` and dies. There is no message and no wrong answer to compare. You know the program crashed, and you know the line it was on is somewhere in a function you wrote an hour ago. You could add prints ([[CON-03.04]]) and run again, and again. Or you could ask the program, at the moment it crashes, *where it is and what it holds*.

That is what a **debugger** does. It runs your program under its control. You can stop at any line, look at any variable, and take one step at a time. For a crash it is the fastest tool there is: you run, it stops at the crash, and you read the answer. This section teaches the small part of `gdb`, the GNU debugger, that covers nearly everything you need in contests.

> [!picture]
> **Everyday picture: a slow-motion replay with a pause button.** In a football match the referee can pause the replay, step forward one frame, point at a player and ask "where was the foot?". The match is not replayed faster or changed. It is only slowed down, so that you can see what actually happened. A debugger lets you do the same with your program: pause at a chosen moment, step line by line, and read the values.
>
> | In the replay | In `gdb` |
> |---|---|
> | The recording | your program, compiled with `-g` |
> | Pause at minute 63 | a **breakpoint** on a line or function |
> | One frame forward | `next`: run one line |
> | Zoom into a play | `step`: go inside the function being called |
> | Play on | `continue` |
> | "Where was the foot?" | `print x`: show a value |
> | The referee's note of how the play arose | `bt`: the chain of calls that led here |
> | The match that ends in a foul | the program crashes: `gdb` stops at that line |

![A timeline of a program with a breakpoint marked. Below it four buttons: next, step, continue and print x.](img/replay.svg)

### The idea in plain words

You do three things:

1. **Compile for the debugger.** Add `-g` so the program carries the names of lines and variables, and use `-O0` so the compiler does not rearrange or delete the code you want to look at.
2. **Start the program inside the debugger** and either let it crash or set a breakpoint.
3. **Look around.** Where am I? What are the values? What called me? Then step forward.

```text
g++ -std=c++20 -g -O0 crashme.cpp -o crashme
gdb ./crashme
```

At the `(gdb)` prompt you type commands. The ones you need are in the next table.

### The precise version: the commands

| Command | Short | What it does |
|---|---|---|
| `run` | `r` | start the program (add `< input.txt` to read a file) |
| `break firstEven` | `b` | stop when the function starts; `b 12` stops at line 12 |
| `next` | `n` | run one line, stepping *over* calls |
| `step` | `s` | run one line, stepping *into* a called function |
| `continue` | `c` | run until the next breakpoint or the end |
| `print x` | `p` | show a variable or an expression, such as `p a[i] + 1` |
| `info locals` | | show all local variables of the current function |
| `backtrace` | `bt` | show the chain of calls that led to the current line |
| `up` / `down` | | move to the caller or back, to see its variables |
| `watch x` | | stop whenever `x` changes |
| `info breakpoints` | | list your breakpoints and how often they were hit |
| `finish` | | run until the current function returns |
| `quit` | `q` | leave `gdb` |

A tip for input: `run < test.in` feeds a file to the program as standard input, which is what you want in contests.

### Example 1 · Let it crash, then look around

Here is the crashing program. It looks for the first even number. The list has no even number, so `found` stays null:

{{code: CON-03/crashme.cpp region=crashme}}

Run it under `gdb` with `run`, then `bt`, `info locals`, `print found`, `up`, and print the vector. The output below was produced by exactly those commands (the addresses are hidden, as they change on each run):

{{trace: CON-03/gdb-session.trace.md}}

Read the first block from the top:

- `Thread 1 received signal SIGSEGV, Segmentation fault.` `gdb` stopped at the crash and named the signal: a bad memory access.
- `in firstEven (…) at crashme.cpp:9` and the line `9  return *found;` say where. The crash is at the dereference.
- `bt` prints two frames: `#0` is `firstEven`, the function that crashed, and `#1` is `main`, which called it from line 15.
- `info locals` and `print found` show a pointer. Its value is the null address (`0x0`, hidden in the trace). Dereferencing a null pointer is the crash.
- `up` moves to frame 1, `main`, at the call. From there `print *a._M_impl._M_start@3` shows the three elements of the vector: `{3, 5, 7}`. That form is rather ugly, since it reaches into the internals of `std::vector`, but it works without any extra setup.

The whole diagnosis took six commands, and none needed a re-run. The cause: the vector holds `3, 5, 7`, none of them even, so the search never set `found`. The fix is to return a default value when `found` is null.

### Example 2 · Stop at a function and step

Sometimes the program does not crash. It gives a wrong answer, and you want to watch the values change. Set a breakpoint at the start of the function, run, and step:

```text
(gdb) break firstEven
(gdb) run
(gdb) next
(gdb) next
(gdb) next
(gdb) print x
(gdb) print found
(gdb) info breakpoints
```

The second block of the trace above is this session:

- `Breakpoint 1 … line 6` confirms where the stop is.
- `Thread 1 hit Breakpoint 1, firstEven …` says the program stopped there.
- Each `next` runs a line and shows the next one: lines 7, 8, 7. You see the loop go round: `for`, the `if`, `for` again.
- `print x` shows `(const int &) @0x…: 3`, the loop variable, which is the first element, `3`. The `@` shows that `x` is a reference.
- `print found` shows the pointer, which is still null, since 3 is odd.
- `info breakpoints` shows the breakpoint and that it was hit once.

Use `continue` to run on until the breakpoint is hit again or the program ends. For a loop that runs a thousand rounds, `break` with a condition (`break 8 if i == 500`) stops only on the interesting round.

### Example 3 · Combine the checking build with `gdb`

A silent bug has no crash to stop at, so `gdb` has nothing to show. The checking build supplies the crash. Recall the vector read from [[CON-03.01]]. Built with the checking flags it stops with this message:

{{code: CON-03/crash-range.checking.run.md}}

The message names the index and the size, and the program ends by `abort`. Under `gdb`, `run` stops when the program aborts, and `bt` lists the chain of calls. The library's frames are at the top. Look down the list until a line from your file appears, move to it with `up` and read the variables with `print i` and `print v.size()`. The checking build says that something went wrong, and the backtrace says where in your code it happened. Used together, the two tools find in a minute a bug that either one alone would show only in part.

For the flags that give no message (the trap mode in [[CON-03.03]]), `gdb` is even more useful: it stops on the illegal-instruction signal, and `bt` points at the line that failed.

### Example 4 · Which tool for which symptom

You have now seen several tools. A short guide to choose:

| Symptom | First tool | Why |
|---|---|---|
| Wrong answer on a small input | `dbg` prints ([[CON-03.04]]) | you see the whole trail at once |
| Crash with no message | `gdb` | it stops at the crash and shows the line and the call chain |
| An endless loop | `gdb`, press Ctrl+C | it stops wherever the program is, and `bt` says where |
| Silent wrong values from undefined behaviour | the checking build ([[CON-03.03]]) | it stops at the first bad operation |
| A broken assumption | `assert` ([[CON-03.05]]) | it names the assumption |
| Wrong answer on a big hidden test | stress test ([[CON-03.07]]) | it finds a small failing input |

A good habit combines two of them: the checking build makes a silent bug *crash*, and `gdb` then shows where.

> [!why]
> **Why you need** `-g` **and** `-O0`. A compiled program is a list of machine instructions. The names of your variables and the line numbers are not part of it. The `-g` flag adds a table that maps instructions back to source lines and variables. The `-O0` flag matters because the optimiser (`-O2`) is free to keep a variable in a register, merge two lines or remove code that has no effect. Then `gdb` shows "optimised out" instead of a value, and a `next` may jump around the file. Debugging at `-O0` is slower to run but shows the program the way you wrote it. If a bug appears only at `-O2`, that is a strong hint of undefined behaviour ([[CON-03.03]]).

### What it costs

Learning the dozen commands takes under an hour, and then a crash costs a few minutes instead of a long hunt. The program runs slowly at `-O0`, so use a small input. On some Windows setups `gdb` needs the compiler's folder on the path. Check that `gdb --version` works. If it is missing, the MinGW package includes it ([[LNG-01.02]] covers installing the tools).

In a contest, a debugger is a fallback. Time is short, and a `dbg` line is often faster for a wrong answer. For a crash, `gdb` is usually the quickest route. Some online contests do not allow tools other than your own editor and compiler, so learn the prints first.

### Where the picture breaks

The replay picture is helpful and misses four things:

- **A replay goes back, and** `gdb` **does not.** You cannot rewind. If you step past the moment, you must run again. (Some systems offer reverse debugging, but it is slow and rarely available.)
- **A replay is one match.** The debugger shows *one* run on *one* input. You need a failing input first, which is what [[CON-03.06]] and [[CON-03.07]] provide.
- **The match is real.** Stepping through undefined behaviour shows what happens on this machine today. The values may differ elsewhere.
- **A referee sees the whole pitch.** `gdb` shows one stack frame at a time. To see other frames, use `up` and `down`.

### Common mistakes

> [!watch]
> **Compiling without** `-g`. Symptom: `gdb` stops at the crash, but `bt` shows only addresses or `??` and no line numbers, and `print x` finds no variable. Cause: without the option, the compiler does not store which machine code belongs to which line. Fix: add `-g`, rebuild, and start the **new** file.

> [!watch]
> **Debugging an optimised build.** Symptom: variables show `<optimized out>` and `next` jumps back and forth. Cause: `-O2` rearranged the code. Fix: use `-O0`, or `-Og`.

> [!watch]
> **Typing the input by hand.** Symptom: the program waits and nothing happens. Cause: it reads from the keyboard and `gdb` shares the terminal. Fix: `run < test.in`.

> [!watch]
> **Using** `step` **everywhere.** Symptom: you land inside library code with unreadable lines. Cause: `step` goes into every call. Fix: use `next`, and `step` only into your own functions.

> [!watch]
> **Believing the crash line is the cause.** Symptom: you fix line 9 and the bug moves. Cause: the crash shows where the program *failed*; the bad value may have been made earlier. Fix: use `bt` and `up` to see the callers, and `print` the values that fed the bad step.

> [!watch]
> **Forgetting that the answer depends on the input.** Symptom: no crash under `gdb`. Cause: a different input, or uninitialised memory that happens to be zero this time. Fix: run the exact failing input, and compare with the checking build.

> [!watch]
> **Printing a variable before its line has run.** Symptom: `print total` shows an old value or rubbish, and you suspect the wrong line. Cause: `gdb` shows the line that comes **next**; it has not been executed yet. Fix: type `next` once, and then print.

### Check yourself

1. **Q1:** Why compile with `-g -O0` before using `gdb`?

<details class="answer">
<summary>Show answer</summary>

`-g` stores the names of lines and variables so `gdb` can show them. `-O0` stops the compiler from reordering or removing code, so each line you step through is the line you wrote.

</details>

2. **Q2:** The program crashes. Which command shows the chain of calls that led to the crash?

<details class="answer">
<summary>Show answer</summary>

`bt` (backtrace). Frame `#0` is where it crashed, `#1` is the caller, and so on. Use `up` to look at the variables of a caller.

</details>

3. **Q3:** What is the difference between `next` and `step`?

<details class="answer">
<summary>Show answer</summary>

`next` runs one line and treats a function call as a single step. `step` goes into the called function, so you can follow it line by line.

</details>

4. **Q4:** A loop runs ten thousand times and goes wrong in round 7,000. How do you stop there?

<details class="answer">
<summary>Show answer</summary>

Put a conditional breakpoint on a line inside the loop where the counter is in scope. If that line is 8 and the first round uses `i = 0`, use `break 8 if i == 6999`. With a one-based counter use 7000. Stop before the suspect update, inspect the old value and step through the change.

</details>

5. **Q5:** Your program loops for ever. How do you find where it is stuck?

<details class="answer">
<summary>Show answer</summary>

Run it in `gdb`, wait a moment, and press Ctrl+C. `gdb` stops where the program is, and `bt` shows the line and the calls. Do it twice to see whether it is always the same place.

</details>

6. **Q6:** A variable `total` has a wrong value at the end, and you do not know which line changes it. What helps?

<details class="answer">
<summary>Answer</summary>

`watch total`. The program then stops each time the value changes, and shows the old and the new value. Compare each change with what you expect.

</details>

### Variants and extensions

- **TUI mode.** `gdb -tui` (or `layout src`) shows the source and the current line in a split window.
- **Core files.** On Linux, a crash can leave a core file, and `gdb program core` opens it after the event.
- **Valgrind** (Linux and macOS) runs a program with no recompilation and reports bad reads, writes and uses of uninitialised memory. It is not available on this Windows setup.
- **IDE debuggers.** Visual Studio Code, CLion and Visual Studio wrap `gdb` or their own debugger in buttons for the same actions.
- **Printing containers.** In `gdb`, `print v` can be unreadable for `std::vector`. Pretty-printers for the standard library make `print v` show `{3, 5, 7}`; many installations include them.
- `lldb` is the debugger of the LLVM project, with similar commands (`b`, `n`, `s`, `p`, `bt`).

### What to practise next

- **Drill 1:** compile `crashme.cpp` with `-g -O0`, run it in `gdb`, and reproduce the six commands of Example 1.
- **Drill 2:** break a function of one of your solutions, step through three rounds of its loop, and print the loop variables.
- **Drill 3:** write an endless loop, run it in `gdb`, interrupt it with Ctrl+C and read the backtrace.

### Quick recap

- A debugger runs your program under control: stop, look, step.
- Compile with `-g -O0`. Run with `run < input.txt`.
- For a crash: `run`, `bt`, `info locals`, `print`, `up`.
- For a wrong answer: `break`, `next`, `print`, `continue`.
- The crash line is where the program failed, not always where the bug is.
- Use the checking build to turn silent bugs into crashes, and `gdb` to find the line.
