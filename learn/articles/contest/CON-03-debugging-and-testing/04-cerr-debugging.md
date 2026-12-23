---
id: CON-03.04
title: "Debugging with cerr"
level: L1
hard: false
prereqs: [CON-03.01]
cues: ["cerr", "debug print", "print debugging", "dbg macro", "-DLOCAL", "stdout and stderr", "buffered output", "flush", "endless loop", "binary search bug", "stopwatch", "chrono timing", "bisect the program", "remove debug output"]
---

### The loop that never ends

You write a binary search. It works on the sample and hangs on the next test. The program does not crash, and it prints nothing. You need to see what it is doing, and the quickest way is to make it *tell* you: print the values it works with, one line per round, and read them.

Printing values while a program runs is the oldest debugging method, and it still beats most tools for small programs. This section shows how to do it without ruining the judge's view of your output, how to keep the prints out of your final submission, and how to read the trail so that it points at the bug.

> [!picture]
> **Everyday picture: a trail of breadcrumbs.** A child walks through a forest and drops a crumb at every turn. When the way gets confusing, the crumbs show the exact path walked. If the same crumbs lie in a circle, the child has gone round in a loop. The crumbs do not change where the child goes. They only record it. And the crumbs are not part of the destination: when the child arrives, nobody expects crumbs on the doorstep.
>
> | In the forest | In the program |
> |---|---|
> | One crumb | one line printed to `cerr` |
> | The crumb's shape | the name of the variable and its value |
> | A turn in the path | a loop round or a branch |
> | A circle of identical crumbs | repeated identical lines: the loop does not move |
> | The destination | the standard output the judge reads |
> | Collecting the crumbs before arriving | removing or switching off the prints |

![Five boxes, one per round of a search, showing lo, mid and hi. From round 3 the boxes are identical.](img/trail.svg)

### The idea in plain words

Your program has two output channels:

- `cout` (standard output). The judge reads this. Anything extra you print here is part of your answer, and one stray line makes it wrong.
- `cerr` (standard error). The judge ignores it. You see it in your terminal. This is the channel for your own notes.

Debugging with prints means: pick the places where something might go wrong, print the values there to `cerr`, run the failing input, and compare what you see with what you expected. The first line that differs from your expectation is where your mental model and the program part ways, and the bug is at that line or a little before it.

### The precise version

| | `cout` | `cerr` |
|---|---|---|
| Goes to | standard output (the answer) | standard error (your notes) |
| Read by the judge | yes | no (usually) |
| Buffered | yes, written in chunks | no, written at once |
| Lost if the program crashes | the unwritten part | no |
| Cost per line | low | higher: it is written immediately |

Two consequences. **Never debug with** `cout` **alone**, because an extra line in the answer fails the test, and because buffered lines vanish in a crash (as in [[CON-03.01]], Example 2). And **remove the prints before submitting**, or switch them off: `cerr` is ignored by the judge's checker, but writing a million lines to it still takes time and can cause "Time limit exceeded".

The usual solution is a small macro that exists only on your machine:

{{code: CON-03/snippets.cpp region=dbg-macro}}

Compile with `-DLOCAL` while testing. Without that flag `dbg(x)` expands to `((void)0)` and costs nothing, so you can leave the calls in the file. The macro prints the *text* of the expression and its value, with the helpers for pairs and vectors:

{{code: CON-03/snippets.local.run.md}}

The first line `snippets ok` is the program's normal output (`cout`). The next two lines come from `dbg` through `cerr`. Notice that `dbg(pv)` printed the vector of pairs in a readable form, which saves you from writing a loop each time.

### Example 1 · Reading the crumbs of an endless search

Here is the search. It should return the first index with `a[i] >= t`, or `n` if there is none. The bug is on one line. The program prints the state each round, and stops itself after six rounds so that it can be shown:

{{code: CON-03/dbg-search.cpp}}

Input: five numbers `0 10 20 30 40` and the target `40`.

{{code: CON-03/dbg-search.run.md}}

The first block is what went to `cout`, and the second is the crumb trail from `cerr`. Read the trail:

```text
lo = 0  mid = 2  hi = 4
lo = 2  mid = 3  hi = 4
lo = 3  mid = 3  hi = 4
lo = 3  mid = 3  hi = 4
```

Round 1 and 2 move: `lo` goes from 0 to 2 to 3. Round 3 and later are identical. With `lo = 3` and `hi = 4`, the middle is `(3 + 4) / 2 = 3`, which is `lo` itself. The line `if (a[mid] < t) lo = mid;` sets `lo` to the value it already has, so nothing changes and the loop repeats for ever.

*What the crumbs told us.* Two identical rows in a row prove the loop makes no progress. The fix must be on the line that should have moved `lo`: `lo = mid + 1`. The fixed version in the file uses a half-open range `[lo, hi)` and `lo = mid + 1`, and gives the correct answer `4` for this input.

*How to read any trail.* Compare the first row with your expectation, then look for the first row that does something you did not expect, or for rows that repeat.

### Example 2 · Where to put the prints

A good place for a print is wherever a *decision* is made or a *value* changes:

- **Start of a loop body:** the loop variables, so you see each round.
- **Before and after a branch:** which side was taken.
- **Function entry and exit:** the arguments and the result. A recursive function becomes a readable trace.
- **After reading the input:** `n` and the first few elements, to check that the program read what you think it read. Many bugs are input-reading bugs.
- **Right before the crash or the wrong output:** the values that feed the bad step.

Use **bisection** when you do not know where to look. Print the state in the middle of the program. If it is right there, the bug is in the second half; if it is wrong, the bug is in the first half. Repeat on the half that holds the bug. Ten halvings find a bug in a thousand-line program.

### Example 3 · Timing with a stopwatch

Time is a value too. A tiny class makes phases measurable:

{{code: CON-03/snippets.cpp region=stopwatch}}

Create a `Stopwatch` at the start of `main`, and after each phase print the time:

```text
Stopwatch total;
// ... read the input ...
cerr << "read: " << total.seconds() << " s\n";
// ... build the table ...
cerr << "built: " << total.seconds() << " s\n";
```

Each line shows the time *since the start*, so subtract the previous line to get the phase. The phase that takes most of the total is where to look for a "Time limit exceeded", and it is often not the one you suspected ([[CPX-01.06]] gives the reasons). Time the *real* worst-case input, built with `-O2`.

> [!why]
> **Why the prints go to a separate stream.** Programs were designed to be chained: the output of one is the input of the next. A message meant for the human at the keyboard must not be mixed into that stream, or the next program would try to read it as data. So Unix gave every program a second channel, standard error, for diagnostics. Your debugging notes are exactly that. They are for a person, and the judge treats your standard output as the contract. The design also explains why `cerr` is unbuffered: an error message is only useful if it arrives even when the program dies a moment later.

### What it costs

A `dbg` call costs a few microseconds. Inside a loop of a million rounds it costs seconds, so debugging with prints works on small inputs. That is fine, because debugging should happen on the smallest input that still fails ([[CON-03.07]] shows how to find one).

The costs to watch are in the *submission*: forgotten prints that slow the program, and prints that go to `cout` and break the answer. The `-DLOCAL` approach removes both risks, as long as you compile the submission without the flag. On many judges the macro `ONLINE_JUDGE` is defined; `#ifndef ONLINE_JUDGE` can serve the same purpose without a flag, but it is a judge-specific habit and not available everywhere.

### Where the picture breaks

The breadcrumbs picture misses four things:

- **Crumbs are seen only after the walk.** A printed trail shows what happened, not why. You still have to reason about it.
- **A forest has no buffer.** Output sent to `cout` may arrive later than the crumbs from `cerr`, so the two channels can look out of order in a terminal. Order within one channel is always right.
- **Dropping a crumb can change the walk.** A print slows the program, and in rare cases (timing-dependent code, uninitialised variables) a new line changes the behaviour you are chasing.
- **Too many crumbs hide the path.** A million lines are unreadable. Print the first rounds, or only the rounds where something is odd.

### Common mistakes

> [!watch]
> **Printing debug lines to** `cout`. Symptom: wrong answer, and the output has extra text. Cause: the judge compares everything on standard output. Fix: print notes to `cerr`, and check that the program prints nothing else.

> [!watch]
> **Leaving the prints in the submission.** Symptom: time limit exceeded after you fixed the bug. Cause: a loop that prints a million lines. Fix: use `dbg` with `-DLOCAL`, or delete the calls.

> [!watch]
> **Printing the wrong thing.** Symptom: the trail looks fine and the bug stays. Cause: you print what you *expect* (`i`) and not what the code *uses* (`a[i]`, `mid`). Fix: print the exact expressions the failing line reads.

> [!watch]
> **A** `dbg` **macro with side effects.** Symptom: the program behaves differently with and without the print. Cause: `dbg(x++)` changes `x`. Fix: pass only plain expressions with no side effects.

> [!watch]
> **Printing without a label.** Symptom: a column of numbers that nobody can read. Cause: no names. Fix: print the name too, as `dbg` does: `lo = 3`.

> [!watch]
> **Reading the trail with the wrong expectation.** Symptom: you stare at a correct-looking trail. Cause: you have not written down what *should* appear. Fix: work out the first three rows by hand before you run the program.

> [!watch]
> **Trusting the order of `cout` and `cerr` on the screen.** Symptom: a debug line appears before an answer that was printed earlier, and you look in the wrong place. Cause: `cerr` is shown at once, while `cout` waits in a buffer. Fix: send only one of them to the screen, or print everything you want to compare to `cerr`.

### Check yourself

1. **Q1:** Why is `cerr` the right stream for debugging output?

<details class="answer">
<summary>Show answer</summary>

The judge reads only standard output, so debug text in `cerr` does not change the answer. `cerr` is also unbuffered, so its lines are not lost if the program crashes.

</details>

2. **Q2:** In the search trace, rows 3, 4, 5 are identical. What does that prove?

<details class="answer">
<summary>Show answer</summary>

The loop makes no progress: the same state leads to the same next state, so it will repeat for ever. The line that should have changed `lo` or `hi` is wrong.

</details>

3. **Q3:** What does `-DLOCAL` do in the `dbg` macro?

<details class="answer">
<summary>Show answer</summary>

It defines `LOCAL`, which switches the printing version of `dbg` on. Without it, `dbg(x)` becomes `((void)0)` and does nothing, so the submission is clean.

</details>

4. **Q4:** You do not know which part of a 200-line program is wrong. What is a fast way to find it?

<details class="answer">
<summary>Show answer</summary>

Bisect: print the state in the middle. If it is correct there, the bug is later; if not, earlier. Repeat on the half that holds the bug.

</details>

5. **Q5:** A phase-by-phase stopwatch prints `read: 0.02 s`, `built: 0.03 s`, `answered: 1.9 s`. Where do you look?

<details class="answer">
<summary>Show answer</summary>

Start with the answering phase. The stopwatch reports elapsed time since the start, so subtract successive readings. Reading took 0.02 seconds, building took `0.03 − 0.02 = 0.01` seconds, and answering took `1.90 − 0.03 = 1.87` seconds. Check the cost per query and how often that work repeats.

</details>

6. **Q6:** How can you see only the debug lines and keep the real output for later?

<details class="answer">
<summary>Answer</summary>

Send the standard output to a file: `./a < test.in > out.txt`. The lines from `cerr` still appear on the screen, because they use the other channel.

</details>

### Variants and extensions

- **Assertions as prints.** `assert` ([[CON-03.05]]) stops the program, and a print only shows. Use a print to *look*, an assert to *guard*.
- **A trace file.** For long runs, write the trail to a file (`ofstream`) and search it afterwards.
- **A** `dbg` **for several values.** A macro with a variable number of arguments can print `dbg(a, b, c)` in one line. It needs a small helper that splits the names.
- **Conditional printing.** Print only when something is odd, for example `if (lo == hi) dbg(lo)`. It keeps the trail short on big inputs.
- **Colour.** Some terminals show `cerr` text in red. It helps to see the two channels.
- **Interactive problems.** Both streams matter. The judge reads `cout` and expects flushes, so use `cerr` for notes.

### What to practise next

- **Drill 1:** take the buggy search, fix the line, and print the trail of the fixed version for the same input. How many rounds does it need?
- **Drill 2:** add a `dbg` of the function arguments to a recursive function you wrote earlier, and read the trace of a small call.
- **Drill 3:** put a `Stopwatch` in a slow solution and find the slowest phase.

### Quick recap

- `cout` is the answer. `cerr` is for you. The judge ignores `cerr`.
- `cout` is buffered and lost in a crash. `cerr` is not.
- A `dbg` macro guarded by `-DLOCAL` prints names and values, and vanishes in the submission.
- Two identical rows in a row mean a loop that makes no progress.
- Print where a decision is made or a value changes. Bisect when you do not know where.
- Use a stopwatch to find slow phases, with `-O2` on the worst-case input.
