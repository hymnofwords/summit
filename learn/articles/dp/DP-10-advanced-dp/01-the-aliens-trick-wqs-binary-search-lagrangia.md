---
id: DP-10.01
title: "The Aliens trick (WQS binary search, Lagrangian relaxation)"
level: L7
hard: false
prereqs: [DP-08]
cues: ["Aliens trick", "WQS binary search", "Lagrangian relaxation", "exactly k parts", "penalty per part", "convex in k"]
---

> [!story] The landlord who wants exactly three tenants
> A landlord wants to let a hall to **exactly** three tenants and hopes for the best possible result. To check every division into three parts is tedious. So he tries something else: he charges a fee per tenant and lets the market decide. If the fee is low, ten people come. If it is high, only one does. So he turns the fee up and down until exactly three come. Then he subtracts the fees again.
>
> This is how to get rid of a troublesome condition "exactly `k`". You put a price on it.

### The picture: a fee controls the number

> [!picture] The fee as a control knob
> Without the word "exactly", the problem is easy. The fee makes sure that the right number comes out by itself.
>
> | For the landlord | In the program |
> |---|---|
> | number of tenants | number of blocks `k` |
> | fee per tenant | the penalty `λ` |
> | "how many come at this fee?" | `solve(λ).second` |
> | turn the fee up or down | binary search over `λ` |
> | give the fees back | subtract `λ·k` |

![Penalise each block, find the right penalty, subtract it back.](img/aliens.svg)

### The idea in plain words

Let `f(k)` be the best cost with exactly `k` blocks. Computing `f` for all `k` needs a table with a second dimension. Now add a penalty `λ` to every block and look for the best total with **any** number of blocks. That is a one-dimensional DP. It delivers `min over k of (f(k) + λ·k)`, and we also note the number of blocks. If `f` falls more and more slowly, each `k` is the winner for some `λ`.

### A tiny example by hand

The array 1 2 3, the cost of a block is the square of its sum.

{{trace: DP-10/aliens.trace.md}}

For `λ = 10`, two blocks win with 38. So `f(2) = 38 − 2·10 = 18`: the blocks (1, 2) and (3), `9 + 9` ✓.

> [!pause] Predict first
> From which `λ` on does one block win against two?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `36 + λ ≤ 18 + 2λ`, so from `λ = 18` on. That is exactly the saving `f(1) − f(2)`.
>
> </details>

### The precise version

The function `f` must be **convex**: the savings `f(k) − f(k + 1)` must not grow with `k`.

1. For a fixed `λ`, compute `g(λ) = min over k of (f(k) + λ·k)` with a DP over prefixes. For ties take the smaller number of blocks.
2. The number of blocks falls as `λ` rises. Search the smallest `λ` for which the DP uses **at most** `k` blocks.
3. The answer is `g(λ) − λ·k`, with the wanted `k`, not with the number that the DP reports.

{{code: DP-10/aliens.teach.cpp region=solve}}

### Why it works

**The picture with the ruler.** Mark the points `(k, f(k))` on paper. Convex means that they lie on a chain that bends upwards. Lay a ruler with the slope `−λ` from below. It touches the chain at some corner: this is the winner for `λ`. If you turn the ruler, it rolls from corner to corner and misses none.

**Whole numbers are enough.** If all `f(k)` are whole, the slopes between neighbouring points are whole too. For `λ = f(k) − f(k + 1)`, both `k` and `k + 1` are best.

**Why not the reported number?** For one `λ`, several `k` in a row can be equally good: the ruler lies along an edge. The DP reports only the smallest of them. But `f(k) + λ·k` is the same for all of them. So subtracting `λ·k` with the wanted `k` is right.

**In one breath.** The penalty is a slope, and in a convex chain each corner is touched by some slope.

**Check on the tiny example.** `f = 36, 18, 14`, the savings are 18 and 4. They fall, so `f` is convex ✓.

### What it costs

(Cost of one DP) × (number of search steps). In the program above the DP costs `O(n²)` and the search about 60 steps. With the convex hull trick ([[DP-08]]) the DP costs `O(n)`, and all together `O(n·log(range))` in place of `O(n·k)`.

### Example problem E1: exactly k blocks

> **Problem.** Cut an array of non-negative numbers into exactly `k` blocks so that the sum of the squared block sums is as small as possible.
>
> Limits in the local tests: `n ≤ 10`.
>
> Example: for zeros only, the answer is 0.

**From first reading to a plan.** Signs: "exactly `k`" or "at most `k`", `n` and `k` both large, and without the condition the DP would be simple.

**Testing.** The table in `O(n²·k)`.

{{code: DP-10/aliens.contest.cpp region=snippet}}

### A larger example with a tie

The array 4 1 3 2 5. By trying everything: `f = 225, 113, 75, 61, 55` for `k = 1 … 5`. The savings are 112, 38, 14, 6.

| `λ` | best number of blocks |
|---|---|
| 0 to 5 | 5 |
| 6 | 5 and 4 equally good |
| 7 to 13 | 4 |
| 14 | 4 and 3 equally good |
| 15 to 37 | 3 |
| 38 | 3 and 2 equally good |
| 39 to 111 | 2 |
| from 112 on | 1 |

For `k = 3`, the search finds the smallest `λ` with at most 3 blocks: 14. There `g = 75 + 42 = 61 + 56 = 117`. The answer: `117 − 14·3 = 75` ✓. For `k = 4` it finds 6, and `g = 55 + 30 = 85`, `85 − 24 = 61` ✓.

**How to print such a table yourself.** Write the slow DP for all `k`, and print `f(k)` and the savings side by side. If the savings never rise, you have a good reason to trust the method. In the same program, print `g(λ) − λ·k` for the `λ` that your search finds. If both columns agree for a hundred random arrays, tie rule and search fit together. Most mistakes in this method are found by exactly this table, and hardly any by staring at the code.

### Is my function convex?

Without convexity, the method gives wrong answers without a warning. Example: `f = 10, 9, 5`. The savings are 1 and 4, so they grow. For no `λ` is `k = 2` the only best one: at `λ = 2.5` the values are 12.5, 14, 12.5.

**Ways to be sure:**

- **Monge costs.** If the cost of a block satisfies the quadrangle inequality ([[DP-09.04]]), `f` is convex. The square of a sum of non-negative numbers does. With negative numbers it need not.
- **A flow model.** The cost of the cheapest flow is always convex in the amount of flow ([[GR-13.08]]). So if `k` is the amount of flow in some network, you are safe. "Choose `k` elements, no two adjacent" is such a case.
- **Matroids.** The cheapest basis with exactly `k` red elements. For example, spanning trees with `k` red edges: add `λ` to each red edge and run Kruskal.
- **The experiment.** Compute `f` by brute force for thousands of small random inputs and test the savings. This takes five minutes and should always be done.

> [!pause] Quick check
> How do you change the method if a **maximum** with exactly `k` is wanted?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `f` must be concave. Subtract `λ` from the gain for every element, and at the end add `λ·k`.
>
> </details>

### The solution itself, not only its value

If the blocks are to be printed, ties cause trouble: the DP finds 3 or 5 blocks, but you need 4. Compute for each prefix the smallest **and** the largest number of blocks in a best solution. Going back from the end, choose a predecessor so that the rest can still be reached. For blocks with Monge costs, one can also combine two solutions, one with too few and one with too many blocks: at some place their cuts lie so that the front of one and the back of the other fit together.

If only the value is asked, you do not need all this.

### Where the picture breaks

> [!picture] Where the landlord differs
> A real market reacts smoothly. Here the number jumps.
>
> | The picture suggests | What is true |
> |---|---|
> | each number can be reached by some fee | only for convex `f`; and at ties several numbers belong to one fee |
> | the fee is positive | if more blocks cost more, a negative `λ` is needed |
> | the fee is part of the cost | it is a tool and is subtracted at the end |
> | more exact fees are better | for whole `f`, whole `λ` suffice; for real numbers stop after about 100 steps |

### Mistakes and misconceptions

> [!watch] Subtracting the reported number
> For `k = 4`, `λ = 6` the DP with the rule "fewer blocks" reports 4, but if ties were resolved the other way it would report 5. `85 − 6·5 = 55` would be wrong. Always `λ·k`.

> [!watch] A tie rule that does not fit the search
> "Smallest `λ` with at most `k`" needs the **smallest** number for ties. With the largest number, 14 would report 4 blocks, and the search would end at 15. Here that also gives 75, since 3 is best there too. But if `k` is never the only best number, the search jumps past it, and the result is wrong.

> [!watch] A range for `λ` that is too small
> The largest saving can be as large as `f(1)`. The code uses `sum² + 1`.

> [!watch] Overflow
> `λ·n` is added to the cost. With `λ ≈ 10^18` and `n = 10^5`, this does not fit. Estimate the savings more closely.

> [!watch] Trusting convexity without a test
> For the costs 10, 9, 5 the savings are 1 and then 4: they grow. No penalty makes two blocks the best, so the search never meets `k = 2` and returns a value for another number, without a warning. Print `f(1), f(2), …` for small random inputs, and check that the savings never grow.

> [!watch] "At most `k`" treated as "exactly `k`"
> If `f` falls all the time, both are the same. Otherwise start the search at `λ = 0`: if at most `k` blocks are used there, that is the answer.

> [!watch] Decimals for a whole-number problem
> At the decisive penalty several numbers of blocks cost exactly the same. With `double`, a rounding error of 10^-9 decides which one you see, and the count jumps. If all costs are whole, whole penalties are enough. Then ties are real ties, and your rule settles them.

### Check yourself

**1. Compute by hand.** `f = 20, 11, 7, 6`. Which `λ` does the search find for `k = 2`?

<details class="answer">
<summary>Answer</summary>

The savings are 9, 4, 1. For 2 blocks at most, `λ ≥ 4`: at 4 there is a tie between 2 and 3, and the smaller one counts. So 4.

</details>

**2. Compute by hand.** And the result?

<details class="answer">
<summary>Answer</summary>

19 with the penalty 2 for each of 4 blocks. `19 − 4·2 = 11` ✓.

</details>

**3. Predict.** How many DP runs are needed for `λ` up to 10^12?

<details class="answer">
<summary>Answer</summary>

About 40, because `2^40` is about 10^12, and each run halves the range.

</details>

**4. True or false.** For `λ = 0` one gets the best result over all `k`.

<details class="answer">
<summary>Answer</summary>

True. Without a penalty, the number of blocks costs nothing, so the smallest `f(k)` wins.

</details>

**5. Find the bug.** A program keeps only the cost in the DP and counts the blocks afterwards by walking back.

<details class="answer">
<summary>Answer</summary>

That is correct if the predecessors were chosen with the right tie rule. If any best predecessor is stored, the count can be too large or too small.

</details>

**6. What changes if.** two conditions are given: exactly `k` blocks and exactly `m` marked elements?

<details class="answer">
<summary>Answer</summary>

Two penalties and nested searches. Then `f` must be convex in both together, and that is rarer. Often one uses the penalty for one condition and a DP dimension for the other.

</details>

**7. Explain it back.** What does the penalty mean on the paper with the points?

<details class="answer">
<summary>Answer</summary>

It is the slope of the ruler. Each more block costs one penalty, and the point where the ruler touches is the best number of blocks.

</details>

### Change one thing

You need the answers for **all** `k` from 1 to `n`. Predict whether the trick helps.

Each `k` would need its own search: `n · 60` DP runs. With a divide-and-conquer method over the convex function (Minkowski sum, [[GEO-03.03]]) or the D&C optimisation ([[DP-09]]) it is faster. The trick is strong for a single `k`.

### Quick recap

- Replace "exactly `k`" by a price per piece.
- Needs a convex `f`; prove it or test it by brute force.
- Binary search for the price, fixed rule for ties.
- Answer: `g(λ) − λ·k` with the wanted `k`.
- Saves one dimension of the table, and works together with every fast DP for blocks.
- Print `f(k)` and its savings for small cases before you rely on it, and keep the slow table for the test.
