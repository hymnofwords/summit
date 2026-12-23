---
id: ADH-13.04
title: "Ternary and golden-section search by queries"
level: L8
hard: true
prereqs: [ADH-13.03]
cues: ["ternary and golden-section search by queries", "golden-section search", "unimodal real function", "minimise a convex function by queries", "nested ternary search", "flat plateau", "precision of queries", "smallest enclosing circle by search"]
---

> [!story] The depot on the long road
> Towns lie along a 1,000 km road. A depot somewhere on the road must serve them, and a courier company will tell you the total weekly cost of any position you name. You need the lowest cost to six decimal places, with about 60 questions.

A binary search needs a sign: "left or right?". The company gives only a cost. One cost says nothing about direction. Two costs do.

[[ADH-09.02]] used two probes to find a peak among whole-number positions, and Fibonacci spacing to reuse one. This lesson moves to **real** positions, where the spacing that reuses probes is the golden ratio. It also shows how far it goes in two dimensions, and where it silently fails.

### The picture: focusing a microscope

> [!picture] Sharpest setting on a knob
> Blur falls as you turn the focus knob, reaches its smallest value, then rises. You compare two knob positions. The blurrier one marks a side you can discard.
>
> | At the microscope | In the program |
> |---|---|
> | the knob | the position `x` |
> | blur | the value `f(x)` |
> | one sharpest setting | a single minimum |
> | two settings tried | probes `a < b` |
> | `f(a) <= f(b)` | the minimum lies in `[lo, b]` |
> | discard the far side | set `hi = b` |

**Where the picture breaks.** A hand on a knob can feel how fast the blur changes. A query gives only the value at one point.

### The idea in plain words

Take two probes inside the interval. Drop the outer piece next to the worse one. Place the probes so that one survives into the next round at the right spot. Then each new round costs **one** question, not two.

### The second picture: two scales that fit one another

> [!picture] A ruler that shrinks into itself
> A ruler has two marks at 38% and 62%. Cut off the right end at the 62% mark. The 38% mark now sits at 62% of the shorter ruler. It is exactly where the next upper mark is wanted.
>
> | On the ruler | In the program |
> |---|---|
> | the two marks | probes `a` and `b` |
> | cutting at `b` | `hi = b` |
> | the old mark at 38% | the old probe `a` |
> | now at 62% of what is left | the new `b` |

**Where the picture breaks.** A ruler is exact. Floating-point probes drift, by a tiny amount that does not matter here.

![Step one shows probes a and b on the interval. Step two shows the interval cut at b, with the old a as the new b.](img/04.svg)

The ratio that makes this work solves `r² = 1 - r`, so `r = 0.618…`. The upper probe sits at `lo + r·(hi - lo)`. After cutting at `b`, the old `a` sits at `lo + (1 - r)·(hi - lo)`, which is `lo + r²` of the old width, hence `r` of the new width.

### A tiny example by hand

The towns are at 10, 62 and 71 with weights 1, 3 and 2. Predict which side is cut after the first two questions.

{{trace: ADH-13/golden.trace.md}}

The first two questions give costs 165.21 and 70.79. The higher cost is on the left, so the left piece up to the first probe is thrown away. The exact minimum of this cost is at 62, and after seven questions the best point seen is 61.80.

> [!pause] Question 3 was at 76.39 and cost 120.36. Which end of the interval moves?
> <details class="answer">
> <summary>Compare with the old probe at 61.80</summary>
>
> 61.80 costs 70.79, which is lower than 120.36. The interval keeps `[38.2, 76.39]`, so `hi` becomes 76.39.
>
> </details>

### The precise version

For a function that strictly decreases then strictly increases on `[lo, hi]`:

1. `r = (√5 - 1)/2`, `a = hi - r·w`, `b = lo + r·w`, with `w = hi - lo`.
2. If `f(a) ≤ f(b)`, set `hi = b`, `b = a`, and compute a new `a`.
3. Otherwise set `lo = a`, `a = b`, and compute a new `b`.
4. Repeat for a fixed number of steps.

{{code: ADH-13/golden.hpp region=golden}}

{{code: ADH-13/golden.teach.cpp region=solve}}

### Why it works

> [!why] One sentence
> When `f(a) ≤ f(b)` the minimum cannot be to the right of `b`, so cutting there keeps it.

**Proof.** Suppose `f(a) ≤ f(b)` and the minimum `m` is greater than `b`. Then `a < b < m`. On the falling side, `f(a) > f(b)`, which contradicts the assumption. So `m ≤ b`, and `[lo, b]` keeps the minimum. The other case is the mirror image. Each step multiplies the width by `r`, so after `k` steps it is `w·r^k`.

**Fixed step count.** A `while (hi - lo > eps)` loop can spin forever when `eps` is below the spacing of doubles near `10^9`. A fixed count always ends, and you can price it.

**Questions.** With `k` probes the width is `w·r^(k-1)`. To reach width `e` you need `w·r^(k-1) ≤ e`. The trace gives the counts. Ternary search keeps 2/3 of the width and spends two questions per step, about twice as many as golden section.

### Example problem E1: the depot

> **Problem (interactive).** `n` towns with weights, positions in `[0, 10^6]`. `? x` returns the total weighted distance. Print the minimum cost with relative error `10^-6`, using at most 62 questions.

The total weighted distance is a sum of V shapes, so it is **convex**: it falls and then rises. It may have a flat bottom, and that is harmless, because every point on it is optimal. Golden section with 60 steps spends 62 questions and narrows the width to `10^6 · 0.618^60`, far below the required error.

Because the answer asked for is the **value**, a flat bottom causes no doubt. If the answer were the position, many positions would be correct.

### Example problem E2: a beacon for buoys

> **Problem (interactive).** Up to 10 hidden buoys in a square of half-width 1000. `? x y` returns the squared distance to the farthest buoy. Print the smallest value any point can achieve.

For a fixed `x`, the value as a function of `y` is the largest of several parabolas, so it is convex. The function `g(x) = min over y of f(x, y)` is also convex. So search over `x`, and at each probe search over `y`.

{{code: ADH-13/circle.teach.cpp region=solve}}

This costs `47 × 47` questions, about 2,200. Each inner search must be accurate enough for the outer comparison to be right. The test compared the result with an exact answer found by trying every circle through one, two or three buoys, to a relative error of `10^-5`.

**Why is g convex?** Take two `x` values, their best `y` values, and any point between. The function at the midpoint of the two pairs is at most the average of the two values, because `f` is convex in both variables together. The inner minimum can only be lower still.

This needs `f` convex in **both variables together**. Convex in `x` alone and in `y` alone is not enough.

> [!pause] How many questions would the nested search need with 30 steps each?
> <details class="answer">
> <summary>(30 + 2) squared</summary>
>
> `32 × 32 = 1024`.
>
> </details>

### What it costs

Golden section: `steps + 2` questions, `O(1)` memory. Nested: the product of the two counts. Check the limit before nesting: three dimensions would need about `100,000`.

### Example problem E3: the shelf that breaks it

The function falls, stays level at 80, falls again to 40 and then rises. It is not strictly unimodal. The two probes can both land on the level stretch. Equal values tell you nothing, yet the code must cut somewhere.

The last line of the trace above reports a run on it: the search stops at `x = 20` with value 80, while the minimum is 40 at 90. No choice of the tie rule saves every such function.

### Which accuracy did the statement ask for?

Near a smooth minimum the curve is almost flat. If `f(x) = (x - 3)^2 + 5`, then a position error of `0.001` changes the value by only `0.000001`. So value accuracy is cheap and position accuracy is expensive. A double holds about 16 digits. A value near 5 cannot show a change much below `10^-15`. That limits the position to about `10^-7`, however many steps you run.

If the statement wants the **position** with high accuracy, comparing values is the wrong tool. Look for a reply that changes sign at the minimum, such as a slope, and use binary search on it. A V-shaped function like the depot cost does not have this problem, because it keeps a clear slope near its minimum.

For whole-number positions, stop the loop while a few candidates remain, then ask each of them. A loop that shrinks until `lo = hi` with rounded probes can stall on a range of three.

> [!pause] You need the minimum value within `10^-6` and the curve has curvature about 2
> How accurate must the position be?
> <details class="answer">
> <summary>Square root</summary>
>
> About `10^-3`, since the error in value is the error in position squared.
>
> </details>

### Where the picture breaks

> [!picture] Limits of the knob
> | The story suggests | What is true |
> |---|---|
> | blur always changes | a level stretch can trap both probes |
> | there is one sharp setting | several minima give a local one only |
> | any reading is exact | a noisy or rounded value can turn the wrong side |

**Rounded replies.** If the judge prints 6 decimals, two points closer than about `10^-3` near a curved bottom may print the same value. Ask for a tolerance the output can support.

### Mistakes and misconceptions

> [!watch] Searching a function with a flat stretch away from the minimum
> The shelf case returns 80 instead of 40. Check that the function is strictly monotone on each side, or convex.

> [!watch] Searching a maximum with the code for a minimum
> For a hill with its top at 60 the search keeps the **lower** side each time and ends at 0 or 100. Turn the comparison round, or search the minimum of `-f`. One test with a known top shows the mistake.

> [!watch] Looping until `hi - lo < eps` with a tiny `eps`
> Near `10^9`, neighbouring doubles are about `10^-7` apart. An `eps` of `10^-9` never triggers. Fix the step count.

> [!watch] Computing both probes again in each step
> With 40 allowed questions, two per step give 20 steps, which shrink the interval by `(2/3)^20`, about 1/3300. With one per step the golden section makes 39 steps, and the factor is about 10^-8. Carry the surviving value over.

> [!watch] Using the ratio 2/3 and still reusing a probe
> On 0 to 90 the probes stand at 30 and 60. After cutting the right part, the new ones should stand at 20 and 40, but the old one is at 30. Only for `r² = 1 − r` does it land in the right place.

> [!watch] Searching inside a search without convexity
> For fixed `x`, `f(x, y)` has a single valley in `y`, and the same the other way round. Still the function "best value for `x`" can have two valleys, and the outer search picks the wrong one. The function must be convex in both **together**.

> [!watch] Printing the position with 6 decimals and asking again
> Ask with enough decimals. A probe rounded to 0 decimals makes the interval useless below width 1.

### Check yourself

**1.** `f(a) < f(b)` with `a < b`. Which piece may be discarded?

<details class="answer">
<summary>The worse end</summary>

Everything right of `b`.

</details>

**2.** What is `r²` to three decimals?

<details class="answer">
<summary>One minus r</summary>

`0.382`.

</details>

**3.** True or false: ternary search uses fewer questions than golden section.

<details class="answer">
<summary>Compare per-question shrinkage</summary>

False. Per question, ternary search keeps the factor `√(2/3) ≈ 0.816` of the range, because each round costs two questions. Golden section reuses one and keeps 0.618.

</details>

**4.** Which shape, `|x - 3|` or `min(|x-3|, 1)`, is safe to search?

<details class="answer">
<summary>Look for flat shelves</summary>

`|x - 3|`, because it rises strictly on both sides. The capped one has the same value 1 everywhere far from 3, so two equal answers there say nothing about the direction.

</details>

**5.** What changes for whole-number positions?

<details class="answer">
<summary>Spacing</summary>

Use Fibonacci spacing from [[ADH-09.02]], or binary search on `f(m) < f(m+1)`.

</details>

**6.** A problem asks for the best angle on a circle. Why may search fail?

<details class="answer">
<summary>Circular data</summary>

The values may have several dips, and there is no end to cut. Sample coarsely first.

</details>

**7.** Why does a convex function with a flat bottom still work?

<details class="answer">
<summary>Equal values then mean both are optimal or the bottom is between</summary>

Probes with equal values on a convex function either both lie on the bottom or sit on opposite sides of it, so either cut keeps a minimum.

</details>

### Variants and extensions

Change one thing: the reply is only a comparison, "is `f(a)` less than `f(b)`?". The method needs nothing more, since it only ever compares. A noisy comparison needs repetition or the weights of [[ADH-13.01]].

### Quick recap

- Two probes pick a side; golden spacing reuses one.
- Fixed step count, never an endless tolerance loop.
- Strictly unimodal or convex only.
- Nested search needs joint convexity and squares the cost.
