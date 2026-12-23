---
id: LNG-01.04
title: "Compiling, flags and warnings"
level: L0
hard: false
prereqs: ["LNG-01.03"]
cues: ["g++ command explained", "what does -O2 do", "what does -Wall do", "-Wextra -Wshadow", "-std=c++20", "how to read compiler errors", "expected initializer before", "was not declared in this scope", "expected '}' at end of input", "undefined reference to", "suggest parentheses around assignment", "comparison of integer expressions of different signedness", "warnings treated as errors", "permission denied when compiling", "compile and run in one line"]
---
> [!story] Zero freezing days
> A weather station sends you n daily temperatures. You must count the days when the reading was exactly 0 degrees. The sample is `5` and then `3 0 -2 0 7`, so the answer is 2. You write the program, compile it with `g++ freezing.cpp -o freezing`, and the compiler prints nothing at all. No news is good news, you think.
>
> The program prints `0`.
>
> You read the code five times. It looks right. The bug is one missing character: `if (t = 0)` where you meant `if (t == 0)`. The compiler noticed. It would have told you, with the file name, the line and a little arrow, if you had asked. This section is about asking: which options to give the compiler, how to read what it says, and why "it compiled" is the start of checking, not the end.

### The picture: the translator's margin notes

> [!picture] The translator from section 1 can be asked to leave notes, or to refuse
> Go back to the translator of your recipe book from [[LNG-01.01]]. By default they translate anything grammatical, without comment. But you can give them instructions. "Write a note in the margin wherever something looks odd." "Be extra fussy." "Refuse to deliver while any note is left." "Translate for speed: you may reword sentences as long as every recipe still turns out the same."
>
> | The translator | The compiler |
> |---|---|
> | Stopping at a sentence that is not grammatical: "page 5, line 3" | A compile **error**: no executable is made |
> | A note in the margin: "add salt, then add salt again?" | A **warning**: the executable is made, but a line looks wrong |
> | "Leave notes wherever something looks odd" | `-Wall -Wextra -Wshadow`: switch on the useful warnings |
> | "Refuse to deliver while any note is left" | `-Werror`: every warning becomes an error |
> | "Translate for the 2011 edition of the language" | `-std=c++20`: which version of C++ to follow |
> | "You may reword for speed, same results" | `-O2`: the optimiser rewrites the program to run faster |
> | One missing word confuses the next few sentences | One missing `;` causes several error messages |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

The compile command has a few parts. You name the compiler, the options, the source file and the output file. The options decide how strict the compiler is, which version of C++ it follows and how hard it works on speed. Learn compiles every program with this **release line**:

```text
g++ -std=c++20 -O2 -Wall -Wextra -Wshadow freezing.cpp -o freezing
```

When something is wrong, the compiler prints messages. An **error** stops the compile. A **warning** lets it finish but points at a line that is legal C++ and probably not what you meant. Read every message, start with the first, and do not submit while any warning is left. *Modern C* puts it in one rule: a program should compile cleanly, without warnings [[book:MC:19|(p. 7 printed)]].

![An error gives no executable. A warning gives an executable and a line to read. No message gives an executable to test.](img/messages.svg)

### The parts of the command

Gustedt's *Modern C* takes a compile command apart piece by piece [[book:MC:17|(p. 5 printed)]], and Laaksonen gives the short contest form `g++ a.cpp -o a -O2` [[book:GCP:335|(p. 328)]]. Here is Learn's line, part by part:

| Part | What it does |
|---|---|
| `g++` | The compiler program. (`gcc` is the same family for C; for C++ use `g++`.) |
| `-std=c++20` | Follow the C++20 standard. Without it, g++ 15.2 used its own default, C++17 with GNU extras, on this computer. |
| `-O2` | Optimise: rewrite the machine code to run faster. The letter is a capital O, not a zero. |
| `-Wall` | Switch on a large set of warnings about common mistakes. Despite the name, not quite all of them. |
| `-Wextra` | Switch on more warnings that `-Wall` leaves out. |
| `-Wshadow` | Warn when a new variable hides another with the same name. |
| `freezing.cpp` | The source file to compile. |
| `-o freezing` | The name of the executable to write (`freezing.exe` on Windows). Without it, g++ writes `a.exe` (or `a.out` on Linux and macOS). |

The order of the parts does not matter, with one exception: the name after `-o` must come straight after it. `g++ -o freezing freezing.cpp -O2` does the same job. The Ladder's day 1 line, `g++ -std=c++17 -O2 -Wall hello.cpp -o hello`, is a shorter cousin of Learn's; both work, and Learn's catches more.

Two more options appear later. `-Werror` turns every warning into an error, so a program with warnings does not compile at all. Learn's own test scripts use it, which is why every program shown in Learn compiles without a single warning. The checking build in [[LNG-01.05]] adds a few more.

### Reading an error message

Here is the smallest message you will see in this section, from a program that is missing its closing brace:

{{trace: LNG-01/err-one.diag.md}}

Every message has the same shape:
- `err-one.cpp: In function 'int main()':` says where the trouble is: inside `main`.
- `err-one.cpp:7:32: error:` gives the **file**, the **line** (7), the **column** (32, counting characters from the left) and the **kind** (`error`, `warning` or `note`).
- After the colon comes the message itself: `expected '}' at end of input`. The compiler reached the end of the file still waiting for a `}`.
- The next lines show the source line with its line number, and a caret `^` under the exact spot.
- A `note:` adds information about the same problem. Here it points back to the `{` on line 3 that was never closed.

The line number is where the compiler **noticed** the problem. That is not always where the mistake is, as the next example shows.

### Example: fixing three mistakes, one message at a time

The Ladder's module A01 asks you to read compiler messages and fix a deliberate error. Here is a short program with three deliberate mistakes. It should read two numbers and print their sum and their product.

{{code: LNG-01/err-three.cpp}}

> [!pause] Count before you look
> Find the three mistakes in the program. Then guess: will the compiler report exactly three errors, fewer, or more?

Compiled with the release line, it produced this:

{{trace: LNG-01/err-three.diag.md}}

Three mistakes, four errors. Look at them in order:
1. Line 5: `expected initializer before 'std'`. The real mistake is the missing `;` at the end of **line 4**, `int a, b`. The compiler read on into line 5 looking for the end of the declaration, and only complained when it met `std`.
2. Line 6: `'cuot' is not a member of 'std'; did you mean 'cout'?`. A plain typo, and the compiler even suggests the fix.
3. Line 6: `'b' was not declared in this scope`. This is not a third mistake. Because line 4 was broken, the compiler never fully understood `int a, b`, so it lost track of `b`. This is a **knock-on error**, caused by the first one.
4. Line 7: `expected '}' at end of input`, with a note pointing at line 3. The closing brace of `main` is missing.

The rule that follows: **fix the first error, then compile again.** Later messages may be knock-ons that disappear on their own. *Modern C* gives the same advice as an exercise: start from the first diagnostic, fix it, recompile, and repeat until the program is clean [[book:MC:19|(p. 7 printed)]]. After adding the semicolon:

{{trace: LNG-01/err-two.diag.md}}

The knock-on error about `b` has gone by itself. Two left. After fixing `cuot`:

{{trace: LNG-01/err-one.diag.md}}

One left, the brace. After adding it, the program compiled with no messages, and on the input `6 7` it printed:

{{trace: LNG-01/err-fixed.run.md}}

> [!pause] Quick check
> A compile prints ten errors. You can see that error 7 is easy to fix. Should you fix it first?
>
> <details class="answer">
> <summary>Where do later errors come from?</summary>
>
> No. Fix error 1 first and compile again. Errors 2 to 10 may be knock-ons of error 1 and may disappear on their own, including error 7.
>
> </details>

### Link errors: when the compile works but the program cannot be built

Not every error comes from the compiler proper. Remember the steps from [[LNG-01.01]]: after compiling, the **linker** joins the pieces. This program promises a function `solve` but never writes it:

{{code: LNG-01/link.cpp}}

{{trace: LNG-01/link.diag.md}}

(The build script shortened the linker's long install path to `.../ld.exe` and the name of a temporary file to `ccXXXXXX.o`.) The message comes from `ld`, the linker, not from the compiler, and it says `undefined reference to 'solve(int)'`. The grammar was fine: every name had been declared. But when the linker went to join the call to `solve` with its code, there was no code. You see this when you misspell a function's name in its definition, forget to write a function, or delete `main`.

### Warnings that catch real bugs

Back to the story. With no options, the freezing program compiled silently:

{{trace: LNG-01/freezing-quiet.diag.md}}

and on the sample it printed the wrong answer:

{{trace: LNG-01/freezing.run.md}}

With the release warnings switched on, the compiler pointed at the bug:

{{trace: LNG-01/freezing-wall.diag.md}}

"Suggest parentheses around assignment used as truth value" is the compiler's polite way of saying: you wrote `=`, which **assigns** 0 to `t`, inside an `if`, which wants a **test**. An assignment's value is the value assigned, here 0, which counts as false, so `freezing++` never runs. If you really meant to assign inside a condition, extra parentheses `if ((t = 0))` silence the warning. You almost never mean it. The fix is `==`.

Here is a program written to show more of the warnings that catch contest bugs, one in each function:

{{code: LNG-01/warnings.cpp}}

With no options, g++ warned about only one of its problems:

{{trace: LNG-01/warnings-none.diag.md}}

With `-Wall -Wextra -Wshadow`, it found all of them:

{{trace: LNG-01/warnings-all.diag.md}}

What each warning is telling you:

| Warning (option) | What the code does | The bug it usually means |
|---|---|---|
| different signedness (`-Wsign-compare`) | Compares an `int` with `marks.size()`, which is an unsigned type that cannot be negative | Harmless here, but with negative numbers or `size() - 1` on an empty vector the comparison goes badly wrong; the vectors article (LNG-10) shows it |
| no return statement (`-Wreturn-type`) | `countAbove` promises an `int` and never returns one | The caller gets garbage, or the program crashes; this one is on even without options |
| shadows a previous local (`-Wshadow`) | A new `n` inside the loop hides the outer `n` | You change one `n` and read the other; a classic in nested loops |
| unused variable (`-Wunused-variable`) | `best` is set and never used | You forgot to use it, often a sign that some part of the answer was never computed |
| may be used uninitialized (`-Wmaybe-uninitialized`) | `total` starts with no value and is added to | The sum starts from garbage; the answer is wrong on some runs and right on others |

One detail is worth knowing. The "may be used uninitialized" warning came only **with** `-O2`. Compiled at `-O0` with the same warning options, g++ reported the other four and missed this one, because it finds uninitialised variables while optimising. One more reason to compile with `-O2` at home.

With `-Werror` added, as in the release line Learn's scripts use, the same warnings became errors and no executable was made:

{{trace: LNG-01/warnings-werror.diag.md}}

The last line, `all warnings being treated as errors`, tells you why a program that "only has warnings" did not compile.

> [!booknote] GCC is lenient, Clang is strict
> *Modern C* compiles a flawed program with two compilers [[book:MC:18|(pp. 6–7 printed)]]. GCC gives three warnings and still produces an executable, whose output is not what the author expected. Clang treats the same three problems as errors and refuses. Gustedt calls the refusal a feature, and shows that `-Werror` makes GCC behave the same way. His summary is the takeaway of this section: the compiler is there to help you, so when it warns you, listen [[book:MC:20|(p. 8 printed)]].

### Choose the version of C++

If you leave out `-std=`, the compiler picks its own default, and it may be older than the code you write. This program uses `contains`, a C++20 feature, and was compiled with no `-std` option:

{{trace: LNG-01/contains-old.diag.md}}

The same file compiled with `-std=c++20` and printed 31, as in [[LNG-01.02]]. The message does not say "use C++20". It says the member does not exist, because in C++17 it did not. When a standard feature "does not exist", check the `-std` option first.

The same applies on the judge. Every site lets you choose the compiler and the version, for example "GNU G++20" or "GNU G++23" on Codeforces. Choose one at least as new as the one you used at home, or a program that compiled at home gets **Compilation error** there ([[CON-01.05]]).

### What `-O2` buys

The `-O2` option lets the compiler rewrite your program into faster machine code: keeping values in the processor instead of memory, removing repeated work, unrolling loops. The program means the same thing, and runs much faster. To measure it, one program that counts the numbers below 300,000,000 whose digit sum is divisible by 7 was compiled three ways and timed on this computer:

| Compiled with | Time (two runs) |
|---|---|
| no `-O` option | 5.45 s, 5.42 s |
| `-O0` (optimisation off) | 5.42 s, 5.43 s |
| `-O2` | 1.42 s, 1.41 s |

All three printed the same count, 42,857,050. No `-O` option means `-O0`: g++ does not optimise unless you ask. On a judge, which compiles with optimisation, a program timed at home without `-O2` looks almost four times slower than it really is. So time your programs with the release line.

### Compile and run in one line

After every edit you compile, then run. The two can be joined with `&&`, which runs the second command only if the first worked:

```output
$ g++ hello.cpp -o hello && ./hello
Hello, World!
```

If the compile fails, the old executable does **not** run, so you never mistake old output for new. Press the up arrow to bring the whole line back after each fix.

On Windows, one more message belongs here. If the program from the last run is still running, for example waiting for input in another window, the linker cannot replace its file:

```output
.../ld.exe: cannot open output file minutes.exe: Permission denied
collect2.exe: error: ld returned 1 exit status
```

(The path was shortened by hand here.) Stop the old program with Ctrl+C in its window, or close that window, and compile again.

> [!why] Why treat warnings as seriously as errors
> An error stops you, so you fix it. A warning lets you carry on, and that is the danger: the program runs, passes the sample by luck, and fails on test 14.
>
> Most warnings point at lines that are legal C++ but almost never what a person means: `=` in a condition, a missing `return`, a variable used before it has a value, a name that hides another. In the freezing program the warning named the exact line of the bug. Without it, finding the bug took five readings and a wrong submission.
>
> Getting every program to compile with zero warnings also keeps the useful warnings visible. If twenty harmless warnings scroll past every time, the one that matters is lost among them.

### Where the picture breaks

- A translator's notes are about style. A compiler's warnings are usually about **bugs**: wrong answers, crashes, garbage values. They deserve more attention than style notes.
- A translator reads in order and explains each problem once. The compiler can report **one** mistake **several** times, as knock-on errors, and report it at a later line than where it is.
- A translator who rewords for speed keeps every recipe working. The optimiser keeps every **correct** program working. A program with a hidden bug, such as reading outside an array, may behave differently with and without `-O2`. That is the subject of [[LNG-01.05]].
- No translator can promise a recipe tastes good, and no compiler can promise your idea is right. Zero warnings means "no obvious slips", not "correct".

### Mistakes and misconceptions

> [!watch] Ignoring warnings because the program runs
> The freezing program ran and printed a number. The number was wrong, and the warning said which line. Read every warning before you run anything, and aim for zero.

> [!watch] Fixing the last error first, or all at once
> Later errors are often knock-ons of the first. Fix the first one, compile again, and look at the new list. Changing code to "fix" a knock-on error can create a real new bug.

> [!watch] Looking only at the line the message names
> "Expected initializer before 'std'" on line 5 meant a missing semicolon on line 4. When the named line looks fine, look at the end of the line above it.

> [!watch] Pointing `-o` at another source file
> `-o` names the file to **write**. g++ refuses `g++ a.cpp -o a.cpp`, with "input file 'a.cpp' is the same as output file". But `g++ b.cpp -o a.cpp` was accepted on this computer, and it replaced the source a.cpp with an executable: the file then started with the letters `MZ`, the mark of a Windows program. Your solution to problem A was gone. Name executables after their source, without `.cpp`.

> [!watch] Forgetting `-std=c++20`
> A C++20 feature then "does not exist", with a message that never mentions the version. Put `-std=c++20` in every compile command, in your editor's Run settings, and pick a C++20 or newer language on the judge.

> [!watch] Timing a program compiled without `-O2`
> No `-O` option means no optimisation: 5.4 seconds instead of 1.4 in the test above. Always time with the release line, because the judge optimises.

> [!watch] "Permission denied" when compiling on Windows
> The old executable is still running somewhere, often waiting for keyboard input you forgot about. Stop it with Ctrl+C or close its window, then compile again.

### Check yourself

**Did you run the file you just wrote?** Your program prints 7. You change it to print 8, forget a closing quote, compile, and run the old executable by hand. Seeing 7 again, what should you inspect first?

<details class="answer">
<summary>Show the reasoning</summary>

Check whether compilation succeeded. A failed compile can leave the previous executable on disk. Read the first compiler error, fix the quote, rebuild and confirm success before running. Changing the input cannot repair a program that never became the new executable.

</details>

**1. In** `g++ -std=c++20 -O2 -Wall -Wextra -Wshadow solve.cpp -o solve`**, which part chooses the version of C++, which part asks for speed, and which part names the executable?**

<details class="answer">
<summary>Find the three jobs in the line</summary>

`-std=c++20` chooses the version of C++. `-O2` asks the compiler to optimise for speed. `-o solve` names the executable (`solve.exe` on Windows). `-Wall -Wextra -Wshadow` switch on warnings, and `solve.cpp` is the source file.

</details>

**2. Find the bug from the message. A compile says** `prog.cpp:12:5: error: expected ';' before 'return'`**, but line 12 is** `    return 0;`**. Where is the mistake most likely to be?**

<details class="answer">
<summary>Look one line up</summary>

At the end of line 11, the line before. The compiler noticed the missing semicolon only when it reached `return` on line 12. Look at the end of the line above whenever the named line looks fine.

</details>

**3. Predict what happens. A program has two warnings and no errors. It is compiled with** `-Wall -Werror`**. Is an executable made?**

<details class="answer">
<summary>What does -Werror do to a warning?</summary>

No. `-Werror` turns each warning into an error, so the compile fails with "all warnings being treated as errors" and no executable is written. Without `-Werror`, the executable would be made and the warnings only printed.

</details>

**4. What is the difference between** `'solve' was not declared in this scope` **and** `undefined reference to 'solve(int)'`**?**

<details class="answer">
<summary>Which tool is speaking?</summary>

The first comes from the compiler: the name `solve` was used before the program said what it is, often a typo or a missing declaration. The second comes from the linker: `solve` was declared, so the grammar was fine, but no code for it was found when the pieces were joined, usually because the function was never written or its definition has a different name.

</details>

**5. True or false, with a reason: if a program compiles with** `-Wall -Wextra -Wshadow` **and no warnings, it is correct.**

<details class="answer">
<summary>What can a compiler not know?</summary>

False. Warnings catch common slips: `=` for `==`, missing returns, unused or uninitialised variables. They cannot check that your method solves the problem. A clean compile means no obvious slips, and the program still has to be tested.

</details>

**6. Explain it back: in three sentences, why does Learn compile with** `-O2` **even when you are only testing?**

<details class="answer">
<summary>Think of the judge and of one warning</summary>

The judge compiles with optimisation, so timing a program without `-O2` makes it look several times slower than it will be there, as the 5.4 s against 1.4 s test showed. Some warnings, such as "may be used uninitialized", only appear when the compiler optimises. Testing with the same options as the judge means fewer surprises after submitting.

</details>

### Change one thing

Keep the freezing program with its bug, `if (t = 0)`, and change only the number in it: `if (t = 5)`. It still compiles, and the compiler still gives the same warning. What does it print for `3 0 -2 0 7`?

An assignment has the value that was assigned. With 0, that counts as false and nothing is counted. With 5, it counts as true **every** time, so all five days are counted and the answer is 5. The output looks completely different, and it is the same bug. That is why you read the message instead of guessing from the output. The line number is the same in both versions.
