---
id: DP-06.02
title: "Precision care"
level: L5
hard: false
prereqs: [DP-06.01]
cues: ["probability DP", "floating point error", "at least k heads", "print with error 1e-9", "catastrophic cancellation", "subtraction of near-equal numbers", "long double"]
---

> [!story] The weather forecaster
> A forecaster has thirty days ahead, each with its own chance of rain, and is asked for the chance of at least twenty rainy days. The answer is tiny. One colleague computes "1 minus the chance of fewer than twenty" and reports `0.0000000000000001`. Another adds up the chances of 20, 21, ..., 30 days and reports `0.000000000000000043`. Both used the same numbers.
>
> Only one of them lost the answer, and it was the one who subtracted.

Probability DP is easy to write and easy to get slightly wrong. The recurrence is exact on paper; the machine keeps only about 16 significant digits.

### The picture: sharing a bucket of sand

> [!picture] Each coin splits every pile
> You start with one pile of sand at "0 heads". Each coin splits every pile: a part `p` moves one step up, a part `1 - p` stays. No sand is created or lost.
>
> | With sand | In the program |
> |---|---|
> | a pile at position `h` | `d[h]`, the chance of `h` heads so far |
> | tossing coin `i` | one pass over the piles |
> | the part that moves up | `d[h] * p` |
> | the total sand | always 1 |
> | piles far from the middle | very small numbers |

![The final shares for coins 0.3, 0.6 and 0.8; the last two bars add to 0.612.](img/coins.svg)

### The idea in plain words

**The state is the number of successes so far.** Coin by coin, each state sends part of its mass forward. After `n` coins, `d[h]` is the chance of exactly `h` heads. Add up the ones you need.

**Keep the arithmetic friendly.** Add non-negative numbers, avoid subtracting nearly equal ones, and add small numbers together before adding them to a big one.

### A tiny example by hand

Three coins with head chances `0.3`, `0.6` and `0.8`.

> [!pause] Before the table: predict
> What is the chance of zero heads? Of all three?

{{trace: DP-06/coins.trace.md}}

Zero heads is `0.7 * 0.4 * 0.2 = 0.056`. All heads is `0.3 * 0.6 * 0.8 = 0.144`. The columns in every row add to 1, which is a quick check for any probability DP.

### The precise version

**State.** `d[h]` = probability of exactly `h` heads among the coins processed.

**Transition.** For coin `i` with probability `p`: `new[h] = d[h] (1 - p) + d[h-1] p`.

**One array.** Update `h` from high to low, so `d[h-1]` is still the old value.

**Answer.** The sum of `d[h]` for `h >= k`, added from the highest `h` down, smallest terms first.

{{code: DP-06/coins.teach.cpp region=solve}}

Rules to remember:

1. **Descending** `h` when reusing one array.
2. **Initialise** `d[0] = 1`**,** all else 0.
3. **Read probabilities as** `double`**.**
4. **Print enough digits,** as the statement asks.

### Why it works

**In one breath.** The events "head" and "tail" on the next coin are independent of the past, so the masses add.

**Proof.** By induction on the number of coins. With none, there are zero heads with certainty. For coin `i`, having `h` heads afterwards means either `h` before and a tail, or `h - 1` before and a head. The two events are disjoint, and independence lets the probabilities multiply. So `new[h]` is exactly the stated sum.

**Why descending order is correct.** When `d[h]` is overwritten, the old `d[h-1]` has not been touched, since lower indices are processed later.

**Check on the tiny example.** `d[2] + d[3] = 0.468 + 0.144 = 0.612`. ✓

### What it costs

`O(n^2)` time, `O(n)` memory. For `n = 3000` that is about 4.5 million updates. If only "at most `k`" is wanted, cut the inner loop at `k`.

### How floating point fails here

A `double` carries 53 bits, about 16 decimal digits. Two facts matter.

**Relative error stays small under** `+`**,** `x` **and** `/` **of positive numbers.** Each operation loses at most one part in `10^16`. After a million operations, the answer is still good to about `10^-10`.

**Subtraction of close values loses digits.** `1.0 - 0.9999999999999999` keeps one or two meaningful digits. If the true difference is `10^-17`, the result is `0` or `1.1 * 10^-16`.

This is why the forecaster's two answers disagree. Summing the tail directly adds positive numbers only. Computing `1 - (everything else)` subtracts two numbers near 1.

### Worked example: seeing the loss

Take forty fair coins and ask for all heads. Directly, `d[40] = 2^-40`, about `9.1 * 10^-13`, with full relative accuracy. As `1 - (sum of the others)`, the sum is `1 - 9.1 * 10^-13`, stored with an absolute error near `10^-16`. The difference then has about four correct digits. With sixty coins the direct value is `8.7 * 10^-19` and the subtraction returns zero or noise.

If the judge accepts absolute error `10^-9`, both pass. If it accepts relative error, only the direct sum passes. Read the statement.

### Worked example: the order of addition

Add `1.0` and then `10^-17` a million times: each addition rounds away, and the total stays `1.0`. Add the million small values first, giving `10^-11`, then add `1.0`: the total is `1.00000000001`. Summing from the smallest upward costs nothing. In the probability DP the far tail holds the smallest values, so start there.

### Example problem E1: the forecaster

> **Problem.** `n` coins with head probabilities `p_i`. Print the probability of at least `k` heads with error at most `10^-8`.
>
> Limits: `1 ≤ n ≤ 3000`, `0 ≤ k ≤ n`.
>
> Example: coins `0.3, 0.6, 0.8` and `k = 2` give `0.612`.

**Plan.** The one-array update, then the tail sum from the top.

**Testing.** The program was compared with enumeration of all `2^n` outcomes in `long double`, up to twelve coins, including coins that are certain or impossible.

**Contest version.**

{{code: DP-06/coins.contest.cpp region=snippet}}

**Edge cases.** `k = 0` gives 1 up to rounding. Coins with `p = 0` or `p = 1` move nothing or everything and need no special code.

### Other precision habits

**Work with the complement only when it is not small.** "At least one success" is `1 - product(1 - p_i)`. It is fine when the answer is near 1 or moderate. When each `p_i` is tiny, use `-expm1(sum log1p(-p_i))`, which keeps the digits.

**Keep probabilities in logs only when they underflow.** A product of a million factors of 0.5 is far below the smallest `double`, about `10^-308`. Summing logarithms keeps it. For DP sums you then need the "log-sum" trick, so avoid logs unless the range demands it.

**Scale instead.** Divide a whole row by its maximum and remember the factor.

**Comparing doubles.** Never test `a == b` on computed values. Use `fabs(a - b) <= eps * max(1.0, fabs(b))`.

`long double` gives about 19 digits on x86 with GCC. It helps a little and costs speed; it does not rescue a bad subtraction.

### Integers instead

When all probabilities are fractions with a small common denominator, count outcomes exactly with integers, or with a modulus as in [[DP-06.05]]. For three fair coins there are 8 equally likely outcomes, and "at least two heads" counts 4 of them: exactly `1/2`, with no rounding.

### Worked example: when the number is too small

The chance of 2,000 heads with fair coins is `2^-2000`. The smallest positive `double` is about `2^-1074`. So the result is 0, although the true value is not. If you only compare such chances, calculate with **logarithms**: products become sums. Here the logarithm is `2000 · ln(0.5) = -1386.3`, a harmless number.

Adding needs a small trick. For `ln(e^x + e^y)` with `x ≥ y`, write `x + ln(1 + e^(y-x))`. For `x = -1000` and `y = -1001` that is `-1000 + ln(1.368) = -999.69`. Computed directly, both powers would have been 0.

### Where the picture breaks

> [!picture] Where sand stops behaving
> Real sand does not round.
>
> | The picture says | What to remember |
> |---|---|
> | no sand is lost | rounding loses a little each step; the total drifts from 1 by about `10^-15` |
> | tiny piles still exist | below `10^-308` they become zero |
> | you can scoop out the difference | subtracting large piles to find a small one destroys digits |
> | coins are independent | dependent trials need a richer state |

### Mistakes and misconceptions

> [!watch] Going upwards with a single array
> One coin with chance 0.5 should give 0.5 and 0.5. Going upwards, `d[0]` becomes 0.5 first, and `d[1]` then uses this new value: 0.25. The coin was thrown twice. Go from high `h` to low, so that `d[h-1]` is still the old value.

> [!watch] Dividing the percentage as a whole number
> The input 30 means 0.3. In C++ `30 / 100` is 0, so the coin never shows heads, and every answer is 0 or 1. Write `30 / 100.0`, or read the value into a `double` first.

> [!watch] Printing with the default format
> `printf("%f")` shows six decimals, and `cout` six significant digits. For 0.123456789 the judge sees 0.123457, and with a demanded error of 10^-9 that is wrong, although your calculation was right. Set the precision: `setprecision(12)` with `fixed`.

> [!watch] Using `float`
> A `float` holds about seven digits. After 3,000 coins with a rounding in each step, perhaps four of them are right. `double` has 15 to 16 and is just as fast here. There is no reason to save the memory.

> [!watch] Testing for exactly 1
> Adding 0.1 ten times gives 0.9999999999999999, so `sum == 1` is false, and your check reports an error that is none. Compare with a tolerance: `abs(sum - 1) < 1e-9`.

> [!watch] Computing a small tail as "1 minus the rest"
> If the chance of at least 90 heads is 10^-18, then the rest rounds to exactly 1, and the difference is 0. All digits are lost. Add up the small terms themselves; sums of positive numbers keep their digits.

> [!watch] Fixed decimals for tiny answers
> A chance of 2.5·10^-13, printed with ten decimals, is 0.0000000000. If the statement measures the **relative** error, that counts as completely wrong. Print in scientific form, `%.12e`, or with more decimals.

### Check yourself

**1. Predict.** Two coins with `0.5`: `d` after both?

<details class="answer">
<summary>Three piles</summary>

`0.25, 0.5, 0.25`. One head can come from the first coin or from the second.

</details>

**2. True or false.** Adding positive doubles in any order gives the same result.

<details class="answer">
<summary>Rounding</summary>

False. After each addition the result is rounded, and another order rounds differently. Small terms first is usually best.

</details>

**3. Find the bug.** `for (h = 0; h <= i + 1; ++h) d[h] = d[h]*(1-p) + d[h-1]*p;`

<details class="answer">
<summary>Old or new?</summary>

`d[h-1]` has already been updated. Also `h = 0` reads `d[-1]`.

</details>

**4. What changes if...** you need "exactly k"?

<details class="answer">
<summary>One entry</summary>

Print `d[k]` alone. "At least" needs a sum over several cells, but "exactly k" is a single one.

</details>

**5. Compute by hand.** Chance of exactly one head for coins `0.3, 0.6`.

<details class="answer">
<summary>Two cases</summary>

`0.3 * 0.4 + 0.7 * 0.6 = 0.54`.

</details>

**6. Explain it back.** Why is subtracting near-equal numbers harmful?

<details class="answer">
<summary>Cancelling</summary>

The equal leading digits cancel. What remains consists mostly of the rounding errors of the two numbers.

</details>

### Worked example: a long series of games

Two teams play a best-of-seven series: the first to four wins takes it. Team A wins each game with chance `0.6`. Let `P(a, b)` be the chance that A wins the series when A still needs `a` wins and B needs `b`.

The base cases are `P(0, b) = 1` and `P(a, 0) = 0`. Otherwise `P(a, b) = 0.6 P(a-1, b) + 0.4 P(a, b-1)`.

| a \ b | 1 | 2 |
|:---:|:---:|:---:|
| 1 | 0.600 | 0.840 |
| 2 | 0.360 | 0.648 |

Check one cell: `P(2, 2) = 0.6 * 0.840 + 0.4 * 0.360 = 0.648`. Every entry is a weighted average of two others, with positive weights that add to 1. Such averages never leave the range from 0 to 1 and never subtract, so this DP is numerically safe for any length.

### How big can the error get?

Each update of the coin DP does two multiplications and one addition on non-negative numbers. Every operation has relative error at most about `1.1 * 10^-16`. An entry passes through at most `n` rounds, so its relative error stays around `3 n * 10^-16`. For `n = 3000` that is about `10^-12`, well inside a `10^-8` demand.

The bound is for positive arithmetic only. One subtraction of near-equal values can turn a `10^-16` error into a relative error of 1.

### A debugging routine for wrong probability output

1. Print the total of the array after each coin. It should stay at 1 up to the last few digits. A drift of `0.01` is a logic bug, not rounding.
2. Test coins that are all `0` or all `1`; the answer must be exactly `0` or `1`.
3. Test `k = 0` and `k = n`.
4. Compare with enumeration for `n` up to 15.
5. Only then look at precision.

### Change one thing

The question is the expected number of heads. Predict the simplest way. By linearity it is just `sum p_i`, with no DP at all. Reach for the distribution only when the question needs it.

### Variants and extensions

- **Success with weights.** `p[w]` is the chance to have total weight `w`. Each item moves part of this chance to `w + wᵢ`, as in a knapsack ([[DP-02.05]]).
- **Probability of winning** a series with unequal games.
- **Long processes.** Keep only the last row of the table. Rounding errors grow slowly, because probabilities are only added and multiplied by numbers up to 1.
- **Modular probabilities** when the answer must be exact.

### What to practise next

- Trace the array for four coins of `0.5`.
- Print `d` and check the total is 1.
- Continue with obstacles and inclusion–exclusion.

### Quick recap

- Spread mass forward; descend with one array.
- Sum tails directly, smallest first.
- Subtraction of near-equal numbers loses digits.
- Know whether the error allowed is absolute or relative.
