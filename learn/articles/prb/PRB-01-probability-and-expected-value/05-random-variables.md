---
id: PRB-01.05
title: "Random variables"
level: L4
hard: false
prereqs: [PRB-01.04]
cues: ["random variable", "distribution", "maximum of dice", "probability that the maximum is", "indicator", "binomial", "geometric"]
---

> [!story] The best of two rolls
> A game lets you roll two dice and keep the larger. You want to price it. The thing you care about is not which of the 36 pairs came up, but one number read off the pair. That number is 1 only for `(1,1)`, and it is 6 for eleven of the pairs.
>
> A number that depends on the outcome of an experiment is a **random variable**. Once you know how likely each of its values is, you can forget the experiment.

### The picture: a meter on a machine

> [!picture] A dial that reads the outcome
> A machine runs an experiment. A dial on its side shows a number computed from what happened. Run it many times and record the dial: some readings come up more often than others.
>
> | On the machine | In probability |
> |---|---|
> | one run | an outcome |
> | the dial reading | the value of the random variable `X` |
> | how often each reading shows | the distribution of `X` |
> | a warning lamp, on or off | an indicator variable, 0 or 1 |
> | two dials on one machine | two random variables that may depend on each other |

![Bars of heights 1, 3, 5, 7, 9 and 11 thirty-sixths for the maximum of two dice taking values 1 to 6.](img/bars.svg)

### The idea in plain words

**A random variable is a function from outcomes to numbers.** Its distribution lists, for each value, the total weight of outcomes giving that value.

**Cumulative counts are often easier.** "The maximum is at most `v`" means every die is at most `v`, which is a product. "The maximum equals `v`" is the difference of two such counts.

### A tiny example by hand

> [!pause] Before the table: predict
> Of the 36 pairs, how many have maximum exactly 4?

{{trace: PRB-01/maxdie.trace.md}}

The counts are the odd numbers `1, 3, 5, 7, 9, 11`. They add to 36. For `v = 4` there are 7 pairs: `16` pairs stay at or below 4, and `9` of those stay at or below 3.

### The precise version

**Random variable.** A function `X` from the sample space to the numbers.

**Distribution.** `P(X = v)` for each value `v`; the values add to 1.

**Independence.** `X` and `Y` are independent when `P(X = a and Y = b) = P(X = a) P(Y = b)` for all `a, b`.

**Indicator.** `I_A` is 1 when event `A` happens and 0 otherwise.

**Three distributions to know.**

| Name | Story | `P(X = x)` |
|---|---|---|
| uniform on `1..m` | one fair die | `1/m` |
| binomial `(n, p)` | successes in `n` independent tries | `C(n,x) p^x (1-p)^(n-x)` |
| geometric `(p)` | tries until the first success | `(1-p)^(x-1) p` |

For the maximum of `k` dice with faces `1..m`:

{{code: PRB-01/maxdie.teach.cpp region=solve}}

### Why it works

**In one breath.** All dice are at most `v` in `v^k` rolls, and the maximum is exactly `v` when they are, but not all at most `v - 1`.

**Proof.** Each of `k` dice has `v` faces that are at most `v`, independently, giving `v^k` rolls. The rolls with maximum at most `v - 1` are among them. The rest have maximum exactly `v`, so there are `v^k - (v-1)^k`. Summing over `v` telescopes to `m^k`.

**The binomial formula.** A particular pattern with `x` successes has probability `p^x (1-p)^(n-x)`. There are `C(n, x)` patterns, and they cannot happen together.

**Check on the tiny example.** `16 - 9 = 7` for `v = 4`. ✓

### What it costs

`O(mk)` for the loop, or `O(m log k)` with fast powers. Counts reach `m^k`, so keep `m^k` below about `9 x 10^18`, or switch to probabilities.

### Example problem E1: the larger face

> **Problem.** Roll `k` dice with faces `1..m`. For each `v` print how many rolls have maximum `v`.
>
> Limits: `1 ≤ k`, `1 ≤ m`, `m^k ≤ 10^18`.
>
> Example: `2 6` prints `1 3 5 7 9 11`.

**Plan.** Differences of consecutive powers.

**Testing.** The program was compared with a brute force that rolls every sequence.

**Contest version.** Keep the previous power instead of computing it twice.

{{code: PRB-01/maxdie.contest.cpp region=snippet}}

**The minimum, by symmetry.** "All dice at least `v`" has `(m - v + 1)^k` rolls, so the minimum has the same counts in reverse order.

### Worked example: three dice and a famous quarrel

With three dice, the totals 9 and 10 can each be made from six combinations, such as `1+2+6`. Yet players noticed that 10 comes more often. Galileo was asked why.

Count the ordered results. A combination with three different numbers has 6 orders, one with a pair has 3, and three equal ones have 1.

- Total 9: `126, 135, 234` give 18; `144, 225` give 6; `333` gives 1. Together 25.
- Total 10: `136, 145, 235` give 18; `226, 244, 334` give 9. Together 27.

So `25/216` against `27/216`. Combinations are not equally likely, ordered results are. If in doubt, colour the dice.

### Worked example: the middle one of three

Roll three dice and take the middle value. When is it at most `v`? When at least **two** dice show at most `v`. All three: `v³` results. Exactly two: `3 · v² · (6 - v)`.

For `v = 3`: `27 + 81 = 108`, exactly half of 216. For `v = 2`: `8 + 48 = 56`. So the middle value is exactly 3 in `108 - 56 = 52` cases. The method "at most" works for every rank: the `r`-th smallest is at most `v` when at least `r` dice are.

### A distribution as a polynomial

Write the chances of a variable as coefficients: a die becomes `(x + x² + … + x⁶) / 6`. Adding independent variables means **multiplying** the polynomials, because exponents add. The mean is the derivative at `x = 1`.

The picture answers strange questions. Are there two other dice whose totals have the same distribution as two ordinary ones? Factor the polynomial of the ordinary die and distribute the factors differently. There is exactly one other pair with positive whole numbers: faces `1, 2, 2, 3, 3, 4` and `1, 3, 4, 5, 6, 8`. Check the smallest cases: total 2 in one way (`1 + 1`), total 3 in two ways (`2 + 1` with either of the 2s), as with ordinary dice. ✓

### From the polynomial to mean and variance

With the chances as coefficients, `G(z) = p₀ + p₁z + p₂z² + …` is called the **probability generating function**. Always `G(1) = 1`. The mean is `G'(1)`, and the variance is `G''(1) + G'(1) - G'(1)²`.

Example: toss a coin until the first head. The chance of `k` tosses is `1/2^k`, so `G(z) = z/2 + z²/4 + … = z / (2 - z)`. Then `G'(z) = 2 / (2 - z)²`, with `G'(1) = 2`. And `G''(1) = 4`. So the mean is 2 and the variance `4 + 2 - 4 = 2`. No infinite sum had to be evaluated by hand.

### Where the picture breaks

> [!picture] Where one dial is not enough
> A dial shows one number. The connection between dials is extra information.
>
> | The picture says | What to remember |
> |---|---|
> | the distribution describes the variable | two distributions do not give the joint behaviour of `X` and `Y` |
> | readings are from a short list | a geometric variable takes endlessly many values |
> | the dial is a number | colours or sets are random objects; turn them into numbers or indicators |
> | runs are independent | without replacement, later readings depend on earlier ones |

### Mistakes and misconceptions

> [!watch] Confusing a variable with its distribution
> A red die X and `Y = 7 − X` both show 1 to 6 with equal chance. Still `X + Y` is always 7, while two separate dice reach 2 to 12. Equal distributions do not say how the values hang together.

> [!watch] Using v^k as the count for exactly v
> `v^k` counts "at most `v`". For `v = 6` on two dice it gives 36 instead of 11.

> [!watch] The binomial formula without putting back
> Two cards from 52: the first is an ace with 4/52, the second then with 3/51, not 4/52 again. The binomial formula needs the same chance each time. Count without replacement: `C(4, k) · C(48, 2 - k) / C(52, 2)`.

> [!watch] Off by one for the first success
> With the chance 1/2 you need 2 tries on average up to the first head, but only 1 **failure** before it. Both are called "geometric" in books. Write beside the variable whether the success itself is counted.

> [!watch] Adding values instead of weights
> `P(X = 2 or 3)` is `P(X=2) + P(X=3)`, not anything involving `2 + 3`.

> [!watch] Using the maximum formula for the minimum
> For two dice, `v² - (v - 1)²` counts the pairs with **maximum** `v`: 11 for `v = 6`. The minimum is 6 only for (6, 6), so 1/36. For the minimum count from above: `(7 - v)² - (6 - v)²`.

> [!watch] Treating `X + X` as two dice
> `2X` for one die is always even, so it is never 7. The sum of two dice is 7 with the chance 6/36. The two dice have the same distribution, but they are two different variables. Give each its own name: `X + Y`.

### Check yourself

**1. Predict.** `P(min of two dice = 6)`?

<details class="answer">
<summary>Both must show six</summary>

`1/36`: both dice must show a six.

</details>

**2. True or false.** For two dice, the sum and the first die are independent.

<details class="answer">
<summary>Test one extreme value</summary>

False. `P(sum = 12) = 1/36`, but given the first die is 1 it is 0.

</details>

**3. Find the bug.** A loop prints `v^k - v^(k-1)`.

<details class="answer">
<summary>Which quantity should shrink?</summary>

The base, not the exponent: `v^k - (v-1)^k`.

</details>

**4. What changes if...** you want the second largest of three dice?

<details class="answer">
<summary>Count how many dice are at most v</summary>

It is at most `v` when at least two of the three are. That count is a binomial sum, and differences give exact values.

</details>

**5. Compute by hand.** `P(exactly 2 heads in 4 flips)`.

<details class="answer">
<summary>Binomial</summary>

`C(4,2)/16 = 6/16 = 3/8`.

</details>

**6. Explain it back.** Why start from "at most"?

<details class="answer">
<summary>Which condition applies to each die on its own?</summary>

"Every die at most `v`" restricts the dice separately, so counts multiply.

</details>

### Worked example: the gap between two dice

Let `D = |a - b|` for two dice. Count by value:

| d | 0 | 1 | 2 | 3 | 4 | 5 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| pairs | 6 | 10 | 8 | 6 | 4 | 2 |

The counts add to 36. For `d >= 1` there are `6 - d` choices of the smaller face and 2 orders, so the count is `2(6 - d)`. The most likely gap is 1, not 0.

### Cumulative distributions

The function `F(v) = P(X <= v)` often has a neater formula than `P(X = v)`. For independent variables, `P(max <= v)` is the product of the separate `F` values. For the minimum, use `P(min >= v)`, which is the product of the tail chances. Then `P(X = v) = F(v) - F(v - 1)`.

This gives a routine for any "largest" or "smallest" question:

1. Write the chance that one item is at most `v`.
2. Multiply over independent items.
3. Subtract neighbouring values if you need exact probabilities.

### The geometric variable in detail

Repeat a trial that succeeds with chance `p`. Needing more than `t` tries means the first `t` all failed, so `P(X > t) = (1-p)^t`. Adding this over `t = 0, 1, 2, ...` gives `E[X] = 1/p`, using the tail-sum idea of [[PRB-01.09]].

It also forgets the past. After ten failures, the chance of needing more than `t` further tries is still `(1-p)^t`. A die that has not shown a six in ten rolls is not "due". This is why a waiting state can be a single state in a DP, whatever happened before.

### From distribution to answer

Once you have the distribution, every question about `X` is a sum over values: chances of ranges, the mean, the mean of a function of `X`. If only the mean is wanted, you often do not need the distribution at all, which is the subject of the next section.

### Worked example: five coin flips

Let `H` be the number of heads in five fair flips. The distribution is the row of Pascal's triangle over 32: `1, 5, 10, 10, 5, 1`. The most likely values are 2 and 3, each `10/32`. "At least four heads" is `6/32`. Because the coin is fair, `H` and `5 - H` have the same distribution.

### Adding independent variables

For independent `X` and `Y`, `P(X + Y = s)` is the sum over `a` of `P(X = a) P(Y = s - a)`. This is a **convolution**. The dice table of [[PRB-01.01]] performs one convolution per die, and the heads DP of [[PRB-01.08]] convolves with a two-value variable each toss.

The cost of adding `n` variables with `m` values each in this way is about `n^2 m^2 / 2`. When all are the same coin, the binomial formula skips the table.

### Two variables at once

A joint distribution is a grid of weights `P(X = a, Y = b)`. Row sums give the distribution of `X`, column sums that of `Y`. The reverse does not work: two different grids can have the same row and column sums. For example, two coins that always agree and two independent coins both have fair margins. Whenever a question links two quantities, you need the grid, or an argument about how they are linked.

### Change one thing

Let the two dice have 4 and 6 faces. Predict `P(max <= v)`. It is `min(v,4) x min(v,6)` over 24. The rule "multiply the separate counts" still works; only the counts change.

### Variants and extensions

- **Maximum of independent variables:** multiply cumulative distributions.
- **Sum of independent variables:** convolve distributions, which is the dice DP.
- **Indicators** are the key to the next section.
- **Variance** measures spread; see [[PRB-02]].

### What to practise next

- Write down the distribution of the difference of two dice.
- Derive the geometric distribution from a tree.
- Continue with expectation.

### Quick recap

- A random variable is a number read from the outcome.
- Its distribution gives each value a weight.
- For maxima, count "at most" and subtract.
- Indicators turn events into numbers.
