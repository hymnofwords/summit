---
id: GEO-02.02
title: "Closest pair (sweep, divide and conquer, randomised)"
level: L6
hard: false
prereqs: [GEO-02.01]
cues: ["closest pair of points", "minimum distance between points", "sweep with a set", "divide and conquer strip", "randomised grid"]
---

> [!story] The air traffic screen
> A controller watches hundreds of aircraft on a screen and must know which two are nearest to each other, right now.
>
> Measuring every pair means tens of thousands of measurements. The controller instead scans from left to right and remembers only the aircraft close enough, horizontally, to beat the best distance found so far. Everything farther behind is no longer worth a glance.

Given `n` points, find the smallest distance between two of them. Checking all pairs is `O(n^2)`. Three standard methods do much better, and all rest on one fact: once the best distance is `d`, only points within `d` of each other can improve it, and **few points can be packed into a small box if they are all at least** `d` **apart**.

### The picture: a moving strip

> [!picture] Forget what is too far behind
> The strip holds only points whose horizontal gap to the newest is at most d.
>
> | On the screen | In the program |
> |---|---|
> | an aircraft | a point |
> | the scan line | the current point in x order |
> | the remembered ones | a set ordered by y |
> | the best separation | `best`, a squared distance |
> | dropping one from memory | erasing from the set |

![Look only at remembered points whose height is within d.](img/closest.svg)

### The idea in plain words

Process points by increasing `x`. Keep a set, ordered by `y`, of the earlier points whose `x` is within the current best distance. For the new point, look only at set entries whose `y` is within that distance. Because the remembered points are pairwise far apart, only a handful fall in that window.

Work with **squared distances**, which are integers. A square root is used only to decide how wide the window is, and it is rounded up, so the window is never too narrow.

### A tiny example by hand

Points `(0,0)`, `(3,4)`, `(4,0)`, `(5,1)` in order of `x`.

> [!pause] Before the table: predict
> When `(5,1)` arrives and the best squared distance is 16, is `(0,0)` still needed?

> [!pause] Predict the neighbours
> How many remembered points can lie in a box of width `d` and height `2d` if they are pairwise at least `d` apart?

<details class="answer">
<summary>Then check</summary>

At most 6. Split the box into six squares of side `d/2` across and `2d/3` high; each has a diagonal shorter than `d`, so holds at most one point.

</details>

{{trace: GEO-02/closest.trace.md}}

No. It is 5 behind in `x`, more than the distance 4, so it is removed.

### The precise version

Sort the points by `(x, y)`. Keep `left`, the index of the oldest point still in the set. For each point compute `reach`, the rounded-up square root of `best`; erase points whose `x` is less than `x - reach`; then visit set entries with `y` from `y - reach` to `y + reach` and update `best`. Finally insert the point. If `best` becomes 0, stop at once: nothing can beat it.

The set stores `(y, x)` pairs. Exact duplicates would be merged by a set, which is why the zero case returns immediately.

{{code: GEO-02/closest.teach.cpp region=solve}}

Rules to remember:

1. **Compare squared distances** as 64-bit integers.
2. **Round the window up,** never down.
3. **Erase by the oldest index,** in sorted order.
4. **Return early on zero.**

### Why it works

**In one breath.** Any pair closer than the current best has both its horizontal and vertical gaps below it, so both tests only skip pairs that cannot help.

**In more detail.** Let `(p, q)` be a closest pair with `p` before `q` in the sorted order, and `d` its distance. When `q` is processed, `best` is at least `d²`, so `reach ≥ d`. The horizontal gap between `p` and `q` is at most `d`, so `p` has not been erased; the vertical gap is at most `d`, so the loop visits `p`. Therefore the pair is examined and `best` becomes `d²`. No pair smaller than `d` exists, so the answer is exact. For speed: the points in the set are pairwise at least `sqrt(best)` apart at the time they could matter, so the packing argument bounds the number visited per step by a constant. The bound is not affected by correctness, only by running time.

**Check on the tiny example.** For the tiny example the best goes infinite, 25, 16, 2. ✓

### What it costs

`O(n log n)`: sorting plus, for each point, a constant number of set operations. Memory `O(n)`.

With coordinates up to `10^9` a squared distance reaches `8·10^18`, just under the signed 64-bit limit of about `9.2·10^18`. Anything larger needs 128-bit arithmetic. The starting value `LLONG_MAX` makes `reach` about `3·10^9`, so that `x - reach` does not overflow.

### Example problem E1: nearest two

> **Problem.** Given `n ≥ 2` integer points, print the smallest squared distance.
>
> Limits: `n ≤ 40` in the tests; `2·10^5` in contests.
>
> Example: `(0,0)` and `(0,0)` give 0.

**Plan.** Sort by x, sweep with a set ordered by y.

**Testing.** Compared with all pairs on dense small grids, where ties and duplicates are common, and on large coordinates.

**Contest version.**

{{code: GEO-02/closest.contest.cpp region=snippet}}

### Divide and conquer

Sort by `x`, split in halves, solve each, and let `d` be the better result. A pair crossing the split has both points within `d` of the dividing line. Take those points in order of `y` and compare each with the few before it whose height differs by less than `d`.

{{code: GEO-02/divide.teach.cpp region=solve}}

The halves come back sorted by `y`, and `inplace_merge` joins them in linear time, so no extra sort is needed and the whole method is `O(n log n)`. One trap: read the middle `x` **before** recursing, because the recursion reorders the points by `y`.

### The randomised grid

Shuffle the points. Keep the current best `d` and a hash grid of cells of side `d`. Insert points one by one, comparing each with the points in the nine surrounding cells. When a new point improves `d`, rebuild the grid with the new side. Because the order is random, the chance that the `i`-th point improves the answer is at most `2/i`, so the expected rebuild cost is `Σ (2/i)·i = O(n)`. The method is expected linear time, but needs a good hash and is rarely worth it in contests.

### Which to use

The sweep is the shortest to type and has no recursion. Divide and conquer avoids the set and runs faster in practice. The grid wins only at very large `n`.

### Worked example: the strip in action

Points `(0,0)`, `(2,7)`, `(3,3)`, `(4,9)`, `(5,4)`. The second point gives best 53. The third: distance to `(0,0)` is 18 and to `(2,7)` is 17, so best is 17 and reach is 5. The fourth: `(4,9)` reaches `y` from 4 to 14, which contains `(2,7)` at distance 8: best 8, reach 3. The fifth, `(5,4)`: erase points with `x < 2`, that is `(0,0)`. Window `y` from 1 to 7 contains `(3,3)` at distance 5 and `(2,7)` at distance 18. The answer is 5.

### Variants of the same idea

The smallest perimeter of a triangle uses the same strip with width `d/2` and pairs of candidates. The closest pair between two colours uses the sweep with two sets, but the packing argument fails because points of the same colour may be arbitrarily dense; use a Voronoi style method or a k-d tree instead.

### Where the picture breaks

> [!picture] Where the screen differs
> Planes move; points here do not.
>
> | The picture says | What to remember |
> |---|---|
> | one look covers the screen | the points are processed in order |
> | distant planes are ignored by eye | the program erases them explicitly |
> | distances are read as numbers | keep them squared |
> | the strip is crowded | it cannot be, beyond a constant |

### Mistakes and misconceptions

> [!watch] Comparing distances as decimals
> Two pairs have the squared distances 10^18 and 10^18 + 1. As `double` both are the same, and the choice is chance. Keep the smallest squared distance as a whole number. Take the root only for the width of the strip.

> [!watch] Using the squared distance as the window
> `best` is 16, so the true distance is 4. If you search from `y - 16` to `y + 16`, the answer stays right, but the window is far too tall. With `best = 10^12` it contains every point, and the sweep is quadratic. Take the root first. Rounding it up is the safe habit, because the window then can never be too narrow.

> [!watch] Forgetting to erase points that lie too far left
> Points leave the set in the order in which they came: by `x`. If you advance the left index in another order, for instance along the set sorted by `y`, points stay that are 10^9 away. They cost time in every query. Keep the sorted array, and move one index through it.

> [!watch] Losing equal points in the set
> A `set` stores (5, 5) only once. If you insert all points first and compare afterwards, two equal points become one, and the distance 0 is never found. Query before you insert, and stop at once when the distance is 0.

> [!watch] Reading the middle too late
> The halves come back sorted by `y`. If you read `p[mid].x` only now, another point stands there, and the strip lies in the wrong place. Close pairs across the middle are missed. Note the `x` **before** the recursive calls.

> [!watch] Checking only the next point in `y` order
> Take (0,0), (5,1), (1,2), sorted by `y`. The neighbours have the squared distances 26 and 17. The closest pair is the first and the **third**, with 5. Compare with every point whose `y` lies within the window; it is only a handful.

> [!watch] Starting `best` at zero
> Then the window has width 0, no pair is ever examined, and the answer is 0 for every input. Start with the largest value of the type, or with the distance of the first two points.

### Check yourself

**1. Predict.** Closest squared distance of `(0,0), (10,0), (6,0)`.

<details class="answer">
<summary>Three pairs</summary>

16, between 6 and 10.

</details>

**2. True or false.** The sweep examines every pair closer than the final answer.

<details class="answer">
<summary>No such pair</summary>

True, emptily: there is none. It examines at least one pair at the final distance.

</details>

**3. Find the bug.** `reach = (ll)sqrtl(best)`

<details class="answer">
<summary>Rounding</summary>

`sqrt` returns 3.16 for 10, and the cast makes it 3. For whole-number points a closer partner still lies within 3, so here it works. With decimal coordinates a gap of 3.1 is missed. Rounding up is right in both cases.

</details>

**4. What changes if....** distance is Manhattan?

<details class="answer">
<summary>Metric</summary>

The window is still valid with reach equal to the best Manhattan distance.

</details>

**5. Compute by hand.** Squared distance from `(1,2)` to `(4,6)`.

<details class="answer">
<summary>Pythagoras</summary>

9 + 16 = 25.

</details>

**6. Explain it back.** Why can only a few points be in the window?

<details class="answer">
<summary>Packing</summary>

They are pairwise at least d apart, and only so many such points fit in a box of size d by 2d.

</details>

**7. Cost.** All pairs for `n = 2·10^5`?

<details class="answer">
<summary>Count</summary>

About 2·10^10 operations: too slow.

</details>

### Following the set step by step

It helps to say out loud what the set means: it holds the points already processed whose horizontal distance to the current point is at most `reach`, ordered so that neighbours in height are neighbours in the set. Two operations keep that meaning true. Before a query, points that have fallen too far behind are removed from the oldest end. After a query, the current point is added. Nothing else ever touches the set.

The removal loop is safe because the input is sorted by `x`: if the oldest remaining point is still within reach, every younger one is too, so the loop can stop at the first survivor. Since `best` only shrinks, `reach` only shrinks, and a point removed once would never have been wanted again.

### A degenerate input

All points on one vertical line is the case people forget. The strip then never drops anything, because every horizontal gap is zero. The method is still fast, because the window in `y` is narrow: the set is large, but the loop visits only the few entries within `reach` of the new height. A solution that scans the whole set instead becomes quadratic exactly here, so include this shape, with a large `n`, among your timing tests.

### Recovering the pair

The statement often asks which two points are closest, not only how far apart they are. Keep the two points alongside `best` and update them together. If original indices are needed, carry the index in the set entry as a third field. Ties are broken however the statement says; if it says nothing, any closest pair is accepted.

### Change one thing

Ask for the **farthest** pair instead. Predict. The strip idea collapses, because far pairs are not local. Take the convex hull and use rotating calipers.

### Variants and extensions

- **Divide and conquer.** Solve left and right, then compare only points near the middle line ([[SRC-10.01]]).
- **Grid with random order.** Cells with the side of the current best distance give linear expected time.
- **Smallest triangle perimeter.** The same division works. In the strip near the middle only a constant number of points can be close enough.
- **Nearest neighbours for many queries.** A k-d tree cuts off regions that are too far away ([[GEO-04.06]]).

### What to practise next

- Trace the sweep on six points.
- Code both methods and compare their speed.
- Continue with segment intersections.

### Quick recap

- Only near points matter.
- Set ordered by y.
- Squared integer distances.
- `O(n log n)`.
