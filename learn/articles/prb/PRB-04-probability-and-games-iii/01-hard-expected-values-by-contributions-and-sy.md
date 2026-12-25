---
id: PRB-04.01
title: "Hard expected values by contributions and symmetry"
level: L7
hard: false
prereqs: [DP-08]
cues: ["linearity of expectation", "contribution technique", "indicator variables", "symmetry in random permutations", "expected number of distinct values"]
---

> [!story] The sticker album
> A child buys packets, each holding one sticker chosen at random from a set of designs. The child asks how many different designs they should expect to own after twenty packets. Writing down every possible run of packets is hopeless. A friend suggests asking one smaller question for each design on its own: what is the chance this particular design has shown up at all?

A hard expected value often falls apart when you stop looking at whole outcomes and ask **how much each single object contributes**. **Symmetry** then tells you that most contributions are equal.

### The picture: the album

> [!picture] One face at a time
> Each design is counted by its own chance of appearing.
>
> | In the album | In the mathematics |
> |---|---|
> | a design | one indicator |
> | owning it | indicator equals 1 |
> | number of designs owned | sum of indicators |
> | average over all runs | sum of probabilities |
> | all designs alike | symmetry: one value times n |

![The indicators depend on each other, and that does not matter.](img/distinct.svg)

### The idea in plain words

Write the quantity as a sum of yes-or-no variables. The expectation of the sum is the sum of the chances of yes. If every object plays the same role, compute one chance and multiply by the number of objects.

### A tiny example by hand

A six-sided die thrown twice.

> [!pause] Before the table: predict
> Expected number of different faces?

> [!pause] Predict first
> With the same die and one throw, what is the expected number of different faces?

<details class="answer">
<summary>Then check</summary>

Exactly 1: each face appears with chance `1/6`, and there are six.

</details>

{{trace: PRB-04/distinct.trace.md}}

Each face appears with chance `1 - (5/6)^2 = 11/36`, so the answer is `6 · 11/36 = 11/6`.

### The precise version

For events `A_i`, `E[number of events that happen] = Σ P(A_i)`. Here `P(face i seen in k throws) = 1 - ((n-1)/n)^k`, so the answer is `n (1 - ((n-1)/n)^k)`.

{{code: PRB-04/distinct.teach.cpp region=solve}}

Rules to remember:

1. **Name the objects** that are being counted.
2. **Compute one chance**, not the whole distribution.
3. **Use the complement** when "at least once" appears.
4. **Group objects that are symmetric.**

### Why it works

**In one breath.** Sums pass through expectations whether or not the parts are independent.

**In more detail.** Expectation is a weighted sum over outcomes. The count in one outcome is `Σ_i [A_i happens]`. Swapping the two finite sums gives `Σ_i Σ_outcomes weight · [A_i happens] = Σ_i P(A_i)`. No step used any relation between different `A_i`, which is why independence is not required.

**Check on the tiny example.** `6 · 11/36 = 11/6`, the value in the trace. ✓

### What it costs

One modular power and one inverse: `O(log k + log p)`, even when `k` is astronomically large.

| n, k | enumeration | formula |
|:---|:---|:---|
| 6, 6 | 46656 runs | two powers |
| 1e9, 1e18 | impossible | two powers |

### Example problem E1: stickers

> **Problem.** Expected number of different faces after `k` throws of an `n`-sided die, modulo `10^9+7`.
>
> Limits: Tests use `n ≤ 6`, `k ≤ 6`.
>
> Example: `k = 0` gives 0.

**Plan.** Complement, then multiply by `n`.

**Testing.** Compared with enumerating every sequence of throws.

**Contest version.**

{{code: PRB-04/distinct.contest.cpp region=snippet}}

### Contributions over subsets

The expected sum of the maximum of a random subset is found by asking, for each element, in how many subsets it is the maximum.

### Pairs

The expected number of inversions in a random permutation is one half per pair: `n(n-1)/4`.

### Second moment

`E[X²] = Σ_i Σ_j P(A_i and A_j)`, so the variance needs only pairs.

### Tail sums

For a non-negative integer `X`, `E[X] = Σ_{t≥1} P(X ≥ t)`.

### Worked example: destroying a tree

A tree is taken apart. In each step a random remaining vertex is removed, and the cost is the size of the piece in which it lies. What is the expected total cost?

Following the pieces looks hopeless. Take **pairs** instead. When `v` is removed, each `u` still connected to `v` costs 1. So for each ordered pair ask: how likely is it that `u` and `v` are still connected when `v` is removed? That happens exactly when `v` is the first vertex to go on the whole path between them. If the path has `d` edges, it has `d + 1` vertices, and each is first with equal chance: `1 / (d + 1)`.

So the answer is `sum over all ordered pairs of 1 / (dist + 1)`, with `u = v` counting 1.

- Path of three vertices: `3 · 1 + 4 · 1/2 + 2 · 1/3 = 17/3`. Listing all six orders gives the same. ✓
- Star with three leaves: `4 + 6/2 + 6/3 = 9`. ✓

For a large tree you need, for every distance, the number of pairs at that distance. Centroid decomposition with a fast convolution delivers it.

Look at what happened. A process with a complicated history has become a question about one path and one moment. **"Who comes first among these?"** is the key question for random orders. It also solves the comparisons in quicksort, where the pivot between two values decides.

### Worked example: the average distance of two points

Two numbers are drawn independently from `1..n`. What is the expected difference? Add up over the **gaps** between neighbouring numbers: the gap between `t` and `t + 1` counts if one number lies at or below `t` and the other above. The chance is `2 · t(n - t) / n²`.

For `n = 6`: `2 · (5 + 8 + 9 + 8 + 5) / 36 = 70/36`, about 1.94. ✓ That matches the list of the 36 pairs. In a grid, treat the two directions separately and add. On a tree, sum over the edges in the same way: `s · (n - s)`, as in [[TR-03.04]].

### Where the picture breaks

> [!picture] Where the album differs
> The designs are equally likely.
>
> | The picture says | What to remember |
> |---|---|
> | some stickers are rare | sum different chances |
> | packets of five without repeats | change one chance |
> | the whole distribution | linearity is not enough |
> | the time to finish | coupon collector, another sum |

### Mistakes and misconceptions

> [!watch] Refusing to add because the parts depend on each other
> If face 1 appears in both throws, no other face can appear. So the six variables depend on each other. The sum of their expectations is still right: `6 · 11/36 = 11/6`. Linearity never asks for independence. Only products do.

> [!watch] Taking `1/n` for "at least once"
> That is the chance for a single throw. With two throws the program gives `6 · 1/6 = 1` different face, as if the second throw did not exist. "At least once" is 1 minus "never": `1 - (5/6)² = 11/36`.

> [!watch] Forgetting `k = 0`
> Without a throw no face appears, so the answer is 0. The formula agrees, if your power function returns 1 for the exponent 0. For `n = 1` it computes `0^0`, and that must be 1 as well.

> [!watch] Subtracting without correcting the sign
> Modulo `p`, the power may be larger than 1, and `1 - power` is negative. C++ keeps the sign, and the judge wants a number from 0 to `p - 1`. Write `(1 - power + p) % p`.

> [!watch] Reducing the exponent modulo `p`
> The remainders of powers repeat with period `p - 1`, not `p`. Modulo 7, `2^7 = 2`, but the reduced exponent 0 would give 1. If `k` is too large to read as a number, reduce it modulo `p - 1`. Otherwise leave it.

> [!watch] Multiplying chances that are not independent
> What is the chance that faces 1 and 2 both appear in two throws? There are two good results of 36, so `1/18`. The product `(11/36)²` is about 0.093, nearly twice as much. Count such pairs directly, or use inclusion and exclusion.

> [!watch] Taking the maximum of expectations
> Two dice each average 3.5, but the larger of the two averages `161/36`, about 4.47. A maximum is not a sum, so linearity does not apply. Add up `P(maximum ≥ t)` over all `t` instead.

### Check yourself

**1. Predict.** Expected fixed points of a random permutation of 100.

<details class="answer">
<summary>Each position</summary>

1. Each of the 100 places is fixed with chance `1/100`.

</details>

**2. True or false.** Linearity needs independent variables.

<details class="answer">
<summary>Swapping sums</summary>

False. Expectations always add, whatever the variables have to do with each other.

</details>

**3. Find the bug.** Answer n times k over n.

<details class="answer">
<summary>Repeats</summary>

`n · k/n` is just `k`, the number of throws. It counts a face again each time it is repeated.

</details>

**4. What changes if....** face i has chance p_i?

<details class="answer">
<summary>No symmetry</summary>

Each face has its own chance: add up `1 - (1 - p_i)^k` over all faces.

</details>

**5. Compute by hand.** n=2, k=2.

<details class="answer">
<summary>2 times 3/4</summary>

3/2. Each design is missing with chance `(1/2)^2 = 1/4`, so the sum is `2 · (1 − 1/4)`.

</details>

**6. Explain it back.** Why the complement?

<details class="answer">
<summary>At least once</summary>

"Never" is a single product, `(1 - 1/n)^k`. "At least once" directly would mean once, twice, three times, and so on.

</details>

**7. Cost.** k=10^18?

<details class="answer">
<summary>Fast power</summary>

About 60 squarings, since `10^18` has 60 binary digits.

</details>

### Worked example: inversions

A permutation of `n` numbers is chosen at random. An inversion is a pair of positions whose values are in the wrong order. Counting the inversions of every permutation is hopeless by hand, but one pair is easy. For positions `i < j`, swapping the two values turns any permutation with the pair in order into one with it out of order, so the two cases are equally many. The chance is one half. There are `n(n-1)/2` pairs, so the expected number of inversions is `n(n-1)/4`. For `n = 3` this gives 1.5, and the six permutations have 0, 1, 1, 2, 2 and 3 inversions, a total of 9, which over six is 1.5.

### Worked example: the sum of a maximum

Choose `k` different numbers from `1..n`. What is the expected largest one? Use the tail sum: the maximum is at least `t` unless all `k` numbers lie below `t`, which has probability `C(t-1, k) / C(n, k)`. So the expectation is `Σ_{t=1}^{n} (1 - C(t-1,k)/C(n,k))`. The hockey stick identity collapses the sum of binomials to `C(n, k+1)`, and the result is `k (n+1) / (k+1)`. For `n = 4, k = 2` the six pairs have maxima 2, 3, 3, 4, 4, 4, a total of 20, and `20/6 = 10/3 = 2·5/3`.

A second route uses symmetry alone. The `k` chosen numbers cut the unchosen `n - k` numbers into `k + 1` gaps. No gap is special, so each has expected length `(n-k)/(k+1)`. The largest chosen number is `n` minus the last gap, which gives `n - (n-k)/(k+1) = k(n+1)/(k+1)`. The same answer, with no algebra at all.

### Choosing the objects

The whole skill is picking what to sum over. Three choices cover most problems. Sum over elements when the question asks how many things have a property. Sum over pairs when it asks about interactions such as collisions, inversions or edges. Sum over thresholds when it asks about a maximum or a minimum. If a first choice gives probabilities that are still hard, switch to another before reaching for dynamic programming.

For graph questions the natural objects are edges and components. The expected number of edges crossing a random split is half the edges, since each edge is cut with chance one half. The expected number of cycles in a random functional graph is a sum over cycle lengths of the number of possible cycles times the chance that all their arrows are chosen.

### Working modulo a prime

Contest statements ask for the value `P/Q` as `P · Q^{-1}` modulo `10^9+7` or `998244353`. Every formula above survives this: additions, multiplications and divisions by numbers not divisible by the prime all carry over. Two things do not carry over. You cannot compare residues to decide which probability is larger, and you cannot take a maximum of residues. If an optimal strategy depends on comparing expectations, compare in floating point and only then convert.

### In a contest

Read the statement for the word "expected" and ask what is being counted. If it is a number of things, write it as a sum of indicators before anything else. Then look at the constraints. A bound of `n` up to a million means each indicator needs a probability computable in constant or logarithmic time, usually a power or a ratio of binomials with precomputed factorials. A bound of a few thousand allows a double loop over pairs, which is exactly what a variance or an expected number of interacting pairs needs.

Test the formula on the smallest cases by listing outcomes. Ten lines of enumeration catch the two classic slips: using the probability for a single trial where "at least once" was meant, and dividing by the number of outcomes when the outcomes were not equally likely. Also test the edges: zero trials, one object, and every object identical.

A second habit is to look for a symmetry before computing. If the elements of a random permutation are interchangeable, the answer for element 1 is the answer for every element. If cutting a circle or a line creates gaps that no rule distinguishes, all gaps have the same expected length. Such arguments often replace a page of binomial sums with one division.

### Change one thing

Expected number of faces seen exactly once. Predict. Each face contributes `k (1/n) ((n-1)/n)^{k-1}`, and you multiply by `n`.

### Variants and extensions

- **Unequal chances.** Linearity does not care: add the chance of each event, even if all are different ([[PRB-02.01]]).
- **Inversions.** In a random permutation each pair is in the wrong order with chance ½. So the expected number is `n(n − 1)/4`.
- **Variance by pairs.** `E[X²]` is the sum over all pairs of events of the chance that both happen ([[PRB-02.06]]).
- **Share in a maximum.** `E[max]` is the sum over `t ≥ 1` of `P(max ≥ t)` for whole numbers ([[PRB-02.03]]).

### What to practise next

- Recompute the die example.
- Code it with modular inverses.
- Then walk between two walls.

### Quick recap

- Split into indicators.
- Add chances.
- Use symmetry.
- Complement for at least once.
