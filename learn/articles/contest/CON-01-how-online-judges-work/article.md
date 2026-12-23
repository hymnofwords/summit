## The 60-second version

An **online judge** compiles your program, runs it on tests and checks its output against the problem's rules. Your program also has to finish within the time and memory limits. The verdict may be your only clue when a hidden test fails.

What happens to one submission:
1. **Compile.** If the code does not build: Compilation error.
2. **Run** on test 1, test 2, … one fresh run per test file. Your program reads the test from **standard input** and writes to **standard output**.
3. **Watch** each run. Too slow: Time limit exceeded. Too much memory: Memory limit exceeded. A crash or a non-zero exit code: Runtime error.
4. **Compare** the output with the checker. Not accepted: Wrong answer on test k.
5. Every test passed: **Accepted.**

Read every statement for its **input format, output format, constraints and samples**. Work the samples by hand. Make your own tests: the smallest case, equal values, the largest values. Print **exactly** what is asked and nothing more: no prompts, no labels, no debug lines. Most checkers compare **tokens**, so spaces and line breaks are forgiven, but words, letters and digits are not, unless the statement says otherwise.

The time limit is **per test file**. A computer does a few hundred million simple steps per second, so count steps for the largest n before you code. Count bytes the same way: 256 MB holds about 67 million `int` values. Keep big arrays **outside functions**. With many test cases, do work that depends on **each case's n**, never the largest possible n.

Contests score differently. **ICPC**: problems solved, then penalty minutes (20 per rejected try on solved problems). **IOI**: points per subtask, best result per subtask over all submissions, no prize for speed. **Codeforces** standard rounds: pretests during the round, system tests after, and hacks. **AtCoder** ABC: points, then time plus 5 minutes per wrong try.

## Use this when

**You are about to make your first submission.** Read [[CON-01.01]] for what the judge does, then submit the Ladder's first problem.

**You are reading a new statement.**
- Find the parts: story, input, output, constraints, samples, notes ([[CON-01.02]]).
- Turn each constraint into a decision: the type (`int` or `long long`), the method's speed, the edge cases.
- Work the sample by hand, then write your own small tests.

**You are not sure how to read the input or print the output.**
- Read the format line by line: one test or many; given by a count, a stop value, or the end of the file ([[CON-01.03]]).
- Check what the checker forgives: spaces and line breaks usually; letter case and decimal places only when the statement says so.
- For decimals, print the number of digits the statement asks for, or more.

**You want to know whether your method is fast enough.**
- Count steps for the largest n and compare with about 10^8 per second ([[CON-01.04]]).
- Count bytes for every array and compare with the memory limit.
- Watch the "sum of n over all test cases" line: it tells you per-case work must depend on that case's n.

**You got a verdict other than Accepted.**
- Read what the verdict and the test number tell you, then check the likely causes in order ([[CON-01.05]]).
- Wrong answer on test 1: the samples fail; run them at home.
- Runtime error: division by zero, an index outside an array, deep recursion, `main` not returning 0.

**You are entering a contest.**
- Know its scoring: ICPC penalty, IOI subtasks, Codeforces pretests and hacks, AtCoder penalty ([[CON-01.06]]).
- Read the round's rules page and announcement first.
- After "Pretests passed", test the smallest case, the largest values and the worst case for speed anyway: system tests and hackers will.

**You are choosing where to practise.**
- CSES for a fixed list of problems in order, with the result of every test shown ([[CON-01.06]]).
- Codeforces and AtCoder for contests and their archives; hide the tags of unsolved problems in the Codeforces settings.

**Not this article:**
- Setting up the compiler, the checking build flags and a larger stack at home: LNG-01 (Toolchain).
- Fast input and output in C++, and all the ways to read input: LNG-03.
- The full table of methods for each n, and counting steps properly: CPX-01 (Time complexity).
- Finding bugs, stress testing and a debugging routine: CON-03 and CON-08.
- How to practise, upsolve and use a rating: CON-02.
- Time use, problem order and pressure during a contest: CON-07.
- Interactive problems in full: a later article.

## When you're stuck on a problem like this

Ask these in order. Stop at the first one that gives you something to do.

1. **Did my code compile at home with warnings on?** Fix every error and look at every warning first.
2. **Does my program print exactly the sample output?** Compare character by character. Remove prompts, labels and debug lines.
3. **Does my program read the input exactly as the format says?** One test or many? A count, a stop value, or the end of the file? Did I read every value, in order?
4. **Did I print every answer in the right form?** One per line or all on one line? `YES` or `Yes`? The asked number of decimal places? "Case #i:" if required?
5. **What is the smallest input the constraints allow?** n = 1, n = 0 if allowed, all values equal. Does my program handle it?
6. **What happens at the largest values?** Do the numbers fit in `int`? Multiply the largest values together and compare with about 2.1·10^9.
7. **Is my method fast enough for the largest n?** Count the steps. More than about 10^8–10^9 means a better method, not tidier code.
8. **Does my memory fit?** Count × bytes for every array. Is a big array declared inside a function?
9. **With many test cases, does each case cost only its own n?** Am I clearing or creating full-size arrays per case?
10. **What does the verdict's test number tell me?** Test 1 is usually a sample. A later test means a case the samples did not show.
11. **Does** `main` **end with exit code 0?** No `return 1`, no uncaught error.
12. **Did I read the statement again, slowly, from the top?** A misread rule gives a correct program for the wrong problem.
13. **Is the answer a decimal?** Print enough digits, and use `double`, not `float`. Check whether the statement allows an error such as 10^-6.
14. **Is the problem interactive?** Flush after every line you print, or the judge never sees your question and the verdict is Idleness limit exceeded.

## Cheat card

**The judge's order.** Compile, run and check the output. On a judge that tests files in order and stops at the first failure, a failure on test `k` means the earlier files passed.

**Verdicts.**

| Verdict | Means | Check first |
|---|---|---|
| WA | Output not accepted | Samples, format, edge cases, overflow, your reading of the rules |
| TLE | Ran past the limit | Step count for the largest n, input speed, per-case clearing, endless loops |
| MLE | Too much memory | Count × bytes per array, n × n tables |
| RE | Crash or exit code not 0 | Division by zero, index out of range, deep recursion, `return 1` |
| CE | Does not build | Compile at home with the same standard and language |
| PE | Values right, layout wrong | Only on strict judges; extra blank lines or spaces |

**Numbers to remember.**

| Fact | Value |
|---|---|
| Simple steps per second | a few hundred million; plan for about 10^8 |
| Largest `int` | 2,147,483,647, about 2.1·10^9 |
| 256 MB | 268,435,456 bytes: about 67 million `int`, 33 million `long long` |
| A default stack on Windows with this compiler | 2 MB: about 18,000 calls deep in the measured test |
| ICPC penalty | solve minute + 20 per rejected try before it, only on solved problems |
| Educational, Div. 3 and Div. 4 penalty | 10 minutes per rejected try |
| AtCoder ABC penalty | 5 minutes per wrong try on solved problems |
| IOI | 3 tasks × 2 days × 100 points; best per subtask counts |

**Statement parts.** Story, input format, output format, constraints, samples, notes. Each constraint is a decision: type, speed, edge cases.

**Output rules.** Print only what is asked. Tokens are compared, so spaces and line breaks are usually forgiven. Letters and digits must match unless the statement allows otherwise. Decimals: at least the asked precision.

**Before every submission.** Compile with warnings. Run all samples. Run the smallest case and the largest values. Count the steps. `main` returns 0. Right language selected on the site.

### Practice assignment · Three tasks, no code needed

You have not learned C++ yet, so these tasks use paper. Take the place of the program, then of the checker, then of the person who writes the hidden tests. Plan about 30 minutes for all three.

**Work each task out before you open its check.** For every answer, write one sentence saying why. If a check surprises you, the line at the end of this page tells you which section to read again.

#### 01 · Be the program

Swimming pool tickets cost nothing for children under 5. Ages 5 to 15 pay 3 coins, and ages 16 and over pay 5 coins. A group never pays more than 20 coins in total.

**Input** — The first line holds t, the number of groups (1 ≤ t ≤ 10^4). Each group has a line with n (1 ≤ n ≤ 10^5), then a line with n ages (0 ≤ age ≤ 120). The sum of n over all groups is at most 10^5.

**Output** — For each group, print one integer on its own line: the price in coins.

**Sample input**

```input
2
2
4 30
3
10 16 5
```

**Sample output**

```output
5
11
```

The first group pays 0 + 5. The second pays 3 + 5 + 3.

Now write down, exactly as a program would print it, the output for this input:

```input
3
1
0
5
16 16 16 16 16
4
4 5 15 16
```

Then answer two questions. Which phrase of the statement did each group test? And what is the largest price, **before** the cap, that a program could ever hold?

<details class="spoiler">
<summary>Hint for 01</summary>

Say the rule out loud for the ages 4, 5, 15 and 16. Each of them sits right next to a border. For the second question, use the most people and the dearest ticket that the constraints allow.

</details>

<details class="spoiler">
<summary>Check 01</summary>

```output
0
20
11
```

Three lines, three numbers, nothing else. Group 1 tests "under 5 costs nothing" and the smallest n. Group 2 would pay 25, so it tests the cap. Group 3 has an age on each side of both borders: 0 + 3 + 3 + 5 = 11.

The largest price before the cap is 10^5 people at 5 coins, which is 500,000. That fits easily in an `int`.

</details>

<details>
<summary>02 · Be the checker</summary>

The author's answer for a test is:

```output
3
0.5000
YES
```

Six programs printed the following. A `/` marks a line break.

| Program | Printed |
|---|---|
| A | `3 0.5000 YES` |
| B | `3 / 0.5 / YES` |
| C | `3 / 0.5000 / Yes` |
| D | `3 / (blank line) / 0.5000 / YES` |
| E | `n=3 / 0.5000 / YES` |
| F | `3 / 0.4999995 / YES` |

Decide for each program whether it is accepted by a **token checker**, which compares words exactly. Then decide again for a **tolerance checker**, which accepts numbers within 10^-6 and still compares words exactly. The statement says nothing about upper and lower case.

<details class="spoiler">
<summary>Hint for 02</summary>

Cut each output into words first and forget the line breaks. Then compare word 1 with word 1, word 2 with word 2, and so on.

</details>

<details class="spoiler">
<summary>Check 02</summary>

| Program | Token checker | Tolerance checker | Why |
|---|---|---|---|
| A | accepted | accepted | Only the spacing differs |
| B | rejected | accepted | `0.5` is the same number but not the same text |
| C | rejected | rejected | `Yes` is not `YES` |
| D | accepted | accepted | A blank line adds no word |
| E | rejected | rejected | `n=3` is a different word from `3`, and it is not a number |
| F | rejected | accepted | It is 0.0000005 away, which is inside 0.000001 |

</details>

</details>

<details>
<summary>03 · Be the hidden test</summary>

Go back to the swimming pool. Three programs pass the sample. Each has one fault, described here in words.

- **Program A** charges 3 coins for ages 5 to 14 and 5 coins from age 15.
- **Program B** computes every price correctly. Before each group it clears a table of 100,000 boxes.
- **Program C** adds up the tickets correctly and forgets the cap of 20.

For each program, do three things. Find the smallest test that makes it fail, meaning as few people as possible for A and C. Name the verdict the judge would show. Say which line of the statement warned you.

Then score the evening. You send program A at minute 20 and program C at minute 35, and both are rejected. You fix everything and get Accepted at minute 50. What does this problem add to your penalty under ICPC rules?

<details class="spoiler">
<summary>Hint for 03</summary>

For A, look at the one age where its rule and the statement disagree. For C, find the smallest number of people who can owe more than 20. For B, the prices do not matter at all: multiply.

</details>

<details class="spoiler">
<summary>Check 03</summary>

- **A:** one group with one person aged 15. It prints 5 and the right answer is 3. Wrong answer. The words "ages 5 to 15" include 15.
- **B:** 10,000 groups of one person each. Clearing costs 10,000 × 100,000 = 10^9 steps, against about 10,000 steps of real work. With a limit of 1 second, expect Time limit exceeded. The warning was the line about the **sum** of n.
- **C:** four people pay at most 20, so you need at least five. Three adults and two children pay 15 + 6 = 21, and the right answer is 20. Wrong answer. "Never pays more than 20" was the warning.

The penalty is 50 + 2 × 20 = 90 minutes.

</details>

</details>

#### Where to return if you get stuck

- **01** · [[CON-01.02|Reading a statement]]. Which words set each border?
- **02** · [[CON-01.03|The exact rules for input and output]]. What counts as one word?
- **03** · [[CON-01.04|Limits]] for program B, [[CON-01.05|Verdicts]] for the other two, and [[CON-01.06|Scoring]] for the penalty.
