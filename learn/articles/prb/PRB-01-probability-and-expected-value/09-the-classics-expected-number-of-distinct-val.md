---
id: PRB-01.09
title: "The classics (expected number of distinct values, expected maximum)"
level: L4
hard: false
prereqs: [PRB-01.08]
cues: ["expected number of distinct values", "expected maximum", "draw n numbers from 1 to m", "sum of tail probabilities", "expected number of different"]
---

> [!story] The sticker shop
> You buy `n` packets, and each holds one of `m` stickers at random. How many different stickers do you expect to own? And if stickers are numbered, what is the expected highest number you see?
>
> Two questions, two tools. The first uses one indicator per sticker. The second counts "at least" thresholds.

These two patterns appear again and again, often inside larger problems. Learn each as a short derivation, not a formula to memorise.

### The picture: ticking boxes and climbing stairs

> [!picture] A checklist and a staircase
> For distinct values, imagine a checklist of `m` boxes: a box is ticked if its value appears. For the maximum, imagine a staircase: you climb to the highest value seen, and count the steps you stand on.
>
> | In the picture | In the maths |
> |---|---|
> | a box on the list | one possible value |
> | tick or blank | indicator of "value appears" |
> | number of ticks | number of distinct values |
> | step `t` of the stairs | the event `max >= t` |
> | steps climbed | the maximum |

![For two draws from 1 to 3 the chance the maximum reaches 1, 2 and 3 is nine, eight and five ninths, adding to 22 ninths.](img/stairs.svg)

### The idea in plain words

**Distinct values:** each value appears with the same chance `1 - ((m-1)/m)^n`. Add over `m` values.

**Maximum:** a number equals the count of thresholds it reaches. So `E[max] = sum over t of P(max >= t)`, and `P(max >= t) = 1 - ((t-1)/m)^n`.

### A tiny example by hand

> [!pause] Before the table: predict
> For two draws from `{1, 2, 3}`, what fraction of the 9 cases contains a given value?

{{trace: PRB-01/classic.trace.md}}

The distinct counts total `15`, so the expectation is `5/3`. The formula gives `3 x (1 - (2/3)^2) = 3 x 5/9 = 5/3`. The maxima total `22`, giving `22/9`.

Look at the value 1 alone. It is missing from 4 of the 9 draws: `2 2`, `2 3`, `3 2`, `3 3`. So it appears in 5 of 9. The values 2 and 3 behave the same way, which gives `3 x 5/9`. You never have to ask how the values influence one another.

The maximum works in layers. It is at least 1 in all 9 draws, at least 2 in 8, and at least 3 in 5. The sum is `9 + 8 + 5 = 22`, as in the table.

### The precise version

**Expected distinct.** `m (1 - (1 - 1/m)^n)`.

**Tail-sum formula.** For a variable taking values `0, 1, 2, ...`: `E[X] = sum over t >= 1 of P(X >= t)`.

**Expected maximum.** `E[max] = m - sum over v = 1..m-1 of (v/m)^n`.

Both are computed modulo a prime when asked:

{{code: PRB-01/classic.teach.cpp region=solve}}

### Why it works

**In one breath.** A value is missing only if all `n` draws avoid it; the maximum is below `t` only if all draws are below `t`.

**Proof of the distinct count.** Let `I_v` indicate that value `v` appears. The draws miss `v` with chance `((m-1)/m)^n`, since each draw misses independently. Linearity adds the `m` equal terms. The indicators are dependent, and that does not matter.

**Proof of the tail sum.** A value `X = k` is counted in exactly `k` of the events `X >= 1, ..., X >= k`. Averaging, `E[X]` is the sum of their probabilities.

**Proof of the maximum.** `P(max >= t) = 1 - P(all draws <= t-1) = 1 - ((t-1)/m)^n`. Sum over `t = 1..m` and set `v = t - 1`.

**Check on the tiny example.** `3 - (1/9 + 4/9) = 3 - 5/9 = 22/9`. ✓

### What it costs

Distinct values: one power, `O(log n)`. Maximum: `m` powers, `O(m log n)`.

Here `n` is the number of draws and `m` the number of values. With `m = 10^6` and `n = 10^9`, the maximum needs a million powers of about 30 squarings each. That is well within a second or two.

### Example problem E1: the sticker shop

> **Problem.** Draw `n` values uniformly from `1..m`. Print the expected number of distinct values and the expected maximum, both modulo 1,000,000,007.
>
> Limits: `1 ≤ m ≤ 10^6`, `1 ≤ n ≤ 10^18`.
>
> Example: `3 2` asks for `5/3` and `22/9`.

**Plan.** The formulas above, with inverses.

**Testing.** The program was compared with a brute force over all `m^n` draws, collecting totals.

**Contest version,** which collects the powers first:

{{code: PRB-01/classic.contest.cpp region=snippet}}

### Worked example: until the first repeat

A die is rolled until some number appears for the second time. How many rolls does that take on average? Use the tail sum: add up the chances that the first `k` rolls are all different, for `k = 0, 1, 2, …`

| `k` | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| all different | 1 | 1 | 0.833 | 0.556 | 0.278 | 0.093 | 0.015 |

The sum is 3.77. After at most 7 rolls it is over in any case.

With 365 birthdays the average is 24.6 people. In general it is about `1.25 · √m`. That is why random hash values collide so early, a theme that returns in [[PRB-03.04]].

### Worked example: until all have appeared

The opposite end is the **coupon collector**. If `j` of `m` stickers are still missing, a packet helps with chance `j/m`, so one waits `m/j` packets for the next new one. Sum over `j`:

`m · (1/m + … + 1/2 + 1/1)`.

For a die: `6 · 2.45 = 14.7` rolls until every face has appeared. For 365 birthdays about 2,365 people.

Look at the parts. The first five faces take `1 + 1.2 + 1.5 + 2 + 3 = 8.7` rolls, the last one alone takes 6. For a big album the last tenth of the stickers takes as long as you would expect of the first nine tenths, and longer. That is why friends swap.

### Two extremes of one experiment

| question | method | size for `m` values |
|:---|:---|:---|
| first repeat | tail sum | about `1.25 √m` |
| half of all values seen | indicators | about `0.69 m` |
| all values seen | sum of waiting times | about `m ln m` |

The middle row follows from the formula of this lesson: after `n` draws a value is missing with chance `(1 - 1/m)^n`, about `e^(-n/m)`. That is one half at `n = 0.69 m`.

### Worked example: how quickly does the maximum grow?

The largest of `k` dice, with the formula `6 - (1^k + 2^k + 3^k + 4^k + 5^k) / 6^k`:

| dice | 1 | 2 | 3 | 4 |
|:---|:---:|:---:|:---:|:---:|
| expected maximum | 3.50 | 4.47 | 4.96 | 5.24 |

For three dice: `1 + 8 + 27 + 64 + 125 = 225`, and `6 - 225/216 = 4.96`. ✓ Each further die brings less than the one before. The gain of the second is 0.97, of the third 0.49, of the fourth 0.29.

For large `m` there is a rough picture that needs no sum. Imagine the `k` values as points spread evenly over a line of length `m`. They cut it into `k + 1` pieces of equal average length. So the largest lies at about `m · k / (k + 1)`, the smallest at about `m / (k + 1)`, and the second largest at `m · (k - 1) / (k + 1)`. For `m = 1000` and `k = 4` that gives 800 for the maximum. The exact value is 800.4.

Such estimates are good for checking a program: compute them first, and only then look at its output.

### Where the picture breaks

> [!picture] Where the checklist misleads
> The list and the stairs assume equal, independent draws.
>
> | The picture says | What to remember |
> |---|---|
> | every value is alike | with weights, add `1 - (1 - p_v)^n` over values |
> | draws are independent | without replacement, use `C(m-1, n)/C(m, n)` as the miss chance |
> | one draw ticks one box | if a draw ticks several, recompute the miss chance |
> | stairs start at 1 | for values starting elsewhere, shift first |

### Mistakes and misconceptions

> [!watch] Answering with n over m
> The expected number of distinct values is not `min(n, m)` or `n/m`. For `m = 3, n = 2` it is `5/3`.

> [!watch] Confusing the expected maximum with the expected draw
> One die gives 3.5 on average. The larger of two gives `161/36`, about 4.47, since the larger one is chosen each time. More dice push it further towards 6. Use the sum over thresholds.

> [!watch] Summing the wrong tail
> `sum of P(X > t)` for `t >= 0` is correct; starting at `t = 1` with `>` misses one term.

> [!watch] Exponent reduced by the wrong modulus
> Reduce a huge exponent modulo `p - 1`, never modulo `p`; or pass the full `n` to fast power, which is safe.

> [!watch] Using floating powers for huge n
> `pow(v/m, n)` underflows to 0, which is fine in doubles but useless modulo `p`.

> [!watch] Subtracting the pairs that match
> "`n` draws, minus the expected number of equal pairs" sounds right. For three draws from 2 values it gives `3 - 3/2 = 3/2`, but the truth is 7/4. Three equal draws form three pairs, although only two draws are superfluous. Ask for each **value** whether it appears.

> [!watch] Mixing up drawing with and without putting back
> Two draws from 1, 2, 3 with putting back have the expected maximum 22/9. Without putting back it is 8/3, because (1,1) and the other doubles cannot happen. The formula with `(t - 1)^n` belongs to the first case. Read which one is meant.

### Check yourself

**1. Predict.** Expected distinct values for `n = 1`?

<details class="answer">
<summary>One draw</summary>

1. A single draw is always one distinct value.

</details>

**2. True or false.** As `n` grows, the expected maximum tends to `m`.

<details class="answer">
<summary>Each term (v/m)^n vanishes</summary>

True. The chance that all draws miss `m` is `((m-1)/m)^n`, and that goes to 0.

</details>

**3. Find the bug.** The loop for the maximum runs `v = 1..m`.

<details class="answer">
<summary>What is the last term?</summary>

`(m/m)^n = 1`, which subtracts one too many. Stop at `m - 1`.

</details>

**4. What changes if...** you want the expected minimum?

<details class="answer">
<summary>Mirror the values</summary>

By symmetry: replace each value `v` by `m + 1 - v`. The minimum becomes the maximum, so the answer is `m + 1 - E[max]`.

</details>

**5. Compute by hand.** Distinct values from 2 values and 3 draws.

<details class="answer">
<summary>Miss chance 1/8</summary>

`2 x 7/8 = 7/4`.

</details>

**6. Explain it back.** Why are thresholds easier than exact values?

<details class="answer">
<summary>Which event factorises?</summary>

"All draws below `t`" is a condition on each draw separately, so its chance is a power.

</details>

### Worked example: collisions and empty boxes

Throw `n` balls into `m` boxes, each uniformly.

- **Empty boxes.** One indicator per box: `m (1 - 1/m)^n`.
- **Colliding pairs.** One indicator per pair of balls: `C(n, 2) / m`. For 23 people and 365 days that is `253/365`, about `0.69`.
- **Balls alone in their box.** One indicator per ball: `n (1 - 1/m)^(n-1)`.

The expected number of colliding pairs passes 1 when `n` is about `sqrt(2m)`. This is why hash values drawn from a range of `10^9` begin to collide after some tens of thousands of items, a fact that decides how large a modulus string hashing needs.

### Worked example: distinct values in all subarrays

Sum, over every subarray, the number of different values in it. This is the same indicator idea without randomness. For each value and each position where it appears, count the subarrays in which this is its first appearance: if the previous equal value is at index `q` and this one at `i`, there are `(i - q) x (n - i)` of them, counting from 0 with `q = -1` for none. Add over all positions.

Picking a subarray at random and asking for the expected count is the same sum divided by the number of subarrays.

### The tail sum, more generally

For a variable that is not negative and takes whole values, `E[X]` is the area under the staircase `P(X >= t)`. A similar formula handles squares: `E[X^2] = sum over t >= 1 of (2t - 1) P(X >= t)`, because the first `k` odd numbers add to `k^2`. So the same threshold probabilities give the second moment too.

For the largest of `n` numbers drawn evenly from the interval `0..1`, the same reasoning with an integral gives `n/(n+1)`. It is a useful sanity check: for huge `m`, the expected maximum from `1..m` is close to `m x n/(n+1)`.

### Worked example: without replacement

Draw `n` **different** values from `1..m`, all sets equally likely. The expected minimum is `(m+1)/(n+1)`. Think of the `m - n` values left out, spread among the `n + 1` gaps between chosen ones. By symmetry each gap holds `(m-n)/(n+1)` of them on average, so the smallest chosen value averages `1 + (m-n)/(n+1) = (m+1)/(n+1)`.

The maximum is the mirror image, `n(m+1)/(n+1)`. For `m = 3, n = 2` the sets are `12, 13, 23`, with maxima `2, 3, 3`: average `8/3`, matching `2 x 4/3`.

The symmetry of gaps is a small idea with a long reach: it gives the expected position of the first ace in a shuffled pack, `53/5`, with no sum at all.

### Choosing between the two tools

| question | tool |
|:---|:---|
| how many kinds of thing appear | one indicator per kind |
| how many pairs share a property | one indicator per pair |
| largest or smallest value | tail sums |
| position of the first success | tail sums, or gap symmetry |
| sum over all subarrays or subsets | count each contribution |

If a question asks for a count, reach for indicators. If it asks for an extreme, reach for thresholds.

### Change one thing

Ask for the expected number of values drawn **exactly once**. Predict the indicator chance: `n x (1/m) x ((m-1)/m)^(n-1)`, times `m`, which is `n ((m-1)/m)^(n-1)`.

### Variants and extensions

- **Expected k-th smallest** of real draws is `k/(n+1)`.
- **Collisions.** Each pair of draws is equal with chance `1/m`. So the expected number of equal pairs is `C(n, 2)/m` ([[PRB-03.04]]).
- **Birthday principle:** a repeat is likely once `n` is about `1.2 sqrt(m)`.
- **Unequal chances.** Value `i` is missing after `n` draws with probability `(1 − pᵢ)ⁿ`. Add `1 − (1 − pᵢ)ⁿ` over all values.

### What to practise next

- Derive the expected minimum directly.
- Check the collision formula with a small simulation.
- Finish with the practice pack.

### Quick recap

- Distinct: one indicator per value.
- Maximum: add tail probabilities.
- Miss chance is a power.
- Linearity needs no independence.
