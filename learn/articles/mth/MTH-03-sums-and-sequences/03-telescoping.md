---
id: MTH-03.03
title: "Telescoping"
level: L2
hard: false
prereqs: [MTH-03.02]
cues: ["telescoping", "telescoping sum", "telescoping product", "cancel the middle", "difference of consecutive terms", "partial fractions", "1/(i(i+1))", "i * i!", "sum of differences", "last minus first", "prefix sums", "range sum", "collapsing sum", "net change", "total variation"]
---

### Terms that cancel their neighbours

Add up `1/(1·2) + 1/(2·3) + 1/(3·4) + … + 1/(100·101)`. A hundred fractions with different denominators look like a job for a calculator. But write each term as a difference:

`1/(i(i + 1)) = 1/i − 1/(i + 1)`.

Now the sum reads `(1 − 1/2) + (1/2 − 1/3) + (1/3 − 1/4) + … + (1/100 − 1/101)`. The `−1/2` of the first bracket meets the `+1/2` of the second, the `−1/3` meets the `+1/3`, and so on. Everything in the middle cancels. What is left is `1 − 1/101 = 100/101`.

This is a **telescoping sum**, named after the old brass telescope whose tubes slide into each other until only the outer ends are visible. The skill is to spot that each term is of the form `g(i + 1) − g(i)`, a difference of **consecutive** values of one function. When it is, the whole sum collapses to `g(last + 1) − g(first)`.

Telescoping hides in many programs. A list of numbers that you walk through adding `a[i + 1] − a[i]` ends at `a[last] − a[first]`. A prefix-sum table answers range sums because each element is a difference of two prefixes. This section teaches the pattern, a few ways to find it, and where it appears in code.

> [!picture]
> **Everyday picture: a telescope folding into its end tubes.** A telescope is built from tubes that slide inside one another. Each tube's length is the distance from where it starts to where it ends. Folded out, the telescope has a length equal to the sum of all the tubes. But when you look at where the tubes meet, every joint is the end of one tube and the start of the next. Add up the tubes, and each joint is counted once going **forwards** and once **backwards**: it cancels. Only the first start and the last end remain.
>
> | In the telescope | In the maths |
> |---|---|
> | one tube | one term `g(i + 1) − g(i)` |
> | the start of tube `i` | the value `g(i)` |
> | the end of tube `i` | the value `g(i + 1)` |
> | the joint between tubes `i` and `i + 1` | `+g(i + 1)` and `−g(i + 1)`, which cancel |
> | the whole telescope | the sum of all terms |
> | the first start and the last end | `g(first)` and `g(last + 1)` |

![Six boxes labelled a1 minus a0, a2 minus a1, up to a6 minus a5, with the joints a0 to a6 marked below. Adding them, every middle value cancels, leaving one box a6 minus a0.](img/telescope.svg)

### The idea in plain words

If every term of a sum is a difference of consecutive values, `t(i) = g(i + 1) − g(i)`, then

`t(first) + … + t(last) = g(last + 1) − g(first)`.

The proof is to write it out. The second value of each term is the first value of the next, so it is added and then subtracted. The sum has `n` terms, but its value takes one subtraction.

A **telescoping product** works the same way with division: if each factor is `g(i + 1) / g(i)`, the product is `g(last + 1) / g(first)`.

The hard part is to **find** `g`. Here are the common ways.

- **Partial fractions.** A fraction with two consecutive factors in the denominator splits into a difference: `1/(i(i + 1)) = 1/i − 1/(i + 1)`. With a gap `k` it is `1/(i(i + k)) = (1/k)(1/i − 1/(i + k))`, and the cancelling still happens, with `k` terms left over at each end.
- **Factorials.** `i · i! = (i + 1)! − i!`, so `Σ i · i! = (n + 1)! − 1`.
- **Products of consecutive numbers.** `i(i + 1) = [i(i + 1)(i + 2) − (i − 1)i(i + 1)] / 3`, so the sum of `i(i + 1)` is `n(n + 1)(n + 2)/3`.
- **Ratios.** `1 + 1/i = (i + 1)/i`, so the product of `(1 + 1/i)` for `i = 1..n` is `n + 1`.
- **Working backwards.** Try guesses for `g` of the same kind as the term, and check `g(i + 1) − g(i)`.

### The precise version

Exact arithmetic with fractions is needed to see the cancellation without rounding. A small fraction type keeps a numerator and a denominator in lowest terms:

{{code: MTH-03/telescope.cpp region=fraction}}

With it, you can add up the 20 terms of `1/(i(i + 1))` and see `20/21` come out exactly. The trace table does this for several `n`.

A telescoping sum over a list is the sum of neighbour differences:

{{code: MTH-03/telescope.cpp region=adjacent-differences}}

Whatever the list holds, the result is `a.back() − a.front()`. If the list is sorted, the differences are the gaps between neighbours, all non-negative, so the gaps add up to `max − min`.

Prefix sums are the same idea in disguise. Let `P[i]` be the sum of the first `i` elements. Then `a[i] = P[i + 1] − P[i]`, and adding up a range collapses:

{{code: MTH-03/telescope.cpp region=range-from-prefix}}

`a[l] + … + a[r] = P[r + 1] − P[l]`. Building `P` takes `n` steps. After that, every range costs one subtraction.

For the factorial identity:

{{code: MTH-03/telescope.cpp region=factorial-sum}}

The loop adds `i · i!` for each `i`, and the program checks that the total equals `(n + 1)! − 1` for every `n` up to 15.

{{trace: MTH-03/telescope.trace.md}}

The trace shows the sum `1/(1·2) + … + 1/(n(n + 1))` equals `n/(n + 1)` for six values of `n`; the product of `(1 + 1/i)` equals `n + 1`; the factorial sum equals `(n + 1)! − 1`, for example 719 for `n = 5`; and the neighbour differences of `7 2 9 4 4 10` add up to 3, which is `10 − 7`. The last table checks range sums against prefix differences.

### Example 1 · A sum of fractions

Find `S = 1/(2·3) + 1/(3·4) + … + 1/(49·50)`. Each term is `1/i − 1/(i + 1)` for `i` from 2 to 49. So `S = 1/2 − 1/50 = 24/50 = 12/25`.

Notice what changed from the opening: the sum starts at `i = 2`, so the surviving first value is `1/2`, not 1. Always read the first and last index carefully. A quick test: write the first two and last two brackets, and see which terms survive.

With a gap: `1/(1·3) + 1/(2·4) + 1/(3·5) + … + 1/(n(n + 2))`. Each term is `(1/2)(1/i − 1/(i + 2))`. The terms `1/3, …, 1/n` cancel against later terms, but `1/1` and `1/2` at the start and `1/(n + 1)` and `1/(n + 2)` at the end survive: `S = (1/2)(1 + 1/2 − 1/(n + 1) − 1/(n + 2))`. For `n = 2` that gives `(1/2)(1.5 − 1/3 − 1/4) = (1/2)(11/12) = 11/24`, and directly `1/3 + 1/8 = 11/24` ✓.

### Example 2 · Factorials and products

`1·1! + 2·2! + 3·3! + 4·4!`: using `i · i! = (i + 1)! − i!`, the sum is `5! − 1! = 119`. Direct: `1 + 4 + 18 + 96 = 119` ✓. The program prints the sums `1, 5, 23, 119, 719` for `n = 1 … 5`, each one less than a factorial.

The sum of `i(i + 1)` for `i = 1 … n` telescopes through the function `g(i) = (i − 1)i(i + 1)/3`. Check: `g(i + 1) − g(i) = [i(i + 1)(i + 2) − (i − 1)i(i + 1)]/3 = i(i + 1) · 3/3 = i(i + 1)` ✓. So the sum is `g(n + 1) − g(1) = n(n + 1)(n + 2)/3 − 0`. The program verifies this for every `n` up to 300.

This is how to find a formula for a sum of consecutive products. The same idea works for the sum of `i(i + 1)(i + 2)`: look for a `g` with four consecutive factors. Finding it is the third drill below.

For a product: `(1 + 1/1)(1 + 1/2)(1 + 1/3)…(1 + 1/n) = (2/1)(3/2)(4/3)…((n + 1)/n) = n + 1`. The trace confirms it for `n = 1, 2, 3, 5, 10`.

### Example 3 · Net change and range sums

A hiker walks along a trail and writes down the altitude at each of six marks: `7, 2, 9, 4, 4, 10`. The sum of the changes between neighbouring marks, `(2 − 7) + (9 − 2) + (4 − 9) + (4 − 4) + (10 − 4)`, is `−5 + 7 − 5 + 0 + 6 = 3`, which is `10 − 7`: the **net** change. The climbing and the descending cancel inside.

Sorted, the same numbers `2, 4, 4, 7, 9, 10` have neighbour gaps `2, 0, 3, 2, 1`, which add up to `8 = max − min`. So in a sorted list, the sum of all gaps between neighbours is the range of the list. This helps when a problem asks for the total of gaps: the answer needs no loop.

Range sums are the third case. Given `P`, the sum of `a[1..3]` is `P[4] − P[1]`. The prefix table has `n + 1` entries, and every query costs one subtraction. The trace table shows four ranges; for `l = 1, r = 3` the sum is 15.

The warning is that the **absolute** differences do not telescope. The sum of `|a[i + 1] − a[i]|` is the total distance walked, which can be much larger than `|a[last] − a[first]|`. Only signed differences cancel.

> [!why]
> **Why the middle cancels.** In `Σ [g(i + 1) − g(i)]` over `i = p … q`, the value `g(j)` appears twice for each `j` strictly between `p` and `q + 1`. It appears as `+g(j)` in the term for `i = j − 1`, and as `−g(j)` in the term for `i = j`. So these pairs add to zero. The values `g(p)` and `g(q + 1)` appear only once each, so they stay. A proof by induction says the same: removing the last term leaves a shorter sum with the same pattern.

### What it costs

| Task | By loop | By telescoping |
|---|---|---|
| `Σ 1/(i(i + 1))` for `i ≤ n` | `n` steps | one subtraction |
| `Σ i · i!` for `i ≤ n` | `n` steps | one factorial |
| the sum of neighbour differences | `n` steps | `a.back() − a.front()` |
| `q` range sums | `q · n` steps | `n` to build, then `q` |
| `q` range sums, when the array changes | per change `n` | needs a tree structure (later) |

Telescoping turns a linear loop into constant work, but the real gain is often in precision. Adding a million fractions in floating point accumulates rounding errors, whereas `1 − 1/(n + 1)` is a single, exact operation.

### Where the picture breaks

- **Not every sum is a telescope.** `Σ 1/i²` has no tube structure, and its closed form is different.
- **Tubes join end to end.** The terms must use consecutive values `g(i)`, `g(i + 1)`. A term such as `g(i + 2) − g(i)` cancels only half, in steps of 2.
- **A telescope has a first tube.** The sum might start where the formula for `g` is unknown or undefined, so the first value must be computed by hand.
- **Rounding hides the cancellation.** With floating-point fractions, the middle terms do not cancel exactly. Exact fractions or integers show the collapse.
- **Differences of absolute values.** The picture adds signed changes. Distances along a path do not cancel.

### Common mistakes

> [!watch]
> **Getting the surviving terms wrong.** Symptom: an answer off by one fraction. Cause: the first and last index were not checked. Fix: write the first two and the last two terms and see which values stay uncancelled.

> [!watch]
> **Forgetting the factor in a gap** `k` **partial fraction.** Symptom: a result `k` times too large. Cause: `1/(i(i + k)) = (1/k)(1/i − 1/(i + k))`. Fix: check with the smallest case.

> [!watch]
> **Using floating point and expecting exact cancellation.** Symptom: results like `0.9900990099` instead of `100/101`. Cause: rounding in each term. Fix: keep numerator and denominator as integers, or use the formula.

> [!watch]
> **Telescoping absolute differences.** Symptom: a total distance computed as `|last − first|`. Cause: absolute values do not cancel. Fix: sum the absolute values in a loop, or sort first when the problem allows.

> [!watch]
> **Off-by-one in a prefix range.** Symptom: sums that include or exclude one element too many. Cause: mixing `P[r]` and `P[r + 1]`. Fix: define `P[i]` as the sum of the first `i` elements and use `P[r + 1] − P[l]`.

> [!watch]
> **Assuming a product of fractions telescopes without checking the ratio form.** Symptom: wrong product. Cause: factors like `(i + 1)/i` telescope, but `(i + 1)/(i + 2)` leaves two survivors at each end. Fix: write the first few factors in full.

> [!watch] **Taking the prefix differences of an array that changes.** Symptom: sums are right at first and wrong after an update. Cause: `P[r] − P[l]` telescopes only with the values from which `P` was built. Fix: rebuild `P` from the changed place on, or use a Fenwick tree if changes are frequent.


### Check yourself

**The cancellation leaves two ends** Expand the sum of 1/k − 1/(k+2) for k from 1 through 4. Do only the first and last fractions survive?

<details class="answer">
<summary>Show the reasoning</summary>

The positives are 1, 1/2, 1/3 and 1/4. The subtractions are 1/3, 1/4, 1/5 and 1/6. That leaves 1 + 1/2 − 1/5 − 1/6 = 17/15. The shift is two, so look for two unmatched terms at each end. A shift of one would leave just one at each end.

</details>

1. **Q1:** Find `1/(3·4) + 1/(4·5) + … + 1/(20·21)`.

<details class="answer">
<summary>Show answer</summary>

Each term is `1/i − 1/(i + 1)` for `i = 3 … 20`. The sum is `1/3 − 1/21 = 7/21 − 1/21 = 6/21 = 2/7`.

</details>

2. **Q2:** Find `1·1! + 2·2! + … + 6·6!`.

<details class="answer">
<summary>Show answer</summary>

It equals `7! − 1 = 5040 − 1 = 5039`.

</details>

3. **Q3:** What is `(1 − 1/2)(1 − 1/3)(1 − 1/4)…(1 − 1/n)`?

<details class="answer">
<summary>Show answer</summary>

Each factor is `(i − 1)/i` for `i = 2 … n`. The product is `(1/2)(2/3)(3/4)…((n − 1)/n) = 1/n`.

</details>

4. **Q4:** A list has the values 5, 9, 3, 8. What is the sum of the neighbour differences `a[i + 1] − a[i]`, and what is the sum of their absolute values?

<details class="answer">
<summary>Show answer</summary>

The differences are 4, −6, 5, and they add to 3, which is `8 − 5`. The absolute values are 4, 6, 5, which add to 15.

</details>

5. **Q5:** Using `P`, how do you get `a[2] + a[3] + a[4]` for a 0-indexed array?

<details class="answer">
<summary>Show answer</summary>

With `P[i]` the sum of the first `i` elements, the range sum is `P[5] − P[2]`, that is `P[r + 1] − P[l]` with `l = 2`, `r = 4`.

</details>

### Variants and extensions

- **Telescoping products.** Ratios such as `(i + 1)/i` collapse to `(n + 1)/1`.
- **Gap** `k`. Terms of the form `g(i + k) − g(i)` leave `k` survivors at each end.
- **Differences of differences.** A second difference telescopes twice, which is how sums of arithmetic progressions arise.
- **Potential functions.** The amortised analysis of an algorithm often assigns a potential `Φ`, and the cost of each operation plus `Φ_after − Φ_before` telescopes over the run.
- **Net flow.** On a path or a cycle, the sum of signed changes is the difference between the end points, or zero on a cycle.
- **Difference arrays.** The inverse of a prefix sum is the difference array. Adding `+x` at a start and `−x` after an end telescopes back into a range update.

### What to practise next

- **Drill 1:** by hand, find the sum of `1/(5·6) + … + 1/(30·31)` and verify with exact fractions in code.
- **Drill 2:** write `rangeSum` and test it against a loop on 500 random arrays and random ranges ([[CON-03.07]]).
- **Drill 3:** find a closed form for the sum of `i(i + 1)(i + 2)` for `i = 1 … n` by guessing `g(i)`, and check it against a loop for `n ≤ 300`.

### Quick recap

- A sum telescopes when each term is `g(i + 1) − g(i)`. Then it equals `g(last + 1) − g(first)`.
- Common sources: partial fractions, `i · i! = (i + 1)! − i!`, differences of products of consecutive numbers.
- A product telescopes when each factor is `g(i + 1)/g(i)`.
- The sum of neighbour differences in any list is last minus first, and in a sorted list it is max minus min.
- A range sum is `P[r + 1] − P[l]`, a telescoped difference of two prefix sums.
- Absolute differences do not telescope, and floating point hides the cancellation.
