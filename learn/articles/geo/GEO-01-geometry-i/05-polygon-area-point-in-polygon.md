---
id: GEO-01.05
title: "Polygon area and point in polygon"
level: L5
hard: false
prereqs: [GEO-01.04]
cues: ["polygon area", "shoelace formula", "point inside polygon", "ray casting", "winding number", "clockwise or counter-clockwise polygon", "on the boundary"]
---

> [!story] The farmer and the fence
> A farmer walks once around the field and notes the position of each fence post. In the evening, two questions are asked: how large is the field? And is the well at (3, 2) inside or outside? The list of the posts is all there is.
>
> Both questions can be answered in one single round, post by post. For the area, one adds up small triangles, some of them negative. For the well, one looks in one direction and counts how often one sees the fence.

### The picture: triangles and a look to the right

> [!picture] Area and inside
> Both times one goes through all edges and adds something small.
>
> | On the field | In the program |
> |---|---|
> | the fence posts in order | the corners `v[0], …, v[n − 1]` |
> | a triangle from the origin to a piece of fence | half of `v[i] × v[i + 1]` |
> | triangles that are walked the other way round | negative: they remove what was too much |
> | looking to the right from the well | a ray in the direction `+x` |
> | passing a fence | a change between inside and outside |

![A quadrilateral and a ray from an inside point that crosses the boundary once.](img/polygon.svg)

### The idea in plain words

**Area.** The cross product of two corners is twice the area of the triangle with the origin, with a sign ([[GEO-01.02]]). Add this up over all edges. What lies outside the polygon is covered once positively and once negatively, and disappears. What remains is twice the area.

**Inside or outside.** Far away on the right, you are certainly outside. Walk back from there to the point: each time you pass the fence, outside and inside change. So an **odd** number of crossings means inside.

### A tiny example by hand

{{trace: GEO-01/polygon.trace.md}}

A rectangle of 4 × 3 without a triangle of `1·3/2`: `12 − 1.5 = 10.5` ✓.

> [!pause] Predict first
> What result do you get if the corners are listed clockwise?
>
> <details class="answer">
> <summary>Answer</summary>
>
> −21. The amount is the same, the sign tells the direction.
>
> </details>

### The precise version

**Shoelace formula:** `2A = Σ (x_i·y_{i+1} − y_i·x_{i+1})`, where after the last corner comes the first. Counter-clockwise: positive.

**Position of a point `p`:**

1. If `p` lies on an edge (cross product 0 and in the box): on the boundary.
2. For each edge from `a` to `b`: does it cross the horizontal line through `p`? The rule: exactly one of the two ends lies **strictly above** `p`.
3. Is the crossing to the right of `p`? Yes, if `p` is to the left of an upward edge, or to the right of a downward one.
4. For each such crossing, `inside = !inside`.

{{code: GEO-01/polygon.teach.cpp region=solve}}

### Why it works

**Area.** For a triangle with corners `O, a, b`, the formula is right, with a sign. Take a convex polygon that contains the origin: the triangles fill it without overlapping. In general: each edge contributes the signed area that the arrow from the origin sweeps over. If one goes once around, each point inside is swept over once more counter-clockwise than clockwise, and each point outside equally often both ways.

**A corner at the height of the ray.** The rule "strictly above" treats each corner as if it lay a tiny bit below the ray when it is exactly on it. So a corner through which the fence passes from below to above counts once, a peak that only touches counts zero or two times. Horizontal edges never count. All special cases have disappeared.

**In one breath.** Area: signed triangles. Position: an odd number of fences to the right.

**Check on the tiny example.** 0 + 12 + 9 + 0 = 21 ✓.

### What it costs

`O(n)` for each. The size: for coordinates up to 10^6 and `n = 1000`, each product is up to 10^12, and the sum up to about 10^15. For coordinates up to 10^9 the single products are up to 10^18, and the **running total** can overflow for large `n`, although the result fits. Shift the origin to the first corner, or use `__int128`.

### Example problem E1: both at once

> **Problem.** Given a simple polygon and a point, print twice the area, and `1`, `0` or `-1` for inside, boundary, outside.
>
> Limits: `3 ≤ n ≤ 1000`, coordinates up to `10^6`.
>
> Example: triangle `(0,0), (4,0), (0,4)`, point `(1,1)`: `16 1`.

**From first reading to a plan.** Twice the area is asked: this way everything stays whole.

**Testing.** The area was compared with the trapezoid formula and the location with summing the angles seen from the point, on random star-shaped polygons in both directions.

{{code: GEO-01/polygon.contest.cpp region=snippet}}

### A polygon with a dent

The corners (0, 0), (6, 0), (6, 4), (3, 1), (0, 4).

**Area:** the cross products are 0, 24, −6, 12, 0. The sum is 30, so the area is 15. Check: the rectangle has 24, the triangle cut out from above has the base 6 and the height 3: `24 − 9 = 15` ✓. The negative term belongs to the edge from (6, 4) to (3, 1): there the arrow from the origin moves back.

**Points:**

| `p` | crossed edges to the right | number | result |
|:---:|---|:---:|---|
| (1, 2) | (6,0)–(6,4), (6,4)–(3,1), (3,1)–(0,4) | 3 | inside |
| (3, 3) | (6,0)–(6,4), (6,4)–(3,1) | 2 | outside, in the dent |
| (5, 1) | (6,0)–(6,4) | 1 | inside |

In the third line, the ray passes exactly at the height of the corner (3, 1), but that lies to the left. And (3, 1) itself is a boundary point.

> [!pause] Quick check
> Is (4, 2) inside? Look at the edge from (6, 4) to (3, 1).
>
> <details class="answer">
> <summary>Answer</summary>
>
> This edge is the line `y = x − 2`. (4, 2) lies on it: boundary.
>
> </details>

### Counting turns: the winding number

In place of only counting, count with a sign: +1 if the fence goes upwards to the right of the point, −1 if downwards. The sum says how often the way goes **round** the point: the winding number.

- 0: outside.
- 1 or −1: inside, counter-clockwise or clockwise.
- 2 and more: only possible if the polygon crosses itself.

**Example.** The five-pointed star, drawn in one stroke: (0, −10), (6, 8), (−10, −3), (10, −3), (−6, 8). To the right of the centre (0, 0), two edges pass, both upwards. The winding number is 2. The count of crossings is 2 as well, so even. So the two rules say different things: "outside" by the even-odd rule, "inside" by the winding number. In a tip such as (0, −7), both say 1: inside. For **simple** polygons both always agree. For others, the statement must say what is meant.

The winding number needs no more work and has a further advantage: for polygons with holes (the outer border counter-clockwise, holes clockwise), just add up all edges. In a hole, `1 − 1 = 0`.

### A round by hand with signs

The triangle (0, 0), (4, 0), (0, 4) and the point (1, 1). Edge 1, from (0,0) to (4,0): both ends are not above 1: it does not count. Edge 2, from (4,0) to (0,4): upwards. The cross product `(−4, 4) × (−3, 1) = −4 + 12 = 8 > 0`: the point is to the left of an upward edge, so the edge is to its right: +1. Edge 3, from (0,4) to (0,0): downwards. `(0, −4) × (1, −3) = 0 + 4 = 4 > 0`: the point is to the left of a downward edge, so the edge is on the left side of the picture: it does not count. The sum is 1: inside ✓.

### More from the list of corners

**Perimeter:** the sum of the lengths of the edges.

**Convex?** All turns have the same sign ([[GEO-01.02]]).

**Centre of gravity of the area:** `x_S = Σ (x_i + x_{i+1})·(v_i × v_{i+1}) / (3·2A)`, the same for `y`. For the quadrilateral above: about (2.238, 1.429). It is **not** the average of the corners, which would be (2.25, 1.5).

**Many points, one polygon:** for a convex one, `O(log n)` per point ([[GEO-03.02]]). For a general one, offline with a sweep line: sort the edges and points by `x`, and keep the present edges in a set.

**Turning the order round:** `if (area < 0) reverse(…)`. Many algorithms demand counter-clockwise order. Do this at the beginning.

### The trapezoid view

One can also write `2A = Σ (x_{i+1} − x_i)·(y_i + y_{i+1})`, up to the sign. Each term is the area between an edge and the x-axis. To the right it counts positively, to the left negatively. That is the form used in school for the area under a curve. It gives the opposite sign: counter-clockwise becomes negative. It is a good independent test for your formula.

### Where the picture breaks

> [!picture] Where the farmer differs
> A fence is thick, and nobody asks whether the well stands exactly in it.
>
> | The picture suggests | What is true |
> |---|---|
> | inside or outside | there is a third answer: on the boundary |
> | one can look in any direction | true, but a horizontal look makes the calculation short |
> | a corner in the line of sight counts once | depends on whether the fence passes or only touches; the rule decides it |
> | each field has a positive size | by the formula it has a sign |

### Mistakes and misconceptions

> [!watch] The last edge forgotten
> From the last corner back to the first. In the polygon above, its term happens to be 0. With a shifted polygon, the mistake becomes visible.

> [!watch] Halving in whole numbers
> Twice the area is 21, and `21 / 2` gives 10 instead of 10.5. Keep the double area as long as possible. For printing: the whole part, and `.5` if the number is odd.

> [!watch] Corners counted twice
> With `>=` at both ends, a corner at the height of the point counts for both edges. The result is wrong exactly for points at the height of corners.

> [!watch] Computing the crossing point by division
> For `y = 1` on the edge from (0, 0) to (1, 3) the crossing point is `x = 1/3`, which a `double` cannot store exactly. A point close to the edge, or on it, then lands on the wrong side. The sign of a cross product answers the same question without division.

> [!watch] Not testing the boundary first
> The counting rule includes one end of each edge and excludes the other. For a point on the left side of a square it may say "inside", on the right side "outside". Test first whether the point lies **on** an edge, and only then count.

> [!watch] Corners in any order
> The corners (0,0), (1,1), (1,0), (0,1) of a square, taken in this order, give a bow tie, and the formula gives 0. It needs the order along the border. If only a set of points is given, sort them around first, or build the hull.

> [!watch] Taking the absolute value of each term
> In a polygon with a dent, some triangles must be subtracted. With `|cross|` in each term they are added, and the area is too large. Add with signs, and take the absolute value once, at the end.

### Check yourself

**1. Compute by hand.** The area of (1, 1), (4, 1), (4, 5)?

<details class="answer">
<summary>Answer</summary>

Terms: `1 − 4 = −3`, `20 − 4 = 16`, `4 − 5 = −1`. Sum 12, area 6.

</details>

**2. Compute by hand.** For this triangle: is (3, 2) inside?

<details class="answer">
<summary>Answer</summary>

Edges at the height 2: (4,1)–(4,5) to the right, and (4,5)–(1,1). The latter has `x = 1.75` at the height 2: to the left. One crossing: inside.

</details>

**3. Predict.** The whole polygon is shifted by (100, 100). What happens to the single terms and to the sum?

<details class="answer">
<summary>Answer</summary>

The single terms change completely, but the sum stays the same, because area does not depend on the place.

</details>

**4. True or false.** The number of crossings does not depend on the direction of the ray.

<details class="answer">
<summary>Answer</summary>

False. Another direction may cross 1 edge or 3. But whether the number is odd or even does not change, and only that decides about "inside".

</details>

**5. Find the bug.** The rule `(a.y >= p.y) != (b.y >= p.y)` in place of `>`: is it wrong?

<details class="answer">
<summary>Answer</summary>

No. It is just as consistent: corners at the height of the ray count as above. Only mixing both would be wrong.

</details>

**6. What changes if.** the polygon is given clockwise?

<details class="answer">
<summary>Answer</summary>

The area is negative, and the position test stays the same, since it takes the direction of each edge into account.

</details>

**7. Explain it back.** Why do the parts outside the polygon cancel out?

<details class="answer">
<summary>Answer</summary>

An arrow from the origin sweeps over them once in one direction and once in the other. The two signed areas add up to 0.

</details>

### Change one thing

You want the area of the part of the polygon above the x-axis. Predict a plan.

Cut the polygon at the line `y = 0`: go through the edges, keep corners with `y ≥ 0`, and insert the crossing point whenever an edge changes the side ([[GEO-03.07]]). Then the shoelace formula.

### Quick recap

- Twice the area = sum of the cross products of neighbouring corners; the sign tells the direction.
- Inside: odd number of crossings to the right; "exactly one end strictly above".
- Test the boundary first.
- Winding number: with signs; for simple polygons the same result.
- Everything in whole numbers.
