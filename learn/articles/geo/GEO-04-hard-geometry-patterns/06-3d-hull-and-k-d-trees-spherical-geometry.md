---
id: GEO-04.06
title: "3D hulls, k-d trees and spherical geometry"
level: L8
hard: true
prereqs: [GEO-04.05]
cues: ["3D convex hull", "incremental hull", "k-d tree", "nearest neighbour", "great circle distance", "spherical geometry"]
---

> [!story] The gift wrapper
> A shopkeeper wraps a bundle of sticks whose tips point every way, stretching film tight over the tips. Each new tip that pokes outside tears out a patch of film, the patch that could be seen from the tip. They then stretch fresh film from the rim of the hole up to the new tip.
>
> Tips that stay under the film change nothing. At the end the film is a closed skin of flat triangles.

This last section is a tour of three tools worth recognising: the **3D convex hull**, the **k-d tree** and **geometry on a sphere**.

### The picture: lit faces are replaced

> [!picture] Lit faces are replaced
> The new point removes the faces it can see and closes the hole with a cone.
>
> | At the counter | In the program |
> |---|---|
> | a patch of film | a triangular face |
> | a tip poking out | a point outside the hull |
> | the torn patch | the faces visible from it |
> | the rim of the hole | the horizon edges |
> | fresh film to the tip | new faces, one per horizon edge |

![A solid with a new point outside it](img/hull3d.svg)

### The idea in plain words

Keep the faces with their corners ordered so that the normal points outwards. A point sees a face when the signed volume of the face and the point is positive. Delete the seen faces; every edge that bordered one seen and one unseen face is on the horizon; join each horizon edge to the point.

### A tiny example by hand

The corner tetrahedron `(0,0,0), (1,0,0), (0,1,0), (0,0,1)` and then the point `(2,2,2)`.

> [!pause] Before the table: predict
> How many of the four faces does the new point see, and how many faces does the hull have afterwards?

> [!pause] Predict first: finding the horizon
> Two visible faces share an edge. Is that edge part of the horizon?

<details class="answer">
<summary>Then check</summary>

No. Both its directions appear among visible faces. A horizon edge appears in only one direction.

</details>

{{trace: GEO-04/hull3d.trace.md}}

It sees one, the slanted face. Removing it leaves three; a cone of three is added, so six.

### The precise version

`side(f, q) = (b - a) × (c - a) · (q - a)` for face corners `a, b, c`. The first four points form a tetrahedron, oriented so the fourth is behind each face. For each later point, collect directed edges of visible faces; an edge `u→v` whose reverse is absent gives the new face `(u, v, q)`, which inherits an outward orientation. The volume is one sixth of the sum of `a · (b × c)` over the faces.

{{code: GEO-04/hull3d.teach.cpp region=solve}}

Rules to remember:

1. **Orient every face outwards.**
2. **Horizon edges are unpaired directed edges.**
3. **Assume no four points on a plane**, or handle coplanar faces on purpose.
4. **Triple products have degree three**; size the integers.

### Why it works

**In one breath.** The hull of the old points plus one new point is the old hull minus the lit faces plus a cone over their rim.

**In more detail.** A face of the old hull stays a face exactly when the new point is not beyond its plane, since then all points are still on one side. The faces the point is beyond form a connected cap. Every new face must contain the new point, and its other edge must be an edge where the old surface passes from visible to hidden, because only there does a plane through that edge and the point support all old points. Orientation is kept because the horizon edge keeps the direction it had on the removed face.

**Check on the tiny example.** Only the slanted face has the point beyond it; its three edges are the horizon. ✓

### What it costs

`O(n²)`: each new point scans all faces, and there are fewer than `2n` of them.

| points | faces at most | work |
|:---|:---|:---|
| 500 | 996 | about 5·10^5 |
| 10,000 | 19,996 | about 2·10^8 |

### Example problem E1: volume of the bundle

> **Problem.** Print six times the volume of the convex hull of the points.
>
> Limits: `n ≤ 10` in the tests; no four on a plane; coordinates up to 15.
>
> Example: four points give the tetrahedron itself.

**Plan.** Incremental hull, then signed tetrahedra from the origin.

**Testing.** Compared with testing every triple for being a face.

**Contest version.**

{{code: GEO-04/hull3d.contest.cpp region=snippet}}

### The k-d tree

To find the closest of many fixed points to a query, split the points at the median of `x`, then each half at the median of `y`, and alternate. Search the side containing the query first; visit the other side only if the splitting line is closer than the best distance found.

{{code: GEO-04/kdtree.teach.cpp region=solve}}

The array itself is the tree: the median of a range is its root. Building takes `O(n log n)`. On random points a query visits a logarithmic number of nodes plus a few; on unlucky inputs, such as all points on a circle around the query, it can visit all of them. The same structure counts points in a rectangle in `O(√n)` worst case. It is the general tool when the problem has two or more coordinates and nothing more special applies.

Use it knowingly: for one nearest pair use the sweep of [[GEO-02]], and for offline rectangle counting use a sweep with a Fenwick tree, both with firm guarantees.

### Spherical geometry

On a globe the shortest route is an arc of a **great circle**. Convert latitude and longitude to angles in radians. The central angle between two places follows from the dot product and the length of the cross product of their unit vectors, and the distance is the radius times that angle.

{{code: GEO-04/sphere.teach.cpp region=solve}}

The textbook formula `acos` of the dot product loses half its digits for nearby places, because the cosine is flat near zero. `atan2` of the two quantities is accurate everywhere.

Other facts to carry: the straight tunnel between two points at angle `θ` has length `2R sin(θ/2)`, so comparing tunnel lengths orders surface distances correctly. A triangle on a sphere has angles summing to more than 180 degrees, and its area is `R²` times the excess. To test which side of a great circle a place lies, take the sign of `(u × v) · w`, the same triple product as the hull test.

### Going further

The expected `O(n log n)` hull keeps, for each point, the faces it can see, and processes points in random order. A planar Delaunay triangulation is the lower part of a 3D hull of the lifted points, so a 3D hull routine can serve both, which ties this section to the previous one.

### Testing

For the hull, check that every point is behind or on every face, and that each directed edge has its reverse exactly once. These two checks catch orientation errors at once and need no second implementation.

### Worked example: a search in a k-d tree

Six points: `(2,3), (5,4), (9,6), (4,7), (8,1), (7,2)`. The first split is at `(7,2)`, by `x`. To the right of it lie `(9,6)` and `(8,1)`. Look for the nearest point to `(9, 2)`.

1. At the root the squared distance is `2² = 4`. The best so far is 4.
2. The query lies to the right, so go there. The point `(9,6)` has 16, `(8,1)` has `1 + 1 = 2`. The best is now 2.
3. Back at the root: could there be something better on the left? The dividing line `x = 7` is at squared distance 4 from the query. Everything on the left is at least that far away, and 4 is not below 2. So the whole left half is skipped.

The answer is `(8,1)`. Three points were looked at and three saved. The saving comes from step 3 alone. In many dimensions the dividing lines are nearly always close enough, and then hardly anything is skipped.

### Where the picture breaks

> [!picture] Where the film differs from the program
> Real film sags and folds; faces are exact planes.
>
> | The picture says | What to remember |
> |---|---|
> | a tip touching the film is fine | coplanar points need a decision |
> | the patch is found by looking | every face is tested |
> | flat bundles can be wrapped | all points on a plane give no solid |
> | a globe can be flattened | distances on a map are distorted |

### Mistakes and misconceptions

> [!watch] Four starting points in one plane
> The first four points of a cube may be its bottom. They enclose no volume, so "behind" and "in front" mean nothing, and all later faces are wrong. Look for two different points, a third off their line, and a fourth off their plane. If there is none, the solid is flat and has volume 0.

> [!watch] Faces with mixed orientation
> If one face lists its corners the other way round, its normal points inwards. It then counts as visible when it is hidden, a hole opens on the wrong side, and its part of the volume is subtracted. Orient each new face so that an inner point lies behind it.

> [!watch] Deleting faces while walking through them
> If you erase face 3 inside the loop, the old face 4 moves to place 3, and the loop goes on with place 4. One face is never tested and stays inside the solid. Copy the faces that survive into a new list and swap at the end.

> [!watch] Giving degrees to `sin` and `cos`
> `sin(90)` is about 0.894, not 1, because the functions expect radians. The distances look plausible and are all wrong. Multiply by `acos(-1) / 180` once, when reading the input.

> [!watch] Using `acos` for near places
> Two spots 0.11 metres apart come out as 0.13 metres on the Earth, and for one centimetre `acos` returns 0. The cosine is almost flat near 1, so the small difference is rounded away. Use `atan2(length of the cross product, dot product)`.

> [!watch] Searching both sides of the k-d tree always
> Without the test, each query visits all `n` nodes, and the tree gains nothing over a plain loop. Go into the far side only if the distance to the splitting line is smaller than the best distance so far. Compare squares with squares.

> [!watch] Expecting logarithmic time from a k-d tree
> Put 10^5 points on a circle and ask from its centre. All are equally far, so no branch can be cut, and each query takes 10^5 steps. The good behaviour holds for spread-out points and near queries. With a hostile test, look for a sweep or a Voronoi diagram.

### Check yourself

**1. Predict.** Faces of a hull with 5 corners, all triangles.

<details class="answer">
<summary>Twice minus four</summary>

6. With triangles only, a solid with `V` corners has `2V - 4` faces.

</details>

**2. True or false.** A point inside the hull removes no face.

<details class="answer">
<summary>Visibility</summary>

True. It lies behind all faces, so it sees none, and nothing changes.

</details>

**3. Find the bug.** Horizon keeps edges whose reverse is present.

<details class="answer">
<summary>Unpaired</summary>

If an edge appears in both directions, both neighbours are visible and it lies inside the hole. The horizon consists of edges whose reverse is **missing**.

</details>

**4. What changes if....** the surface area is wanted?

<details class="answer">
<summary>Norms</summary>

Add up half the length of the normal of each face. The cross product of two edges is twice the area of the triangle.

</details>

**5. Compute by hand.** Distance on a unit sphere from the north pole to the equator.

<details class="answer">
<summary>Quarter</summary>

About 1.5708. It is a quarter of the great circle: `2π / 4`.

</details>

**6. Explain it back.** Why search the near side first in a k-d tree?

<details class="answer">
<summary>Bound</summary>

A good find early makes the best distance small. Then the far side is more often out of reach and can be skipped.

</details>

**7. Cost.** Hull of 2,000 points this way?

<details class="answer">
<summary>Square</summary>

About `8·10^6` face tests: 2,000 points times at most 4,000 faces.

</details>

### From statement to method

**A problem to read.** "A courier drone flies between rooftops inside a convex safety volume spanned by the given beacons. Is a delivery point inside it?" Build the hull once, then a point is inside exactly when it sees no face. That is `O(h)` per question, fine for a few thousand questions.

**A second problem to read.** "Given shops as points on a map and many customers, report the nearest shop for each." All points are fixed before the questions, so a k-d tree fits. If all questions are also known in advance there are exact alternatives based on sweeps, but the tree is shorter and adapts to "the nearest three", "all within distance d" or "the nearest with a different colour" by changing only what `search` records and when it prunes.

**A third.** "Which of two cities is closer to the airport along the surface of the globe?" No trigonometry is needed beyond building unit vectors: the larger dot product is the smaller angle. Reserve `atan2` for printing the actual distance.

**Walking the k-d search.** Take the points `(1,1)`, `(5,2)`, `(9,9)` and the query `(4,4)`. The median in `x` is `(5,2)`, the root, at squared distance 5. The query is left of the splitting line `x = 5`, so go left first: `(1,1)` is at 18, no improvement. Now ask about the right side. The gap to the line is 1, its square is 1, which is below 5, so the right side must be searched, and `(9,9)` gives 50. The answer is 5. Had the gap been 3, its square 9 would have exceeded the best, and the right side could be skipped whole. That single comparison is all the cleverness in the structure.

### Change one thing

Ask for the distance from a point inside the hull to the nearest wall. Predict. Take the minimum over faces of the distance to the face plane, using the normal from the same cross product.

### Variants and extensions

- **Gift wrapping.** From an edge of the hull, turn a plane until it meets the next point. That costs `n` per face.
- **Random order.** Keep for each point a face it can see. In random order the expected cost is `n log n` even in three dimensions.
- **Other ways to group points.** Balls or grid cells can replace the boxes of the k-d tree. A grid is best if the points are spread evenly.
- **Area on a sphere.** A polygon with `n` corners and angles `αᵢ` has the area `r²·(Σαᵢ − (n − 2)π)`.

### What to practise next

- Do the tetrahedron step by hand.
- Code the nearest-neighbour search.
- Then take the practice pack.

### Quick recap

- Lit faces out, cone in.
- Unpaired edges form the horizon.
- Prune by the splitting line.
- Use atan2 on spheres.
