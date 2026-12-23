---
id: CON-03.09
title: "Test harnesses"
level: L1
hard: false
prereqs: [CON-03.06, CON-03.07]
cues: ["test harness", "scaffolding", "driver program", "run all tests", "tests folder", "N.in and N.out", "unit test", "regression test", "CHECK macro", "compare outputs token by token", "pass fail summary", "exit code of a test run", "scripted testing", "check.mjs"]
---

### The tenth manual run

You have a solution and nine small test files. After each change you type the same commands: run on test 1, look at the output, run on test 2, look at the output. By the fifth change you stop looking at all nine and check only the one you were fixing. On the sixth change, an old test breaks, and you do not notice until the judge tells you.

A **test harness** removes the human from this loop. It is a small program or script that runs your solution on *every* test, compares each output with the expected answer, and prints one line per test and a total. You run it with one command. It makes testing cheap enough that you do it after every change, which is the whole point.

Jon Bentley calls the supporting code around a function being tested *scaffolding*: a driver that calls the function with many inputs, and checks that the results are right (Programming Pearls, Column 5). A harness is the same scaffolding, built for whole programs.

> [!picture]
> **Everyday picture: a marking bench with an answer key.** A teacher marks thirty exam papers against one answer key. For each paper a small lamp lights green if it matches the key and red if it does not, and a counter at the end says "27 of 30". The teacher does not read every paper again after a correction, since the bench does the comparing. A harness is the bench: your program is the pupil, the `.out` files are the answer key, and each test has its lamp.
>
> | At the bench | In the harness |
> |---|---|
> | The answer key | the `N.out` files |
> | A paper | one test input `N.in` |
> | The pupil | your solution |
> | A lamp per paper | a `PASS` or `FAIL` line per test |
> | The counter | "3 of 5 passed" |
> | The bench itself | the runner program or script |
> | A paper added after a mistake | a new test file for every bug found |

![Five test files go into a runner which runs the program on each one. Lamps show pass, pass, fail, pass, fail, and a counter reads 3 of 5 passed.](img/bench.svg)

### The idea in plain words

Keep your tests in one folder, with a fixed naming scheme:

```text
tests/
  1.in   1.out
  2.in   2.out
  3.in   3.out
```

Write one program or script that, for each `N.in`, runs your solution with the file as input, then compares what it printed with `N.out`. It prints a verdict for each test. If any test failed, it exits with a non-zero code, so other scripts can react.

Three details decide whether a harness is pleasant to use:

- **Compare tokens, not bytes.** Trailing spaces and the last newline are not part of the answer, so compare word by word, as most judges do.
- **Say where it differs.** "FAIL" alone is not enough. "FAIL at token 1: expected none, got 5" tells you the first wrong value.
- **Keep it quiet when all is well.** The summary line is the message that matters.

### The precise version: a runner in forty lines

This is a complete runner in C++. It takes the program and the folder as arguments:

{{code: CON-03/runner.cpp region=runner}}

Four points to notice:

- The test names are sorted by length first, so that `2` comes before `10`.
- The program is started with `system`, with its input taken from the test file and its output sent to a temporary file.
- `tokens` splits each file into words, so spacing does not matter.
- A non-zero exit code from your program is reported as `CRASH`, separately from a wrong answer.

Here is the runner on the second-largest program with the "duplicates" bug from [[CON-03.06]]. The folder has five tests. It prints one line per test and a total:

{{trace: CON-03/harness.trace.md}}

Tests 3 and 5 fail, and both contain a repeated maximum. Test 3 is the two numbers `5 5`, whose right answer is `none`, and the program printed `5`. Test 5 is `9 9 8`, whose right answer is `8`, and the program printed `9`. It is the same bug seen from two sides, and the harness shows both at once. The line "FAIL at token 1" names the first word that differs, which is the whole answer here.

> [!why]
> **Why a harness beats checking by eye.** People are good at spotting a wrong answer that looks odd, and bad at spotting a wrong answer that looks plausible, such as `9` instead of `8`. They also tire: the fifth run is checked less closely than the first. A machine compares every token of every test each time, at no extra effort. The second benefit is *regression*: when a fix for one test breaks another, the harness shows it at once. Programmers call a test kept for this purpose a **regression test**, and the habit of adding one for each bug is the cheapest quality tool there is.

### Example 1 · Unit checks inside a program

Sometimes you want to test one *function*, not the whole program: a helper for the leap year rule, a function that parses a string, a small geometry routine. For that, a few lines of macro are enough, with no framework:

{{code: CON-03/unit-demo.cpp region=check-macro}}

`CHECK_EQ(got, want)` evaluates both sides, compares them and, if they differ, prints the line number, the text of the expression, and the two values. It keeps counts and does not stop at the first failure.

Here is a function with a bug, the leap year rule without the century exception:

{{code: CON-03/unit-demo.cpp region=leap-year}}

The five checks, one for each kind of year (ordinary leap, ordinary non-leap, divisible by 400, divisible by 100 only, another century), give:

{{code: CON-03/unit-demo.run.md}}

Two lines fail: 1900 and 2100 are divisible by 4 and by 100 and not by 400, so they are not leap years. The harness names the line of the failed check and shows both values (`1` for true, `0` for false). The program ends with exit code `1`, so a script can tell that something failed.

Notice how the tests were chosen: one per branch of the rule. That is the same thinking as in [[CON-03.06]], applied to a function.

### Example 2 · A harness for any language, and the Summit one

The idea does not depend on C++. The same loop can be a shell script:

```text
for f in tests/*.in; do
  n=${f%.in}
  ./solution < $f > got.txt
  if diff -wq got.txt $n.out > /dev/null; then echo "$n: PASS"; else echo "$n: FAIL"; fi
done
```

The `-w` option ignores spaces, and `-q` prints only whether the files differ. In PowerShell, use `Compare-Object` as in [[CON-03.07]].

The practice packs in Summit work in the same way. Each pack has a folder of tests and a small script (`check.mjs`) that compiles your solution, runs it on the public tests, and then on hidden ones, and prints a verdict per test. You run it with `node check.mjs 01` from the pack's folder. Reading its output follows the same loop as this article: find the first failing test, make the input small, locate the line.

### Example 3 · Making the harness part of the stress test

The runner above has a fixed set of tests. The stress test in [[CON-03.07]] makes new ones every time. A strong setup uses both:

1. **Fixed tests** (the sample, hand-made edge cases, every past bug) run first. They are quick, and a failure is a regression.
2. **Random tests** run next, for a minute or two, against the brute force.
3. **Every failure found by the random tests**, once shrunk, is saved as a new fixed test.

Over a long practice session the folder of fixed tests grows to cover the mistakes *you* tend to make.

### What it costs

The runner above takes about ten minutes to write once, and you can keep it in your snippet folder ([[LNG-02.05]]). A test costs a minute or two to make. The harness itself costs nothing after that: running forty tests takes a second or two. What it asks from you is the habit of **adding a test whenever you find a bug**. The returns grow with each one.

A harness also has a cost in trust. If a test's expected output is wrong, the harness will blame a correct program. When a test fails and you cannot see why, check the test as well as the code.

### Where the picture breaks

The marking bench is a fair picture and it hides four things:

- **A bench judges only the papers it has.** A harness passes if the tests pass, and says nothing about cases that are missing. Passing all your tests means "no known bug", not "correct".
- **The answer key can be wrong.** Expected outputs made by running your own program copy its bugs ([[CON-03.06]]). Make them by hand or from a trusted brute force.
- **Some answers are not unique.** If a problem accepts many valid outputs, comparing with a fixed file fails correct programs. You need a *checker* that tests validity ([[CON-08]]).
- **A harness does not measure time well.** A slow test is flagged only roughly. Time the big cases separately, with `-O2`.

### Common mistakes

> [!watch]
> **Comparing bytes instead of tokens.** Symptom: every test fails although the answers look the same. Cause: a trailing space or a different line ending. Fix: compare word by word, or use `diff -w`.

> [!watch]
> **Expected output made by the program under test.** Symptom: all tests pass and the judge says no. Cause: the bug is in the answer key. Fix: write the answers by hand, or generate them with a brute force.

> [!watch]
> **Stopping at the first failure.** Symptom: you fix one test and meet the next one. Cause: the harness quits early. Fix: run all the tests and print a total, so you see the full picture at once.

> [!watch]
> **No exit code.** Symptom: the runner prints "2 of 10 failed", but the script goes on as if all were well. Cause: `main` returns 0 in every case, and a script sees only this number. Fix: count the failures, and `return failed ? 1 : 0;`. Then `runner && submit` stops at the right place.

> [!watch]
> **Not saving the failing case.** Symptom: the same bug returns a week later. Cause: the failing input lived only in the terminal. Fix: write it to `tests/N.in` with its answer, as soon as you find it.

> [!watch]
> **Test names that sort wrongly.** Symptom: tests run in the order 1, 10, 2. Cause: sorting names as text. Fix: sort by length and then by text, or number the files with leading zeros.

> [!watch]
> **No time limit for a test.** Symptom: the harness stands still at test 7, and the tests after it are never run. Cause: the solution hangs in an endless loop, and the harness waits for ever. Fix: give each run a limit, for example `timeout 5` on Linux, report "too slow", and go on.

### Check yourself

1. **Q1:** What does a test harness do?

<details class="answer">
<summary>Show answer</summary>

It runs your solution on every test in a folder, compares each output with the expected one, prints a verdict per test and a total, and signals failure through its exit code.

</details>

2. **Q2:** Why compare token by token?

<details class="answer">
<summary>Show answer</summary>

The answer is the sequence of words. Trailing spaces and the final newline do not belong to it, and judges ignore them. A byte comparison would reject correct programs.

</details>

3. **Q3:** What is a regression test?

<details class="answer">
<summary>Show answer</summary>

A regression test saves an input that exposed a bug together with the correct expected result. Run it after each change. If an edit reintroduces the same failure, the comparison should catch it. Keep related boundary cases too, because one passing example cannot rule out every variation of the bug.

</details>

4. **Q4:** Why should a failing test from a random run be saved?

<details class="answer">
<summary>Show answer</summary>

A random failure is easy to lose. Saved as a file with its answer, it becomes a permanent test, and the harness checks it every time.

</details>

5. **Q5:** A problem accepts any valid answer. Can you use a plain `N.out` comparison?

<details class="answer">
<summary>Show answer</summary>

No. A correct program may print a different valid answer and fail the comparison. You need a checker program that tests whether the output is valid.

</details>

6. **Q6:** All tests passed yesterday. After a change, test 4 fails. What do you look at first?

<details class="answer">
<summary>Answer</summary>

At the change itself, because it is the only thing that is new. Undo it and run again. If test 4 passes then, the error lies in those few lines.

</details>

### Variants and extensions

- **Test frameworks.** Libraries such as Catch2 or GoogleTest offer macros like `CHECK_EQ` with more features. Contest code rarely needs them.
- **Timing in the harness.** The runner can print the time per test and flag slow ones. Add a warning above 1 second.
- **A time limit.** Kill the program after a few seconds, so an endless loop does not hang the harness.
- **Parallel runs.** For hundreds of tests, run several at once. A simple loop is enough for a few dozen.
- **Continuous running.** An editor or `watch` command can run the harness every time you save.
- **Interactive problems.** The harness plays the judge and talks to the program through pipes.

### What to practise next

- **Drill 1:** build the runner and a `tests` folder for your last solution, with the sample and four edge cases.
- **Drill 2:** break the solution on purpose and see which tests fail.
- **Drill 3:** write `CHECK_EQ` tests for a helper function (greatest common divisor, leap year, digit sum) with one case per branch.

### Quick recap

- A harness runs all tests with one command and prints a verdict per test and a total.
- Keep tests in a folder as `N.in` and `N.out`. Compare tokens, not bytes.
- Report where the first difference is, and report crashes separately.
- Add a test for every bug you find. That is the regression habit.
- A harness shows that the known tests pass, not that the program is correct.
- Fixed tests plus a random stress test is a strong combination.
