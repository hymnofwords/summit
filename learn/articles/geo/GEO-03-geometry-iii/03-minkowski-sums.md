---
id: GEO-03.03
title: "Minkowski sums"
level: L7
hard: false
prereqs: [GEO-03.02]
cues: ["Minkowski sum", "merge edges by angle", "convex polygon addition", "distance between convex polygons", "collision of shapes"]
---

> [!story] The robot with a wide body
> A robot with the shape of a triangle drives through a hall with obstacles. Planning the path of a whole triangle is hard. So the engineers use a trick: they shrink the robot to a **point** and make every obstacle larger by the shape of the robot. The point may go exactly where the triangle fits.
>
> "Larger by a shape" is a kind of addition for polygons. It is named after Hermann Minkowski. For convex polygons it can be computed as fast as merging two sorted lists.

### The picture: one shape glides along the other

> [!picture] Adding two shapes
> Hold the second shape by one of its corners and lead this corner over the whole first shape. Everything that gets covered is the sum.
>
> | In the hall | In the mathematics |
> |---|---|
> | the obstacle | the convex polygon `A` |
> | the robot, mirrored | the convex polygon `B` |
> | the enlarged obstacle | `A + B`, all sums `a + b` |
> | the outline of the enlarged obstacle | the edges of `A` and `B`, sorted by direction |
> | two walls with the same direction | one longer edge |

![Like the merge step of merge sort, on angles.](img/minkowski.svg)

### The idea in plain words

The sum's boundary consists of the edges of both polygons, no more and no less. Going round a convex polygon, the directions of the edges turn steadily. So both lists of edges are sorted by angle. Merge them, and you have the outline of the sum.

### A tiny example by hand

Two triangles with the corners (0, 0), (1, 0), (0, 1):

{{trace: GEO-03/minkowski.trace.md}}

The result is the triangle (0, 0), (2, 0), (0, 2). Its area is 2, not `1/2 + 1/2`.

> [!pause] Predict first
> A unit square plus the segment from (0, 0) to (2, 0). What is the result?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A rectangle of 3 by 1: the square is dragged along the segment.
>
> </details>

### The precise version

`A + B = { a + b : a in A, b in B }`. For convex polygons in counter-clockwise order:

1. Rotate both lists so that they begin at the lowest corner (the leftmost one if there are several).
2. The first corner of the sum is the sum of the first corners.
3. Take from the two next edges the one with the smaller angle and append it. If they are parallel, append both at once.
4. Stop when all edges are used.

{{code: GEO-03/minkowski.teach.cpp region=solve}}

### Why it works

**The farthest point in a direction.** Let `d` be any direction. The farthest point of `A + B` in this direction is (farthest of `A`) + (farthest of `B`), since `d·(a + b) = d·a + d·b`, and both summands can be chosen freely. So the corners of the sum are sums of corners.

**The edges.** Turn `d` slowly around. The farthest corner of `A` jumps to the next one exactly when `d` is perpendicular to an edge of `A`. Then the farthest corner of the sum jumps by the same edge. The same holds for `B`. So during one full turn, each edge of both polygons appears exactly once, in the order of the angles.

**The common start.** The lowest corner is the farthest one in the direction "down". Both lists must begin at the same `d`. From there, all angles run from 0° up to 360°.

**Comparing by the cross product.** The cross product compares angles correctly if they differ by less than 180°. In the merge this is so for the next edges as long as both lists have some left.

**In one breath.** Turning a direction once round visits the edges of both shapes in sorted order, and the sum follows every one of these steps.

**Check on the tiny example.** Three pairs of parallel edges give three edges with double length. ✓

### What it costs

`O(n + m)` for `n` and `m` corners, and the result has at most `n + m` corners. Three or more polygons are added one after another, or all their edges are sorted together. Without convexity it is much worse: the sum of two arbitrary polygons can have about `n²·m²` corners.

### Example problem E1: the sum of two hulls

> **Problem.** Given are two sets of points. Print the hull of the sum of their hulls.
>
> Limits in the local tests: hulls of 3 to 7 points.
>
> Example: parallel edges become one.

**From first reading to a plan.** "All sums `a + b`" with points in the plane. All pairs would be `n·m` points. Only the hull is wanted, so the hulls of the two sets are enough.

**Testing.** All `n·m` sums, and their hull.

{{code: GEO-03/minkowski.contest.cpp region=snippet}}

### What it is good for

**Do two convex shapes touch?** `A` and `B` have a point in common exactly when `a − b = 0` for some pair. So form `A + (−B)`, where `−B` is `B` mirrored at the origin, and test whether (0, 0) is inside ([[GEO-03.02]]).

**The distance between two convex shapes.** It is the distance from the origin to `A + (−B)`.

**Moving without touching.** By which vector `v` must `B` be moved so that it touches `A`? By all `v` in `A + (−B)`. For many questions with different `v`, one sum is computed and then queried in `O(log n)` each.

**Rounded shapes.** The sum of a polygon and a circle with radius `r` is the set of all points with a distance of at most `r`. Its perimeter is that of the polygon plus `2πr`. Its area is `F + U·r + π·r²`, with `F` the area and `U` the perimeter.

**Dynamic programming with convex functions.** The formula `c_k = max over i of (a_i + b_(k−i))` with concave sequences `a` and `b` is a Minkowski sum of the areas under two curves. The result: merge the differences in falling order. That is an `O(n)` step in place of `O(n²)`, often used in tree knapsacks and divide and conquer ([[SRC-10.01]]).

> [!pause] Quick check
> `a = 0, 5, 8` and `b = 0, 4, 6` are concave. Compute `c`.
>
> <details class="answer">
> <summary>Answer</summary>
>
> The differences are 5, 3 and 4, 2. Merged: 5, 4, 3, 2. So `c = 0, 5, 9, 12, 14`.
>
> </details>

### Contact step by step

`A` is the square from (0, 0) to (2, 2). `B` is the triangle (3, 1), (5, 1), (3, 3). Do they touch, and if not, how far apart are they?

1. Mirror `B`: (−3, −1), (−5, −1), (−3, −3). In counter-clockwise order from the lowest corner: (−3, −3), (−3, −1), (−5, −1).
2. The edges of `A`: (2, 0), (0, 2), (−2, 0), (0, −2). The edges of `−B`: (0, 2), (−2, 0), (2, −2).
3. The start: (0, 0) + (−3, −3) = (−3, −3). Merged by angle: (2, 0), then (0, 4), (−4, 0), (0, −2), (2, −2).
4. The corners: (−3, −3), (−1, −3), (−1, 1), (−5, 1), (−5, −1).
5. The origin is to the right of the edge `x = −1`, so it is outside: no contact. The nearest point of the sum is (−1, 0). The distance is 1.

Indeed `A` ends at `x = 2`, and `B` begins at `x = 3`. If `B` is moved by (−1, 0), the shapes touch. The nearest point of the sum tells not only the distance but also the **shortest move** to contact.

### The area of a sum

The two areas do not add up by themselves. For convex `A` and `B`: `area(A + B) = area(A) + 2·V(A, B) + area(B)`, with a "mixed area" `V`. For the two triangles: `1/2 + 1 + 1/2 = 2`, so `V = 1/2`. If `A` grows by the factor `s` and `B` by the factor `t`, the area is `s²·area(A) + 2st·V + t²·area(B)`. So it is a quadratic polynomial, and three sums are enough to know it for all `s` and `t`.

### Where the picture breaks

> [!picture] Where the hall differs
> The robot in this model can slide but not turn.
>
> | The picture suggests | What is true |
> |---|---|
> | the robot may turn | each direction of the robot needs its own sum |
> | the obstacle grows by the robot | it grows by the **mirrored** robot; for symmetric shapes the difference is invisible |
> | every shape can be handled like this | for shapes with dents, split them into convex parts and join the sums |
> | touching is a collision | the boundary of the sum means touching; the statement decides |

### Mistakes and misconceptions

> [!watch] Forgetting to mirror
> Let `A` be the unit triangle (0, 0), (1, 0), (0, 1) and `B` the same triangle moved by (−1, −1). `B` ends at the line `x + y = −1`, so the two have no common point. But `A + B` has the corners (−1, −1), (1, −1), (−1, 1), and the origin lies on its edge. The test without the minus sign reports contact where there is none.

> [!watch] Different starting corners
> If `A` starts at the lowest corner and `B` at the leftmost one, the two lists are not sorted by the same start angle. The result crosses itself.

> [!watch] One polygon in clockwise order
> The merge takes the edge with the smaller angle first. If one list runs the wrong way round, it is not sorted, and the outline crosses itself. Compute the signed area of both, and reverse a polygon whose area is negative.

> [!watch] Points on a line in the result
> If parallel edges are not taken together, a corner lies in the middle of an edge. Harmless for the area, but harmful for the binary search in [[GEO-03.02]].

> [!watch] Overflow in the sum
> If both polygons have coordinates up to 10^9, the sum goes up to 2·10^9, which no longer fits in an `int`. The products in its cross product become four times as large. Use `long long` for the corners, and check the limit again for the products.

> [!watch] The sum of two non-convex polygons by merging
> The merge sorts the edges by angle. For an L-shape, this changes the order of its own edges, and the dent disappears or the outline crosses itself. The method is proved for convex polygons only. If you need the hull of the sum, take both hulls first. For the exact sum, cut into convex pieces.

> [!watch] Adding all pairs of corners
> Every corner of one plus every corner of the other, and then the convex hull: that is right, and handy as a slow check. But for 100,000 corners each it makes 10^10 points. The merge needs only 200,000 steps, one per edge.

### Check yourself

**1. Compute by hand.** The unit square plus the unit square?

<details class="answer">
<summary>Answer</summary>

A square with the side 2. The edges are parallel in pairs, so each pair joins to one edge of double length.

</details>

**2. Compute by hand.** The triangle (0,0), (1,0), (0,1) plus the unit square: the corners?

<details class="answer">
<summary>Answer</summary>

Edges by angle: (1,0)+(1,0), (0,1), (−1,1), (−1,0), (0,−1)+(0,−1). Corners: (0,0), (2,0), (2,1), (1,2), (0,2). Five corners.

</details>

**3. Predict.** The area of that pentagon?

<details class="answer">
<summary>Answer</summary>

`4 − 1/2 = 3.5`: the square of side 2 without one corner.

</details>

**4. True or false.** `A + B` always contains `A`.

<details class="answer">
<summary>Answer</summary>

False. It does so if `B` contains the origin. If `B` is the single point (5, 0), all of `A` moves away.

</details>

**5. Find the bug.** A learner tests "do `A` and `B` touch?" with "does `A + B` contain the origin?"

<details class="answer">
<summary>Answer</summary>

It must be `A + (−B)`. They touch if `a = b` for some points, that is `a − b = 0`. The plus version tests the mirrored `B`.

</details>

**6. What changes if.** `B` is a single point?

<details class="answer">
<summary>Answer</summary>

The sum is `A`, moved by this vector, because the same vector is added to every point. Shape and area do not change.

</details>

**7. Explain it back.** Why do the edges of the sum come in the order of the angles?

<details class="answer">
<summary>Answer</summary>

If one turns the viewing direction round, the farthest corner changes once for each edge, at the moment when the direction is perpendicular to it.

</details>

### Change one thing

Three convex polygons are given, and you want to know whether three points, one from each, can have their **centre** at a point `q`. Predict the solution.

The centre is `(a + b + c)/3`. So test whether `3q` lies in `A + B + C`. Compute the sum with two merges, then answer each `q` in `O(log n)`.

### Quick recap

- `A + B` is the set of all sums; for convex polygons it is convex.
- Merge the edges by angle, starting at the lowest corners: `O(n + m)`.
- Contact and distance: look at `A + (−B)` and the origin.
- For concave sequences, "best split" is the merging of differences, largest first.
- The robot becomes a point, and each obstacle grows by the mirrored robot.
- The nearest boundary point of `A + (−B)` gives the shortest move to contact.
