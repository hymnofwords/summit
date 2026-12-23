---
id: DS-17.03
title: "2D segment trees and BIT of BITs"
level: L7
hard: true
prereqs: [DS-17.02]
cues: ["2D Fenwick tree", "BIT of BITs", "rectangle sum with point updates", "rectangle add rectangle sum", "offline compressed 2D tree"]
---

> [!story] The delivery map
> A courier firm splits a city into a grid. Parcels are dropped at cells, and dispatch asks "how many parcels are waiting in this rectangle?" all day.

[[DS-10.08]] built a segment tree of segment trees for rectangle **minimum**. Sums are easier, because you can subtract. Three questions remain. What if the grid is small and dense? What if the coordinates are up to 10^9 but the points are known? What if whole rectangles are updated at once?

Scanning a 2,000 by 2,000 grid costs 4·10^6 steps per question. With 10^5 questions that is 4·10^11.

### The picture: two nested filing systems

> [!picture] Cabinets inside cabinets
> A library files by author. Inside each author's drawer, it files by year in a second set of drawers. To count books by authors A to C printed between two years, you open a few author drawers, and in each you open a few year drawers.
>
> | In the library | In the program |
> |---|---|
> | an author drawer | an outer Fenwick cell, a block of rows |
> | the year drawers inside it | that cell's inner Fenwick tree |
> | a few drawers by author | `i -= i & -i` |
> | a few by year | `j -= j & -j` |
> | adding a book | climbing both with `+= i & -i` |

**Where the picture breaks.** A library shelf holds each book once. Here one point is counted in about `log n × log m` cells.

### The idea in plain words

A Fenwick tree ([[DS-07.02]]) answers prefix sums by adding a few blocks. Put a Fenwick tree inside every block of an outer Fenwick tree. A rectangle then comes from four corner prefixes, each costing one short loop inside another.

### A dense grid

The update climbs the rows, and for each row block climbs the columns. A prefix query walks down the same way. A rectangle is four prefixes, added and subtracted as in 2D prefix sums.

{{code: DS-17/twod.hpp region=dense}}

`prefix(r, c)` means rows `[0, r)` and columns `[0, c)`. The half-open corner removes `-1` cases. The array is flat, with `m + 1` slots per row.

> [!pause] First sub-idea
> Which four prefixes give rows 2 to 4 and columns 1 to 3?
>
> <details class="answer">
> <summary>Big minus two, plus the corner</summary>
>
> `prefix(5,4) - prefix(2,4) - prefix(5,1) + prefix(2,1)`.
>
> </details>

### When coordinates are huge

A sparse tree of sparse trees works online, but each point update creates about `31 × 31` nodes. That is too much memory for large tests. If every point is known before the queries start, do this instead:

1. Collect the distinct `x` values and number them.
2. For each outer Fenwick cell, collect the `y` values of the points that will climb through it.
3. Sort and deduplicate each list. That cell gets an inner Fenwick tree with one slot per value.

The inner trees together hold at most `k log k` slots for `k` points. A query binary searches in each list.

![An outer Fenwick tree whose cells hold sorted lists of y values.](img/03.svg)

{{code: DS-17/twod.hpp region=offline}}

### The second picture: sign-up sheets

> [!picture] Sign-up sheets per floor group
> A block has floors. Each group of floors keeps a sheet listing only the flat numbers that ever have residents in that group. A count looks up positions on a few sheets.
>
> | In the block | In the structure |
> |---|---|
> | a group of floors | outer cell `i` |
> | the flats listed on its sheet | `ys[i]` |
> | the tally beside each name | `t[i][j]` |
> | finding a name by halving | `lower_bound` |

**Where the picture breaks.** Sheets cannot gain a new name later. A point not in the list has nowhere to go, so the method is offline.

### A worked example by hand

Four points will be used: (10, 70), (30, 20), (30, 90), (80, 50), with weights 4, 1, 2 and 8.

{{trace: DS-17/03.trace.md}}

Outer cell 2 covers both of the smallest `x` values, so it lists three `y` values. Cell 3 covers only `x = 80`. The first question, `x <= 30` and `y <= 70`, sees weights 4 and 1.

> [!pause] Second sub-idea
> Why does `below` use `upper_bound`, while `add` uses `lower_bound`?
>
> <details class="answer">
> <summary>At most versus at exactly</summary>
>
> A query wants everything up to and including `x`, so it counts values `<= x`. An update wants the slot of the exact value.
>
> </details>

### Why it works

> [!why] One sentence
> Every point sits in every block that a prefix query could use for it, and each query adds disjoint blocks.

**Outer level.** The outer cells visited by a query for the first `i` ranks cover ranks 1 to `i` exactly once. This is the Fenwick property.

**Inner level.** Inside an outer cell, the inner tree is an ordinary Fenwick tree over that cell's sorted `y` values. Its prefix up to the last value `<= y` sums exactly the points of the block with `y' <= y`.

**Together.** Every point with `x' <= x` and `y' <= y` is in exactly one visited outer block. Inside it, it is counted once.

**Updates.** A point `(x, y)` lies in each outer block on the update path of its rank. Its `y` was placed in that block's list during construction, so the slot exists.

The four-corner formula subtracts the strips left and below, then adds back the corner that was removed twice. It needs a sum that can be undone. Minima cannot, which is why [[DS-10.08]] used a tree that only combines.

### What it costs

Dense: `O(log n log m)` per operation and `O(nm)` memory. A 2,000 by 2,000 grid of 64-bit numbers takes about 32 MB. A 5,000 by 5,000 grid takes 200 MB.

Offline: `O(log² k)` per operation and `O(k log k)` memory. Construction sorts lists of total size `O(k log k)`.

Laaksonen's two-dimensional segment tree answers queries in `O(log² n)` and uses `O(n²)` memory for a square grid [[book:GCP:283|(pp. 275–276)]]. The Fenwick version needs less code and a quarter of the space.

### Rectangle add with rectangle sum

One dimension has a trick: two Fenwick trees give range add with range sum ([[DS-07.02]]). Two dimensions need four.

Add `v` to every cell with row `>= r` and column `>= c`. A prefix of rows `< R` and columns `< C` then gains `v × (R - r) × (C - c)` when `r < R` and `c < C`. Expand it:

`v·R·C - v·r·C - v·c·R + v·r·c`

Each term is a sum over corners of one quantity: `v`, `v·r`, `v·c` and `v·r·c`. So keep one Fenwick tree for each. A rectangle add is four corner adds with alternating signs.

{{code: DS-17/twod.hpp region=rect}}

The corner arithmetic reaches `v × n × m`. Check that it fits in 64 bits.

### Example problem E1: the noisy sensors

**Statement.** `k` sensors lie at points with huge coordinates, all listed at the start. Messages change one sensor's reading. Questions ask the total reading in a rectangle.

**First thought.** A dense grid is impossible at 10^9. A sparse 2D tree would create nodes by the hundred.

**Key observation.** All positions are fixed in advance. Only readings change.

**Solution.** Build `OfflineBit2` from the positions. A change from `old` to `new` is `add(x, y, new - old)`. Each question is one `sum`. If the points arrived online you would need a different plan.

### A second example: counting points added so far

Events insert a point or ask for points in a rectangle. Read all events first, take the inserted points as the known set, then replay. The queries need no preparation. This is the same job as the sweep in [[DS-10.06]], except that the sweep answers only when points are never removed and time is one of the axes.

### A third example: painting fields

A farm adds fertiliser over rectangles and asks for the total in a rectangle. That is `RectBit2`, `O(log n log m)` per operation. With minimum instead of sum, this trick fails: there is no formula to separate a corner's effect.

### One question, checked by hand

Take the four points again: (10, 70), (30, 20), (30, 90), (80, 50), with weights 4, 1, 2 and 8. What lies in x from 30 to 80 and y from 50 to 90?

Four corner sums answer it. Everything up to (80, 90) is 15. Take away what lies left of 30, which is 4, and what lies below 50, which is 1. The corner in both was removed twice, so add it back: it is 0. The result is 10. And the points inside are (30, 90) and (80, 50), with 2 + 8. ✓

### Where the picture breaks

- **Order matters.** The outer level is rows or `x`, the inner is columns or `y`. Swapping them in one place breaks everything.
- **Nothing is free to add later** in the offline version.
- **Range update in 2D segment trees** is not a simple lazy tag. A tag on an outer node cannot be pushed into inner trees cheaply.

### Mistakes and misconceptions

> [!watch] Wrong sign on the corner prefix
> On a 2 × 2 grid with one in cell (0,0), ask for cell (1,1). The right answer is 0, the wrong sign gives -2.

> [!watch] Using the wrong stride in a flat array
> A 3 × 1 grid indexed with `n + 1` per row runs past the end. The checked build crashes.

> [!watch] `lower_bound` in the query
> A point at x = 5 with value 3 is missed by the query from 0 to 5. It prints 0 instead of 3.

> [!watch] Forgetting the minus one
> The left strip must be `below(x1 - 1, ...)`. Using `x1` removes the points on the left edge: a query starting exactly at the point prints 0, not 3.

> [!watch] Skipping the sort of the inner lists
> `unique` then removes only adjacent repeats, and binary search fails. The checked build stops with an error.

> [!watch] A missing row weight
> In `b.add(r, col, v)` instead of `v * r`, the rectangle query on a 3-row grid prints 18 instead of 9.

> [!watch] Closing the rectangle at the wrong corner
> The fourth corner is `(r2 + 1, c2 + 1)`. Using `(r2, c2)` gives 6 where 2 is right.

### Check yourself

**1. Compute.** How many inner updates, at most, for one point in a dense 1,000 × 1,000 grid?

<details class="answer">
<summary>Product of two logarithms</summary>

At most about `10 × 10 = 100`: ten outer cells, each with ten inner ones.

</details>

**2. True or false.** The offline structure can insert a brand new point.

<details class="answer">
<summary>Fixed lists</summary>

False. The sorted lists and tree sizes are fixed at construction.

</details>

**3. Predict.** Two inserted points share the same `(x, y)`. What happens?

<details class="answer">
<summary>One slot</summary>

They share one slot after deduplication, and their weights add.

</details>

**4. Which structure?** A 500 × 500 grid, point changes, rectangle maximum.

<details class="answer">
<summary>No subtraction</summary>

A segment tree of segment trees ([[DS-10.08]]). A maximum cannot be undone by subtraction.

</details>

**5. Find the bug.** `for (int i = r; i > 0; i -= i & -i)` in `add`.

<details class="answer">
<summary>Updates climb</summary>

Updates use `i += i & -i` up to `n`. Going down is for queries.

</details>

**6. What changes if** the grid is 1 × 10^6?

<details class="answer">
<summary>Only one dimension</summary>

Use an ordinary Fenwick tree. A dense 2D structure would waste effort.

</details>

**7. Explain it back.** Why does the offline version only need `k log k` slots?

<details class="answer">
<summary>Each point, a few cells</summary>

Each point enters at most about `log k` outer cells, and takes at most one slot in each.

</details>

**Change one thing.** Add an operation that removes a point. In the offline structure it is `add` with the negated weight. Check that a removed point and a later re-insert leave the sums right.

### Book shelf for this lesson

[[book:GCP:283|GCP §15.2.4 (pp. 275–276)]] describes a two-dimensional segment tree with point updates. [[book:CPH:273|CPH (p. 263)]] gives the same idea briefly. The offline compressed Fenwick version and the four-tree rectangle update are extensions, checked here by brute force.
