---
id: CON-03.03
title: "Sanitizers"
level: L1
hard: false
prereqs: [CON-03.02]
cues: ["sanitizers", "-fsanitize=address", "-fsanitize=undefined", "AddressSanitizer", "UBSan", "ASan", "_GLIBCXX_DEBUG", "trap on error", "undefined behaviour", "out of range", "signed overflow", "shift too large", "checking build", "silent wrong answer", "heap buffer overflow"]
---

### Mistakes that do not crash

Some of the worst bugs show no sign at all. The program reads one cell past the end of an array and prints a plausible number. It adds one to the biggest `int` and carries on with a negative value. It shifts by 40 bits and gets `256`. The judge may accept it today and reject it tomorrow, on another machine or with another compiler setting.

C++ calls these cases **undefined behaviour**: the language makes no promise about what happens, so the compiler is free to do anything, including nothing. You cannot find such bugs by looking at the output, because the output looks fine. You find them by adding *checks* that stop the program at the bad moment. Those checks are called **sanitizers**, and this section shows what they catch and what they miss.

Here is a small program with five classic mistakes, one per mode:

{{code: CON-03/sanity.cpp}}

> [!picture]
> **Everyday picture: a food-safety inspector in a kitchen during service.** The restaurant cooks and serves as usual. The inspector stands in the kitchen and checks each step: is this chicken cold enough, is this knife clean, is this pan too hot? Nothing is cooked differently, but a bad step is caught at the moment it happens and the service stops. The inspector slows the kitchen down. For a day of cooking that is a bad trade, but for a test day it is worth it.
>
> | In the kitchen | In the program |
> |---|---|
> | The cooks | the normal code |
> | The inspector | the sanitizer or the checked containers |
> | A check on one step | a test on one array index, one addition, one shift |
> | Stopping service with a note | the program stops and says where |
> | A dish nobody inspects | a pointer access the compiler cannot see through |
> | The slower kitchen | a program that runs several times slower |
> | A test day | your local runs, never the judge |

![Two lanes of the same four steps. In the plain lane nothing is checked and a garbage read goes on. In the checking lane the inspector stops at the bad read.](img/inspector.svg)

### The idea in plain words

You compile the same source with extra flags. The compiler adds a small test before each risky operation, such as an index, an addition or a shift. If the test fails, the program stops at once, close to the cause, instead of drifting on with a wrong value.

Three families matter:

- **Container checks** (`-D_GLIBCXX_DEBUG`): `vector`, `string`, `map` and the other standard containers check their own indices and iterators. This is a library feature and needs no special runtime.
- **UndefinedBehaviorSanitizer** (`-fsanitize=undefined`, UBSan): checks signed overflow, bad shifts, array bounds the compiler can see, null pointers and more.
- **AddressSanitizer** (`-fsanitize=address`, ASan): checks every memory access against a table of valid memory, so it also finds reads and writes past the end of heap arrays, use after free, and stack overflows inside a local array.

### The precise version: what each check caught here

This table comes from compiling `sanity.cpp` twice and running all five modes. The "checking build" uses the flags `-D_GLIBCXX_DEBUG -fsanitize=undefined -fsanitize-undefined-trap-on-error`:

{{trace: CON-03/sanity-table.trace.md}}

Read the rows:

- `int` **overflow** and **shift by 40**: the plain build prints a wrong value without complaint (`-2147483648`, `256`). The checking build stops.
- `vector` **read at index 5 of 5**: the access is out of bounds. A plain build can appear to work, print an arbitrary value or crash. The checking build stops **with a message** that names the index and the size. That message comes from the container check, not from UBSan.
- **A plain array** `a[5]`: the compiler can see that `a` has five elements, so UBSan stops it.
- **A heap array read through a pointer**: nothing stops it, even in the checking build. The pointer is passed to a function that sees only an address, and `-fsanitize=undefined` has no way to know how long the block is. This is the case AddressSanitizer was made for.

The checking build stops with an exit code and no text for the UBSan cases (`0xC000001D`, "illegal instruction"). The trap flag turns each failed check into a deliberate crash. It tells you *that* something was wrong, not *where*. To find the line, run the program under a debugger ([[CON-03.08]]), which shows where the crash happened.

### Example 1 · The toolchain on Windows has no runtime library

On Linux and macOS, `-fsanitize=undefined` prints a message such as "runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'", with file and line. On the MinGW compiler used in this book, the sanitizer *library* is not installed. The flags fail at the link step:

{{code: CON-03/ubsan.diag.md}}

{{code: CON-03/asan.diag.md}}

So on this setup, you have two options:

1. **The trap flag**: `-fsanitize=undefined -fsanitize-undefined-trap-on-error` needs no library. It stops at the bad operation but cannot print a message.
2. **A Linux environment** (WSL, a virtual machine, or any online compiler that supports sanitizers): there, `-fsanitize=address,undefined -g` gives full reports with the file, the line and a stack of calls. The code is the same; only the compile line changes.

A command for Linux or WSL, which this book does not run here:

```text
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer file.cpp -o file
```

An AddressSanitizer report states the *kind* of error (for example heap buffer overflow), the address, whether it was a read or a write, the size of the access, and the calls that led to it. You read it from the top: the first line says what happened, and the first line of the stack that names your file says where.

### Example 2 · Make it part of the routine

A habit that costs almost nothing: keep two compile commands in your notes.

```text
fast:   g++ -std=c++20 -O2 -Wall -Wextra -Wshadow file.cpp -o fast
check:  g++ -std=c++20 -O1 -g -Wall -Wextra -Wshadow -D_GLIBCXX_DEBUG -fsanitize=undefined -fsanitize-undefined-trap-on-error file.cpp -o check
```

Run the samples, and every test you made yourself ([[CON-03.06]]), through the *check* build. A crash there on an input where the *fast* build gives an answer is a bug of the kind in the table, even if the answer was right.

The programs in this book are tested in exactly this way: each article's code is run under the checking build, and the same code is compiled with `-O2` for the timing figures.

### Example 3 · The price

The checks are not free. This program sorts two million random numbers and then adds them up in 20 passes. It was timed once on this machine, in three builds:

| Build | Sort of two million numbers | 20 passes over the vector |
|---|---|---|
| `-O2` | 0.13 s | 0.005 s |
| `-O0`, no checks | 0.22 to 0.29 s | 0.12 s |
| checking build (`-O1` with the flags above) | 3.6 s | 0.026 s |

The checking build is about 28 times slower on the sort, since every access inside the library is checked. The plain loop is cheaper, because at `-O1` the compiler can drop many checks in a simple loop. For a test with `n = 10⁵` the slowdown is still quick. For `n = 10⁶` it may be too slow, and then you test the logic on small and medium inputs under the checking build, and the speed on the big one under `-O2`. Your own numbers will differ, but the order of magnitude will not.

> [!why]
> **Why undefined behaviour exists, and why the check cannot be left on.** C++ was designed so that the compiler can translate `a[i]` into a single instruction, with no check. A check costs time on every access, and languages that always check are slower. The price is that the programmer must never cross the line. If you do, the language makes no promise, and compilers use that freedom: an optimiser may assume that signed overflow never happens and delete a test that depends on it. This is why a bug can appear only in the `-O2` build. The sanitizers rebuild the missing checks on request. You pay the time only on test day, and the judge gets the fast build.

### What it costs

Two kinds of cost. **Time**: the checking build is many times slower, and ASan also needs more memory. **Attention**: a check that fires is a real bug in most cases, and you have to look at it. The benefit is that bugs that produce correct output *today* are found before they cost a submission.

### Where the picture breaks

The inspector picture is too kind in three ways:

- **The inspector sees only the visits it makes.** A sanitizer checks the paths your test inputs reach. A bug on a path no test touches stays hidden. Passing under the checking build means "no check failed on these inputs", not "no bug".
- **Some checks are impossible.** The heap-array row shows a gap: with only an address, UBSan cannot know the size. Different tools cover different gaps, which is why Linux users run ASan and UBSan *together*.
- **The kitchen does not change.** A sanitizer changes the compiled program a little (padding, layout). Rare bugs that depend on memory layout can look different with and without it.
- **No inspector at the judge.** The judge runs the normal build. A program the checking build passes can still fail there for other reasons, such as time.

### Common mistakes

> [!watch]
> **Submitting the checking build.** Symptom: time limit exceeded on a correct solution. Cause: `-D_GLIBCXX_DEBUG` and sanitizers make the program many times slower, and the judge compiles your source with *its* flags anyway. Fix: use the checks locally; the source is the same.

> [!watch]
> **Defining** `_GLIBCXX_DEBUG` **after an include.** Symptom: the checks seem to do nothing. Cause: the macro must be set before any standard header, which is why it belongs on the command line. Fix: use `-D_GLIBCXX_DEBUG` on the compile line, not a `#define` in the file.

> [!watch]
> **Reading "no output" as "no bug".** Symptom: the trap flag ends the program with an exit code and no text, and you think the run failed for no reason. Cause: trap mode prints no message. Fix: run in a debugger, or add `cerr` lines until you find the last good point.

> [!watch]
> **Believing the checking build catches everything.** Symptom: a raw pointer or a `new[]` array read past the end passes. Cause: UBSan and the container checks cannot see the size of a pointer's block. Fix: use `vector` (checked) in practice code, or run ASan on Linux.

> [!watch]
> **Treating a sanitizer finding as a false alarm.** Symptom: "but the output was right". Cause: undefined behaviour often gives the right answer on one machine. Fix: assume it is a bug, fix it, and run again.

> [!watch]
> **Mixing sanitizer and non-sanitizer object files.** Symptom: link errors or odd crashes in a larger build. Cause: all files must be compiled with the same flags. Fix: rebuild everything with the same flags (not a problem for single-file contest programs).

> [!watch]
> **Making the array larger until the message goes away.** Symptom: the check is quiet, but the answer is wrong. Cause: a loop runs to `i <= n`, and the extra cell holds a 0 that is now part of the calculation. Fix: do not touch the size first. Find out why this index was asked for, and correct the loop.

### Check yourself

1. **Q1:** What is undefined behaviour, in one sentence?

<details class="answer">
<summary>Show answer</summary>

A situation where the language makes no promise about what the program does: it may crash, give a wrong value, or seem to work, and the compiler may assume it never happens.

</details>

2. **Q2:** The checking build stopped at `x += big` with exit code `0xC000001D` and no message. What does it tell you, and what next?

<details class="answer">
<summary>Show answer</summary>

A UBSan check failed: a signed overflow (or another undefined operation) happened there. Find the line with a debugger or with `cerr` lines, then widen the type or restructure the code.

</details>

3. **Q3:** Why did the checking build miss the read through a pointer?

<details class="answer">
<summary>Show answer</summary>

The function that reads receives only an address. It cannot know how many elements the block holds, so there is nothing to compare the index with. AddressSanitizer tracks every allocation and would catch it.

</details>

4. **Q4:** Why must `-D_GLIBCXX_DEBUG` be on the command line?

<details class="answer">
<summary>Show answer</summary>

It changes what the standard headers define, so it must be known before any of them is included. A `#define` placed after an include is too late.

</details>

5. **Q5:** A program passes under the checking build on all your tests. Is it correct?

<details class="answer">
<summary>Show answer</summary>

No. It only shows that no check failed on those inputs. The answer can still be wrong, or too slow, or fail on a path your tests did not take.

</details>

6. **Q6:** A program reads `a[n]` in a vector of size `n`. Why can the normal build print the right answer, and what does the checking build do?

<details class="answer">
<summary>Answer</summary>

The memory behind the vector often belongs to the program and may hold a harmless 0. The checking build compares the index with the size, stops at this line, and reports that `n` is outside.

</details>

### Variants and extensions

- `-fsanitize=leak` reports memory that was never freed. Contest programs rarely need it.
- `-fsanitize=thread` finds data races in multi-threaded programs.
- `-fsanitize=float-divide-by-zero` and `-fsanitize=integer` (Clang) add checks that GCC's `undefined` group does not include, for example unsigned wrap-around, which is legal but often a bug.
- **Valgrind** (Linux) runs an unmodified program under a checker and finds memory errors without recompiling. It is slower than ASan but needs no flags.
- **Debug allocators** on Windows (the debug heap) and **Application Verifier** play the role of ASan for MSVC programs.
- `-ftrapv` makes signed overflow trap. It is older than UBSan and less precise.

### What to practise next

- **Drill 1:** compile `sanity.cpp` with and without the checking flags and run all five modes. Match your output with the table.
- **Drill 2:** write a loop that reads `a[i]` for `i` up to `n` (not `n - 1`) on a plain array, and see which build stops.
- **Drill 3:** if you have WSL or a Linux machine, run the same file with `-fsanitize=address,undefined` and read the report from the top.

### Quick recap

- Checks can catch a fault close to its cause. They only examine operations that run, so include inputs that exercise each boundary.
- Three tools: container checks (`-D_GLIBCXX_DEBUG`), UBSan, ASan.
- On this Windows toolchain, the sanitizer libraries are missing. Use the trap flag, or a Linux environment for full reports.
- The checking build can be about 30 times slower, so test logic on small inputs with it and speed with `-O2`.
- A raw pointer's block size is invisible to UBSan. ASan or `vector` covers it.
- A passing checking run means "no check failed on these inputs", not "no bug".
