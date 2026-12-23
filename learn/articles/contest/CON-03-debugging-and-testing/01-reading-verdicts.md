---
id: CON-03.01
title: "Reading verdicts"
level: L1
hard: false
prereqs: [CON-01]
cues: ["reading verdicts", "wrong answer on test", "runtime error", "exit code", "what to do after a verdict", "reproduce the failure", "debugging loop", "works on my machine", "passes the sample", "lost output before a crash", "first move after a verdict"]
---

### The sample passes and the judge says no

You solve a problem, run the sample, and the output matches. You submit. The judge answers **Wrong answer on test 7**, and nothing else. It does not say which line is wrong, what the input was, or what it expected. You can see only a verdict, a test number and a time.

This is the normal state of debugging in a contest. You hold a symptom and you must find the cause. [[CON-01.05]] explained what each verdict *means*. This section turns each verdict into a **first move**: the three things to check before you touch the code, the tool that suits the symptom, and the loop that leads from "something is wrong" to "this line is wrong".

> [!picture]
> **Everyday picture: the dashboard from** [[CON-01.05]]**, now with the repair manual in the glovebox.** The warning lights on a car tell you which *system* has a problem: engine, temperature, tyres. A light never tells you which part failed. The manual does not repair the car either. It says where to look first for each light and what to try in what order. The verdicts are the lights, and this section is the manual.
>
> | On the car | In the contest |
> |---|---|
> | A warning light | the verdict (WA, RE, TLE, MLE) |
> | The system the light belongs to | the kind of fault: logic, crash, speed, memory |
> | "Check the tyre pressure first" | the first three checks for that verdict |
> | The garage with special tools | warnings, checking build, `cerr`, brute force, `gdb` (the next sections) |
> | Reproducing the noise at a standstill | making the failure happen on a small input you control |
> | Driving on with the light on | resubmitting without understanding the cause |

![Four warning lights, wrong answer, runtime error, time limit and memory limit, each pointing at the first things to check](img/dashboard.svg)

### The idea in plain words

A verdict says *that* something is wrong and, roughly, *what kind*. Debugging is the work of turning that into *where*. It always follows the same loop:

1. **Name the kind of fault** from the verdict.
2. **Check the cheap suspects** for that kind. They take a minute and explain most failures.
3. **Reproduce the failure** on your own machine, on an input small enough to read.
4. **Locate the line** with the right tool: a warning, a check, a printed value, a brute force, a debugger.
5. **Fix one thing**, then run the same input again.
6. **Run everything again**, so that the fix did not break the cases that worked.

Step 3 is the one beginners skip. Without a failing input on your own machine, every change is a guess, and you cannot tell whether the guess helped.

### The precise version: verdict to first move

| Verdict | What it tells you | First three checks | Next tool |
|---|---|---|---|
| Wrong answer on test 1 | the idea or the reading is wrong, since the *sample* fails | re-read the statement; run the sample yourself; compare the output with the sample, character by character | `cerr` ([[CON-03.04]]) |
| Wrong answer on test 2 or later | works on the sample, fails on a case you have not thought of | overflow (`int` against `long long`); the smallest and largest `n`; variables not reset between tests | edge cases ([[CON-03.06]]), brute force ([[CON-03.07]]) |
| Runtime error | the program crashed or returned a non-zero code | index out of range; division by zero; recursion too deep or an array too big for the stack | checking build ([[CON-03.03]]), `gdb` ([[CON-03.08]]) |
| Time limit exceeded | right answer, too slow, or an endless loop | the class of your method against the limits ([[CPX-01.04]]); `endl` and slow input ([[CPX-01.06]]); a loop that cannot end | `cerr` timing ([[CON-03.04]]) |
| Memory limit exceeded | too many bytes | size of arrays and containers ([[CPX-01.05]]); copies of large vectors; recursion depth | memory estimate, then fewer copies |
| Compilation error | the judge's compiler disagrees with yours | the language standard; a header that is missing there; the exact message | warnings ([[CON-03.02]]) |

Two points make the table more useful than it looks.

**What does the test number tell you?** If the judge runs the samples first, an early failure gives you a case you can replay. A later failure tells you to look beyond those samples. Try one change at a time. Can you break the program by making two values equal, using the largest input or running two cases together?

**A wrong answer and a crash are different species.** A wrong answer means the program ran to the end and produced something. You can print, compare and reason. A crash means it stopped early, and the clues are the last thing it did and the exit code.

### Example 1 · Wrong answer on a big test: an overflow

*Problem.* Print the sum of the squares `1² + 2² + … + n²`. The sample is `n = 10` with answer `385`. Our program:

{{code: CON-03/wa-overflow.cpp}}

*Run it* on the sample and two more values:

{{code: CON-03/wa-overflow.run.md}}

For `n = 10` and `n = 1000` the two columns agree. At `n = 2000` the `int` total is negative. The true sum is 2,668,667,000, above the `int` limit of about 2.1 billion, so signed overflow occurs. The negative value shown here is specific to this run.

*What the verdict would have been.* The sample passes. A mid-size test passes. A bigger one fails with "Wrong answer". The pattern "sample passes, large tests fail, the answer is a plausible number or a strange negative one" points to overflow before you read any code. The fix is a `long long` accumulator.

*The lesson.* Check 2 in the table, "overflow", takes one minute: look at the largest value in the limits, multiply it out, and compare with `2.1 · 10⁹`. If the result is larger, the type is wrong.

### Example 2 · Runtime error that works on your machine

*Problem.* The judge says **Runtime error on test 5**. On your machine the same program ends with no complaint. Here is a minimal version of the situation, with the failing test as input:

{{code: CON-03/crash-range.cpp}}

Compiled normally (release build), it reads one element past the end of the vector:

{{code: CON-03/crash-range.release.run.md}}

It prints a number (here `0`), exits with code 0, and shows nothing wrong. Reading outside a vector is *undefined behaviour*: the program may crash, or it may read some other memory and carry on. On the judge, with a different memory layout, it crashed.

Now the same program compiled with the checking flags from [[LNG-01.05]]:

{{code: CON-03/crash-range.checking.run.md}}

The checking build stops at the bad read and says *which index* and *how many elements*. It also shows a surprise: the line `about to read v[3]` is **missing**. The program printed it, but the output sits in a buffer, and when the program is aborted, the buffer is never written. This matters whenever you debug with prints: if the program may crash, print to `cerr` (which is not buffered) or flush after each line ([[CON-03.04]]).

*The lesson.* "It works on my machine" usually means you are not running the checks that the judge's crash would have come from. Switch the checks on and reproduce.

### Example 3 · A crash with no message at all

Some crashes give you nothing but a number:

{{code: CON-03/crash-div.cpp}}

{{code: CON-03/crash-div.run.md}}

The program printed one line, then stopped. The only clue is the exit code, `0xC0000094`, which on Windows means "integer divide by zero". On Linux the same fault ends the program with the signal `SIGFPE` (shown as 136 by many shells, since `128 + 8`). Other common codes:

| Cause | Windows code | Linux signal (shell code) |
|---|---|---|
| division by zero | `0xC0000094` | `SIGFPE` (136) |
| reading or writing a bad address | `0xC0000005` | `SIGSEGV` (139) |
| stack overflow (recursion too deep) | `0xC00000FD` | `SIGSEGV` (139) |
| `abort()`, failed `assert`, library check | `0xC0000409` | `SIGABRT` (134) |

You do not have to memorise the numbers. Remember the habit: **a non-zero exit code is a clue; look it up**. The judge often shows the signal name in its "Runtime error" message, which narrows the field at once.

> [!why]
> **Why the verdict is so short.** The judge must run thousands of submissions, and it hides the tests on purpose. If it showed you the input and the expected output of every failing test, you could write a program that prints those answers and passes without solving anything. So it tells you the category and the test number, and no more. This is why you must build your own tests: the judge's secret tests are not available, so you recreate the *kind* of input that fails. The skill of the rest of this topic is to make failures visible on your own machine, where you can print, stop and compare.

### What it costs

The loop above sounds slow, and that is a fair worry in a timed contest. Two numbers help. A reproduction on a small input usually takes five to ten minutes. A resubmission without understanding costs a time penalty, and guesses often fail again, so five blind resubmissions cost more than one careful reproduction. In a contest with penalty time, a wrong submission is a real cost. In practice (not a contest), no penalty exists, so the whole value of the task is in understanding the bug.

A simple rule keeps it honest: **after two failed submissions on the same problem, stop and reproduce**. [[CON-02.01]] on time boxes gives the budget side of the same idea.

### Where the picture breaks

The dashboard is a good picture for *categories*, and it hides four facts:

- **A light can be right and the cause somewhere else.** A "Time limit exceeded" can be caused by a bug (an endless loop) and not by the method. The light does not say which.
- **Several faults can share a light.** Wrong answer covers logic errors, overflows, reading errors and output format mistakes.
- **The judge's tests are not your tests.** A car's light stays on in the garage. Your failing test is invisible until you make your own.
- **Some verdicts are about the judge.** A different compiler, a smaller stack, or different handling of line endings can turn a working program into a failing one.

### Common mistakes

> [!watch]
> **Changing code before reproducing the failure.** Symptom: three edits, three resubmissions, still the same verdict. Cause: no failing input on your own machine, so no way to tell whether an edit helped. Fix: find or make a small input where your program is wrong, and keep it.

> [!watch]
> **Trusting the sample as proof.** Symptom: "it passes the sample, so it is right". Cause: samples are tiny and chosen to explain the statement. Fix: treat a passing sample as the *start* of testing ([[CON-03.06]]).

> [!watch]
> **Ignoring the test number.** Symptom: debugging a deep case when test 1 fails. Cause: not reading the verdict fully. Fix: test 1 and 2 are the samples; re-read the statement and diff your output against the sample.

> [!watch]
> **Ignoring the exit code.** Symptom: "it crashes and I do not know why". Cause: not looking at the number the program ends with. Fix: print the exit code (`echo $?` on Linux, `echo %errorlevel%` in `cmd`, `$LASTEXITCODE` in PowerShell) and look it up.

> [!watch]
> **Debugging with** `cout` **in a program that may crash.** Symptom: the last print is missing, so you think the crash is earlier. Cause: buffered output is lost on a crash. Fix: print to `cerr`, or end each debug line with `endl` or `flush`.

> [!watch]
> **Blaming the judge too soon.** Symptom: "the tests must be wrong". Cause: the cheapest explanation (a bug in your code) is skipped. Fix: assume your program is wrong until a brute force and a hand check both agree that it is right.

> [!watch]
> **Taking "Time limit exceeded" for "a little too slow".** Symptom: you save a few operations, and nothing changes. Cause: the program may never end at all, for example in a binary search that stops moving. The verdict is the same. Fix: run the smallest inputs first. If `n = 1` hangs, it is an endless loop and not a slow method.

### Check yourself

1. **Q1:** A program passes the sample and fails test 6 with "Wrong answer". The limits say values up to `10⁹` and `n` up to `10⁵`, and the answer is a sum. What do you check first?

<details class="answer">
<summary>Show answer</summary>

Overflow. The sum can reach `10⁵ · 10⁹ = 10¹⁴`, far above `int`. Use `long long` for the sum.

</details>

2. **Q2:** What is the difference between a wrong answer on test 1 and a wrong answer on test 40?

<details class="answer">
<summary>Show answer</summary>

Test 1 is usually the sample, so the idea or the reading of the statement is wrong. Test 40 means the program works on many cases and fails on a special one, such as a big input, an extreme value, or an unreset variable.

</details>

3. **Q3:** A crash leaves no message and the last debug line you printed with `cout` is not in the output. What should you try?

<details class="answer">
<summary>Show answer</summary>

Print to `cerr`, or flush after each line. The `cout` buffer is lost when the program crashes, so the missing line does not mean the crash came earlier.

</details>

4. **Q4:** Why can a program that crashes on the judge run quietly on your machine?

<details class="answer">
<summary>Show answer</summary>

A read or write outside an array or vector is undefined behaviour. On your machine it may touch harmless memory; on the judge it may touch something that causes a crash. The checking build makes the problem visible at once.

</details>

5. **Q5:** You have failed twice on the same problem. What is the next move?

<details class="answer">
<summary>Show answer</summary>

Stop submitting. Build a failing input on your own machine, with a small brute force if needed, and locate the line. Then fix and resubmit.

</details>

6. **Q6:** "Time limit exceeded on test 9." Does this say that the answers of the program are right?

<details class="answer">
<summary>Answer</summary>

No. It passed tests 1 to 8. On test 9 it was stopped before its answer could be compared. After speeding it up, a wrong answer may still appear there.

</details>

### Variants and extensions

- **Other judges, other words.** Some judges say "Runtime error (SIGSEGV)", "Run-time error", "Non-zero exit code" or "Crashed". Others add "Idleness limit exceeded" for interactive problems. [[CON-01.05]] lists them.
- **Partial scoring.** In contests with subtasks, a verdict applies per test group. A failure only in the group with large `n` points to speed or overflow.
- **Hacks and open tests.** On some platforms other contestants can add tests against your code. A hacked solution had a bug that your own tests missed. Treat it as a free, specific edge case.
- **Reading the compiler's message as a verdict.** A compilation error is also a verdict with a precise location. Read the first message; the rest are often consequences.
- **Local judges.** The Summit practice packs run your code on numbered cases and show the first failing one. The same loop applies.

### What to practise next

- **Drill 1:** take the last three problems where you got Wrong answer. For each one, write the verdict, the test number and your first three checks from the table.
- **Drill 2:** run `crash-div.cpp` and look up the exit code on your own system. What is the equivalent message?
- **Drill 3:** write a program that crashes in a vector and run it in release and checking builds. Which one told you more?

### Quick recap

- Use the verdict to choose your first check. Look for a compiler or runtime diagnostic that names a line.
- The loop: name the kind, check the cheap suspects, reproduce on a small input, locate the line, fix one thing, rerun everything.
- A test number is a clue. Reproduce the failure before deciding what caused it.
- `int` overflow is the first suspect for a wrong answer on big tests.
- A crash that is silent on your machine needs the checking build; the exit code is a clue; buffered `cout` is lost on a crash.
- After two failed submissions, stop and reproduce.
