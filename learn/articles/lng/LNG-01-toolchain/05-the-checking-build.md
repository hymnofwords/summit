---
id: LNG-01.05
title: "The checking build"
level: L0
hard: false
prereqs: ["LNG-01.04"]
cues: ["what is undefined behaviour", "_GLIBCXX_DEBUG", "fsanitize=undefined", "sanitizer on windows", "cannot find -lubsan", "cannot find -lasan", "illegal instruction", "segmentation fault", "my program works sometimes", "index out of range not detected", "debug build vs release build", "stack overflow recursion", "increase stack size windows", "ulimit -s unlimited", "-g flag", "gdb valgrind"]
---
> [!story] Right by accident
> A program adds up three exam scores, 70, 85 and 90, kept in a vector. The loop is written `for (int i = 0; i <= 3; i++)`, so it visits index 3 as well, one place past the end. That is a bug: the vector has only indexes 0, 1 and 2.
>
> Compiled with the release line from [[LNG-01.04]] and run on this computer, the program printed `Total: 245`. That is 70 + 85 + 90, the right answer. Whatever sat in memory right after the vector happened to be 0 that day. The bug was there, and nothing showed it.
>
> On the judge, a different machine, the same read may find a different number and print a wrong total, or crash, or pass every test until the one that matters. C++ does not check this kind of mistake for you, unless you ask. This section shows how to ask: a second way of compiling, the **checking build**, that stops the program at the bad line and says what went wrong.

### The picture: a driving-school car

> [!picture] A learner's car with a second brake on the instructor's side
> When you learn to drive, the school's car has an extra brake pedal in front of the instructor. You drive as normal. Most of the time the instructor does nothing. The moment you are about to hit something, the instructor stamps on the brake, the car stops, and they tell you exactly what you nearly did. Lessons are slower and more careful than real driving. On the day of your test, and every day after, the instructor is gone.
>
> | Driving school | Compiling |
> |---|---|
> | The learner driving | Your program running on your tests |
> | The instructor's extra brake | The checks added by the checking build |
> | Stopping the car before the crash, and saying why | Stopping the program at the bad line, with a message |
> | Driving with no instructor: a near miss nobody notices | The release build: reading outside a vector, often silently |
> | Lessons are slower | The checking build runs many times slower |
> | Test day and real life: no instructor | The judge compiles your plain code without these checks |
> | The instructor only reacts to dangers they know | Each check catches certain mistakes and misses others |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

Some mistakes in C++ have no defined result. Reading past the end of a vector, adding two `int`s whose sum does not fit, or using a variable that was never given a value: the C++ standard says the behaviour is **undefined**. The program might crash, print garbage, or print the right answer by luck. Nothing promises you a message.

Sannemo warns about exactly this in *Principles of Algorithmic Problem Solving*: C++ is unforgiving, and a mistake often makes a program behave strangely instead of crashing with an error [[book:PAPS:29|(p. 17)]]. The cure is a second compile command that adds checks. With them, the same mistakes stop the program at once, loudly. You test with the checking build and submit the plain code. Learn's own test scripts run every program in Learn this way, thousands of times.

### The checking line

Here is the checking build Learn uses:

```text
g++ -std=c++20 -O1 -g -Wall -Wextra -Wshadow -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error solve.cpp -o solve
```

It is long, so it is worth knowing what each part adds to the release line:

| Part | What it adds |
|---|---|
| `-O1` | Light optimisation instead of `-O2`. The program stays closer to what you wrote, and still runs at a reasonable speed. |
| `-g` | Stores line numbers and variable names inside the executable, so that debuggers can tell you which line failed. |
| `-D_GLIBCXX_DEBUG` | Switches the standard library (g++'s library is called libstdc++) into its checking mode. Every `v[i]` on a `vector` or `string` is checked against the size, and so are iterators and many library functions. |
| `-D_GLIBCXX_DEBUG_PEDANTIC` | Makes that checking mode stricter still, rejecting library uses that g++ normally tolerates. |
| `-fsanitize=undefined` | Adds the **undefined behaviour sanitizer**: checks for signed integer overflow, shifts by too many bits, integer division by zero and several other undefined operations. |
| `-fsanitize-undefined-trap-on-error` | When a sanitizer check fails, stop the program at once instead of printing a report. Needed on Windows with MinGW, as explained below. |

The `-D` options work by defining a name for the preprocessor before the program is compiled. The library's header files check for that name and switch on their extra checks.

### Example: reading past the end of a vector

Here is the program from the story:

{{code: LNG-01/bug-index.cpp}}

> [!pause] Predict both runs
> The loop visits indexes 0, 1, 2 and 3. What might the release build print? What should a build that checks every index do?

![Indexes 0 to 2 hold the scores. Index 3 is outside. The release build adds whatever is there, the checking build stops.](img/past-the-end.svg)

Built with the release line, it ran without complaint and printed the right total, by luck:

{{trace: LNG-01/bug-index.release.run.md}}

Built with the checking line, it stopped at the bad read:

{{trace: LNG-01/bug-index.checking.run.md}}

(The build script replaced a memory address that changes from run to run with "(address)".) The long "In function" part names the library function that did the checking: `operator[]` of a vector. The important line is the one starting with `Error:` — "attempt to subscript container with out-of-bounds index 3, but container only holds 3 elements". The exit code 0xC0000409 means the program was stopped on purpose. A judge would call it a Runtime error, as [[CON-01.05]] explained; at home, it is a gift: you know the bug, the index and the size.

### Example: writing into an empty vector

A classic first-week mistake is to make an empty vector and then read numbers straight into it. The size was never set, so there is nowhere to put them:

{{code: LNG-01/bug-empty.cpp}}

The release build, given `4` and `10 20 30 40`, printed nothing and crashed:

{{trace: LNG-01/bug-empty.release.run.md}}

Exit code 0xC0000005 is Windows' "access violation": the program touched memory it did not own. In a bash terminal the same crash is reported in the Linux style:

```output
$ ./empty < bug-empty.in; echo $?
bash: line 1:  1432 Segmentation fault         ./empty < bug-empty.in
139
```

A crash with no message tells you that something went wrong, not what or where. The checking build tells you both:

{{trace: LNG-01/bug-empty.checking.run.md}}

"Out-of-bounds index 0, but container only holds 0 elements": the very first write, into a vector of size 0.

> [!booknote] The same bug, found with a debugger
> Laaksonen shows the same kind of mistake in *Guide to Competitive Programming*, an empty vector written at index 0, and finds the line with two debugging tools that are usually installed on contest machines: **Valgrind**, which watches every memory access, and **gdb**, the GNU debugger, which stops at the crash and shows the line [[book:GCP:336|(pp. 329–330)]]. Both need the program compiled with `-g` and without optimisation. How to use them, and a whole debugging routine, belong to the debugging and testing article (CON-03). Valgrind runs on Linux and in WSL, not with MinGW on Windows (not checked on this computer). gdb installs in MSYS2 as its own package, `mingw-w64-ucrt-x86_64-gdb` (version 17.1 on this computer).

### Example: a number too big for `int`

An `int` holds values up to 2,147,483,647, about 2.1·10^9 (the types article, LNG-04, explains why). This program multiplies a width by a height:

{{code: LNG-01/bug-overflow.cpp}}

With 50000 and 50000, the true area is 2,500,000,000, too big for `int`. The release build printed a negative number and reported success:

{{trace: LNG-01/bug-overflow.release.run.md}}

The checking build stopped instead:

{{trace: LNG-01/bug-overflow.checking.run.md}}

It printed nothing, and the exit code 0xC000001D means "illegal instruction". That is the trap option at work: when the sanitizer's check fails, the program runs a deliberately invalid instruction and stops on the spot. Bash names it:

```output
$ ./overflow-check < bug-overflow.in; echo $?
bash: line 1:  1429 Illegal instruction        ./overflow-check < bug-overflow.in
132
```

So on Windows, "Illegal instruction" from a checking build means a sanitizer check failed: usually signed overflow, a shift that is too large or a division by zero. To find the exact line, run the program in gdb (CON-03), or shrink the input until you can see it.

> [!pause] Quick check
> Your checking build stops with "Illegal instruction". Your release build printed a negative total. What kind of mistake should you look for first?
>
> <details class="answer">
> <summary>Why would a sum of sizes turn negative?</summary>
>
> Signed integer overflow: a calculation whose result does not fit in `int`, such as a product or a sum of large values. The sanitizer stopped it in the checking build; the release build let it wrap around to a negative number.
>
> </details>

### Why the trap option is needed on Windows

On Linux and macOS, `-fsanitize=undefined` on its own prints a report naming the file, the line and the operation, and AddressSanitizer (`-fsanitize=address`) adds checks for raw arrays and freed memory. Those reports come from small support libraries that are linked into your program. The MinGW g++ used on this computer does not ship them. Without the trap option, the build stopped at the linker:

{{trace: LNG-01/ubsan-notrap.diag.md}}

and AddressSanitizer failed the same way:

{{trace: LNG-01/asan-mingw.diag.md}}

The trap option avoids the missing library: the check is still compiled in, and on failure it stops the program instead of printing a report. You lose the message, you keep the stop. If you work in WSL or on Linux, you can drop the trap option and add `-fsanitize=address` to get full reports; those versions were not run on this computer.

### What the checks do not catch

The instructor reacts only to dangers they know. So do these checks.
- **Plain arrays.** `int a[3]` is not a library container, so `_GLIBCXX_DEBUG` does not check it, and without AddressSanitizer nothing else does. This is one reason Learn's code uses `vector`.
- **Uninitialised variables.** A variable used before it has a value is not caught by these options. The compiler warning "may be used uninitialized" ([[LNG-01.04]]) is your main defence.
- **Code your test never runs.** A check fires only when the bad line actually runs with bad values. If no test reaches the case, the bug stays hidden. Good tests still matter ([[LNG-01.06]]).
- **Wrong ideas.** A program that correctly computes the wrong thing passes every check.

### What the checks cost

The checks run on every access, so the program slows down. One program that walks through a vector of 10 million numbers 20 times was timed on this computer:

| Build | Time (two runs) |
|---|---|
| Release line | 0.04 s, 0.04 s |
| Checking line | 1.12 s, 1.11 s |

On this loop the checking build was about 28 times slower. Compiling took about the same time either way (0.33 s and 0.36 s for Hello World). The rule that follows has three parts:
- **Test** with the checking build, on the samples and on your own small and tricky inputs.
- **Time** with the release build, because that is closer to what the judge runs.
- **Submit** the plain code. Never put `#define _GLIBCXX_DEBUG` at the top of a submitted file: it would make the judge's run as slow.

### The stack: how deep can calls go

[[CON-01.04]] introduced the **stack**, the part of memory that holds every function call still waiting to finish. A function that calls itself many times, called **recursion** (taught in the recursion article, LNG-16), can fill it. Here is a small recursive program that adds 1 + 2 + … + n by calling itself n times, so all n calls wait at once:

{{code: LNG-01/deep.cpp}}

With n = 1,000,000 and the release line, it crashed:

{{trace: LNG-01/deep.default.run.md}}

0xC00000FD is Windows' "stack overflow". With this compiler a program gets a small stack by default. A search over n found the largest value that still worked: about 26,000 calls deep for this function (25,986 in one run, 25,992 in another).

The stack size can be set when the program is linked. On Windows with MinGW g++, add this option to the compile line:

```text
-Wl,--stack,268435456
```

`-Wl,` passes what follows to the linker, and 268,435,456 bytes is 256 MB. With it, the same program on the same input printed the right sum:

{{trace: LNG-01/deep.bigstack.run.md}}

and the largest working n rose to about 3,355,000.

On Linux, and in WSL, the stack limit belongs to the terminal instead. Laaksonen gives the command `ulimit -s unlimited`, after which programs started from that terminal have no stack limit [[book:GCP:336|(p. 329)]]. (Not checked on this computer.)

These options change only your own computer. The judge decides its own stack size; the site's help pages say what it is, and some give a stack as large as the memory limit. Use the bigger stack at home so that a deep but legal recursion does not crash in your tests while it would pass on the judge.

> [!why] Why have two builds instead of one
> Checks cost time. If C++ checked every vector access and every addition, all programs would be slower, including the ones that are already correct. So C++ leaves the checks out and lets you add them when you want them.
>
> Contest work wants both. While you test, you want every mistake to stop the program loudly, at the line where it happens. When you measure speed and when the judge runs your code, you want no checks at all. Two compile lines give you both: the checking build finds the bugs, the release build tells you the real speed.
>
> The cost of not using the checking build is the story at the top: a program that is wrong and looks right. The judge will find it, at the worst moment.

### Where the picture breaks

- A driving instructor watches **everything**. The checks watch only certain operations: library containers, signed arithmetic, shifts. Raw arrays and uninitialised values slip past, as listed above.
- An instructor explains every stop. On Windows, the sanitizer's stop says only "Illegal instruction"; you work out the line yourself or with gdb.
- After driving lessons you are a better driver for good. The checking build makes nothing permanent: the code you submit is the same code, compiled without checks. Its bugs are only found if your tests reach them.
- Lessons are a little slower than real driving. The checking build can be **many** times slower (28 times in the test above), so its timings mean nothing.

### Mistakes and misconceptions

> [!watch] Timing the checking build
> A program that takes 1.1 seconds in the checking build may take 0.04 in the release build. Never decide that a method is too slow from a checking-build timing. Time with the release line.

> [!watch] Submitting with `#define _GLIBCXX_DEBUG`
> Some people put the define at the top of their file to save typing the option. If it is still there when you submit, the judge runs the slow checking library and you may get Time limit exceeded. Keep the checks in the compile command, not in the code.

> [!watch] Trusting a clean checking run on plain arrays
> `int a[3]` reading `a[3]` is not caught by `_GLIBCXX_DEBUG`, and on Windows nothing else catches it either. Use `vector` while learning, or test in WSL with AddressSanitizer.

> [!watch] Dropping the trap option on Windows
> Without `-fsanitize-undefined-trap-on-error`, MinGW g++ fails to link with "cannot find -lubsan". The compile seems broken; it is only the missing report library. Keep the option.

> [!watch] Thinking "no crash" means "correct"
> The release build printed `Total: 245`, the right answer, while reading outside the vector. Undefined behaviour can look correct. Only the checking build, or careful reasoning, shows that it is not.

> [!watch] Expecting the bug to look the same with `-O2` and without
> Once an operation has undefined behaviour, C++ gives no guarantee about the result. An optimiser may assume that operation never occurs. Even if both builds print the expected answer, check the index or arithmetic bound that made the operation unsafe.

> [!watch] Expecting the stack option to help on the judge
> `-Wl,--stack,…` and `ulimit -s` change your computer only. If a recursion is deeper than the judge allows, the cure is less recursion: fewer calls, or a loop instead. The recursion articles show how.

### Check yourself

**1. Your program prints the right answers on all three samples with the release build. The checking build stops on sample 2 with "attempt to subscript container with out-of-bounds index 5, but container only holds 5 elements". Is the program correct?**

<details class="answer">
<summary>Which indexes exist?</summary>

No. It reads index 5 of a vector with indexes 0 to 4, which is undefined behaviour. The release build happened to print the right answer, but on the judge the same read may give a wrong answer or a crash. Fix the loop or the index so it stays below the size.

</details>

**2. What does each of these options do:** `-g`**,** `-D_GLIBCXX_DEBUG`**,** `-fsanitize=undefined`**?**

<details class="answer">
<summary>Numbers, library, arithmetic</summary>

`-g` stores line numbers and names in the executable for debuggers. `-D_GLIBCXX_DEBUG` switches g++'s standard library into checking mode, so container indexes and iterators are checked. `-fsanitize=undefined` adds checks for undefined operations such as signed integer overflow, oversized shifts and integer division by zero.

</details>

**3. On Windows, a checking build fails to link with "cannot find -lubsan". What is missing from the command, and why?**

<details class="answer">
<summary>Which option avoids the missing library?</summary>

`-fsanitize-undefined-trap-on-error` is missing. Without it, the sanitizer wants a support library that prints reports, and MinGW g++ does not ship that library. With the trap option, failed checks stop the program directly and no library is needed.

</details>

**4. True or false, with a reason: if the checking build runs all your tests without stopping, your program has no undefined behaviour.**

<details class="answer">
<summary>Ask what the checks never see</summary>

False. The checks cover library containers and certain arithmetic, not plain arrays or uninitialised variables, and they only fire on lines your tests actually run with bad values. A clean run is strong evidence, not proof.

</details>

**5. A recursive solution crashes at home with exit code 0xC00000FD on the largest test. What happened, and what can you do at home?**

<details class="answer">
<summary>Too many calls waiting at once</summary>

The stack overflowed: too many calls were waiting at once for the small default stack. At home, link with `-Wl,--stack,268435456` on Windows (or run `ulimit -s unlimited` on Linux) to get a bigger stack. Then check the judge's stack size; if the recursion is too deep for the judge too, the solution itself must use fewer nested calls.

</details>

**6. Explain it back: in three sentences, why does Learn test with one build and time with another?**

<details class="answer">
<summary>One finds bugs, the other measures</summary>

The checking build adds checks that stop the program at mistakes C++ normally lets through silently, such as reading outside a vector or overflowing an `int`. Those checks make the program many times slower, so its timings say nothing about speed on the judge. The release build has no checks and is close to what the judge runs, so it is the one to time.

</details>

### Change one thing

In the exam-score program, change `i <= 3` to `i < 2`. Now the loop stops too early and never reads the 90. Which of the two builds notices?

Neither. Every index it uses exists, so there is nothing to stop. Both builds print 155, quietly and wrongly. The checking build finds steps that C++ forbids. It cannot find steps that are allowed but not what you wanted. For that you need a test with a known answer: 70 + 85 + 90 is 245, and 155 is not. The next section is about running such tests without effort.
