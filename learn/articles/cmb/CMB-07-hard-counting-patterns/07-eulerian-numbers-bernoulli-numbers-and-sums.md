---
id: CMB-07.07
title: "Eulerian numbers, Bernoulli numbers and sums of powers"
level: L8
hard: false
prereqs: [CMB-07.06]
cues: ["Eulerian numbers", "Bernoulli numbers", "sum of powers", "permutation descents", "Faulhaber"]
---

> [!story] The falling staircase
> Take a random shuffle of the numbers 1 to `n` and draw it as a line that goes up and down. How often does it go down? For `n = 3`, one shuffle never falls, one falls twice, and four fall exactly once.
>
> These numbers 1, 4, 1 and the next row 1, 11, 11, 1 have been known since Euler. He did not find them with shuffles. He was looking for sums such as `1² + 2² + … + n²`. That the same numbers answer both questions is one of the pleasant surprises of counting.

### The picture: insert the largest

> [!picture] The new peak
> Take a shuffle of `i − 1` numbers and insert the largest number `i` somewhere.
>
> | In the line | In the program |
> |---|---|
> | a place where the line falls | a **descent**, `p[j] > p[j + 1]` |
> | inserting `i` between two numbers | up before it, down after it |
> | inserting it into a fall | the fall is replaced: no new descent |
> | inserting it into a rise | one descent more |
> | inserting it at the end | no descent; at the front, one more |

![The largest number goes into a fall or the end, or it creates a new fall](img/eulerian.svg)

### The idea in plain words

The largest number always makes a peak. Right after it, the line falls, unless it stands at the end. So you need to know only one thing about the old shuffle: how many falls it has. This number becomes the second index of the table.

### A tiny example by hand

{{trace: CMB-07/eulerian.trace.md}}

From `1 2` (no fall): inserting 3 at the end gives `1 2 3`, still none. The two other places give `3 1 2` and `1 3 2`, one fall. From `2 1` (one fall): into the fall, `2 3 1`, or at the end, `2 1 3`: one fall. At the front, `3 2 1`: two.

> [!pause] Predict first
> Use 1, 4, 1 to find how many shuffles of four numbers have exactly one fall.
>
> <details class="answer">
> <summary>Answer</summary>
>
> From 0 falls: there are 4 places, 1 of which (the end) keeps 0, and 3 make one: `3·1 = 3`. From 1 fall: 2 places keep it: `2·4 = 8`. Together 11.
>
> </details>

### The precise version

The **Eulerian number** `A(n, k)` counts the permutations of `n` numbers with exactly `k` descents:

`A(n, k) = (k + 1)·A(n − 1, k) + (n − k)·A(n − 1, k − 1)`, with `A(1, 0) = 1`.

{{code: CMB-07/eulerian.teach.cpp region=solve}}

The rows are 1; 1 1; 1 4 1; 1 11 11 1; 1 26 66 26 1.

There is also a direct formula: `A(n, k) = Σ for j = 0 … k of (−1)^j · C(n + 1, j) · (k + 1 − j)^n`. For `n = 3`, `k = 1`: `2³ − 4·1 = 4`. ✓

### Why it works

**In one breath.** Removing the largest number says exactly from which smaller shuffle the present one came, and where it was inserted.

**In more detail.** A shuffle of `n − 1` numbers has `n` places for insertion. Let it have `k` falls. Then `k + 1` places keep the number of falls: the `k` falls themselves and the end. If it has `k − 1` falls, then `n − k` places raise it to `k`: all `n` places except the `k` that keep it. Each permutation of `n` numbers arises exactly once, since removing the `n` is unique.

**Symmetry.** Read a permutation backwards: falls become rises. So `A(n, k) = A(n, n − 1 − k)`.

**Check on the tiny example.** The sum of a row is `n!`: `1 + 4 + 1 = 6`. ✓

### What it costs

`O(n²)` for all rows up to `n`. A single value by the direct formula costs `O(k log n)`. A whole row is a convolution of `(−1)^j·C(n + 1, j)` with `(j + 1)^n`, so NTT gives it in `O(n log n)`.

### Example problem E1: the falls

> **Problem.** Print the number of permutations of `n` numbers with exactly `k` descents, modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 8`.
>
> Example: `3 1` gives 4; for `k ≥ n` the answer is 0.

**From first reading to a plan.** The condition speaks only about neighbours in the order. Insert the numbers by size, and the number of falls is all that has to be remembered.

**Testing.** All permutations are generated and their descents counted.

{{code: CMB-07/eulerian.contest.cpp region=snippet}}

### The same numbers in other clothes

**Excedances.** The number of permutations with exactly `k` places where `p[i] > i` is also `A(n, k)`. The proof writes the permutation in cycles, each beginning with its largest number, sorts the cycles by this number and removes the brackets.

**Sums of random numbers.** Draw `n` random real numbers between 0 and 1. The probability that the sum lies between `k` and `k + 1` is `A(n, k)/n!`. For three numbers: `1/6, 4/6, 1/6`.

**A given pattern of ups and downs.** If the **pattern** is given, as in "up, up, down", a different DP is needed: `dp[i][j]` is the number of ways to arrange the first `i` numbers so that the last one is the `j`-th smallest among them. With prefix sums this is `O(n²)`.

### Sums of powers in three ways

We want `S_p(n) = 1^p + 2^p + … + n^p` for `n` up to 10^18.

**Way 1: with Eulerian numbers.** Every power can be written as `x^p = Σ over k of A(p, k)·C(x + k, p)`. For `p = 3`, `x = 2`: `1·0 + 4·1 + 1·4 = 8`. ✓ A sum over binomial coefficients in the upper index is a single binomial coefficient again: `S_p(n) = Σ over k of A(p, k)·C(n + k + 1, p + 1)`. For `p = 2`, `n = 3`: `C(4, 3) + C(5, 3) = 4 + 10 = 14`. ✓

**Way 2: interpolation.** `S_p(n)` is a polynomial in `n` of degree `p + 1`. Compute it for `n = 0, 1, …, p + 1` and evaluate the polynomial at the wanted place with Lagrange's formula ([[ALG-05.04]]). With prefix products this costs `O(p)` after the powers. **This is the best way in a contest for a single `p`.**

**Way 3: Bernoulli numbers.** They are defined by `B_0 = 1` and `Σ for j = 0 … m of C(m + 1, j)·B_j = 0` for `m ≥ 1`. The first are `1, −1/2, 1/6, 0, −1/30, 0, 1/42`. Then

`0^p + 1^p + … + (n − 1)^p = 1/(p + 1) · Σ for j = 0 … p of C(p + 1, j) · B_j · n^(p + 1 − j)`.

For `p = 2`: `(n³ − (3/2)n² + (1/2)n)/3`, and for `n = 4`: `(64 − 24 + 2)/3 = 14 = 0 + 1 + 4 + 9`. ✓ This way is the best when **all** `p` up to a limit are needed: the Bernoulli numbers come from one series inversion, since `Σ B_j x^j/j! = x/(e^x − 1)`.

> [!pause] Quick check
> The sum in way 3 ends at `n − 1`. How do you get the sum up to `n`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Use `n + 1` in place of `n`, or add `n^p`. For `p ≥ 1` this is the same as changing `B_1` to `+1/2`.
>
> </details>

### Where sums become integrals: Euler's summation

Bernoulli numbers also say how far a sum is from an integral. For the harmonic numbers:

`H_n = ln n + 0.577216 + 1/(2n) − 1/(12n²) + …`

For `n = 10`: `2.302585 + 0.577216 + 0.05 − 0.000833 = 2.928968`, and the true value is `2.928968…`. So for `n` up to 10^18 the sum `1 + 1/2 + … + 1/n` is known to many digits without a loop. The same idea gives Stirling's formula: `ln n! ≈ n·ln n − n + ½·ln(2πn) + 1/(12n)`. That is useful for comparing huge binomial coefficients by their logarithms.

### Where the picture breaks

> [!picture] Where the staircase differs
> The insertion works because the numbers are all different.
>
> | The picture suggests | What is true |
> |---|---|
> | equal neighbours are a fall or a rise | with repeated numbers, there is a third case, and the recurrence changes |
> | only the number of falls counts | for given positions of falls, use the rank DP or inclusion–exclusion |
> | fractions are in the way | in the field modulo `p`, `B_j` is an ordinary number as long as `p > j + 1` |
> | the smallest number would do as well | true: it goes to the front or into a fall without a new descent |

### Mistakes and misconceptions

> [!watch] Exchanging the two factors
> With `(n − k)·A(n − 1, k) + (k + 1)·A(n − 1, k − 1)`, the row for `n = 2` becomes 2, 2. Its sum is 4, but it must be `2! = 2`. Check the row sum in every test.

> [!watch] Off by one in the index
> Some books begin at `k = 1` and count rising runs, one more than descents. `A(3, 1) = 4` here is their `A(3, 2)`. Compare with the row 1, 4, 1.

> [!watch] Using way 2 with too few points
> A polynomial of degree `p + 1` needs `p + 2` points. With `p + 1` points the result is right for these points only.

> [!watch] Evaluating Lagrange's formula at a known point
> If `n` is itself one of the points, a factor `n − i` is 0, and dividing by it fails. Return the stored value for `n ≤ p + 1`, or work with prefix and suffix products.

> [!watch] Not reducing `n`
> For `n = 10^18`, first take `n mod p`. A polynomial with coefficients modulo `p` only needs this. But the limit `n ≤ p + 1` must be tested with the **reduced** value.

> [!watch] Treating the sum of powers as periodic
> `1^p + … + n^p` is not found by adding `n mod (p − 1)` terms. Periodic is the exponent, not the number of terms.

> [!watch] Bernoulli numbers with decimals
> From `B_14 = 7/6` on, they grow quickly: `B_30` is about 6 · 10^8. In the recurrence huge terms with changing signs nearly cancel, and the digits get lost. Compute with fractions, or modulo a prime.

### Check yourself

**1. Compute by hand.** The row for `n = 5` from 1, 11, 11, 1.

<details class="answer">
<summary>Answer</summary>

`A(5, 1) = 2·11 + 4·1 = 26`, `A(5, 2) = 3·11 + 3·11 = 66`. So 1, 26, 66, 26, 1.

</details>

**2. Compute by hand.** `1³ + 2³ + 3³ + 4³` with way 1.

<details class="answer">
<summary>Answer</summary>

`C(5, 4) + 4·C(6, 4) + C(7, 4) = 5 + 60 + 35 = 100`. ✓

</details>

**3. Predict.** The expected number of falls in a random permutation?

<details class="answer">
<summary>Answer</summary>

`(n − 1)/2`. There are `n − 1` neighbouring pairs, and each one falls with the chance 1/2, since both orders are equally likely.

</details>

**4. True or false.** `A(n, 1) = 2^n − n − 1`.

<details class="answer">
<summary>Answer</summary>

True. Choose the set of numbers before the fall, `2^n` ways, both parts sorted. The `n + 1` sets that consist of the smallest numbers give no fall.

</details>

**5. Find the bug.** For `S_p(n)` with `p = 10^6` a program computes all Bernoulli numbers with the double loop.

<details class="answer">
<summary>Answer</summary>

That needs 10^12 steps. Use interpolation: `O(p)` steps after computing the powers with a linear sieve.

</details>

**6. What changes if.** you want permutations with **at most** `k` falls?

<details class="answer">
<summary>Answer</summary>

Sum the row up to `k`. There is no simpler closed form in general.

</details>

**7. Explain it back.** Why does the number of falls contain enough information?

<details class="answer">
<summary>Answer</summary>

The effect of inserting the largest number depends only on whether the place is a fall, a rise, the front or the end. How many of each there are follows from the number of falls.

</details>

### Change one thing

Count the permutations that go up and down **alternately**, beginning with a rise. Predict the first values.

1, 1, 2, 5, 16 for `n = 1` to 5. For `n = 3`: `1 3 2` and `2 3 1`. These are the zigzag numbers. Look at the largest number: to its left stands an alternating permutation of odd length, to its right one too, and the numbers are shared out with a binomial coefficient.

### Quick recap

- Insert the largest number: into a fall or at the end, nothing changes; elsewhere there is one fall more.
- `A(n, k) = (k + 1)·A(n − 1, k) + (n − k)·A(n − 1, k − 1)`; the row sum is `n!`.
- Sums of powers: interpolation for one exponent, Bernoulli numbers for many, Eulerian numbers for small ones.
- `S_p(n)` is a polynomial of degree `p + 1`: `p + 2` points.
- Euler's formula turns long sums into logarithms.
