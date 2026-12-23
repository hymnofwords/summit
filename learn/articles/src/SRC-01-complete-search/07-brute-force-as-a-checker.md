---
id: SRC-01.07
title: "Brute force as a checker"
level: L2
hard: false
prereqs: [SRC-01.06]
cues: ["brute force as a checker", "slow but right", "check a clever idea", "counterexample", "find a pattern", "small cases", "compare two solutions", "stress test", "greedy fails", "count small cases to guess a formula", "verify the idea before coding it", "first disagreement"]
---

### The slow answer is worth a lot

Complete search is rarely the solution you submit for a hard problem. It is too slow. But it is often the most valuable thing you write, because it is **correct and simple**, and with it you can judge every other idea.

You have a clever idea: *take the biggest coin first*, or *the answer is always the sum of the two before*. The idea may be right, or it may fail on one input in a thousand. A brute force on small inputs tells you. Run both on every small case. If they agree, your confidence grows. If they disagree, you have a **concrete input that breaks the idea**, which is the best clue you can get.

This article uses a brute force in three ways: to *test an idea* before coding it, to *find a pattern* from small cases, and to *check a finished solution* by comparing it with the slow one. The full method of building a random tester belongs to the contest-habits topic ([[CON-03.07]]), and here we focus on the **idea** side.

> [!picture]
> **Everyday picture: walking the small streets.** A mapmaker has a satellite picture and a clever program that draws the street map from it. The program is fast and works for a whole city, but the mapmaker does not trust it yet. So they walk a few small streets by hand, with a notebook, and write down every turn. Then they compare the notebook with what the program says. If they match on twenty streets, the mapmaker trusts the program a little more. If they differ on one street, that street is the clue: *here is where the program goes wrong*.
>
> | On the streets | In the search |
> |---|---|
> | the clever program | the **fast solution** or the idea you want to test |
> | walking the street by hand | the **brute force** on a small input |
> | the notebook | the slow, certain answer |
> | a small street | a **small input**: `n` up to 6 to 8, values up to 9 |
> | a mismatch | a **counterexample** |
> | the whole city | the real input, too big to walk |

![A big square for the city and a small square in its corner. An arrow carries the small square to a slow walk box and a fast map box, which are compared with the question: same answers?](img/walk.svg)

### The idea in plain words

A brute force is a useful judge for three reasons.

1. **It is simple.** A bug in a loop over all candidates is easy to see and easy to fix. A bug in a clever method may hide for days.
2. **It does not rely on an argument.** It only needs the definition of the problem. So it cannot be wrong in the way a greedy rule or a formula can.
3. **Small inputs are enough.** Most wrong ideas fail on a tiny input. Counterexamples are usually short: three coins, four numbers, a path of five nodes.

There are three jobs for it:

| Job | You have | You do | You get |
|---|---|---|---|
| **Test an idea** | a greedy rule or a formula you believe | run the rule and the brute force on every small input | a counterexample, or growing trust |
| **Find a pattern** | no formula yet | compute the answer by brute force for `n = 1, 2, 3, …` and look at the list | a guess (such as "each is the sum of two before") that you then prove or test |
| **Check a solution** | a fast solution you wrote | run both on random small inputs | the first input they disagree on |

### The precise version

The comparison loop is short. It makes random small inputs, runs both solutions, and returns the first input on which they disagree:

{{code: SRC-01/snippets.cpp region=compare-loop}}

The inputs are small on purpose: the length is at most `maxN`, and each value is 0 to 9. Small values make **ties and repeated values** likely, and those are where bugs live. The seed is fixed so that a failure can be reproduced. Returning the input, rather than only `false`, is the point: *you want to see the case that failed*, then run it by hand.

This is the shape of every stress test. In a real contest you do the same with two programs and a generator in files, as in [[CON-03.07]].

### Example 1 · Testing an idea: does the greedy rule work?

A cashier must pay a target amount with the fewest coins. The quick idea is to take the largest coin that still fits, again and again. It is fast and it feels right, and for many coin systems it *is* right. Does it hold for the coins `4, 3, 1`?

First the quick idea, then a brute force that tries every count of each coin:

{{code: SRC-01/checker.cpp region=greedy-coins}}

{{code: SRC-01/checker.cpp region=brute-coins}}

Compare them on every target from 1 up to 12:

{{trace: SRC-01/checker.trace.md}}

They agree on targets 1 to 5, and **disagree at 6**: greedy takes `4 + 1 + 1`, three coins, while `3 + 3` is two coins. The brute force found the counterexample in a fraction of a second, and it also found the next one at 10 (`4 + 4 + 1 + 1` against `4 + 3 + 3`). Nobody had to be clever. The *first* failing target, 6, is exactly the kind of small case you can check by hand.

The same program also checks that with the coins `25, 10, 5, 1` greedy and brute force agree for every target from 0 to 60. That does not *prove* greedy works for those coins, but a failure there would have been a quick end to the idea. A brute force can only give evidence for an idea. Only a counterexample is a proof, and only in the negative direction.

### Example 2 · Finding a pattern from small cases

Sometimes you know nothing about the answer except its definition. *How many binary strings of length `n` have no two neighbouring 1s?* A brute force looks at all `2ⁿ` strings:

{{code: SRC-01/checker.cpp region=adjacent-ones}}

The test `mask & (mask >> 1)` is zero exactly when no 1 sits next to another 1, since shifting by one aligns each bit with its neighbour. Run it for `n = 1, 2, 3, …` and write the results down:

`2, 3, 5, 8, 13, 21, 34, 55, 89, 144, …`

Each value is the sum of the two before it. Once you see this, you can *guess* a formula: `f(n) = f(n − 1) + f(n − 2)`. You can then argue why it is true: a good string ends in `0` (and what comes before is any good string of length `n − 1`) or ends in `01` (and what comes before is any good string of length `n − 2`). The program also checks the pattern up to `n = 20`.

This is the way many dynamic programming recurrences are found. A brute force gives you the numbers. Your eyes give you the guess. A short argument gives you the proof. A later article will build on the same idea, and here you only need the habit: **if you cannot see the pattern, compute small cases and look**.

### Example 3 · Checking a solution you wrote

Suppose you wrote a fast solution for a practice problem, and it passes the sample. Before you submit, write the slow one beside it, and compare on small random inputs, as in the code above. A good routine is:

1. Write the brute force **first**, in the simplest way, even if it is only good for `n ≤ 8`.
2. Write the fast solution.
3. Run the comparison for a few thousand random small inputs, with small values so that ties are common.
4. If they disagree, print the input, work out the right answer by hand, and see which program is wrong. *Sometimes the brute force is the one with the bug*, and that is fine: it is easier to fix.
5. When they agree on thousands of cases, include the extreme values (the empty input, one item, all equal) as separate hand-made cases.

The practice pack for this article follows the same pattern. Each of the four problems has a quick solution and a small-case check, and the wrong solutions the checker rejects are exactly the kind of mistake that a brute force finds: an off-by-one at the end, an overflow at the largest sum, a rule that was ignored.

> [!why]
> **Why a counterexample is worth more than a proof attempt.** To show that a clever idea is *right*, you need an argument that covers every input. That is hard, and an argument with a gap feels as good as one without. To show that an idea is *wrong*, you need one input where it fails. That is easy to check and cannot be argued with. A brute force is a machine for finding that one input. And small inputs are enough because a wrong rule usually fails by a *local* effect, such as one coin being bigger than the next, which already shows up with three coins. So the cheap tool (the brute force on small inputs) settles the most important question (is the idea wrong?) quickly.

### What it costs

A brute force costs one more program and a few minutes to write. In return:

| Cost | What you buy |
|---|---|
| the slow program, 10 to 30 lines | the answer on every small input |
| a random loop, 10 lines | a first failing input in a second or two |
| thinking time to build tiny cases | trust before the contest submission |

The runtime of the test is governed by the same counting as before ([[SRC-01.02]]): keep `n` small enough that the brute force finishes in milliseconds, so that thousands of rounds are possible.

### Where the picture breaks

The mapmaker walking the streets is a fair picture, with four caveats:

- **A city has many streets and a program can run many tests.** A mapmaker walks twenty. A computer can walk a million small ones, which is a much stronger check.
- **Agreement on small streets does not cover the big city.** Some bugs appear only for large inputs, such as overflow or a slow path. The brute force does not see those, so also test the largest values by hand ([[CON-03.06]]).
- **The walker may also be wrong.** A bug in the brute force makes you chase the fast solution for nothing. Keep the slow one as plain as you can.
- **The mapmaker knows what a street is.** A program only knows what the problem says. If you misread the statement, both programs may agree on the wrong answer. Check the samples.

### Common mistakes

> [!watch]
> **Making the brute force clever.** Symptom: it has bugs of its own, so mismatches are confusing. Cause: optimising the slow solution. Fix: the plainest, most literal loop you can write.

> [!watch]
> **Inputs that are too large.** Symptom: the comparison runs for minutes and finds nothing. Cause: `n` is too big for the brute force, or too few rounds fit. Fix: `n` up to 6 or 8, values up to 9, and thousands of rounds.

> [!watch]
> **Inputs that are too varied.** Symptom: no mismatch, but the bug is still there. Cause: random values from a huge range rarely produce ties and repeats. Fix: small ranges, so equal values and edge cases come up often.

> [!watch]
> **Not fixing the seed.** Symptom: a failure that cannot be reproduced. Cause: a different random stream each run. Fix: seed the generator with a constant and print the failing input.

> [!watch]
> **Stopping at agreement.** Symptom: a solution that passes thousands of random tests and fails on a hand-made case. Cause: random small inputs do not include the extremes. Fix: add the empty input, one item, all equal and the largest values as separate cases.

> [!watch]
> **Treating agreement as a proof.** Symptom: a greedy rule trusted after 20 small cases, then failing later. Cause: the first counterexample may need a longer input. Fix: use the brute force to *find* mistakes, and use an argument for a final proof when it matters.

> [!watch]
> **Changing the brute force until both agree.** Symptom: all tests pass, and the judge still says no. Cause: the slow program was "corrected" to give the answer of the fast one. Fix: when they differ, solve this input by hand from the statement. Only that decides which program is wrong.

### Check yourself

**When two programs share a bug** A fast program counts unordered pairs of distinct positions with sum 6. Its slow checker also sorts and removes duplicates first. Try [3, 3, 3]. Why might both programs agree and still be wrong?

<details class="answer">
<summary>Show the reasoning</summary>

Removing duplicates leaves one value. The three valid index pairs are (0, 1), (0, 2) and (1, 2). Build the slow checker from the original input by trying every `i < j`. Sharing the disputed preprocessing step lets both programs erase the same evidence.

</details>

1. **Q1:** What are the three jobs of a brute force in this section?

<details class="answer">
<summary>Show answer</summary>

To test an idea (find a counterexample), to find a pattern from small cases, and to check a finished solution by comparing outputs on small random inputs.

</details>

2. **Q2:** With coins `4, 3, 1`, what is the first target where greedy fails, and what is the better answer?

<details class="answer">
<summary>Show answer</summary>

Target 6. Greedy takes `4 + 1 + 1` (3 coins), while `3 + 3` uses 2.

</details>

3. **Q3:** Why use small values (0 to 9) in the random inputs?

<details class="answer">
<summary>Show answer</summary>

Small values make equal numbers and ties common, and bugs often hide in those cases. Huge random values would almost never repeat.

</details>

4. **Q4:** The counts of strings with no two neighbouring 1s are `2, 3, 5, 8, 13`. What is the next, and why?

<details class="answer">
<summary>Show answer</summary>

21. Each is the sum of the two before: a good string ends in `0` after any good string one shorter, or in `01` after any good string two shorter.

</details>

5. **Q5:** Can agreement on a million small inputs prove a solution is correct?

<details class="answer">
<summary>Show answer</summary>

No. It is strong evidence, but a bug may need a larger input or a special case. Add hand-made extreme cases and, for important claims, an argument.

</details>

### Variants and extensions

- **Brute force in the contest itself.** If a small input is all you can solve, a brute force may earn partial points on some judges.
- **Shrinking a failing input.** After a mismatch, remove items one at a time while the failure remains, to get the smallest counterexample.
- **Checkers for many answers.** When a problem allows several correct outputs, write a checker that validates an answer rather than comparing text.
- **Exhaustive tests.** For tiny limits, test *every* input up to a size, not a random sample.
- **A slower correct solution as the judge.** The judge may be a medium-speed method such as a quadratic loop, not only a complete search.
- **Pattern finding for formulas.** Compute small cases, guess, then prove by induction or by a counting argument.

### What to practise next

- **Drill 1:** pick a greedy rule you used recently, write a brute force for it, and run both on all inputs of size up to 6.
- **Drill 2:** use the mask trick to count strings of length `n` that have no three equal neighbours, and look for a pattern.
- **Drill 3:** for each of the four practice problems, write the brute force first, then the fast solution, and compare.

### Quick recap

- A brute force is slow, simple and correct, so it judges clever ideas.
- Use it to test an idea, to find a pattern, and to check a solution.
- Keep inputs small and values small, and fix the random seed.
- A counterexample proves an idea wrong. Agreement is only evidence.
- Add hand-made extreme cases on top of the random ones.
- Keep the brute force as plain as you can, because its job is to be right.
