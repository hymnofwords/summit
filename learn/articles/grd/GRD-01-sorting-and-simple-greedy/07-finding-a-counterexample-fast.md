---
id: GRD-01.07
title: "Finding a counterexample fast"
level: L2
hard: false
prereqs: [GRD-01.06]
cues: ["counterexample", "find a counterexample", "greedy fails", "break a greedy rule", "smallest failing case", "random small tests", "brute force comparison", "shrink the input", "coin systems", "knapsack greedy fails", "hand-made counterexample", "boundary cases", "test before you trust", "wrong greedy", "greedy or dynamic programming"]
---

### One bad case is enough

A greedy rule is a claim about **every** input. To prove it you need an argument ([[GRD-01.06]]). To disprove it you need only one input where it fails. That input is called a **counterexample**. Finding one is often quick, and the skill saves hours: it tells you not to submit a wrong rule, and it often shows what the right rule should be.

Many greedy rules look natural and are wrong. "Take the most valuable item first." "Take the largest coin first." "Do the shortest job first." Each is right in some settings and wrong in others. The only way to know is to check, and checking small inputs is cheap.

This section gives a routine with four steps, a few hand tricks for making failing cases on paper, and two worked searches. It uses the program tools from [[SRC-01.07]] and [[CON-03]]: write a slow method you can trust, and compare.

> [!picture]
> **Everyday picture: testing a bridge with a small truck.** Before you trust a bridge, you do not drive every possible vehicle over it. You try a few small, awkward loads: one heavy truck, a line of light cars, a load at the middle. If any load makes it creak, you know. A greedy rule is a bridge, and the small awkward cases are the test loads. If it holds on thousands of small cases, you can trust it a lot more. If it breaks on one, you have the exact load that broke it.
>
> | At the bridge | In the search |
> |---|---|
> | the bridge | the greedy rule |
> | a test load | a small input |
> | a load that makes it creak | a counterexample |
> | a trusted engineer's calculation | the slow, certain method |
> | trying loads in many shapes | random small inputs, plus hand-made edge cases |
> | the exact load that failed | the failing input you print |

![Two bars for the target 6 with coins 1, 3 and 4. The first bar, labelled largest first, shows the coins 4, 1 and 1: three coins. The second bar, labelled best possible, shows the coins 3 and 3: two coins.](img/bars.svg)

### The idea in plain words

The routine has four steps.

1. **Write the greedy rule as a function.** Keep it short and exactly the rule you plan to submit.
2. **Write a slow method that is certainly right.** It tries every possibility. For tiny inputs, that is fast enough ([[SRC-04]], [[SRC-01]]).
3. **Feed both many tiny random inputs and compare.** Small ranges of values (1 to 8) and few items (1 to 5) make clashes and ties common, and failures show up early.
4. **When they differ, print the input and shrink it.** Remove items one by one while the two methods still differ. The smallest failing input shows *why* the rule fails.

Two points make this work. The inputs must be **small**, so the slow method finishes and so you can read the failing case by hand. And the inputs must be **varied**, with small values, equal values, and extreme values, because greedy failures hide at the edges.

If after tens of thousands of small tests nothing fails, the rule is probably right, and the swap proof ([[GRD-01.06]]) can finish the job. If a test fails, you have saved yourself a wrong submission.

### The precise version

Our test subject is a rule for a bag with a weight limit and items that must be taken **whole**. The tempting rule: take the most valuable item first, then the next most valuable that still fits.

{{code: GRD-01/counter.cpp region=greedy-by-value}}

The function `greedyByValue` sorts by value, highest first, and takes each item that fits. The function `bestByAllSubsets` tries every subset of the items and keeps the best total value that fits. It uses a bitmask over at most a handful of items, as in [[SRC-01.04]]. It is slow but it cannot be wrong.

A second subject is the coin rule for a general coin set. Here the check is a table: for each amount up to a limit, the best number of coins, built from smaller amounts.

{{code: GRD-01/counter.cpp region=coin-systems}}

The function `greedyWorks` first fills a table `best[t]` with the true fewest coins for each amount `t`. It then runs the largest-first rule for each amount and compares. It stops at the first amount where they differ, and reports it.

Here is the output of both searches:

{{trace: GRD-01/counter.trace.md}}

The random search for the bag found a failing case after **75** small inputs. The bag limit is 10, and the items are `(weight 3, value 5)`, `(4, 4)`, `(2, 6)`, `(6, 7)`. "Most valuable first" takes the value-7 item (weight 6) and then the value-6 item (weight 2): total 13. The best subset is `(3,5) + (2,6) + (4,4)`, weight 9, total 15. The second table shows the hand-made case below. The third table lists four of the coin systems that fail. Of the 91 coin systems `{1, a, b}` with `b ≤ 15`, **49** fail for some amount up to 60.

### Example 1 · A counterexample found by machine

The random search above found a case in under a hundred tries. The printed input has four items, and a person can check it with a pencil:

- Limit 10. Items `(3,5) (4,4) (2,6) (6,7)`.
- Most valuable first: the order of values is 7, 6, 5, 4. Take `(6,7)`: weight 6, value 7. Take `(2,6)`: weight 8 in total, value 13. Item `(3,5)` would reach weight 11, too much, so it is skipped. `(4,4)` would reach 12, so it is skipped. The total is 13.
- Best: `(3,5)`, `(2,6)`, `(4,4)` have weight `3 + 2 + 4 = 9` and value `5 + 6 + 4 = 15`.

The rule loses 2. The reason shows in the case: the item with the highest value (7) is also heavy, and it uses up room that three lighter items use better.

### Example 2 · A counterexample made by hand

You can often produce a counterexample without a computer, by asking "what would make the first greedy choice a mistake?" For "most valuable first", the first choice is a mistake if the most valuable item is so heavy that it blocks two others that are worth more together.

Make the limit 10. Item A has weight 6 and value 10. Items B and C each have weight 5 and value 8.

- Greedy takes A (value 10). Then neither B nor C fits (6 + 5 = 11). Total 10.
- Better: B and C together, weight 10, value 16.

That is the hand-made case in the trace. It took one minute and has only three items. The pattern is general: **one big attractive choice versus two medium choices that fill the space better**. It works against many greedy rules.

Other patterns that often break a rule:

- **The extreme item.** One huge value or weight next to small ones.
- **Ties.** Two items with the same key but different other properties.
- **A tight fit.** A limit that equals the sum of the second-best choices, so a small change in what you pick breaks it.
- **Single item.** One item that fits barely, or not at all.
- **Everything equal.** All values the same, to check that the rule does not rely on differences.

### Example 3 · Coins: which sets break the rule?

The coin rule is right for some sets and wrong for others. We can ask the program, for every set `{1, a, b}` with `2 ≤ a < b ≤ 15`.

| coins | first failing amount | greedy gives | best |
|---|---:|---|---|
| 1, 3, 4 | 6 | 4+1+1 | 3+3 |
| 1, 4, 5 | 8 | 5+1+1+1 | 4+4 |
| 1, 4, 6 | 8 | 6+1+1 | 4+4 |
| 1, 4, 9 | 12 | 9+1+1+1 | 4+4+4 |

Look at the pattern. In each failing row, the large coin leaves a remainder that needs many small coins, while a smaller coin used repeatedly lands exactly on the amount. For `1, 4, 9`: `9 + 1 + 1 + 1` is four coins, `4 + 4 + 4` is three. Ordinary currencies avoid this because each coin is a **multiple** of the one below, or close to it, and the program confirmed that `1 5 10 25` works for every amount up to 200.

**The lesson:** when the coin set is not given as a standard one, either test it, or use dynamic programming, which does not depend on a lucky structure.

**Shrinking.** Suppose the program had found a failure with six coins and the amount 487. You would remove coins one at a time, and lower the amount, as long as the failure remains. You end at something like `1 3 4` and 6, a case you can hold in your head. The procedure is simple: try to delete each item, keep the deletion if the methods still disagree, and repeat until no deletion keeps the failure.

> [!why]
> **Why small tests find most bugs.** A wrong rule fails because of *some* feature of the input: two items that compete for room, a tie, a boundary. That feature usually appears in a tiny input already. A big random input hides the feature in noise and makes the failure hard to read. A small range of values makes the feature likely, and a slow trusted method can check thousands of such inputs in a second.

### What it costs

The search is cheap because inputs are tiny.

| Step | Cost |
|---|---|
| greedy on a tiny input | microseconds |
| the slow method on `n ≤ 8` items (subsets) | `2ⁿ`, at most 256 steps |
| the slow method on `n ≤ 8` items (permutations) | `n!`, at most 40,320 steps |
| 10,000 random cases | well under a second |

Write the generator so that values are in a small range, such as `1..8`. Fix the random seed, so a failure can be reproduced ([[LNG-19.09]]). Print the failing input in the exact input format of the problem, so you can paste it into your real solution.

Keep the slow method separate from the fast one. If you reuse the same code for both, a bug is invisible: the two agree on the wrong answer.

### Where the picture breaks

- **A bridge fails visibly.** A wrong greedy rule may agree with the slow method on thousands of cases and fail on one rare one. Passing tests is evidence, not proof.
- **Test loads are chosen by an engineer.** A random generator can miss the one shape that matters. Add hand-made edge cases to the random ones ([[CON-03.06]]).
- **A bridge is either safe or not.** A greedy rule may be right for one goal and wrong for a similar goal, such as cuttable versus whole items.
- **The slow method must be right.** If it is wrong, you may "fix" a correct rule.
- **Small cases may not show big-case failures.** A rule that fails only when numbers exceed `10⁹` (overflow) will not fail on tiny numbers. Check limits separately.

### Common mistakes

> [!watch]
> **Testing only the sample.** Symptom: "take the largest coin first" passes the sample, and test 7 is wrong. Cause: samples are friendly. For the coins 1, 3, 4 the rule fails only at the amount 6. Fix: compare with the slow method on thousands of small random inputs before you submit.

> [!watch]
> **Using values that are too large for the slow method.** Symptom: the test run hangs. Cause: a brute force over big ranges. Fix: keep `n ≤ 8` and values `≤ 10`, as in the generators here.

> [!watch]
> **Reusing the fast code inside the slow method.** Symptom: no failures, but wrong answers on the judge. Cause: both versions share the same bug. Fix: write the slow method from the problem statement alone.

> [!watch]
> **Not fixing the seed.** Symptom: the comparison found a counterexample, and after a small change it does not come back. Cause: the generator starts differently in every run. Fix: use a fixed seed, or print it in each run. Better still, save the failing input in a file at once.

> [!watch]
> **Stopping at a big failing input.** Symptom: a failing case with 30 numbers that nobody can read. Cause: no shrinking. Fix: delete items while the failure remains, and keep the smallest.

> [!watch]
> **Treating "no failure found" as a proof.** Symptom: confidence in a rule that was only lightly tested. Cause: too few or too narrow tests. Fix: more tests, a wider generator, and a swap argument ([[GRD-01.06]]).

> [!watch]
> **Random tests that all look the same.** Symptom: no failure in 10,000 tests, and the judge still finds one. Cause: the generator always makes different values, so ties never occur, or it always makes 5 items. Fix: draw the number of items from 1 on, and use a tiny range such as 1 to 3 in half of the tests.

### Check yourself

**A small counterexample to taking the largest** Coins are worth 1, 3 and 4. You may use as many as you like. Can the largest affordable coin always minimise the number of coins? Try amounts from 1 to 6.

<details class="answer">
<summary>Show the reasoning</summary>

Amounts 1 through 5 need 1, 2, 1, 1 and 2 coins, and the rule succeeds each time. At 6 it takes 4, 1, 1. Two threes win. A single coin cannot make 6, so the two-coin solution is optimal. The smallest failure explains what the tempting rule ignored.

</details>

1. **Q1:** What are the four steps of the routine?

<details class="answer">
<summary>Show answer</summary>

Write the greedy rule as a function. Write a slow method that is certainly right. Compare both on many tiny random inputs. When they differ, print the input and shrink it.

</details>

2. **Q2:** Limit 7. Items `(weight 4, value 9)`, `(weight 3, value 5)`, `(weight 3, value 5)`. Does "most valuable first" give the best total?

<details class="answer">
<summary>Show answer</summary>

Yes, on this input. The rule takes `(4,9)`, then one `(3,5)`, for weight 7 and value 14. No subset does better: both weight-3 items give only 10. One passing input proves nothing, though. A counterexample needs a heavy top item that blocks two others worth more together, as in the hand-made case.

</details>

3. **Q3:** Coins `1 5 12`, amount 15. What does largest-first give, and what is best?

<details class="answer">
<summary>Show answer</summary>

Largest-first: `12 + 1 + 1 + 1`, four coins. Best: `5 + 5 + 5`, three coins. The rule fails.

</details>

4. **Q4:** A generator uses values up to `10⁹`. Why is that a poor choice for finding greedy failures?

<details class="answer">
<summary>Show answer</summary>

Failures come from small structures: ties, tight fits, two items competing for room. With huge random values such coincidences almost never happen, and the slow method may also be too slow. Small values make the failures likely.

</details>

5. **Q5:** Why should the slow method not share code with the greedy one?

<details class="answer">
<summary>Show answer</summary>

A shared bug gives the same wrong answer from both, so the comparison reports no difference. The slow method must be written from the statement, independently.

</details>

### Variants and extensions

- **Counterexample by structure.** For a rule "take the biggest first", build an input where the biggest blocks two others that are worth more together.
- **Fixing a wrong rule.** The counterexample often points to the fix: for the whole-items bag, the fix is dynamic programming, which tries each weight limit in a table.
- **Checking a proof.** If you believe a rule is right, search for a counterexample for ten minutes anyway. A failed search adds confidence to the proof.
- **Stress testing a full solution.** The same routine, with a slow solution and random inputs, tests your whole program ([[CON-03.07]]).
- **Case analysis.** For a rule on pairs, check by hand the cases "both equal", "one much bigger", and "one zero".
- **Minimal counterexamples in proofs.** Mathematicians use the smallest failing case too: if a smallest one exists, study it.

### What to practise next

- **Drill 1:** build a counterexample by hand for "sort jobs by weight only, largest first" with the cost `weight × finish time`. Use two jobs.
- **Drill 2:** write the program for the whole-items bag with both methods and find a failing case. Then shrink it by hand to three items.
- **Drill 3:** find the smallest coin set `{1, a, b}` for which largest-first fails, and the first amount where it does. Explain the failure in one sentence.

### Quick recap

- One failing input disproves a greedy rule. Look for it before you prove, and before you submit.
- Routine: greedy function, slow trusted method, many tiny random inputs, then print and shrink the failing one.
- Small values and few items make clashes likely. Fix the seed and keep the slow method independent.
- Typical breakers: a big attractive choice blocking two medium ones, ties, and tight fits.
- The coin rule works for ordinary coins and fails for sets such as `1 3 4`, `1 4 5`, `1 4 6` and `1 4 9`.
- A failed swap argument and a failing small case point to the same flaw: use them together.
