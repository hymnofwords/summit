---
id: GEO-02.05
title: "Rotating calipers (diameter, width)"
level: L6
hard: false
prereqs: [GEO-02.04]
cues: ["rotating calipers", "diameter of a point set", "farthest pair", "minimum width", "antipodal pairs", "two pointers on a hull"]
---

> [!story] Measuring a stone
> A mason measures an irregular flat stone with a pair of sliding jaws. Closing the jaws against the stone at some angle gives one width. Turning the stone slowly inside the jaws, one side lies flat against a jaw at a time.
>
> The mason learns two things: the largest distance between two points of the stone, and the narrowest gap the stone can pass through. Neither needs more than one full turn.

**Rotating calipers** walk two pointers around a convex polygon together. As one goes over the edges, the other goes over the vertices farthest from each edge, and never needs to go back. After computing the hull, the farthest pair and the width come out in linear time.

### The picture: jaws turning around

> [!picture] One side flat, one corner opposite
> For each edge, the opposite jaw rests on the farthest vertex.
>
> | With the stone | In the program |
> |---|---|
> | the stone | the convex hull |
> | the flat jaw | the edge from vertex i to i + 1 |
> | the other jaw | the farthest vertex j |
> | turning the stone | moving to the next edge |
> | the reading | a distance or a height |

![The opposite corner moves only forward as the flat side advances.](img/calipers.svg)

### The idea in plain words

For edge `a b` of a counter-clockwise hull, the **distance of a vertex from the line** of the edge is proportional to `cross(a, b, v)`. Walking around the hull, this value rises to a single maximum and falls again. So from the previous farthest vertex, keep stepping while the next one is strictly farther.

The **diameter** is achieved by one of the end points of an edge together with that farthest vertex. The **width** is the smallest, over all edges, of the height of the farthest vertex.

### A tiny example by hand

The square `(0,0), (4,0), (4,4), (0,4)`.

> [!pause] Before the table: predict
> For the bottom edge, which vertex does the pointer rest on?

> [!pause] Predict the total moves
> How many times can the far pointer advance in the whole loop?

<details class="answer">
<summary>Then check</summary>

At most about two full turns of the hull: it never moves backwards, so the loop is linear.

</details>

{{trace: GEO-02/calipers.trace.md}}

On `(4,4)`. The vertex `(0,4)` is equally far, and the pointer only moves on a strict improvement.

### The precise version

Compute the hull first. For each edge index `i` with ends `a = h[i]`, `b = h[i+1]`, advance `j` while `cross(a, b, h[j+1]) > cross(a, b, h[j])`. Then update the diameter with `d²(a, h[j])` and `d²(b, h[j])`, and the width with `cross(a, b, h[j]) / |b − a|`. A hull with fewer than three vertices is a segment or a point: its diameter is the segment and its width is zero.

{{code: GEO-02/calipers.teach.cpp region=solve}}

Rules to remember:

1. **Hull first:** calipers need a convex polygon.
2. **Counter-clockwise,** or every cross product is negative.
3. **Indices modulo the hull size.**
4. **Keep the diameter squared** and integer; only the width is a floating number.

### Why it works

**In one breath.** Turning the edge direction one way turns the direction of the farthest point the same way, so the pointer never has to back up.

**In more detail.** **Unimodal.** On a convex polygon, the signed distance from the line of an edge increases from the edge, reaches a maximum on one vertex or one parallel edge, then decreases. So a local maximum found by walking forward is global. **Monotone.** The outward normal of the edges rotates steadily counter-clockwise; the vertex extreme in the opposite direction therefore also advances counter-clockwise. **Diameter.** Let `p, q` be a farthest pair. Lines through `p` and `q` perpendicular to `pq` hold the polygon between them. Rotate both lines together until one of them lies along an edge; `p` or `q` is then an end of that edge and the other is a farthest vertex from it, or ties with one, so the pair, or one at least as far, is examined. **Width.** A narrowest strip can always be turned until one of its sides contains an edge.

**Check on the tiny example.** Each edge of the square gives squared distances 32 and 16, and width 4. ✓

### What it costs

`O(n log n)` for the hull and `O(h)` for the calipers. With coordinates up to `10^9`, the squared diameter reaches `8·10^18`, still within signed 64 bits, and cross products likewise.

### Example problem E1: two measurements

> **Problem.** Given `n` points, print the largest squared distance between two of them and the width of the set.
>
> Limits: `n ≤ 12` in the tests; `2·10^5` in contests.
>
> Example: a square of side 4 gives 32 and 4.

**Plan.** Hull, then one pass of the far pointer.

**Testing.** Compared with all pairs for the diameter, and for the width with every line through two points that has all points on one side. The width is checked to a relative error of 10^-6.

**Contest version.**

{{code: GEO-02/calipers.contest.cpp region=snippet}}

### A common wrong version

Some solutions advance `j` while the **distance from the vertex** `a` increases. Distance from a point is not unimodal on a convex polygon: it can rise, fall and rise again. The height above an edge is unimodal. Always step by the cross product.

### Ties and parallel edges

When the opposite side is parallel, two vertices are equally far. Stopping on the first is fine, because the second becomes the farthest for the next edge, and both ends of the current edge are tested against the first. Using `>=` in the loop instead of `>` can spin for ever on degenerate input, such as when all points coincide.

### Other caliper problems

**Smallest enclosing rectangle:** for each edge, keep three pointers: the farthest vertex, the leftmost and the rightmost in the projection onto the edge. All three advance forwards only. **Distance between two convex polygons:** walk an antipodal pair, one on each. **Largest triangle:** fix one vertex, move the other two forwards.

### Why the diameter is on the hull

The distance from a fixed point is a convex function, so over a polygon it is largest at a corner. Applying this to each end of the pair in turn shows that both ends can be taken to be hull vertices. That is why a set of a million random points reduces to a few dozen candidates.

### Worked example: a flat triangle

Vertices `(0,0)`, `(10,0)`, `(5,1)`. Edge one: height of the third vertex is 1, squared distances 26 and 26. Edge two, from `(10,0)` to `(5,1)`: the far vertex is `(0,0)`, squared distances 100 and 26. Edge three: far vertex `(10,0)`, squared distances 26 and 100. Diameter 100. The widths are 1 on the long edge and about 1.96 on each short one, so the width is 1.

### Worked example: the smallest rectangle around a tilted shape

Take the corners `(0,0), (2,2), (1,3), (-1,1)`. A box parallel to the axes goes from -1 to 2 and from 0 to 3, with area 9.

Now use the edge `e = (2,2)` as the base. Two numbers per corner are enough, both whole:

- **Height:** the cross product of `e` with the corner. The largest is `2 · 1 − 2 · (−1) = 4`, at `(-1,1)`.
- **Position along the edge:** the dot product with `e`. It runs from 0 to 8.

The area is height times width, divided by the squared length of `e`: `4 · 8 / 8 = 4`. ✓ So the tilted box has less than half the area.

The theorem behind it: one side of the best rectangle always lies along an edge of the hull. So there are only as many candidates as edges. Three pointers move with the base: the highest corner, the one furthest forward, and the one furthest back. Compare the areas as fractions, and use `double` for the output only.

### Where the picture breaks

> [!picture] Where the jaws differ
> Real jaws measure any angle.
>
> | The picture says | What to remember |
> |---|---|
> | turn the stone continuously | only edge directions are checked |
> | read with the eye | compare cross products |
> | any stone | only the convex hull matters |
> | one reading | diameter and width need different formulas |

### Mistakes and misconceptions

> [!watch] Moving on by the distance from a corner
> Walking round the hull, the distance to a fixed corner can rise, fall and rise again. The pointer stops at the first small dip and misses the largest one. Use the distance from the **edge**, that is, the area of the triangle: it has a single peak.

> [!watch] Using `>=` in the advance test
> If all points lie on one line, every height is 0. With `>=` the pointer always finds "at least as far" and walks round for ever. Demand strictly farther. A tie loses nothing, since the second corner of a parallel side is the farthest one for the next edge.

> [!watch] Leaving out the hull
> In input order the heights go up and down many times. The pointer stops at the first small peak, and a far point behind it is never seen. The method needs a convex polygon, corner by corner. Compute the hull first.

> [!watch] Forgetting hulls with one or two points
> All points equal gives one corner, all on a line gives two. There is no edge with a third corner, so the loop finds nothing or divides by zero. Return 0 for one corner, and the distance of the two for two corners.

> [!watch] Testing only the far end of the edge
> For the parallelogram (0,2), (1,2), (2,4), (1,4), compare the far corner only with the **second** end of each edge. You get the squared distance 5, but the diameter is 8, from (0,2) to (2,4). Test both ends; it costs one line.

> [!watch] Dividing by the wrong length
> The point (0, 3) above the edge from (0,0) to (4,0) has the cross product 12. The height is `12 / 4 = 3`. If you divide by the squared length 16, you get 0.75. Area of the parallelogram divided by its base is the height.

> [!watch] Taking the root too early
> 10^18 and 10^18 + 1 are different squared distances, but as `double` their roots are the same number. The comparison may then pick the wrong pair. Compare the whole-number squares, and take one root at the very end.

### Check yourself

**1. Predict.** Width of a segment.

<details class="answer">
<summary>Flat</summary>

0. Two parallel lines can lie on the segment itself. The code must allow this, since the hull then has only two corners.

</details>

**2. True or false.** The farthest pair always includes the leftmost point.

<details class="answer">
<summary>Counterexample</summary>

False: a tall thin set has its pair top and bottom.

</details>

**3. Find the bug.** `j = 0;` inside the loop over edges.

<details class="answer">
<summary>Reset</summary>

The pointer begins anew for each edge and walks round the whole hull. The answer is still right, but `n` edges times `n` steps is quadratic. The pointer must go on from where it stopped.

</details>

**4. What changes if....** you need the closest pair?

<details class="answer">
<summary>Different</summary>

Calipers do not help, since the closest pair may lie deep inside. Use the sweep from [[GEO-02.02]].

</details>

**5. Compute by hand.** Height of `(0,3)` above the edge `(0,0)` to `(4,0)`.

<details class="answer">
<summary>Cross over length</summary>

12 / 4 = 3.

</details>

**6. Explain it back.** Why does the pointer not go back?

<details class="answer">
<summary>Rotation</summary>

Edge directions rotate one way, and so does the extreme vertex.

</details>

**7. Cost.** Hull of 30 vertices from 10^6 points: calipers cost?

<details class="answer">
<summary>Hull only</summary>

About 30 to 60 steps. The cost depends on the corners of the hull, not on the million points.

</details>

### Why a single pass is enough

Picture the direction of the current edge as the hand of a clock. As the loop goes round the hull, the hand turns steadily one way and completes exactly one revolution, because the polygon is convex: its exterior angles are all positive and add to a full turn. The vertex farthest from the edge is the one whose own direction is opposite to the hand. So it also turns one way and completes one revolution. That is the whole proof of the linear bound, and it also explains why the method fails on a non-convex order, where the hand sometimes turns back.

### Choosing the start

The loop may start the far pointer at vertex 1 for edge 0. It will walk forward to the true farthest vertex during the first step, which costs at most one turn, and from then on the invariant holds. There is no need to search for the best starting vertex separately.

### Printing the width

The width is irrational in general. If the statement asks for it, print enough digits, commonly six to nine. If it asks only whether the set fits through a gap of integer size `g`, avoid the root entirely: compare `cross² ≤ g² · |b − a|²` in 128-bit integers, which is exact.

### Change one thing

Ask for the smallest area enclosing rectangle. Predict the extra work: two more pointers for the extreme projections along the edge direction, each advancing by a dot product, and area = width along edge times height.

### Variants and extensions

- **Smallest rectangle around the points.** One side lies on a hull edge. Three pointers follow the other sides ([[GEO-04.01]]).
- **Distance between two polygons.** Put one jaw on each polygon and turn both, or use the Minkowski difference ([[GEO-04.04]]).
- **Largest triangle inside.** For a fixed corner, move the second and let the third follow. That takes `n²`.
- **Another view.** The extent of `P` in a direction is how far `P − P` reaches from 0 in that direction. So the diameter is the distance from 0 to the furthest corner of `P − P` ([[GEO-03.03]]).

### What to practise next

- Walk the pointer around a hexagon by hand.
- Code diameter and width, test against brute force.
- Continue with precision rules.

### Quick recap

- Hull first.
- Advance while strictly farther.
- Check both edge ends.
- Linear after the hull.
