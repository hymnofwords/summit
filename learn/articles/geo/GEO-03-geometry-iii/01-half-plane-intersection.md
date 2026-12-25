---
id: GEO-03.01
title: "Half-plane intersection"
level: L7
hard: false
prereqs: [DP-08]
cues: ["half-plane intersection", "clip a polygon", "feasible region", "linear constraints in two variables", "kernel of a polygon"]
---

> [!story] The baker with a long knife
> A baker rolls out a large square of dough. Then come the customers' wishes: "Nothing below this line." "Nothing to the right of that one." For each wish the baker makes one straight cut across the whole dough and throws one side away. What is left at the end satisfies everybody.
>
> Many problems are like this. Each condition `a·x + b·y ≤ c` allows one side of a line, a **half-plane**. The question is what all conditions together leave: nothing, a point, or a polygon with a certain area.

### The picture: one cut per condition

> [!picture] Dough and knife
> The piece on the table is convex at every moment, since a straight cut cannot make a dent.
>
> | In the bakery | In the program |
> |---|---|
> | the large square | the box with the corners `±limit` |
> | a straight cut | a directed line from `a` to `b` |
> | the side that stays | the left side, `side ≥ 0` |
> | a new corner at the edge of the cut | the crossing of an edge with the line |
> | no dough left | an empty list of corners |

![Each cut is one walk around the polygon](img/halfplane.svg)

### The idea in plain words

Walk once round the present polygon. Keep each corner on the good side. Whenever an edge changes sides, add the point where it crosses the line. The new list of corners is the polygon after the cut.

### A tiny example by hand

The box goes from −10 to 10. The wishes: `y ≥ 0`, `x + y ≤ 2`, `x ≥ 0`.

{{trace: GEO-03/halfplane.trace.md}}

After the second cut, the corners are (−10, 0), (2, 0), (−8, 10) and (−10, 10). The line leaves the box at the top, at (−8, 10). This shape has two parallel sides of length 12 and 2 and the height 10, so its area is `(12 + 2)/2 · 10 = 70`. The last cut leaves (0, 0), (2, 0), (0, 2) with the area 2.

> [!pause] Predict first
> What remains if the wish `x + y ≥ 3` is added?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Nothing. In the triangle, `x + y` is at most 2. All corners are on the wrong side, and the list becomes empty.
>
> </details>

### The precise version

A half-plane is stored as a directed line `a → b`. The points to the **left** of it are allowed, including the line itself. For a point `p`, let

`side(p) = (b − a) × (p − a)`.

It is positive on the left, 0 on the line and negative on the right ([[GEO-01.02]]). For an edge from `p` to `q` with `sp = side(p)` and `sq = side(q)`:

- If `sp ≥ 0`, keep `p`.
- If `sp` and `sq` have opposite signs, add the point `p + t·(q − p)` with `t = sp/(sp − sq)`.

{{code: GEO-03/halfplane.teach.cpp region=solve}}

### Why it works

**The crossing point.** Along the edge, `side` changes linearly: at the parameter `t` its value is `sp + t·(sq − sp)`. It is zero for `t = sp/(sp − sq)`. With opposite signs, this `t` lies between 0 and 1.

**The order stays right.** The corners are visited in the order of the walk, and each crossing is added between its two neighbours. So the new list goes round the new polygon in the same direction.

**All conditions together.** After the first `k` cuts, the polygon is the box intersected with the first `k` half-planes. The next cut takes away exactly the points that break the condition `k + 1`. So the statement stays true to the end.

**Why the box?** Without it, the region could be unbounded, and a list of corners could not describe it. If the final polygon touches the box, the true region is unbounded or larger than the box.

**In one breath.** Cut after cut, the polygon is exactly what the conditions so far allow.

**Check on the tiny example.** The areas are 400, 200, 70, 2. ✓

### What it costs

Each cut walks round the polygon once. A convex polygon loses or keeps corners and gains at most one per cut, so after `k` cuts it has at most `k + 4`. In total `O(m²)` for `m` conditions. That is fine up to a few thousand.

### Example problem E1: the common region

> **Problem.** Given are half-planes. Print the area of their intersection inside a given box.
>
> Limits in the local tests: `m ≤ 5`.
>
> Example: contradictory rules give 0.

**From first reading to a plan.** Several linear conditions with two unknowns. If only the area or a corner is wanted and `m` is small: cut. For `m = 10^5`, use the faster method below.

**Testing.** All pairs of lines are intersected. The feasible points among them are the corners, and their hull gives the area. Parallel and identical lines are part of the tests.

{{code: GEO-03/halfplane.contest.cpp region=snippet}}

### The fast method: sort by direction

For large `m`, use the same trick as for the convex hull.

1. Sort the lines by their direction angle ([[GEO-03.06]]). Of several parallel lines with the same direction keep only the strictest one.
2. Go through them with a double-ended queue. It contains the lines that form the boundary so far. Neighbours in the queue have a corner in common.
3. Before a new line is added: as long as the **last** corner is outside the new half-plane, remove the last line. As long as the **first** corner is outside, remove the first line.
4. At the end, remove lines at the back whose corner is outside the first half-plane, and lines at the front whose corner is outside the last one.
5. Fewer than three lines: the region is empty.

Sorting costs `O(m log m)`. Each line is added once and removed at most once, so the rest is linear.

**Why both ends?** The directions turn once completely around. The last lines may cut off corners at the beginning as well.

The difficult cases are parallel lines with opposite directions. If two neighbouring lines in the queue are parallel and their half-planes have nothing in common, the region is empty. Adding the four sides of a big box makes sure that the queue never starts with such a pair.

> [!pause] Quick check
> How many corners does the region have at most with 100 conditions (without a box)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 100. Each line contributes at most one edge.
>
> </details>

**The queue by hand.** Take the four wishes `y ≥ 0`, `x ≤ 2`, `y ≤ 5` and `x + y ≤ 3`. The allowed side lies on the left, so the directions are 0° for the first, 90° for the second, 180° for the third and 135° for the last. Sorted: `y ≥ 0`, `x ≤ 2`, `x + y ≤ 3`, `y ≤ 5`. The first two lines meet at (2, 0), the next pair at (2, 1). Now comes `y ≤ 5`. The last corner (2, 1) satisfies it and stays. The new corner is (−2, 5). At the end the queue is still open on the left: between 180° and 360° no line is left. So the region is unbounded, and only the box closes it.

### Duality: a hull in disguise

If all half-planes have the form `y ≥ a·x + b`, their intersection lies above all lines: it is the **upper envelope**. The convex hull trick computes the same thing ([[DP-08]]). And the envelope of lines corresponds to a hull of points: map the line `y = a·x + b` to the point `(a, −b)`. A line that never appears in the envelope belongs to a point inside the hull. So conditions that all point upwards need nothing but a hull program.

### What problems use this for

**The kernel of a polygon.** From which points can a guard see the whole room? Such a point lies to the left of every wall. Cut with each edge.

**The largest inscribed circle.** Is there a point with a distance of at least `r` from every edge? Move each edge inwards by `r` and test whether anything remains. Then binary search on `r`.

**Whose area is nearest to me?** The points closer to `A` than to `B` form a half-plane, bounded by the perpendicular bisector. The Voronoi cell of `A` is the intersection of all these half-planes.

**A race with unknown lengths.** "Can competitor `i` win if the swimming and running distances may be chosen freely?" Each opponent gives one linear condition.

**A small linear program.** Maximise `c·x + d·y` under the conditions. The optimum is at a corner. With conditions in random order, there is a method with an expected time of `O(m)` for two unknowns ([[RARE-18]] treats the general case).

### Where the picture breaks

> [!picture] Where the dough differs
> Dough has a size and a thickness. A region may have neither.
>
> | The picture suggests | What is true |
> |---|---|
> | a remaining piece has an area | it may be a segment or a single point with area 0 |
> | the dough ends somewhere | the true region may be unbounded; the box is only our addition |
> | a cut is exact | corners are rounded; after many cuts, small errors add up |
> | the order of the cuts matters | the result is always the same, only the time differs |

### Mistakes and misconceptions

> [!watch] The wrong side
> The line runs from (4, 0) to (0, 0). Its left side is **below**, so the point (1, 1) gives the cross product −4 and counts as outside. Your picture shows the line, but not its direction. Take a point that must lie inside, and test that `side` is positive for each line.

> [!watch] A box that is too small
> For the rules `x ≥ 0`, `y ≥ 0`, `x + y ≤ 10^6` and a box of ±1000, the result is wrong and looks fine. Choose the box larger than any possible corner.

> [!watch] A box that is far too large
> Then the coordinates near the box lose precision: at 10^18 a `double` has steps of 128.

> [!watch] Multiplying the sides in whole numbers
> `sp·sq` is harmless for `double`. In integers it overflows. Compare the signs directly.

> [!watch] Touching counted as crossing
> If a corner lies exactly on the line, `sp = 0`. It is kept once. If the program also adds a crossing there, the corner appears twice, and later steps divide by an edge of length 0.

> [!watch] Asking "empty?" by the area
> The conditions `x ≥ 1`, `x ≤ 1`, `y ≥ 0` and `y ≤ 0` leave exactly one point, (1, 0). Its area is 0, and the program says "empty". With strict signs, that would be right. Read whether the border belongs to the region, and test with this example.

> [!watch] The simple method for 10^5 lines
> Each cut walks round the present polygon, and that may have as many corners as there were cuts. For 100,000 lines this gives up to 5·10^9 steps. The method shown here is for a few thousand lines. For more, sort the lines by angle and work with a queue.

### Check yourself

**1. Compute by hand.** The unit square is cut with `x + y ≤ 1`. Corners and area?

<details class="answer">
<summary>Answer</summary>

(0, 0), (1, 0), (0, 1), the area 1/2. The corner (1, 1) is removed; the crossings coincide with corners.

</details>

**2. Compute by hand.** An edge from (0, 0) to (4, 2) is cut by the line `x = 1`. Where?

<details class="answer">
<summary>Answer</summary>

At (1, 0.5). The line is reached after a quarter of the edge, `t = 1/4`, and `2/4 = 0.5`.

</details>

**3. Predict.** Can a cut increase the number of corners by two?

<details class="answer">
<summary>Answer</summary>

No. A line crosses the boundary of a convex polygon at most twice. Two corners are added, and at least one is removed.

</details>

**4. True or false.** The intersection of half-planes is always convex.

<details class="answer">
<summary>Answer</summary>

True. If two points satisfy a linear condition, so does each point between them.

</details>

**5. Find the bug.** A program for the kernel of a polygon cuts with every edge, but the polygon was given clockwise.

<details class="answer">
<summary>Answer</summary>

The inside is then on the right of each edge. The program keeps the wrong sides, and the result is usually empty. Reverse the order first.

</details>

**6. What changes if.** the conditions are strict, `<` in place of `≤`?

<details class="answer">
<summary>Answer</summary>

The area stays the same. But a region without an inner part counts as empty.

</details>

**7. Explain it back.** Why is `t = sp/(sp − sq)` the right position?

<details class="answer">
<summary>Answer</summary>

The signed distance from the line changes evenly along the edge, from `sp` to `sq`. It reaches 0 after the fraction `sp/(sp − sq)`.

</details>

### Change one thing

You only want to know whether **any** point satisfies all `m = 10^5` conditions. Predict a short method without a deque.

For a fixed `x`, the conditions give a lower and an upper limit for `y`. The function "largest lower limit minus smallest upper limit" is convex in `x`. Search its minimum with a ternary search. If it is at most 0, a point exists. Each step costs `O(m)`, and vertical lines limit the range of `x`.

### Quick recap

- A half-plane is everything on the left of a directed line.
- Cut a big box with each line: `O(m)` per cut.
- New corner at `t = sp/(sp − sq)`.
- For many lines: sort by angle and use a deque, `O(m log m)`.
- Kernel, inscribed circle and Voronoi cell are the same problem.
