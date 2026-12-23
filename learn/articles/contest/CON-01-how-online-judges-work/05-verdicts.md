---
id: CON-01.05
title: "Verdicts and what each one tells you"
level: L0
hard: false
prereqs: []
cues: ["what does wrong answer mean", "time limit exceeded", "runtime error", "memory limit exceeded", "compilation error", "presentation error", "idleness limit exceeded", "wrong answer on test 1", "wrong answer on test 2", "my code works locally but runtime error", "exit code", "accepted but wrong", "what to check after a verdict", "skipped", "hacked"]
---
> [!story] Five programmers, one problem
> Halim and his co-authors tell a story about five programmers who meet the same problem [[book:CP4-1:32|(p. 2)]]. The first tries a quick rule that sounds right and gets **Wrong answer**. Then they try every possibility, which is correct but far too slow, and get **Time limit exceeded**. The second does not know the method and moves on to another problem. The third knows the method and gets **Accepted** after three hours of coding and debugging. The fourth does the same in thirty minutes, and the fifth in ten.
>
> Notice what the verdicts did for the first programmer. "Wrong answer" said: the rule is wrong for some input. "Time limit exceeded" said: the method is right but too slow. Each verdict is a short message with real information in it, if you know how to read it. This section teaches you to read all of them.

### The picture: warning lights on a car dashboard

> [!picture] The lights on your dashboard
> When something goes wrong with a car, a light comes on. The light tells you **which system** has a problem, not which part is broken. "Check engine" means the engine has a fault somewhere; you still have to find it. Some lights mean "stop at once". Some cars have an overload light for when the boot is too heavy. And sometimes the car will not start at all, because you used the wrong key.
>
> | On the dashboard | At the judge |
> |---|---|
> | The green "ready" light | **Accepted**: every test passed |
> | "Check engine": a fault somewhere in the engine | **Wrong answer**: some output is wrong; you must find out why |
> | The engine overheating after working too hard for too long | **Time limit exceeded**: your program ran past the limit |
> | The overload light: the car is carrying too much | **Memory limit exceeded**: your program used too much memory |
> | The engine stalling in the middle of the road | **Runtime error**: your program crashed or ended badly |
> | The car will not start: wrong key | **Compilation error**: the judge could not even build your program |
> | The light names a system, not the broken part | The verdict names a kind of problem and a test number, not the line of code |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

After judging, the site shows a **verdict**: one short message. Accepted means every test passed. Every other verdict names the first problem the judge met, and usually the number of the test where it happened. The verdict tells you what kind of problem it was: wrong output, too slow, too much memory, a crash, or code that does not compile. It does not tell you why, and it does not show you the test. Your job is to turn the verdict into a short list of likely causes and check them one by one.

### The verdicts at a glance

| Short | Full name | What it means |
|---|---|---|
| AC | Accepted | Every test passed within the limits |
| WA | Wrong answer | Your program finished, but its output on some test was not accepted by the checker |
| TLE | Time limit exceeded | Your program was still running when the time limit ran out, so the judge stopped it |
| MLE | Memory limit exceeded | Your program used more memory than allowed |
| RE | Runtime error | Your program crashed, or ended with an exit code other than 0 |
| CE | Compilation error | The judge's compiler could not build your program |

Sannemo lists the same main rejections: wrong answer, time limit exceeded and run-time error, with Accepted only when every test passes [[book:PAPS:24|(pp. 12–13)]]. Diks and his co-authors describe the same four results being sent to teams during an ICPC contest [[book:LFC2:8|(p. viii)]].

### The order in which the judge checks

The judge checks things in a fixed order, and the order explains what a verdict can and cannot tell you.

1. **Compile.** If this fails, you get Compilation error, and nothing else is tried.
2. For test 1, then test 2, and so on:
   - **run** your program, watching time and memory. If it runs too long, it is stopped: Time limit exceeded. If it uses too much memory: Memory limit exceeded. If it crashes or ends badly: Runtime error.
   - Only if the run ended normally, **compare** the output with the checker. If it is not accepted: Wrong answer.
3. If every test passed: **Accepted.**

![Compile, time, memory, exit code, output. Each failed gate has its own verdict. Only a test that passes all gates leads to the next one.](img/gates.svg)

Two facts follow. First, **a verdict on test k means tests 1 to k − 1 passed.** "Wrong answer on test 5" tells you that the first four tests were fine. Second, **Time limit exceeded says nothing about correctness.** The judge stopped your program before it printed anything, so nobody knows whether its answer would have been right. A slow program can also be a wrong one.

### Example: every verdict, produced for real

The programs below are small broken versions of the problems from [[CON-01.01]] and [[CON-01.02]], "Cinema tickets" and "Library returns", plus one new one. Each was compiled with the same release flags a judge would use and run on four test files by a small local judge written for Learn, with a time limit of 1 second. The tables were printed by that judge. Times are from the computer used to write this section.

#### Accepted

The correct programs from [[CON-01.01]] and [[CON-01.02]] passed all four tests. The correct "Library returns" took 371 ms on its largest test, a file with 200,000 books; the other tests took under 20 ms each.

#### Wrong answer

Three different broken programs, three different stories.

- **The prompt** (from [[CON-01.01]]) printed `Enter n: Total: 20` on the sample. Wrong answer on test 1. The calculation was right; the extra words were not.
- **The boundary bug** (from [[CON-01.01]]) charged a 65-year-old the adult price. It passed the sample and failed on test 3, where someone was exactly 65.
- **The overflow** (from [[CON-01.02]]) kept the fee in an `int`. It passed tests 1 and 2 and failed on test 3, where it printed −1294967269 instead of 70.

Here is the overflow program's run:

| Test | Time | Exit code | Verdict |
|---:|---:|---|---|
| 1 | 31 ms | 0 | Accepted |
| 2 | 7 ms | 0 | Accepted |
| 3 | 7 ms | 0 | Wrong answer |
| 4 | 375 ms | 0 | Wrong answer |

All three got the same verdict for completely different reasons: a format mistake, a mistake in reading the rules, and a type too small for the numbers. That is why "Wrong answer" alone never tells you what to fix. The test number helps: test 1 points to the format or the reading of the input, later tests to cases the sample did not show.

#### Time limit exceeded

The calendar walk from [[CON-01.04]] checks every book on every day:

| Test | Time | Exit code | Verdict |
|---:|---:|---|---|
| 1 | 30 ms | 0 | Accepted |
| 2 | 7 ms | 0 | Accepted |
| 3 | 904 ms | 0 | Accepted |
| 4 | > 1000 ms | killed | Time limit exceeded |

Test 3 had only two books, but one of them spanned a billion days, and it already took 0.9 seconds. Test 4 has 200,000 books and was stopped at the limit. On a real judge you would see only "Time limit exceeded on test 4". The fix is a better method, not faster typing: count the steps, as [[CON-01.04]] showed.

#### Memory limit exceeded

A version of "Library returns" that keeps a counter for every day from 1 to 10^9 asks for 4,000,000,004 bytes, almost 15 times a 256 MB limit. It was not run on purpose. On a judge it gets Memory limit exceeded, or a Runtime error if the memory cannot be handed out at all. The fix is to store only what you need: here, one fee per book.

#### Runtime error

A runtime error means your program did not end normally. The judge sees this through the program's **exit code**: a number every program hands back when it ends. 0 means "all went well". Anything else means something went wrong. Here are five ways to get there, all measured:

| What the program did | Exit code seen | Verdict |
|---|---|---|
| Divided by zero ("Split the bill" with nobody at the table) | 3221225620 (0xC0000094) | Runtime error on test 3 |
| Recursed 200,000 calls deep on a 2 MB stack | 3221225725 (0xC00000FD) | Runtime error on test 4 |
| Asked a `vector` for an element that does not exist with `.at()`, which throws an error | 3 | Runtime error on test 1 |
| Read past the end of a `vector`, built with the checking flags from LNG-01 | 3221226505 (0xC0000409) | Runtime error on test 1 |
| Printed the right answer, then ended `main` with `return 1` | 1 | Runtime error on test 1 |

The last row surprises people: the output was perfect, and it still failed. A non-zero exit code tells the judge your program failed, so the judge believes it. End `main` with `return 0;`, or with no return at all, which means the same.

The divide-by-zero case comes from a small problem written for Learn: "n people share a bill of b coins; print each share, rounded down; if nobody came (n = 0), print 0". The constraint said 0 ≤ n, and the broken program forgot the n = 0 case:

| Test | Time | Exit code | Verdict |
|---:|---:|---|---|
| 1 | 28 ms | 0 | Accepted |
| 2 | 7 ms | 0 | Accepted |
| 3 | 7 ms | 3221225620 (0xC0000094) | Runtime error |
| 4 | 7 ms | 0 | Accepted |

Some judges show the exit code in the details of a verdict, which helps you guess the kind of crash. On judges that run Windows, two codes are worth remembering: 0xC0000094 (integer division by zero) and 0xC00000FD (stack overflow). They are sometimes written as negative numbers instead: −1073741676 is the same code as 0xC0000094, and −1073741571 the same as 0xC00000FD.

#### The strange case: reading outside an array

One more broken "Cinema tickets" program reads one element past the end of its list of ages. What happens then is called **undefined behaviour**: the C++ rules say nothing about the result, so anything may happen. Built with the normal release flags and run twice on the same sample, it printed 25 the first time and 26 the second; the right answer is 20. The judge would say **Wrong answer**, not Runtime error. Built with the checking flags that Learn uses for testing, the same program stopped at once with this message:

```output
Error: attempt to subscript container with out-of-bounds index 3, but
container only holds 3 elements.
```

So the same bug can show up as Wrong answer, Runtime error, or, on an unlucky day, even Accepted. That is why the toolchain article (LNG-01) has you test with the checking flags: they turn silent mistakes into loud ones, at home, before the judge sees them.

#### Compilation error

A program with one missing semicolon gave this from the compiler:

```output
bug-compile.cpp: In function 'int main()':
bug-compile.cpp:5:5: error: expected initializer before 'std'
    5 |     std::cin >> n;
      |     ^~~
bug-compile.cpp:6:18: error: 'n' was not declared in this scope
    6 |     std::cout << n * 2 << "\n";
      |                  ^
```

Look closely: the mistake was at the end of line 4 (`int n` with no semicolon), but the compiler noticed only at line 5, and then complained about line 6 as well. Compiler messages often point just **after** the real mistake. Most sites show you the compiler's message when you click on the verdict. On many sites a compilation error does not count as a wrong try, but check the contest's rules. The best habit is never to see this verdict: compile at home, with warnings on, before every submission.

### Other verdicts you may meet

- **Presentation error (PE).** The values are right but the layout is not, such as an extra blank line. Strict judges such as the old UVa judge use it [[book:CP4-1:54|(p. 24)]]. Most modern judges compare tokens and never give it.
- **Idleness limit exceeded.** Your program sat doing nothing, usually waiting for input that never comes. It appears in interactive problems, often because the program forgot to flush its output, so the judge never saw its question.
- **Judgement failed, or Denial of judgement.** The judge itself had a problem. It is not your fault. Wait, then submit again or ask the organisers.
- **Skipped.** The judge did not judge this submission fully, for example because a later submission to the same problem replaced it.
- **Hacked.** On Codeforces, another contestant found a test that breaks your submission. [[CON-01.06]] explains hacks.
- **Pretests passed.** Your submission passed the tests used during the contest. It is not Accepted yet; the full tests run later ([[CON-01.06]]).
- **Partial points.** In olympiad-style contests, each group of tests (a **subtask**) gives points of its own, so a submission can score, say, 40 out of 100.
- **In queue, Running on test 5.** Not verdicts, just progress messages while you wait.

### What each verdict tells you, and what to check first

| Verdict | What it tells you | What it does not tell you | Check first |
|---|---|---|---|
| WA on test 1 | The sample (usually test 1) fails | — | Run the sample at home; look for prompts, debug lines, format, multiple test cases |
| WA on a later test | The sample passed; some hidden case fails | Which case | Smallest inputs, equal values, the largest values (overflow), the exact output wording, your reading of the rules |
| TLE | Too slow on that test | Whether the answer would have been right | Count steps for the largest n; reading speed; clearing arrays per test case; a loop that never ends |
| MLE | Too much memory | Which array | Multiply out every array's size; tables over n × n; arrays per test case that are never freed |
| RE | Crash or non-zero exit code | Where it crashed | Division by zero, index outside an array, deep recursion, `return` value of `main`, exceptions |
| CE | The code does not build | — | Compile at home with the same standard; check the language chosen on the site |

### Example: from a verdict to the bug

Here is the table in action, on the "Split the bill" program from above. Pretend you do not know the bug yet. All you have is the verdict: **Runtime error on test 3**.

> [!pause] Your turn first
> The program reads n and the bill, then prints `bill / n`. It passed two tests and crashed on the third. Which value of n would you try, and which line of the statement tells you whether it is allowed?

1. **What the verdict says.** Tests 1 and 2 passed, so the format and the usual case are fine. On test 3 the program crashed or ended badly.
2. **What kind of crash fits this program?** It has no arrays and no recursion. It has one division, `bill / n`. A division crashes when the divisor is 0.
3. **Can n be 0?** Read the constraints again: "0 ≤ n". Yes. And the statement even says what to print then: 0.
4. **Test the guess at home.** Run the program on the input `0 50`. It crashes with exit code 0xC0000094, the code for division by zero. Guess confirmed.
5. **Fix and check.** Handle n = 0 first, then divide. The fixed program passed all four tests.

Five short steps, and you never saw test 3. The verdict and the test number pointed at a kind of problem; the statement pointed at the case. This is the normal way to work from a verdict, and the debugging article (CON-03) builds a whole toolbox on top of it.

Diks and his co-authors describe the path every contestant follows: first fight the compiler errors, then the logical errors, and finally the speed of the solution [[book:LFC2:7|(p. vii)]]. The verdicts follow the same path.

### Accepted is not a proof

Sannemo points out that Accepted is necessary for a correct program, but not enough to prove it correct [[book:PAPS:25|(p. 13)]]. The tests are only a sample of all possible inputs. A program with a bug may pass if no test happens to trigger it. In the boundary example from [[CON-01.01]], a test set without anyone aged exactly 65 would have accepted the wrong program. Sannemo also notes that people sometimes exploit this in contests by submitting a solution they know is not fully correct, hoping the tests miss its weakness. It sometimes works. It is not something to rely on, and on sites with hacks ([[CON-01.06]]) other contestants hunt for exactly those weaknesses.

> [!booknote] A real report from CSES
> Laaksonen shows the report CSES gave for one real submission: ten tests, most of them ACCEPTED, three TIME LIMIT EXCEEDED and one WRONG ANSWER, all from one cause, a value too large for an `int` [[book:GCP:23|(pp. 6–7)]]. The problem he uses is on Ladder day 3, so read his walkthrough only after you have solved it yourself. His closing line is worth keeping: even very simple programs can hide subtle bugs.

> [!why] Why verdicts say so little
> It would be easy for a judge to show you the failing test. Judges do not, on purpose. If you could see the failing input, you could patch your program for that one input, submit again, see the next one, and so on, without ever understanding the problem. Hiding the tests forces you to think about every input the statement allows.
>
> The short verdict still carries real information: the kind of failure and the test number. Learning to turn those two facts into a list of likely causes is a skill, and it grows quickly with practice.

### Where the picture breaks

- Dashboard lights come on while you drive. A verdict comes after the run, and on most judges only for the first test that failed.
- A car with two faults can show two lights at once. The judge shows one verdict, so a program that is both wrong and slow may show only Time limit exceeded until you fix the speed.
- A light is caused by a fault in the car. A Wrong answer can come from a correct program for the wrong problem: your code may do exactly what you meant while you misread the statement.
- A mechanic can read a fault code. A verdict may give you no failing input, so try to construct a small case that produces the same error.

### Mistakes and misconceptions

> [!watch] Submitting the same code again, hoping for a different verdict
> Judges are almost always consistent. The same code on the same tests gives the same verdict. A new submission is worth making only after you have changed something for a reason.

> [!watch] Reading "Wrong answer on test 2" as "the second sample"
> Test numbers count all the tests, hidden ones included. The samples usually come first, one test each, and the hidden tests follow. Count the samples in the statement: with one sample, test 2 is already hidden; with three samples, test 2 is the second sample. Either way, run every sample at home first.

> [!watch] Assuming WA means a typo in the code
> A Wrong answer can come from the idea as well as the code. Before hunting typos, ask whether your method is right for the smallest inputs, equal values and the largest values.

> [!watch] Thinking TLE means "almost right"
> Time limit exceeded only says the program was too slow. It may also be wrong. Fix the speed, but test the answers on small inputs too.

> [!watch] Ignoring the warnings that predicted the crash
> Many runtime errors are visible at home: the compiler warns about a variable used before it is set, and the checking flags stop a program that reads outside an array. Compile with warnings and test with the checking build before submitting.

> [!watch] Forgetting that `return 1` is a failure
> A program that prints the right answer and then returns 1 from `main` gets Runtime error. End `main` with `return 0;` or leave the return out.

> [!watch] After a WA, testing only the samples again
> The samples already passed (unless it was test 1). Make new tests: the smallest case, equal values, the largest values. The hidden test that failed is one of those kinds far more often than not.

### Check yourself

**What did the judge actually tell you?** Your submission passes the samples and receives Wrong Answer. A friend says the largest test must have overflowed. What evidence would distinguish that guess from a boundary mistake?

<details class="answer">
<summary>Show the reasoning</summary>

Try a tiny equality case first. If a rule says “at least 5”, test 4, 5 and 6. A failure at 5 with small values gives a reproducible boundary problem. If all three pass, try values whose intermediate product exceeds your type. The verdict alone identifies neither cause.

</details>

**1. Predict the verdict. A program prints the right answer on every test and then ends with** `return 1;`**.**

<details class="answer">
<summary>Follow the order of the gates</summary>

Runtime error on test 1. The judge treats any exit code other than 0 as a failure, before it ever looks at the output.

</details>

**2. True or false, with a reason: "Time limit exceeded on test 7" means my answers for tests 1 to 7 were right.**

<details class="answer">
<summary>Ask what happened on test 7 itself</summary>

False. Tests 1 to 6 passed. On test 7 the judge stopped the program before it finished, so nobody knows whether its answer would have been right.

</details>

**3. Which verdict fits? (a) The program divides by a count that can be 0. (b) It declares a table of 50,000 × 50,000** `int` **values. (c) It forgets the semicolon after a declaration. (d) It prints** `yes` **where the statement asks for** `YES`**, and the statement does not say case is ignored.**

<details class="answer">
<summary>Match each fault to a gate</summary>

(a) Runtime error, on the first test where the count is 0. (b) Memory limit exceeded: 50,000 × 50,000 × 4 bytes is 10^10 bytes, far above any limit. (c) Compilation error. (d) Wrong answer, because the checker compares the letters exactly.

</details>

**4. Find the bug in the reasoning. "My program read outside its array, but it got Accepted on the judge, so the bug cannot matter."**

<details class="answer">
<summary>Ask what could change next time</summary>

Reading outside an array is undefined behaviour: the result can change from run to run and from machine to machine. In the measured example, the same program printed 25 on one run and 26 on the next. It passed this time by luck. It can fail on the next test set, after a hack, or after a tiny change. Fix it.

</details>

**5. You get "Wrong answer on test 1". List the first three things you check.**

<details class="answer">
<summary>Start with what you can see at home</summary>

Run every sample at home and compare character by character. Look for extra output: prompts, labels, debug lines. Check the input format: multiple test cases, the order of values, and whether you read everything. Test 1 is usually the sample, so the problem is almost always visible at home.

</details>

**6. Explain it back: why do judges hide the failing test, and what information does a verdict still give you?**

<details class="answer">
<summary>Ask what you would do with the test</summary>

If you could see the failing test, you could patch your program for that input without understanding the problem. Hiding it makes you think about every input the statement allows. The verdict still tells you the kind of failure (wrong output, too slow, too much memory, a crash, or no compile) and the test number, which together narrow down the likely causes.

</details>

### Change one thing

Keep the "Split the bill" program with its bug, and change only the constraint from 0 ≤ n to 1 ≤ n. The program is now correct for every input the judge may send, and it gets Accepted. The code did not change. The promise did.

Now change the program instead. It checks `n == 0` first, but prints nothing in that case, where the statement asks for 0. No crash any more, so the verdict moves from Runtime error to Wrong answer on the same test. A different verdict on the same test number is good news: you fixed one fault and uncovered the next one behind it.
