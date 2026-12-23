## The 60-second version

C++ is a **compiled** language. You write source code in a `.cpp` text file. The **compiler**, `g++`, checks it and translates it into an **executable** that the computer can run. After every change: save, compile, run. Judges do the same with your submission.

Set up once:
1. **Install g++.** Windows: MSYS2, then `pacman -S mingw-w64-ucrt-x86_64-gcc`, then add `C:\msys64\ucrt64\bin` to the PATH and open a **new** terminal. Linux: `sudo apt install g++`. macOS: `xcode-select --install`, but its `g++` is Apple's Clang, without `bits/stdc++.h`.
2. **Check it.** `g++ --version` prints a version; the C++20 test program prints 31.
3. **Pick an editor.** VS Code with the C/C++ extension is a good default. Learn the terminal anyway: contest machines may have nothing else.

Compile with the **release line** and read every message, first error first:

`g++ -std=c++20 -O2 -Wall -Wextra -Wshadow solve.cpp -o solve`

Test with the **checking line**, which stops the program at out-of-range reads and `int` overflow instead of letting them pass silently:

`g++ -std=c++20 -O1 -g -Wall -Wextra -Wshadow -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error solve.cpp -o solve`

Run with files, never by retyping: `./solve < 1.in > got.txt`, then compare with `diff --strip-trailing-cr got.txt 1.out`. Time with the release build. Submit plain code.

Three habits prevent most set-up trouble. Compile and run in one line, `g++ … solve.cpp -o solve && ./solve < 1.in`, so a failed compile never runs an old program. Aim for zero warnings, because the warning usually names the line of the bug: in this article a one-character slip, `=` for `==`, compiled silently without warning options and printed 0 instead of 2. And keep two builds: the checking build to find mistakes, the release build to measure speed, because the checks made one loop about 28 times slower.

## Use this when

**You are setting up a computer for the first time.** Follow [[LNG-01.02]]: install g++, put it on the PATH, check the version, compile Hello World from [[LNG-01.01]].

**The terminal says** `'g++' is not recognized` **or** `command not found`**.**
- The compiler's folder is not on the PATH, or the terminal was opened before you added it ([[LNG-01.02]]).
- Run `where.exe g++` (PowerShell), `where g++` (cmd) or `which g++` (bash) to see what the terminal finds.

**You do not know your way around the terminal.** [[LNG-01.03]] has the dozen commands: `pwd`, `ls`, `cd`, `mkdir`, `cp`, `mv`, `rm`, `cat`, `head`, `tail`, `grep`, `wc`, with the PowerShell equivalents.

**The compiler prints errors or warnings you do not understand.**
- Read the first message only: file, line, column, kind, text ([[LNG-01.04]]).
- If the named line looks fine, look at the end of the line above it.
- "Undefined reference" comes from the linker: a function was declared but never written.

**Your program gives different answers at home and on the judge, or works "sometimes".** That smells of undefined behaviour. Run it with the checking build ([[LNG-01.05]]).

**A recursive program crashes on big inputs at home.** The default stack is small. Link with `-Wl,--stack,268435456` on Windows, or run `ulimit -s unlimited` on Linux ([[LNG-01.05]]).

**You are tired of typing the sample.** Put it in a file and use `<`, `>`, `diff` and the sample loop ([[LNG-01.06]]).

**You use an editor's Run button.** Open its settings and check the command it runs. Add `-std=c++20 -O2 -Wall -Wextra -Wshadow`, or the button compiles with the compiler's defaults: no warnings and, on the computer used for this article, C++17 ([[LNG-01.02]], [[LNG-01.04]]).

**You are preparing for an onsite contest.** Expect Linux, a plain editor and a terminal. Read the contest's environment document, try its virtual machine image if there is one, and practise compiling and running from the command line until it is automatic ([[LNG-01.02]], [[LNG-01.03]]).

**You are on a borrowed computer with no compiler.** Use the judge's own run page (Custom invocation on Codeforces) for quick checks, and install g++ when you can ([[LNG-01.02]]).

**Your output looks right but** `diff` **says it differs.** On Windows your program writes CR LF line endings. Compare with `diff --strip-trailing-cr`, `fc` or `Compare-Object` ([[LNG-01.06]]).

**Not this article:**
- What each line of Hello World means, `cin`, `cout` and fast input: LNG-03.
- The contest template, `bits/stdc++.h` and a folder for each problem: LNG-02.
- Why `int` overflows, and the other types: LNG-04.
- Debuggers, debug printing and stress testing: CON-03.
- What the judge does with your program and every verdict: [[CON-01.01]] and [[CON-01.05]].

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **Did I save the file?** An unsaved editor tab compiles the old text.
2. **Did I compile again after the last edit?** Use `g++ … && ./solve` so a failed compile never runs the old program.
3. **Am I in the right folder?** `pwd` and `ls`. "No such file or directory" usually means the terminal is somewhere else.
4. **Which compiler answered?** `g++ --version` and `where.exe g++`. An old compiler first on the PATH explains missing C++20 features.
5. **Did I give** `-std=c++20`**?** A standard feature that "has no member named …" often means the compiler used an older default.
6. **What does the first error say?** Fix it, compile again, and only then look at the rest. Later errors are often knock-ons.
7. **Are there warnings?** Treat every warning as a bug report until you know it is harmless. `=` in a condition, a missing `return`, a shadowed name, an unused or uninitialised variable.
8. **Does the checking build stop?** "Out-of-bounds index" names the size and the index. "Illegal instruction" on Windows usually means signed overflow.
9. **Does it crash only on big inputs with exit code 0xC00000FD?** The stack is full. Try the big-stack option at home, then reduce the recursion depth if the judge's stack is small.
10. **Is the program waiting for input?** If it seems to hang, it is reading the keyboard. Run it with `< file`, or press Ctrl+C.
11. **Did** `diff` **report a difference you cannot see?** Check line endings with `cat -A`; use `--strip-trailing-cr`.
12. **Am I in PowerShell, typing** `<`**?** Use `Get-Content in.txt | .\solve.exe`, `cmd /c "solve.exe < in.txt"`, or a bash terminal.
13. **Did I time the release build on the largest input?** The checking build is many times slower, and a build with no `-O2` is several times slower.
14. **Does** `main` **return 0?** A non-zero exit code is a Runtime error on the judge.

## Cheat card

**Two compile lines.**

| Build | Command | Use it to |
|---|---|---|
| Release | `g++ -std=c++20 -O2 -Wall -Wextra -Wshadow a.cpp -o a` | Compile, time, and get warnings |
| Checking | add `-O1 -g -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error` (in place of `-O2`) | Test: stops at bad indexes and `int` overflow |
| Big stack (Windows) | add `-Wl,--stack,268435456` | Deep recursion at home |

**Terminal basics (bash / PowerShell).** `pwd` / `Get-Location` · `ls` · `cd folder`, `cd ..` · `mkdir` · `cp a b` · `mv a b` · `rm a` (no undo) · `cat` / `Get-Content` · `head -n 5`, `tail -n 5` · `grep word file` / `Select-String` · `wc`. Run a program here: `./a` (bash), `.\a.exe` (PowerShell). Tab completes; Up repeats; Ctrl+C stops.

**Moving input and output.**

| Write | Means |
|---|---|
| `./a < in.txt` | Input from a file (not in PowerShell 5.1) |
| `./a > out.txt` | Output into a file, emptied first |
| `./a >> out.txt` | Output added to the end of a file |
| `./a < in.txt \| ./b` | Output of a into input of b |
| `./a < in.txt \| tee out.txt` | Output to a file and the screen |
| `./a 2> err.txt` | Standard error (`cerr`) into a file |
| `cmd1 && cmd2` | Run cmd2 only if cmd1 worked |
| `diff --strip-trailing-cr got.txt want.txt` | Compare, ignoring Windows line endings |
| `echo $?` / `$LASTEXITCODE` | Exit code of the last program |
| `time ./a < big.in` | How long one run takes |

**Numbers measured here.** `-O2` against no optimisation: 1.4 s against 5.4 s. Checking build against release: about 28 times slower on a vector loop. Default stack: about 26,000 calls of a small function; 256 MB stack: about 3.4 million.

**Most common set-up bugs.** Old executable run after an edit. Compiler folder missing from the PATH, or a terminal opened before it was added. Warnings ignored. `>` pointed at the input file. Timing the checking build and deciding a correct method is too slow.

### Practice assignment · Three jobs at the terminal

You do not write a solution here. You do the jobs that surround every solution: build it, read what the tools say, and prove where it goes wrong. Plan about 45 minutes.

**Predict before you press Enter.** Write your guess down first, then run the command. A wrong guess is the useful part. The two programs are also in the folder `learn/work/LNG-01/Practice`, ready to compile.

#### 01 · First flight

Type Hello World from [[LNG-01.01]] into `hello.cpp`, but let it greet you by name. Then do these four steps in order.

1. Compile with the release line and run it.
2. Change the greeting to `Good morning, …!` and save. Run `./hello` **without** compiling. What do you expect to see? Then compile and run.
3. Delete the `;` at the end of the `std::cout` line. Use the one-line form, `g++ … hello.cpp -o hello && ./hello`. Will anything be printed by your program?
4. Put the `;` back and add the line `return 4;` below it. Compile, run, and ask the shell for the exit code.

For each step, write down one sentence: what you expected, and what happened.

<details class="spoiler">
<summary>Hint for 01</summary>

There are two files on the disk, `hello.cpp` and the executable. In each step, ask which of them has changed. The exit code is `echo $?` in bash and `$LASTEXITCODE` in PowerShell.

</details>

<details class="spoiler">
<summary>Check 01</summary>

1. Your greeting appears.
2. The **old** greeting appears, because the executable is still the old one. After compiling, the new one appears.
3. Nothing from your program. The compile fails, so `&&` stops there. The message was:

```output
hello.cpp:4:41: error: expected ';' before '}' token
    4 |     std::cout << "Good morning, Asha!\n"
      |                                         ^
      |                                         ;
```

Typing `./hello` by itself still works, and prints the greeting from the last good compile.

4. The greeting appears and the exit code is 4. At home it looks fine. A judge would say Runtime error.

</details>

<details>
<summary>02 · Repair shop</summary>

A shelf holds n water bottles. This program should print two numbers: the total amount of water in millilitres, and how many bottles are empty. It has **four** faults. Two stop the compiler, one gives a warning, and one gives no message at all.

{{code: LNG-01/repair.cpp}}

For the input `4` and `500 0 750 0`, the right output is `1250 2`.

Repair it without rewriting it. Each fault needs a change of one line or less. Keep a small log with one row per compile:

| Compile | First message | What I changed |
|---|---|---|
| 1 | | |

You are finished when three things are true: the release line prints no message, the output is `1250 2`, and the **checking line** also runs to the end and prints `1250 2`.

<details class="spoiler">
<summary>Hint for 02</summary>

The first compile reports seven errors. Do not let that worry you. Fix the first, compile, and count again. One message contains the exact line you need to add.

When the output is right but the checking build stops, read the line that starts with `Error:`. It names an index and a size.

</details>

<details class="spoiler">
<summary>Check 02</summary>

| Compile | First message | Change |
|---|---|---|
| 1 | line 5: `expected initializer before 'std'` | Line 4 needs a `;` after `int n` |
| 2 | `'vector' is not a member of 'std'` | Add `#include <vector>`, as the note suggests |
| 3 | warning: `'empty' may be used uninitialized` | `int empty = 0;` |
| 4 | none, but the checking build stops | `i <= n` becomes `i < n` |

Seven errors came from two mistakes. The other five were knock-ons.

After the third fix the program compiles in silence, and it is still wrong. The release build printed `1250 3` on one run and `6489366 2` on another, because it read one bottle that does not exist. The checking build said why:

{{trace: LNG-01/repair-read.checking.run.md}}

Four elements have the indexes 0 to 3. With `i < n` both builds print `1250 2`.

</details>

</details>

<details>
<summary>03 · Find the failing test</summary>

Cars wait in a queue for a ferry. They board **in order**. Boarding stops at the first car that does not fit into the room that is left, and no later car may overtake it. Print how many cars board.

**Input** — The first line holds n, the number of cars (1 ≤ n ≤ 1000), and the free length of the ferry (1 to 10^6). The second line holds the n car lengths (1 to 10^6 each).

**Output** — One integer.

**Sample** — Input `3 12` and `4 5 3`. Output `3`.

This program passes the sample and compiles without a message. It is wrong. Do not repair it yet.

{{code: LNG-01/ferry-bug.cpp}}

1. Save it as `ferry.cpp` and compile it. Make three test files. `1.in` is the sample. `2.in` holds `4 10` and `3 3 3 9`. `3.in` holds `4 20` and `8 9 7 2`.
2. Work out the right answers **from the statement, by hand**, and save them as `1.out`, `2.out` and `3.out`.
3. Run all three with the sample loop from [[LNG-01.06]]. Which test fails?
4. Now find the **smallest** input that shows the fault: as few cars as possible, then as little room as possible. Save it as `4.in` and `4.out`.
5. Describe the fault in one sentence, without using any C++ words.

<details class="spoiler">
<summary>Hint for 03</summary>

The right answer for test 3 is not what the program prints, so do not copy the program's output into `3.out`. For the smallest test, ask what must happen: one car must be refused, and a later one must still fit. How many cars is that?

</details>

<details class="spoiler">
<summary>Check 03</summary>

The right answers are 3, 3 and 2. In test 3, the cars of 8 and 9 board and 3 units are left. The car of 7 does not fit, so boarding stops.

```output
1.in ok
2.in ok
3.in DIFFERENT
```

The program prints 3 for test 3. The smallest failing input has two cars and room for 1:

```input
2 1
2 1
```

The first car is too long, so the right answer is 0. The program prints 1. One car can never show the fault, because nobody is behind it.

The fault in plain words: after refusing a car, it keeps letting smaller cars overtake. Test 2 did not show this, since the refused car was the last in the queue. The loops article (LNG-07) teaches `break`, which repairs it.

</details>

</details>

#### Where to return if you get stuck

- **01** · [[LNG-01.01|From source code to a running program]] for the two files, and the exit code.
- **02** · [[LNG-01.04|Compiling, flags and warnings]] for the messages, and [[LNG-01.05|The checking build]] for the silent fault.
- **03** · [[LNG-01.06|Running and testing]] for the loop and `diff`, and [[LNG-01.03|The command line]] if the files are not found.
