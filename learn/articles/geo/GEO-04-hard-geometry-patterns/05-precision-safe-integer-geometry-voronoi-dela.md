---
id: GEO-04.05
title: "Precision-safe integer geometry, and Voronoi and Delaunay"
level: L8
hard: true
prereqs: [GEO-04.04]
cues: ["in-circle predicate", "exact integer geometry", "Delaunay triangulation", "Voronoi diagram", "Lawson flips", "128-bit determinant"]
---

> [!story] The wells
> A region has several wells. Each household walks to its nearest one, so the land splits into cells, one per well. Two wells whose cells share a fence are neighbours, and a path between each pair of neighbours cuts the region into triangles.
>
> A surveyor checks the triangles with one rule: draw the circle through the three wells of a triangle. No fourth well may lie inside it. If one does, the surveyor swaps one path for the other diagonal and checks again.

The cells are the **Voronoi diagram** and the triangles the **Delaunay triangulation**. Building them safely needs an **exact** test of whether a point lies inside a circle.

### The picture: no point inside the circle

> [!picture] No point inside the circle
> Of the two diagonals of a four-point shape, exactly the good one has empty circles.
>
> | In the region | In the program |
> |---|---|
> | a well | a site |
> | the cell of a well | a Voronoi cell |
> | a path between neighbours | a Delaunay edge |
> | the circle through three wells | the circumcircle |
> | swapping a path | an edge flip |

![A four-sided shape and its two diagonals](img/delaunay.svg)

### The idea in plain words

Start with any triangulation. Look at each shared edge with its two triangles. If the far corner of one triangle lies inside the circle through the other, replace the shared edge by the other diagonal. When no edge can be flipped, every circle is empty.

### A tiny example by hand

`A(0,0)`, `B(10,0)`, `C(5,1)`, `D(5,-1)`, triangulated with the long edge `AB`.

> [!pause] Before the table: predict
> Is `D` inside the circle through `A`, `B` and `C`?

> [!pause] Predict first: size of the numbers
> Coordinates up to `10^9`. How large can the in-circle determinant become?

<details class="answer">
<summary>Then check</summary>

Each term is a squared length times a cross product, about `10^18 · 10^18`, so `10^36`. 64 bits hold `9·10^18`; 128 bits hold about `1.7·10^38`.

</details>

{{trace: GEO-04/delaunay.trace.md}}

Yes. That circle is huge, since `C` is nearly on the line. Flip to the short edge `CD`.

### The precise version

With `u = a - d`, `v = b - d`, `w = c - d`, the sign of `|u|²(v×w) + |v|²(w×u) + |w|²(u×v)` is positive exactly when `d` lies inside the circle through `a, b, c`, given `a, b, c` counter-clockwise. The code builds a first triangulation by adding points in order of `x` and joining each to the hull edges it can see, then flips until stable. Points are assumed in general position: no three on a line, no four on a circle.

{{code: GEO-04/delaunay.teach.cpp region=solve}}

Rules to remember:

1. **Order the triangle counter-clockwise** before testing.
2. **Translate to the test point** to keep numbers small.
3. **Use 128-bit products** for the determinant.
4. **Decide the policy for ties** before writing code.

### Why it works

**In one breath.** A triangulation where every shared edge passes the circle test has all circles empty, and flips always reach it.

**In more detail.** Lift each point `(x, y)` to height `x² + y²` on a bowl-shaped surface. Four points are on a common circle exactly when their lifted points are on a common plane, and `d` is inside the circle when its lifted point is below the plane through the other three. A flip of an illegal edge replaces two lifted triangles by the two that lie lower. The surface strictly descends at each flip, so no triangulation repeats and the process ends. At the end the lifted surface is locally convex across every edge, hence globally convex: it is the lower hull of the lifted points, and its projection is the Delaunay triangulation.

**Check on the tiny example.** In the toy, `AB` lifts to a segment above `CD`, because 25 + 25 heights beat 26. The flip lowers the surface. ✓

### What it costs

Flips can number `O(n²)`, and this simple version rescans after each, so it is for small inputs. Production versions keep adjacency and take `O(n log n)`.

| points | this version | adjacency version |
|:---|:---|:---|
| 100 | comfortable | instant |
| 100,000 | far too slow | fraction of a second |

### Example problem E1: the triangles of the wells

> **Problem.** Print the Delaunay triangles of the given points.
>
> Limits: `n ≤ 9` in the tests; general position is guaranteed.
>
> Example: three points give one triangle.

**Plan.** Sweep triangulation, then flips.

**Testing.** Compared with testing every triple for an empty circle, which follows the definition and shares no code path with flipping.

**Contest version.**

{{code: GEO-04/delaunay.contest.cpp region=snippet}}

### Precision-safe integer geometry

Wrong geometry answers rarely come from wrong formulas. They come from a **decision** made with a rounded number. Every decision in this article that can be made with integers is made with integers.

- **Orientation:** a cross product, degree two. With coordinates up to `10^9` use differences and 64 bits, or 128 bits if differences can reach `2·10^9` and are then multiplied and subtracted.
- **Segment meeting, point in polygon:** orientations only.
- **Comparing fractions** such as two intersection abscissae `p/q`: cross-multiply in 128 bits, after making denominators positive.
- **Comparing angles:** half test then cross product.
- **Comparing distances:** squared distances.
- **In circle:** degree four, 128 bits for coordinates up to about `10^9`.

The **degree** of a predicate is the number of coordinate factors multiplied together. Multiply the coordinate bound by itself that many times, add a small factor for the sums, and you know the type you need.

When something must be irrational, such as a length, postpone it to the last step and keep all comparisons before it exact. When a problem forces floating point, choose the tolerance relative to the size of the quantity: a cross product of numbers near `10^6` is near `10^12`, and an error of `10^-4` in it is nothing.

### What the triangulation is good for

- The **nearest neighbour** of every point is joined to it by a Delaunay edge.
- The **Euclidean minimum spanning tree** uses only Delaunay edges, so Kruskal on `O(n)` edges replaces all `n²` pairs.
- The **largest empty circle** is centred on a Voronoi vertex, the circumcentre of a triangle, or on the hull boundary.
- Among all triangulations it **maximises the smallest angle**, which is why meshes use it.

### Voronoi from Delaunay

The two are dual. Each triangle gives a Voronoi vertex at its circumcentre; each interior edge gives a Voronoi edge joining the two centres; each hull edge gives a ray outwards. A single cell can also be computed directly as the intersection of the half-planes on its side of each perpendicular bisector, using the second section, at `O(n log n)` per cell.

### Degenerate inputs

Four points on one circle make both diagonals valid. The strict test leaves whichever is present, which is correct but not unique. All points on one line have no triangles; the Voronoi diagram is then parallel strips. Real libraries break ties symbolically. In a contest, read whether general position is promised before choosing this tool.

### Why the closest pair is always joined

Let `A` and `B` be the two closest points of all. Draw the circle that has `AB` as its diameter. Could another site `C` lie inside it? Seen from such a point, `AB` appears under an angle of more than 90 degrees. The side opposite the largest angle of a triangle is the longest. So `AC` and `BC` would both be shorter than `AB`, and `AB` would not be the closest pair. That is a contradiction.

So there is an empty circle through `A` and `B`, and that is exactly the condition for a Delaunay edge. The same argument with a slightly larger empty region shows that the whole minimum spanning tree lies in the triangulation. So instead of `n(n-1)/2` pairs you look at fewer than `3n` edges.

### Where the picture breaks

> [!picture] Where the wells differ from the program
> Real wells are never exactly on a circle; integer inputs often are.
>
> | The picture says | What to remember |
> |---|---|
> | a surveyor judges by eye | the determinant decides exactly |
> | any swap helps eventually | only illegal edges are flipped |
> | paths are walking routes | edges ignore terrain |
> | every well has a closed cell | hull sites have unbounded cells |

### Mistakes and misconceptions

> [!watch] A clockwise triangle in the circle test
> For (0,0), (4,0), (0,4) and the point (3,3) the determinant is 96: inside. Give the same triangle clockwise and it is -96: outside. Orient each triangle counter-clockwise first, or multiply by the sign of its area.

> [!watch] Computing the determinant in 64 bits
> With coordinate differences near 10^9 the terms reach 10^36, but 64 bits end at 9·10^18. The sign becomes random, good edges are flipped, and the loop may never end. Use `__int128`; it holds about 1.7·10^38.

> [!watch] Flipping when the determinant is 0
> The four corners of a square lie on one circle, so both diagonals are equally good. With `>= 0` the first diagonal is replaced by the second, and that one again by the first, for ever. Flip only if the point is strictly inside.

> [!watch] Trying to flip an edge of the outer border
> A border edge has a triangle on one side only. The lookup for the partner on the other side finds nothing, and the program reads a corner that does not exist. Skip an edge unless both of its directions belong to a triangle.

> [!watch] Assuming that no four points share a circle
> Test data on a grid has squares everywhere, and each square is a tie. A program that expects a unique answer then differs from the sample, although both are right. Decide on a rule for ties, and check your output for the empty-circle property instead of comparing text.

> [!watch] Deciding with a computed circumcentre
> For a flat triangle the centre is far away and its division nearly 0/0. A point close to the circle then lands on the wrong side. Use the centre for printing or measuring only. The decision "inside or outside" belongs to the exact determinant.

> [!watch] Flipping on large inputs
> The simple version may need about `n²` flips, and it looks for the next one again each time. For 10^5 points that is 10^10 or more. It is meant for a few hundred points. For more, use divide and conquer or random insertion, `O(n log n)`.

### Check yourself

**1. Predict.** Triangles for four points, one inside the triangle of the others.

<details class="answer">
<summary>Three</summary>

3. The inner point is joined to all three corners. The formula agrees: `2·4 - 3 - 2`.

</details>

**2. True or false.** Every triangulation of the same points has the same number of triangles.

<details class="answer">
<summary>Euler</summary>

True. The number is `2n - h - 2`, and it depends only on the points and the hull, not on the diagonals.

</details>

**3. Find the bug.** Test uses `a, b, c` without translating.

<details class="answer">
<summary>Size</summary>

The idea is right, but the products contain the full coordinates and may overflow. If you subtract one point first, only the small differences are multiplied.

</details>

**4. What changes if....** four points form a square?

<details class="answer">
<summary>Tie</summary>

All four points lie on one circle, so both diagonals are allowed. The triangulation is not unique.

</details>

**5. Compute by hand.** Triangles for 10 points with 4 on the hull.

<details class="answer">
<summary>Formula</summary>

14, from `2n - h - 2 = 20 - 4 - 2`.

</details>

**6. Explain it back.** Why do flips terminate?

<details class="answer">
<summary>Lifting</summary>

Lift each point to the height `x² + y²`. Each flip lowers the surface over the four points. It never rises, so no triangulation comes twice, and there are finitely many.

</details>

**7. Which tool.** Spanning tree of `10^5` points in the plane?

<details class="answer">
<summary>Sparse edges</summary>

Delaunay edges and Kruskal: some cheapest tree uses only these at most `3n` edges, instead of `5·10^9` pairs.

</details>

### From statement to method

**A problem to read.** "Villages must be connected by straight cables of least total length." A spanning tree over all pairs needs `n²/2` edges. For five thousand villages that is fine with the dense form of Prim. For a hundred thousand it is not, and the Delaunay edges are the standard reduction: at most `3n` of them, and the tree is among them.

**Why the tree edges are Delaunay.** Take a tree edge `ab` and the circle having `ab` as diameter. If a third village `c` were inside, both `ac` and `cb` would be shorter than `ab`, and one of them would reconnect the two halves of the tree more cheaply. So the circle is empty, and an edge with an empty circle through its ends is a Delaunay edge. It is a three-line proof worth being able to reproduce.

**A second problem to read.** "Where should a new well go, inside the fenced area, to be farthest from all existing wells?" The distance to the nearest well is greatest at a vertex of the Voronoi diagram or on the fence. Alternatively bisect the distance and ask whether the disks of that radius cover the area, which is often easier to code for small inputs.

**Working the determinant.** Take `a = (0,0)`, `b = (4,0)`, `c = (0,4)` and `d = (3,3)`. Translate to `d`: the vectors are `u = (-3,-3)`, `v = (1,-3)` and `w = (-3,1)`, with squared lengths 18, 10 and 10. The cross products are `v×w = 1·1 - (-3)(-3) = -8`, `w×u = (-3)(-3) - 1·(-3) = 12` and `u×v = (-3)(-3) - (-3)·1 = 12`. The sum `18·(-8) + 10·12 + 10·12 = 96` is positive, so `d` is inside. Confirm it by distance: the circle has centre `(2,2)` and radius about 2.83, and `d` is about 1.41 from the centre.

### Change one thing

Ask for the largest circle with its centre inside the hull and no site inside. Predict. Evaluate circumcentres of the triangles and the points where Voronoi edges cross the hull.

### Variants and extensions

- **Building Delaunay point by point.** Bowyer and Watson remove all triangles whose circle contains the new point and fill the hole from that point.
- **Fortune's sweep.** A line moves over the plane. Behind it, a chain of parabolas marks the finished part of the Voronoi diagram. Cost `n log n`.
- **Cheapest network.** Every edge of the Euclidean spanning tree is a Delaunay edge. So Kruskal needs only about `3n` edges ([[GR-05.11]]).
- **Nearest place.** The cell of the Voronoi diagram that contains the query names the nearest place ([[GEO-04.03]]).

### What to practise next

- Check the toy determinant by hand.
- Code the in-circle test with 128 bits.
- Continue with three dimensions.

### Quick recap

- Empty circles.
- Flip bad edges.
- Degree decides the integer type.
- Dual is Voronoi.
