---
id: DS-11.08
title: "Hilbert-curve order"
level: L6
hard: false
prereqs: [DS-11.07]
cues: ["Hilbert order", "space filling curve", "faster Mo", "no block size", "sort queries by curve position", "locality of points"]
---

> [!story] The snow plough
> A snow plough must visit houses scattered over a square town. Driving strip by strip works, but every strip is long and narrow.
>
> A cleverer driver finishes one quarter of the town completely before moving to the next, and inside each quarter does the same with its own quarters. The route never jumps far, because it lingers wherever it is.

A **Hilbert curve** is that route: a single line that passes through every cell of a square, finishing each quarter before leaving it. Sorting Mo's queries by their position along this curve gives a good visiting order with no block size to choose.

### The picture: a route that lingers

> [!picture] Quarter within quarter
> Points close along the curve are close in the square, so consecutive queries need few pointer moves.
>
> | In the town | In the program |
> |---|---|
> | a house | the point `(l, r)` |
> | the plough's route | the Hilbert curve |
> | how far along the route | `hilbert(l, r)` |
> | visiting houses in route order | sorting queries by that number |

![One unbroken line visiting all cells of an eight by eight square.](img/hilbert.svg)

### The idea in plain words

**Give each query a number:** how far along the curve its point lies.

**Sort by that number** and run the same four loops as before.

**Nothing else changes.** `add`, `remove` and the answers are as before.

### A tiny example by hand

Here is the position along the curve for every cell of a 4 by 4 square.

> [!pause] Before the table: predict
> Which cell is visited last, and do consecutive numbers always sit side by side?

{{trace: DS-11/hilbert.trace.md}}

Follow 0, 1, 2 and so on with a finger: every step goes to a neighbouring cell. The first four numbers fill one quarter, the next four another quarter, and so on.

### The precise version

Work from the largest square downwards. At side `s`, decide which of the four quarters holds the point; add `s * s` times the quarter's rank on the curve; then rotate or flip the coordinates so that the smaller square looks like the original, and repeat with `s / 2`.

{{code: DS-11/hilbert.teach.cpp region=solve}}

Rules to remember:

1. **The square's side is a power of two** at least `n`.
2. **The rank of quarter** `(rx, ry)` **is** `(3 * rx) ^ ry`**.**
3. **Compute all keys once,** then sort by key.
4. **Keys need 64 bits:** they reach `4^bits`.

### Why it works

**In one breath.** Recursively the curve covers one quarter fully before the next, so nearby keys mean nearby points.

**Correctness.** The answers do not depend on the visiting order, since each window is rebuilt exactly by the pointer moves. So the order affects only the time.

**Why the moves are few.** Cut the square into cells of side `s`. The curve enters each cell once and finishes it before leaving. With `q` points and `(n/s)^2` cells, the route between points has length about `q s` inside cells plus `(n/s)^2 s` to pass between them. Choosing `s = n / √q` gives `O(n √q)` in total, the same order as the best block size, achieved without choosing one.

**Check on the tiny example.** Cells `(0,0)` to `(1,1)` hold keys `0..3`. ✓

### What it costs

| part | cost |
|:---|:---|
| one key | `O(bits)`, about 20 steps |
| sorting | `O(q log q)` |
| pointer moves | `O(n √q)` |

In practice Hilbert order often beats the plain block order when queries are many and spread out. It is not guaranteed to; measure.

### Example problem E1: distinct values again

> **Problem.** For each query `(l, r)`, the number of distinct values.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: `2 1 2 1 2`, query `(1,5)` gives `2`.

**Plan.** Key by the curve, sort, slide.

**Testing.** The program was compared with a map per query.

**Contest version.**

{{code: DS-11/hilbert.contest.cpp region=snippet}}

**Precompute keys.** Calling the curve function inside the comparator repeats the work `O(q log q)` times.

### Comparing the two orders

Block order is simpler to write and to reason about: one comparator, a known bound. Hilbert order needs a dozen more lines but has no parameter and handles clustered queries gracefully. Suppose all queries lie in a small corner of the square. Block order with a size chosen for the whole array may put them all in one block, sorting by `r` only and letting the left pointer jump freely. The curve still visits them locally.

### Worked example: four queries

Take the queries `(0,3)`, `(1,2)`, `(3,3)`, `(2,2)`, with `l` as the column and `r` as the row. The table gives keys 5, 7, 10 and 8, so the curve order is `(0,3)`, `(1,2)`, `(2,2)`, `(3,3)`. That route needs `2 + 1 + 2 = 5` pointer moves between queries. The order of the list needs `2 + 3 + 2 = 7`.

### Why not sort by the Z-order

Interleaving the bits of `l` and `r` gives another space-filling order that is easier to compute. It jumps: the step from the end of one quarter to the start of the next can cross half the square. The Hilbert curve's rotations exist to remove those jumps.

### Other uses

The same key sorts points so that nearby ones are processed together, which helps cache use in geometric queries, and in building trees over points in the plane.

### Checking your key function

A wrong rotation still gives a number for every point, and Mo still gives right answers, so the mistake shows only as slowness. Test the function directly on a small square: all keys must be different, must cover `0` to `4^bits - 1`, and cells with consecutive keys must be neighbours. Three short loops check all of it, and the trace above was checked that way by eye.

It is also worth printing the total pointer movement once for block order and once for curve order on the same large random input. If the curve is not at least close, suspect the key.

### When to bother

Write block order first. It is short and fast enough for nearly every limit you will meet. Move to the curve when the limits are tight, the judge is slow, or the queries are clustered in ways that hurt blocks. Improving `add` and `remove`, reading input quickly, and using a plain array for counts usually buy more than changing the order.

### What does it bring? A measurement

Random queries on 2,000 elements, and the total number of pointer steps:

| queries | as given | blocks, alternating | Hilbert curve | `n √q` |
|:---:|:---:|:---:|:---:|:---:|
| 200 | 214,125 | 24,812 | 25,086 | 28,284 |
| 2,000 | 2,156,179 | 75,847 | 78,819 | 89,442 |
| 20,000 | 21,292,388 | 236,603 | 246,348 | 282,842 |

The block size here was `n / √q`. Both orders are far better than none, and they lie close together. With a well-chosen block the simpler one is even slightly ahead in this test.

So the strength of the curve lies elsewhere. It needs **no choice**: the same line of code fits 200 queries and 20,000. With a badly chosen block the other order loses that lead quickly. And once keys have been computed, sorting compares two whole numbers, without any case distinction for even and odd blocks.

Draw your conclusion from it. If you know `n` and `q`, use blocks and set the size by the formula. If you write a building block for later, or the input varies strongly from test to test, use the curve. And do not expect a miracle from either: if your program is five times too slow, look at `add` and `remove`.

Measure with your own limits before you choose; the counting loop has four lines.

### Where the picture breaks

> [!picture] Where the curve is no help
> The order is only a heuristic route.
>
> | The picture says | What to remember |
> |---|---|
> | no parameter | the number of bits must cover `n` |
> | short route | not the shortest possible route |
> | always faster | if `add` is expensive and queries few, the difference is small |
> | two dimensions | with time as a third pointer, block order is usually used |

### Mistakes and misconceptions

> [!watch] Too few bits for the coordinates
> With 10 bits the square ends at 1023. For `n = 2,000`, the point (1,500, 30) lies outside and gets the same key as a point inside. The answers stay right, but neighbours in the order are no longer near each other. Choose `bits` with `2^bits > n`.

> [!watch] Storing the key in an `int`
> 20 bits per coordinate give keys up to `2^40`. Cut to 32 bits, distant points share similar keys and the order becomes almost random. The program gives right answers, only slowly. Return `long long`.

> [!watch] Computing keys in the comparator
> A sort of 10^5 queries makes about 1.7·10^6 comparisons. With two keys of 20 steps each that is 7·10^7 extra steps. Compute each key once, store it in the query, and compare the stored numbers.

> [!watch] Leaving out the rotation
> Without turning the quarters, the curve jumps from the end of one quarter to the far corner of the next. On the 4 by 4 square, the keys 3 and 4 are then not neighbours. The answers are right, and the number of moves grows. Test: consecutive keys must be neighbouring cells.

> [!watch] Shrinking before growing
> Here the next query may lie in any direction, so the trap of block order is even more likely: moving `right` down past `left` removes elements that were never added. Extend first in both directions, then shorten. The four loops are the same as before.

> [!watch] Expecting a better complexity class
> The number of moves is `O(n√q)`, the same as for block order with a well-chosen `B`. The gain is a constant factor, and no tuning of `B`. If block order needs 20 seconds, this curve will not bring it to 1.

### Check yourself

**1. Predict.** How many cells does the curve with 10 bits visit?

<details class="answer">
<summary>Square</summary>

`4^10`, about a million: the square has the side `2^10` and `2^10 · 2^10` cells.

</details>

**2. True or false.** A wrong key function gives wrong answers in Mo.

<details class="answer">
<summary>Only time</summary>

False, as long as the answers are stored by index.

</details>

**3. Find the bug.** `int key = hilbert(l, r, 20);`

<details class="answer">
<summary>Width</summary>

With 20 bits per coordinate the keys reach `2^40`, and an `int` keeps only 32 bits. Different places then get the same or nearly random keys. Use `long long`.

</details>

**4. What changes if...** `n = 2 * 10^6`?

<details class="answer">
<summary>More bits</summary>

Use at least 21 bits. `2^20` is only 1,048,576, so larger positions would lie outside the curve and share keys with others.

</details>

**5. Compute by hand.** Which quarter of the 4 by 4 square is visited first?

<details class="answer">
<summary>Read the table</summary>

The one with the keys 0 to 3, at the corner (0, 0). The curve finishes one quarter completely before it enters the next.

</details>

**6. Explain it back.** Why is no block size needed?

<details class="answer">
<summary>Every scale</summary>

The curve stays together at every scale: in squares of side 2, 4, 8 and so on. So it contains a good block size for every number of questions, without choosing one.

</details>

### Following the function on one point

Take the point `(3, 1)` in the 4 by 4 square, so `s` starts at 2.

The bit 2 of `x` is set and that of `y` is not, so `rx = 1` and `ry = 0`. The quarter's rank is `(3 * 1) ^ 0 = 3`, the last of the four. It adds `3 x 4 = 12`. Since `ry = 0` and `rx = 1`, the point is flipped and its coordinates swapped, so that this quarter is walked like the whole square.

After masking, the point inside the quarter is `(0, 0)` with `s = 1`. Both bits are zero, the rank is 0, and nothing more is added. The key is 12, which matches the table: column 3, row 1.

> [!pause] Before reading on
> Which quarter holds the keys 4 to 7, and which side of the first quarter does it touch?

It is the quarter with small `x` and large `y`. The step from key 3 to key 4 crosses straight into it from `(0, 1)` to `(0, 2)`.

### Why quarters are flipped

Without rotation every quarter would be walked from the same corner to the same corner. The end of one would be far from the start of the next, as in the Z-order. Flipping the first and last quarters along their diagonals makes each exit sit next to the following entrance. The four ranks, taken as `(0,0), (0,1), (1,1), (1,0)` in `(rx, ry)`, form a U shape, and every smaller square repeats that U in a turned form.

### Mistakes worth a special test

> [!watch] Swapping before flipping
> Inside the rotation, "flip both, then swap" and "swap, then flip only one" give different curves, and mixing them breaks the chain. You cannot see that in the answers. For 3 bits, print all 64 cells by key and check that each step goes to a direct neighbour.

Run that test on side 8. It visits 64 cells and needs only a few lines: store each cell at its key, then walk the list and check that consecutive cells differ by one step.

### Check one more

**7. Predict.** Two cells have keys that differ by 1. How far apart are they?

<details class="answer">
<summary>One unbroken line</summary>

Exactly one step, to the side or up and down. This is the property that keeps the movements of both ends short, and it is a good test for the function.

</details>

### Change one thing

Queries have `l` close to `r` always. Predict. All points lie near the diagonal, and even simple sorting by `l` is nearly optimal. The curve also does well, but offers nothing extra.

### Variants and extensions

- **Mo on trees.** The two ends in the Euler tour are the coordinates, so the same order works ([[DS-16.02]]).
- **More dimensions.** With time as a third pointer one can use a curve through a cube. The gain is smaller there.
- **Other curves.** The Z curve mixes the bits of `x` and `y`. It is easier to compute, but makes longer jumps.
- **Points in memory.** Points sorted along the curve have neighbours nearby in memory. Loops over neighbours then run faster ([[LNG-20.01]]).

### What to practise next

- Count pointer moves under both orders.
- Draw the order-3 curve by hand.
- Revisit [[DS-11.04]].

### Quick recap

- Key each query by its place on the curve.
- Sort by the key; keep the four loops.
- No block size.
- Same order of cost as tuned blocks.
