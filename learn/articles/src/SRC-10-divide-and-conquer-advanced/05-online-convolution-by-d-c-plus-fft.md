---
id: SRC-10.05
title: "Online convolution by D&C plus FFT"
level: L7
hard: false
prereqs: [SRC-10.04]
cues: ["online convolution", "relaxed convolution", "semi-online FFT", "divide and conquer NTT", "self-referential recurrence"]
---

> [!story] The rabbit calendar
> A farmer keeps a list of the number of rabbits. Every rabbit that is `j` months old brings `g_j` young ones into the world in that month. So the number of births this month depends on the births of **all** earlier months.
>
> As a formula: `f_i = g_1·f_(i−1) + g_2·f_(i−2) + … + g_i·f_0`. That looks like the product of two polynomials, and FFT computes such products in `n log n`. But there is a snag. FFT wants to see both lists completely before it begins. And the list `f` is what we are only just computing.

### The picture: the past feeds the future

> [!picture] Finish the left half, then send its gifts
> Split the calendar in the middle. When the first half is completely known, compute with **one** product everything it contributes to the second half.
>
> | In the calendar | In the program |
> |---|---|
> | the months of the first half | `f[lo … mid)` |
> | the months of the second half | `f[mid … hi)` |
> | the gifts of the first half to the second | the product of `f[lo … mid)` and `g[1 … hi − lo)` |
> | a month that has received all gifts | the end of the recursion, `hi − lo = 1` |

![The order matters: left, push, right](img/online.svg)

### The idea in plain words

It is the order from the DP version of [[SRC-10.02]]: left, pass on, right. Passing on is a convolution, and for it both lists are known: `g` from the beginning, and the left part of `f` has just been finished. So each product is an ordinary one, and there are few large ones.

### A tiny example by hand

`g_1 = 1`, `g_2 = 1`, all others 0:

{{trace: SRC-10/online.trace.md}}

These are the Fibonacci numbers. For `n = 4` the steps are: solve [0, 2): `f_0 = 1`, pass on to `f_1`: 1. Pass on from [0, 2) to [2, 4): `f_2` gets `g_2·f_0 + g_1·f_1 = 2`, `f_3` gets `g_2·f_1 = 1`. Solve [2, 4): `f_2 = 2` is finished and gives 2 to `f_3`: 3.

> [!pause] Predict first
> After the first large step, `f_3` has the value 1. Is that wrong?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No, only unfinished. The contribution of `f_2` is still missing. It comes in the smaller step.
>
> </details>

### The precise version

Given: `g_1, …, g_(n−1)`. Wanted: `f_0 = 1` and `f_i = Σ for j = 1 … i of g_j·f_(i−j)`.

`solve(lo, hi)` has the condition: all contributions from `f[0 … lo)` to `f[lo … hi)` have already been added.

1. If `hi − lo = 1`, `f[lo]` is finished.
2. `solve(lo, mid)`.
3. Multiply `f[lo … mid)` by `g[0 … hi − lo)`. Add the coefficients `mid − lo … hi − lo − 1` to `f[mid … hi)`.
4. `solve(mid, hi)`.

{{code: SRC-10/online.teach.cpp region=solve}}

**A look at the size of the transform.** The product has a length of up to `(mid − lo) + (hi − lo) − 1`, but the program uses only a size of at least `hi − lo`. The terms beyond it wrap round to the beginning. There they fall on places below `mid − lo`, which are not read. This saves half of the work. It is correct only because the wrapped terms do not reach the places that are read: at most `(mid − lo) − 1` places wrap round.

### Why it works

**In one breath.** Each contribution from `f_a` to `f_b` is added exactly once: at the node that separates `a` and `b`.

**In more detail.** Let `a < b`. There is exactly one node with `a` in the left and `b` in the right half. There the term `f_a·g_(b−a)` is added to `f_b`, and `f_a` is already finished at this time, because the left half has been solved. When the recursion reaches `b` alone, all nodes that separate some `a` from `b` have been processed. So `f_b` is complete.

**Check on the tiny example.** `f_3 = f_1·g_2` (upper node) `+ f_2·g_1` (lower node) `= 1 + 2 = 3`. ✓

### What it costs

At each level, products with a total length of about `2n` are computed: `O(n log n)` per level, `O(n log² n)` in total. For `n = 10^5` that corresponds to about 17 levels of transforms. In practice it takes a few tenths of a second. For small ranges, up to about 64, the double loop is faster: use it there.

### Example problem E1: the rabbits

> **Problem.** Given `g`, compute `f` with `f_0 = 1` modulo 998244353.
>
> Limits in the local tests: `n ≤ 70`.
>
> Example: `g = 1, 1, 0` gives `1 1 2 3`; `n = 1` gives `1`.

**From first reading to a plan.** A DP in which the state `i` collects from **all** earlier ones with a factor that depends only on the distance. The distance is the signal for a convolution.

**Testing.** The quadratic loop. Sizes that are not powers of two are important, since there the halves are unequal.

{{code: SRC-10/online.contest.cpp region=snippet}}

### Several lists at once

Many counting problems lead to two or three kinds of objects that feed each other. Example: words over `a` and `b` in blocks, where an `a`-block of length `j` can be chosen in `g_j` ways and a `b`-block in `h_j` ways, and the kinds alternate. Let `A_i` be the number of words of length `i` that end with an `a`-block, and `B_i` the same for `b`. Then `A_i = Σ g_j·(B_(i−j))` and `B_i = Σ h_j·(A_(i−j))`, with the empty word allowed before the first block. One recursion computes both. At each node, two products are passed on. The leaf finishes `A_i` and `B_i` together.

### When g depends on f as well

**Catalan numbers:** `f_(i+1) = Σ f_j·f_(i−j)`. Both factors are unknown. At a node with `lo > 0`, the contribution of the left half to the right one is `f[lo … mid)` times `f[0 … hi − lo)`. As `hi − lo ≤ lo` in this case (for sizes that are powers of two), the second part is already finished. Each product appears twice: once as `f_a·f_b` and once as `f_b·f_a`. So double the contribution. For `lo = 0`, use only `f[0 … mid)` with itself, once.

**The exponential function of a series.** For `F = exp(H)`: `F' = H'·F`. Compare coefficients: `i·f_i = Σ for j = 1 … i of j·h_j·f_(i−j)`. So it is our problem with `g_j = j·h_j`, and at the leaf one divides by `i`. That is shorter to write than Newton's method and fast enough for `n = 10^5` ([[ALG-05.02]]).

**A condition at the leaf.** At the leaf, `f[lo]` may be changed in any way: a constant may be added, it may be set to 0 for forbidden positions, or multiplied by a factor. The method allows everything that depends only on the finished sum. A formula with series does not allow that so easily. **This freedom is the real reason to know the method.**

> [!pause] Quick check
> A staircase has `n` steps. You may climb `j` steps at once in `g_j` ways, but some steps are broken and must not be touched. What happens at the leaf?
>
> <details class="answer">
> <summary>Answer</summary>
>
> For a broken step set `f[lo] = 0`. Then it passes nothing on.
>
> </details>

### A larger example in detail

Let `g_1 = 1`, `g_2 = 2`, `g_3 = 1` and `n = 4`. All nodes, in the order in which they are processed:

| Node | finished before | passes on | state of `f` |
|---|---|---|---|
| [0, 2) | `f_0 = 1` | `f_1 += 1·1` | `1 1 0 0` |
| [0, 4) | `f_0, f_1` | `f_2 += 2·1 + 1·1`, `f_3 += 1·1 + 2·1` | `1 1 3 3` |
| [2, 4) | `f_2 = 3` | `f_3 += 1·3` | `1 1 3 6` |

Check with the formula: `f_3 = 1·3 + 2·1 + 1·1 = 6`. ✓ The large node comes in the **middle** of the work, after its left child and before its right one. That order is the whole algorithm.

### Compare: with and without D&C

| Situation | Method | Cost |
|---|---|---|
| both lists known | one product | `n log n` |
| `f = 1/(1 − g)` without special rules | inverse of a series | `n log n` |
| `f` with special rules at single places | D&C | `n log² n` |
| `g` has only `k` nonzero values, `k` small | direct loop | `n·k` |
| `g` satisfies a short recurrence itself | turn it into a DP with extra states | `n·k` |

The last two lines are easy to forget. For `g_j = 1` for all `j`, `f_i` is a prefix sum. For `g_j = j`, two prefix sums are enough. Look at `g` before you take out the big tool.

### Where the picture breaks

> [!picture] Where the calendar differs
> The weight of a gift may depend only on the age.
>
> | The picture suggests | What is true |
> |---|---|
> | the past influences the future in any way | the factor must depend on `i − j`; for a factor `w(i, j)` of another kind, this method fails |
> | the farmer computes month by month | the program jumps: large blocks first, details later |
> | only sums are possible | for maxima there is no FFT; but with concave `g`, other D&C methods work |
> | a half is half | for sizes that are not powers of two, the halves are unequal; harmless here, but not in the Catalan version |

### Mistakes and misconceptions

> [!watch] Solving the right half before passing on
> In the example, `f_2 = f_1 + f_0`. If you solve [2, 4) directly after [0, 2), `f_2` is read as 0, because nothing has been passed on yet. Everything after the middle is then wrong. The order is always: left half, pass on to the right, right half.

> [!watch] One product for everything
> `f` is unknown at the start. A product with zeros in place of the unknown values gives only the contribution of `f_0`.

> [!watch] Reading from the wrong place
> The coefficient `t` of the product belongs to `f[lo + t]`. Whoever reads `a[i − mid]` in place of `a[i − lo]` shifts all contributions.

> [!watch] Including `g_0`
> With `g_0 ≠ 0`, `f_i` would appear on both sides. If the formula has such a term, bring it to the left side first and divide by `1 − g_0`.

> [!watch] A transform that is too small
> In the version here, wrapping round does no harm. If you use the same size for the Catalan version with a product of two longer lists, wrapped terms fall on places that are read. When in doubt, take twice the size.

> [!watch] Rounding errors with floating-point FFT
> Each value enters many later ones, so errors grow. Use NTT with a suitable prime. For other moduli see [[ALG-04.09]].

> [!watch] Transforming `g` again at each node
> On one level, all nodes need the same beginning of `g`. If you store its transform per level, you save about a third of the time.

### Check yourself

**1. Compute by hand.** `g_1 = 2`, all others 0. What is `f`?

<details class="answer">
<summary>Answer</summary>

`1, 2, 4, 8, …`: only the previous one counts, times 2.

</details>

**2. Predict.** How many products are computed for `n = 8`?

<details class="answer">
<summary>Answer</summary>

7. There is one product for each inner node of the tree: `4 + 2 + 1`.

</details>

**3. True or false.** The contributions of `f_0` to `f_1, …, f_7` are all added in one product for `n = 8`.

<details class="answer">
<summary>Answer</summary>

False. To `f_4 … f_7` in the first node, to `f_2, f_3` in the next, to `f_1` in the last.

</details>

**4. Compute by hand.** `f = exp(x)` with the method: `h_1 = 1`. What are `f_1, f_2, f_3`?

<details class="answer">
<summary>Answer</summary>

`f_i = f_(i−1)/i`: `1, 1/2, 1/6`.

</details>

**5. Find the bug.** In the exp version, a learner divides by `i` when passing on, not at the leaf.

<details class="answer">
<summary>Answer</summary>

Then each contribution is divided, which gives the same sum. But the division must use the **target** index `i`, not the source. It is safer at the leaf, where only one index exists.

</details>

**6. What changes if.** `f_i` should be the **sum over pairs** `f_j·g_(i−j)` for `j ≤ i/2` only?

<details class="answer">
<summary>Answer</summary>

The condition does not depend on the distance alone. Split it into nodes where the whole left half satisfies it. In general, this method does not fit.

</details>

**7. Explain it back.** Why is it allowed to use FFT although `f` is unknown at the beginning?

<details class="answer">
<summary>Answer</summary>

At each node, only the finished left half of `f` is used. Every single product has two completely known factors.

</details>

### Change one thing

You have two lists that need each other: `f_i = Σ g_j·h_(i−j)` and `h_i = Σ g_j·f_(i−j)`. Predict the change.

Solve both in the same recursion. At each node, pass on from the left half of `h` to the right half of `f`, and from `f` to `h`. The leaves finish both values. The transform of `g` can be shared.

### Quick recap

- A DP with a factor that depends on the distance is a convolution with itself.
- Left, pass on with one product, right.
- Each contribution is added at the node that separates source and target.
- At the leaf, any rule for the finished value is allowed.
- Look first whether `g` is simple enough for prefix sums.
