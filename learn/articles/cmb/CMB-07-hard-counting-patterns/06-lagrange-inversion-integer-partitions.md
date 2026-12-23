---
id: CMB-07.06
title: "Lagrange inversion and integer partitions"
level: L8
hard: false
prereqs: [CMB-07.05]
cues: ["integer partitions", "pentagonal number theorem", "Lagrange inversion", "partition function", "generating function inverse"]
---

> [!story] The change machine
> A machine pays out an amount `n` in coins, and there is a coin for every whole value 1, 2, 3, …. How many different handfuls of coins make 5? The order in the hand does not matter.
>
> Seven: 5, 4+1, 3+2, 3+1+1, 2+2+1, 2+1+1+1 and 1+1+1+1+1. For 100 there are 190,569,292.

These numbers have no simple formula. But they satisfy a strange recurrence in which almost everything cancels, and only about `√n` terms are left. The second tool of this lesson, Lagrange inversion, treats series that are defined by **themselves**, as trees are.

### The picture: two crowds that cancel

> [!picture] Pair up and look who is left
> Multiply out an infinite product. Nearly every term meets a partner with the opposite sign. A few remain, at very special places.
>
> | At the machine | In the mathematics |
> |---|---|
> | a handful of coins | a partition of `n` |
> | any number of coins of value `k` | the factor `1/(1 − x^k)` |
> | handfuls of different coins, counted with a sign | the product `(1 − x)(1 − x²)(1 − x³)…` |
> | the ones without a partner | the **pentagonal numbers** 1, 2, 5, 7, 12, 15, … |
> | the final rule | a recurrence with signs `+ + − − + + …` |

![Only the pentagonal numbers survive, about √n of them per value](img/partition.svg)

### The idea in plain words

The series of the partition numbers is an infinite product of fractions. Its reciprocal is an infinite product of simple factors, and there almost everything cancels. "Series times reciprocal = 1" is a recurrence, and it is short because the reciprocal has few terms.

### A tiny example by hand

{{trace: CMB-07/partition.trace.md}}

The recurrence is `p(n) = p(n−1) + p(n−2) − p(n−5) − p(n−7) + p(n−12) + p(n−15) − …`, with `p(0) = 1` and `p` of a negative number equal to 0.

`p(1) = 1`, `p(2) = 2`, `p(3) = 3`, `p(4) = 5`, `p(5) = 5 + 3 − 1 = 7`.

> [!pause] Predict first
> Compute `p(6)` and `p(7)`.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `p(6) = 7 + 5 − p(1) = 11`. `p(7) = 11 + 7 − p(2) − p(0) = 15`.
>
> </details>

Check the 7 by listing: `5`, `4+1`, `3+2`, `3+1+1`, `2+2+1`, `2+1+1+1`, `1+1+1+1+1`. The recurrence reaches the same number from three earlier values and never writes a list. The minus sign is needed because `p(4) + p(3) = 8` counts one partition too many.

### The precise version

For `k = 1, 2, 3, …` the pentagonal numbers are `g = k(3k − 1)/2` and `g' = k(3k + 1)/2`. Both get the sign `(−1)^(k+1)`:

`p(n) = Σ over k ≥ 1 of (−1)^(k+1) · (p(n − g_k) + p(n − g'_k))`.

{{code: CMB-07/partition.teach.cpp region=solve}}

The pairs `g, g'` begin 1 and 2, 5 and 7, 12 and 15, 22 and 26. The signs of the pairs alternate: plus, minus, plus, minus. Stop as soon as `g` is larger than `n`.

How many terms is that? `g` grows like `1.5 · k²`, so `k` reaches only about `0.8 · √n`. All values up to `n` together take `O(n√n)` steps.

### Why it works

**The series.** For coins of value `k`, take none, one, two, …: `1 + x^k + x^(2k) + … = 1/(1 − x^k)`. All values together: `P(x) = Π 1/(1 − x^k)`.

**The reciprocal.** Multiply out `(1 − x)(1 − x²)(1 − x³)…`. Each term chooses a set of **different** numbers. It gives `x^sum`, with a minus for an odd number of parts. So the coefficient of `x^n` is (partitions into an even number of different parts) − (those into an odd number).

**Franklin's pairing.** Draw a partition into different parts as rows of dots, the longest on top. Let `s` be the smallest part. Let `t` be the length of the diagonal at the right end: how many of the largest parts are consecutive numbers, `m, m − 1, m − 2, …`.

- If `s ≤ t`, take the smallest row away and put one dot at the end of each of the first `s` rows.
- If `s > t`, take one dot from each of the first `t` rows and make a new smallest row of them.

Each step undoes the other, and the number of parts changes by one. So the partitions cancel in pairs. The step fails only if the smallest row belongs to the diagonal itself, with `s = t` or `s = t + 1`. These shapes have `k + (k + 1) + … + (2k − 1) = k(3k − 1)/2` or `(k + 1) + … + 2k = k(3k + 1)/2` dots. These are the pentagonal numbers.

**In one breath.** Moving the smallest row to the diagonal and back cancels everything except the pentagonal shapes.

**Check.** For `n = 5` the partitions into different parts are 5, 4+1 and 3+2. Even minus odd: `2 − 1 = 1`. The coefficient is +1 for `k = 2`, `5 = 2·5/2`. ✓

### What it costs

For a value `n`, `k` goes up to about `√(2n/3)`, with two terms each. For all values up to `n = 10^5` that is about 34 million additions, `O(n√n)`. With series inversion by NTT, `O(n log n)` is possible.

### Example problem E1: the change machine

> **Problem.** Print the number of partitions of `n` modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 200`.
>
> Example: `4` gives 5; `0` gives 1.

**From first reading to a plan.** "Order does not matter" and "any positive parts" are partitions. For `n ≤ 5,000`, the coin DP with `O(n²)` is simpler and enough. The pentagonal recurrence is for larger `n`.

**Testing.** The comparison is the coin DP.

{{code: CMB-07/partition.contest.cpp region=snippet}}

### Partitions with extra conditions

Draw the parts as rows of dots and read the columns instead: **at most `k` parts** becomes **all parts at most `k`**. This turning is worth more than any formula. The number of partitions of `n` into exactly `k` parts satisfies `p(n, k) = p(n − 1, k − 1) + p(n − k, k)`: either there is a part 1, or every part can be lowered by 1.

**Different parts.** At most about `√(2n)` parts fit, since `1 + 2 + … + k ≤ n`. So a DP over the number of parts takes `O(n√n)`: `q(n, k) = q(n − k, k) + q(n − k, k − 1)`. Lower all `k` parts by 1; the smallest may disappear.

**Odd parts.** There are as many partitions into odd parts as into different parts: for `n = 6`, four each: 5+1, 3+3, 3+1+1+1, six ones; and 6, 5+1, 4+2, 3+2+1. The series shows why: `Π(1 + x^k) = Π(1 − x^(2k))/(1 − x^k)`, and all even factors cancel.

**The √n split.** For many limits, treat parts below `√n` with the coin DP, and larger ones by their number, of which there are at most `√n`.

> [!pause] Quick check
> How many partitions of 6 have at most 2 parts?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 4: 6, 5+1, 4+2, 3+3. Turned round: partitions into ones and twos, with 0 to 3 twos.
>
> </details>

### Lagrange inversion: series defined by themselves

A rooted tree with named vertices is a root with a **set** of such trees below it. As a series: `T = x·e^T`. The unknown appears on both sides. The general form is `T = x·φ(T)`, with `φ(0) ≠ 0`.

**Theorem.** For `n ≥ 1`: `[x^n] T = (1/n) · [u^(n−1)] φ(u)^n`.

`[x^n]` means "the coefficient of `x^n`". More generally, for a series `H`: `[x^n] H(T) = (1/n) · [u^(n−1)] H'(u)·φ(u)^n`. Wilf proves it in [[book:GFO:172|section 5.1]].

**Example 1: named rooted trees.** `φ(u) = e^u`. `[u^(n−1)] e^(nu) = n^(n−1)/(n − 1)!`. Divide by `n`: `n^(n−1)/n!`. The series is exponential, so multiply by `n!`: `n^(n−1)` rooted trees. Dividing by the `n` choices for the root gives Cayley's `n^(n−2)`.

**Example 2: ternary trees.** Each inner vertex has three places for subtrees. With `B` for "empty or a tree": `B = 1 + x·B³`. Put `T = B − 1`: `T = x·(1 + T)³`. Then `[u^(n−1)] (1 + u)^(3n) = C(3n, n − 1)`, and the number is `C(3n, n − 1)/n`: 1, 3, 12, 55. With 2 instead of 3, these are the Catalan numbers.

**Example 3: plane trees with given numbers of children.** If a vertex may have 0 or 2 or 3 children, take `φ(u) = 1 + u² + u³`. For one coefficient of `φ^n`, a power of a polynomial is enough.

**How to use it in a contest:** write the recursive description of the object, bring it to `T = x·φ(T)`, where `x` counts one vertex, and compute **one** coefficient of a power. That is a product of binomials or a single `exp`/`log`.

### Where the picture breaks

> [!picture] Where the machine differs
> Partitions ignore names and order. Trees ignore neither by themselves.
>
> | The picture suggests | What is true |
> |---|---|
> | the coins are equal in every hand | if the order of paying matters, there are `2^(n−1)` ways, a much easier count |
> | every value has a coin | with a few given coins, use the coin DP; there is no pentagonal rule |
> | cancellation always leaves little | it is a special gift of this product |
> | a self-defined series can be read off | only in the form `T = x·φ(T)`; bring it into this form first |

### Mistakes and misconceptions

> [!watch] Stopping when the second pentagonal number is too large
> For `n = 5`, `k = 2`: `g = 5` fits and `g' = 7` does not. The term with 5 must still be used. The code tests both separately.

> [!watch] Changing the sign with every term
> In the recurrence the signs come in pairs: `+ + − − + +`. With `+ − + −` you get `p(2) = p(1) − p(0) = 0`, although 2 can be written in two ways, `2` and `1 + 1`. The sign changes with `k`, and each `k` gives two terms.

> [!watch] Counting ordered sums
> The DP `ways[s] += ways[s − c]` with the loop over `s` **outside** counts orders. For partitions, the loop over the coins must be outside.

> [!watch] Negative values modulo p
> Two of the four terms are subtracted. If both are near `p`, the sum falls to almost `−2p`, and one `+ p` is not enough. Reduce after each subtraction, or add `p − term` instead of subtracting.

> [!watch] Forgetting the factor 1/n in Lagrange's formula
> For ternary trees and `n = 2`: `C(6, 1) = 6`, divided by 2 gives 3. Test with `n = 1` **and** `n = 2`, since for `n = 1` the factor is invisible.

> [!watch] Forgetting `n!` for named objects
> The coefficient `n^(n−1)/n!` belongs to the exponential series. For `n = 3` it is `9/6`, and the number of trees is 9.

> [!watch] Overflow in `k·(3k − 1)`
> For `n` up to 10^9 the loop runs to `k ≈ 25,820`, and the product reaches `2·10^9`, close to the limit of `int`. Use 64 bits for large `n`.

### Check yourself

**1. Compute by hand.** `p(8)`.

<details class="answer">
<summary>Answer</summary>

`p(7) + p(6) − p(3) − p(1) = 15 + 11 − 3 − 1 = 22`.

</details>

**2. Compute by hand.** Partitions of 7 into different parts.

<details class="answer">
<summary>Answer</summary>

5: 7, 6+1, 5+2, 4+3, 4+2+1.

</details>

**3. Predict.** How many rooted trees with 4 named vertices are there?

<details class="answer">
<summary>Answer</summary>

`4³ = 64`: `4²` trees by Cayley, times 4 choices of the root.

</details>

**4. True or false.** Partitions of `n` into parts of at most 3 are as many as partitions of `n + 3` into exactly 3 parts.

<details class="answer">
<summary>Answer</summary>

True. Turn round: at most 3 parts. Then add 1 to each of the three places.

</details>

**5. Find the bug.** A program for `p(n)` uses only `k(3k − 1)/2`.

<details class="answer">
<summary>Answer</summary>

It misses 2, 7, 15, …. Already `p(2) = p(1) = 1` is wrong.

</details>

**6. What changes if.** each value may be used at most twice?

<details class="answer">
<summary>Answer</summary>

The factor for `k` is `1 + x^k + x^(2k) = (1 − x^(3k))/(1 − x^k)`. So it equals the number of partitions without parts divisible by 3.

</details>

**7. Explain it back.** Why is a short reciprocal so valuable?

<details class="answer">
<summary>Answer</summary>

From `P·Q = 1` follows a recurrence for the coefficients of `P` with as many terms as `Q` has.

</details>

### Change one thing

Count the partitions of all `n ≤ 10^5` with `n` divided into parts from 1 to 300 only. Predict the method.

The coin DP: 300 coins times 10^5 sums is 30 million steps. The pentagonal rule does not apply, since the product is finite.

### Quick recap

- Partitions: order and names do not matter; the series is `Π 1/(1 − x^k)`.
- The reciprocal has terms only at `k(3k ± 1)/2`: a recurrence in `O(n√n)`.
- Turn the diagram: number of parts and largest part change places.
- At most `√(2n)` different parts.
- `T = x·φ(T)`: `[x^n] T = (1/n)·[u^(n−1)] φ(u)^n`.
