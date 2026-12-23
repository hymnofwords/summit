---
id: CON-03.02
title: "Compiler warnings"
level: L1
hard: false
prereqs: [CON-03.01]
cues: ["compiler warnings", "-Wall", "-Wextra", "-Wshadow", "-Wconversion", "-Werror", "sign-compare", "unused variable", "maybe uninitialized", "assignment in condition", "control reaches end of non-void function", "warning is not an error", "read the first warning"]
---

### A program with eight mistakes that compiles

Here is a short program. It compiles. It runs. It prints numbers. It contains eight mistakes, and one of them makes the average of `3, 4, 5` come out as `0`.

{{code: CON-03/warn-tour.cpp}}

Now compile it the way most people do, with optimisation and nothing else:

{{code: CON-03/warn-tour.plain.diag.md}}

One warning, out of eight problems. The compiler knew about the others and said nothing, because you did not ask. Ask with `-Wall -Wextra -Wshadow -Wconversion` and it names all of them in a few milliseconds. That is the cheapest debugging you will ever do: the compiler reads your code *before* it runs and points at suspicious lines.

> [!picture]
> **Everyday picture: yellow road signs.** A road has warning signs: "slippery when wet", "sharp bend", "children". You can drive past every one of them, and most of the time nothing happens. But each sign names a hazard at a place, and the accidents happen exactly at the signs you ignored. A compiler warning is the same: the program *can* run, and the warning says where the road is dangerous. An *error* is a closed road. A *warning* is a sign.
>
> | On the road | In the compiler |
> |---|---|
> | Closed road | an error: the program is not built |
> | A warning sign | a warning: the program is built and may be wrong |
> | The shape of the sign (bend, ice, school) | the flag in brackets, such as `[-Wshadow]` |
> | The place of the sign | the file, the line and the column |
> | Signs that are only put up on request | warnings that need `-Wall` and friends |
> | Driving past all the signs | ignoring the warnings and testing by hand |

![Four yellow warning signs on a road: an assignment in a condition, signed against unsigned, an unused variable and a missing return. The program drives on.](img/signs.svg)

### The idea in plain words

The compiler already analyses your code to translate it. With the warning flags on, it reports the places where the code is *legal but suspicious*. Most suspicious patterns are real bugs, a few are harmless, and all of them are cheap to look at. The rule of this section:

> Compile every program with `-Wall -Wextra -Wshadow`, and read each warning before you run.

A warning that you cannot explain is a bug until you prove otherwise. A warning that you understand and decide to keep should be silenced by rewriting the code, so that the list stays empty and a *new* warning stands out.

### The precise version: flags and what they find

| Flag | What it reports | Example in `warn-tour.cpp` |
|---|---|---|
| `-Wall` | a large set of common mistakes | `if (total = 0)`, unused variable, missing return |
| `-Wextra` | more mistakes that `-Wall` skips | signed against unsigned comparison |
| `-Wshadow` | a variable that hides another with the same name | the second `n` in the loop |
| `-Wconversion` | a value that may change when it is squeezed into a smaller type | `int small = big;`, `int n = a.size();` |
| `-Wpedantic` | code that is not standard C++ | variable-length arrays, some extensions |
| `-Werror` | turns every warning into an error | a build that stops while any warning remains |

The flags appear in the message in brackets, so you can search for them: `[-Wsign-compare]`, `[-Wparentheses]`. A command line for local work:

```text
g++ -std=c++20 -O2 -Wall -Wextra -Wshadow -Wconversion file.cpp -o file
```

`-Wconversion` is noisy in contest code, since `vector::size()` returns an unsigned type and every `int n = a.size();` triggers it. Use it as an occasional *audit*, as in the table below, and keep `-Wall -Wextra -Wshadow` always on.

The eight mistakes, as the compiler's flag sees them:

{{code: CON-03/warn-tour.wall.diag.md}}

### Example 1 · Read one warning completely

A message has a fixed shape:

```text
warn-tour.cpp:9:15: warning: suggest parentheses around assignment used as truth value [-Wparentheses]
    9 |     if (total = 0)                             // 2: assignment instead of ==
      |         ~~~~~~^~~
```

Read it from left to right: *file*, *line* 9, *column* 15, the word *warning* (not *error*), a **sentence**, and the **flag** in brackets. Below it the compiler copies the line and draws `~~~^~~` under the part it means. Here, the single `=` assigns zero to `total` and then tests the result. An assignment is always "false" when the value assigned is zero, so the `if` body runs every time, and `total` is zero afterwards.

The result is visible in the program's output:

{{code: CON-03/warn-tour.run.md}}

Read the line in pieces. The loop in `main` prints `0 1`. Then come `average`, `pick`, `sign`, `small` and `n`. So `average` returned **0** instead of 4, because of the `=`. `pick(1)` gave 2 and `sign(5)` gave 1, as they should. `small` is `-1294967296`: the number `3000000000` squeezed into an `int` wraps around to a negative value. The last value, `3`, is the outer `n`.

The fix for the first one is one character: `==`. For a deliberate assignment inside a condition, write `if ((x = f()))` with double parentheses, which says "I mean it".

### Example 2 · A warning that depends on optimisation

The same file compiled with the same flags but **without** optimisation (`-O0`):

{{code: CON-03/warn-tour.o0.diag.md}}

Compare with the `-O2` list above: the warning `'result' may be used uninitialized` is missing. The compiler needs the optimiser's data-flow analysis to see that `result` is only set when `k > 0`. At `-O0` it does not look.

So warnings depend on the build. A program that is silent at `-O0` can warn at `-O2`. Compile with the same optimisation level as the judge (`-O2`), at least once, before you submit.

### Example 3 · Which warnings to keep, and which to rewrite

Take the three conversion-style warnings in the list:

- `int n = a.size();` warns because `size()` is unsigned 64-bit. For `n ≤ 10⁶` there is no danger, but the warning clutters the output. Write `int n = (int)a.size();` to show that you chose it.
- `i < a.size()` can warn because the operands have different signedness. If `i` becomes negative, the comparison may convert it to a large unsigned value. In a reverse loop, `size_t i` makes `i >= 0` true even after decrementing zero. Start at `a.size()`, test `i > 0` and access `a[i - 1]`.
- `int small = big;` with `big = 3000000000` is a real bug: digits are lost.

You cannot judge from the flag alone. You judge from the *values* the variable can take. That is why you read each one: the same flag is noise in one place and a bug in the next.

### Example 4 · One build command that you never retype

Typing the flags by hand is how they get forgotten. Put them in one line that you reuse, such as a small script or an alias, and use it for every program:

```text
g++ -std=c++20 -O2 -Wall -Wextra -Wshadow -o prog prog.cpp && ./prog < in.txt
```

The `&&` runs the program only if the build succeeded. A warning does not stop the build, so the list scrolls past on top of the output. That is the moment to read it, before the output. For practice problems, add `-Werror` so that a warning stops the build and cannot be skipped. You will fix the warning at once, because you have no choice, and after a few weeks the lists are empty by habit.

A second use of the same command is *after* a bug is fixed. Rebuild, and check that the fix did not bring in a new warning. A change that adds a warning to a clean list is easy to see. The same change in a list of thirty is invisible.

> [!why]
> **Why the compiler does not warn about everything by default.** Warnings cost time and annoy people when they are wrong. Old code bases contain thousands of harmless patterns, and a compiler that complained about all of them would be switched off by its users. So the defaults are quiet, and each flag opts in to a family of checks. The flags are free: they add milliseconds to the build and nothing to the running time of the program. The only price is your attention, which is why the goal is an *empty* list. When the list is always empty, a new warning is an alarm, not another line of noise.

### What it costs

Reading warnings costs a few seconds per build, and fixing them costs a few minutes in a larger program. In a contest, typing the flags once into a build script is free after that ([[LNG-01.04]] covers the compile command and its warning flags). The failure it prevents, a wrong answer caused by `=` for `==`, an unused variable that hides a typo, a missing `return`, costs at least one submission and often half an hour.

One caution about `-Werror`: it is a good habit in your own practice, since it forces you to clear the list. Do not rely on it for the judge, because their compiler version may warn about something yours does not.

### Where the picture breaks

The road-sign picture simplifies three points:

- **A sign never says "this one will crash you".** A warning is a *suspicion*, and some warnings are false alarms. Your job is to decide.
- **Signs are put up by a program, not a person.** The compiler cannot know your intent. It will warn about a conversion you made on purpose, and stay silent about a plain logic error such as `i <= n` where `i < n` was meant.
- **No sign means no hazard is false.** A silent compile does not prove the program is right. Warnings find *patterns*, not wrong ideas.

### Common mistakes

> [!watch]
> **Ignoring warnings because the program runs.** Symptom: a wrong answer that a warning predicted. Cause: "it compiled, so it is fine". Fix: read every warning once, before the first run.

> [!watch]
> **Reading the last warning first.** Symptom: confusion, a pile of messages. Cause: later messages are often consequences of earlier ones. Fix: start at the *first* message and fix from the top, then recompile.

> [!watch]
> **Silencing a warning with a cast without understanding it.** Symptom: `(int)x` everywhere, bug stays. Cause: the cast hides the loss of digits rather than preventing it. Fix: ask what values `x` can take; if they can exceed the type, change the type, not the cast.

> [!watch]
> **Testing with** `-O0` **and submitting with** `-O2`. Symptom: no warnings at home, different behaviour on the judge. Cause: some warnings, and some bugs, need the optimiser to appear. Fix: compile with `-O2` and the warning flags at least once before submitting.

> [!watch]
> **Using** `-Wconversion` **all the time and drowning in noise.** Symptom: you stop reading warnings. Cause: too many harmless messages. Fix: keep `-Wall -Wextra -Wshadow` always on and use `-Wconversion` as an occasional audit.

> [!watch]
> **A warning inside a library header.** Symptom: messages about files you did not write. Cause: a template instantiated with your types. Fix: look for the line *in your file* in the message; it names the call that caused it.

> [!watch]
> **Shrugging off "comparison of different signedness".** Symptom: a crash on empty input only. Cause: in `i < v.size() - 1`, the size has no sign. For an empty vector, `0 - 1` becomes 18446744073709551615, and the loop starts to run. Fix: write `i + 1 < (int)v.size()`, and read this warning as a question: "can a value be below zero here?"

### Check yourself

1. **Q1:** What is the difference between a warning and an error?

<details class="answer">
<summary>Show answer</summary>

An error stops the build, so no program is produced. A warning lets the build finish and tells you that a line looks suspicious.

</details>

2. **Q2:** `if (count = 0) { … }` compiles. What does it do, and which flag reports it?

<details class="answer">
<summary>Show answer</summary>

It assigns 0 to `count` and then tests the value 0, which is false, so the body never runs and `count` is changed. `-Wall` reports it as `[-Wparentheses]`.

</details>

3. **Q3:** Why is `for (size_t i = v.size() - 1; i >= 0; --i)` a bug, and what warns about it?

<details class="answer">
<summary>Show answer</summary>

An unsigned `i` is never below 0, so the condition is always true and the loop does not end (it wraps around). The compiler warns that the comparison is always true (`-Wtype-limits`, part of `-Wextra`).

</details>

4. **Q4:** A program shows no warnings at `-O0`. Is it clean?

<details class="answer">
<summary>Show answer</summary>

Not necessarily. Warnings such as `maybe-uninitialized` need the optimiser's analysis, so compile with `-O2` as well.

</details>

5. **Q5:** Why are `-Wall -Wextra -Wshadow` always on, but `-Wconversion` only now and then?

<details class="answer">
<summary>Show answer</summary>

The first three have few false alarms and find real bugs. `-Wconversion` complains about many harmless things in contest code (such as `int n = a.size()`), which makes the list too long to read carefully.

</details>

6. **Q6:** Inside a loop you write `int best = 0;`, although `best` already exists outside. What goes wrong, and which flag tells you?

<details class="answer">
<summary>Answer</summary>

The inner variable hides the outer one. All updates go to the inner one, which disappears after each round, and at the end you print the untouched outer value. `-Wshadow` reports it.

</details>

### Variants and extensions

- `-Wfloat-equal` warns about `==` on floating-point numbers. `-Wformat=2` checks `printf` formats. `-Wcast-qual` and `-Wuseless-cast` audit casts.
- `-fanalyzer` (GCC) runs a deeper static analysis. It is slower and has false alarms, but can find leaks and null dereferences.
- **Clang and MSVC** have their own flags (`-Weverything`, `/W4`), and they warn about different things. A second compiler is a second pair of eyes.
- **Editors** can show warnings as you type, by running the compiler in the background.
- **Static analysers** such as `cppcheck` and `clang-tidy` look for more patterns than compilers do.
- `#pragma GCC diagnostic` switches a warning off for a few lines. Use it for a *known* harmless case, with a comment.

### What to practise next

- **Drill 1:** compile your last five solutions with `-Wall -Wextra -Wshadow`. How many warn? Read each one.
- **Drill 2:** write a loop that goes down with `size_t` and see what the compiler says with `-Wextra`.
- **Drill 3:** add `-Wconversion` to a solution that reads `n` numbers into a vector. Which messages are bugs and which are noise?

### Quick recap

- The compiler can find many bugs before the program runs, if you ask.
- Always use `-Wall -Wextra -Wshadow`. Use `-Wconversion` as an audit.
- A message has a file, line, column, a sentence and a flag in brackets. Read the first one first.
- `=` in a condition, signed against unsigned, shadowed names, unused variables, a missing `return`: each is a real bug often enough to deserve a look.
- Some warnings appear only with optimisation. Compile with `-O2` too.
- Aim for an empty list, so that a new warning stands out.
