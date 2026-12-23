---
id: GEO-03.02
title: "Point in a convex polygon in O(log n)"
level: L7
hard: false
prereqs: [GEO-03.01]
cues: ["point in convex polygon", "logarithmic query", "binary search on a fan", "many point queries", "wedge search"]
---

> [!story] The fan and the fly
> A fan lies open on the table. All its ribs start at the same point. A fly sits down on it. To find out between which two ribs it sits, you do not look at every rib. You look at the middle one: is the fly to the left or to the right? After a few looks the gap is found. Then only one question remains: is the fly on the paper, or beyond its edge?
>
> A convex polygon with 100,000 corners and 100,000 query points: testing all edges for each point means 10^10 steps. The fan reduces that to about 17 looks per point.

### The picture: ribs from one corner

> [!picture] From fan to polygon
> Corner 0 is the pivot. Each other corner is the end of a rib, and the ribs are sorted by angle.
>
> | On the table | In the program |
> |---|---|
> | the pivot | `h[0]` |
> | the ribs | the rays from `h[0]` to `h[1], …, h[n−1]` |
> | looking at a rib | the sign of `cross(h[0], h[mid], q)` |
> | the gap with the fly | the wedge between `lo` and `lo + 1` |
> | the paper's edge | the polygon edge from `h[lo]` to `h[hi]` |

![Find the wedge, then test one edge.](img/inside.svg)

### The idea in plain words

In a convex polygon, the directions from one corner to all others are sorted by angle. So binary search works on them. It finds the one triangle that could contain the point. Whether the point is really inside is decided by the triangle's outer edge.

### A tiny example by hand

The square has the corners (0, 0), (4, 0), (4, 4), (0, 4). The point is (3, 2).

{{trace: GEO-03/inside.trace.md}}

The middle rib goes to (4, 4). The cross product is `4·2 − 4·3 = −4`: the point is on its right. So it is in the first wedge. The edge from (4, 0) to (4, 4) has the point on its left: `0·2 − 4·(−1) = 4`. It is inside.

> [!pause] Predict first
> And (5, 2)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The rib gives `4·2 − 4·5 = −12`, the same wedge. The edge gives `0·2 − 4·1 = −4`: outside.
>
> </details>

### The precise version

Let `h` be the corners in counter-clockwise order, without three on a line, and `n ≥ 3`.

1. If `q` is to the right of the rib to `h[1]` or to the left of the rib to `h[n−1]`: outside.
2. Search for the last `lo` such that `q` is to the left of the rib to `h[lo]` or on it.
3. `q` is inside or on the boundary exactly when `cross(h[lo], h[lo+1], q) ≥ 0`.

{{code: GEO-03/inside.teach.cpp region=solve}}

The hull function is that of [[GEO-02.01]]. If the statement gives a polygon that is already convex, you need only the second function.

### Why it works

**The ribs are sorted.** All corners lie to the left of the edge from `h[0]` to `h[1]`, within an angle of less than 180°. Going round, one always turns left. So the angles increase.

**The binary search.** The statement "`q` is to the left of the rib `i` or on it" is true for small `i` and false for large ones. Step 1 made it true for `i = 1`. The loop keeps: true for `lo`, and not known to be true beyond `hi`.

**The last test.** Within the wedge, the polygon is exactly the triangle `h[0], h[lo], h[hi]`. Two of its sides are the ribs, and they have been tested. The third one remains.

**In one breath.** The angle tells which triangle, the edge tells inside or outside.

**Check on the tiny example.** `lo = 1, hi = 3`, then `hi = 2`. One edge test. ✓

### What it costs

`O(log n)` per query: about 17 cross products for 10^5 corners. Building the hull costs `O(n log n)` once. All calculations are in integers. For coordinates up to 10^9, the differences reach `2·10^9` and the cross product `8·10^18`. That just fits in 64 bits with a sign.

### Example problem E1: inside or not

> **Problem.** Build the convex hull of given points. For each query, say whether the point is inside or on the boundary.
>
> Limits in the local tests: `n ≤ 9`, `q ≤ 8`; coordinates up to `10^9`.
>
> Example: a corner of the hull counts as inside.

**From first reading to a plan.** Three words matter: "convex", "many queries", "on the boundary". If the polygon is not convex, this method fails; use ray casting in `O(n)` ([[GEO-01.05]]).

**Testing.** Test every edge: the point is inside if it is on the left of all. Degenerate hulls, with all points on a line, are treated separately.

{{code: GEO-03/inside.contest.cpp region=snippet}}

### A larger example by hand

The pentagon (0, 0), (4, 0), (6, 3), (3, 6), (0, 4), and three questions. The pivot is (0, 0), and the ribs are numbered 1 to 4.

| `q` | rib 1 | rib 4 | search | edge test | answer |
|---|:---:|:---:|---|:---:|---|
| (4, 4) | 16 | −16 | rib 2: 12, rib 3: −12, wedge 2–3 | 3 | inside |
| (5, 5) | 20 | −20 | rib 2: 15, rib 3: −15, wedge 2–3 | −3 | outside |
| (5, −1) | −4 | — | — | — | outside at once |

For (5, 5) the edge goes from (6, 3) to (3, 6): `(−3)·2 − 3·(−1) = −3`. The point lies a little beyond the line `x + y = 9`. The value 3 for (4, 4) and −3 for (5, 5) shows that both are equally far from this edge, one on each side.

### Degenerate cases on the first rib

What if `q` lies on the line through `h[0]` and `h[1]`, but beyond `h[1]`? Example: the square and the point (6, 0). Step 1: `cross(h[0], h[1], q) = 0`, not negative, so it goes on. The search ends with `lo = 1`, `hi = 2`. The edge from (4, 0) to (4, 4): `0·0 − 4·2 = −8`: outside ✓. And behind the pivot, (−2, 0)? The rib to `h[3] = (0, 4)`: `0·0 − 4·(−2) = 8 > 0`: outside in step 1 ✓.

On the last rib: `q = (0, 6)`. The rib to `h[3]` gives 0, not positive. The search ends with `lo = 2`, `hi = 3`, since the index `n − 1` is never tested as `mid`. The edge from (4, 4) to (0, 4): `(−4)·2 − 0·(−4) = −8`: outside ✓.

So no special case is needed if `n ≥ 3` and no three corners are on a line. For `n = 1` compare the points. For `n = 2` test whether `q` is on the segment.

### The other way: upper and lower hull

Split the polygon at its leftmost and rightmost corners into a lower and an upper chain. Both are sorted by `x`. For `q`, find the edge above and the edge below by binary search over `x`, and test one cross product each. This version is a little longer. Its advantage: it also works while points are being **added**, if each chain is stored in a `std::set`. That is the dynamic hull for insertions only.

> [!pause] Quick check
> Which data structure do you use if corners are only added and the question is always "is q inside the hull"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two ordered sets by `x`, one per chain. A new point removes the neighbours that are now inside. Each point is removed at most once.
>
> </details>

### More binary searches on a convex polygon

The sorted order of the edges allows further questions in `O(log n)`:

- **The farthest corner in a direction** `d`. The product `h[i]·d` rises and falls once around the polygon. Better: search among the edge directions, sorted by angle, for the place where they turn past the perpendicular of `d`.
- **Does a line hit the polygon?** Find the farthest corners on both sides. It hits if they are on different sides.
- **The tangents from an outside point.** The two corners at which the whole polygon lies on one side. They can also be found by binary search, with several cases. For a single point a loop is simpler.

### Where the picture breaks

> [!picture] Where the fan differs
> A fan has a round edge and equal gaps. A polygon has neither.
>
> | The picture suggests | What is true |
> |---|---|
> | any polygon can be opened like a fan | only convex ones (or those that are star-shaped around the pivot) |
> | the wedges have equal angles | they can be extremely thin; only exact arithmetic separates them |
> | the edge of the paper is the same everywhere | each wedge has its own edge |
> | the fly is either on or off | it may sit on the edge; the statement decides whether that counts |

### Mistakes and misconceptions

> [!watch] Clockwise order
> The square is given as (0,0), (0,2), (2,2), (2,0), that is clockwise. All signs are reversed, and the point (1, 1) in the middle is reported as outside. Many statements do not promise a direction. Compute the signed area first, and reverse the list if it is negative.

> [!watch] Three corners on a line
> With (0, 0), (4, 0), (0, 4), (0, 2), the last two ribs have the same direction. For the point (0, 6), the search ends in the wedge between them, which has no width. The edge test gives 0, and the point outside is reported as inside. Remove such corners first.

> [!watch] Forgetting the first test
> For the point (3, −1) below the square, no rib has it on its left. The search ends in the wedge 1. The edge from (4, 0) to (4, 4) has it on its left, with the value 4. So the point is reported as inside.

> [!watch] Counting the boundary as outside
> With `> 0` in the last line, the point (4, 2) on the right edge of the square is rejected, because its cross product is 0. Some statements count the boundary, others do not. Read the word: "inside or on" needs `>= 0`. Test a corner and the middle of an edge.

> [!watch] Computing angles with `atan2`
> The directions (1000000000, 999999999) and (999999999, 999999998) are different, but their angles differ only by about 10^-18. As `double` both are the same number, and the search picks the wrong wedge. The cross product is -1, exactly. Use it for every comparison.

> [!watch] Overflow with larger coordinates
> For coordinates up to 10^10, a difference can reach 2·10^10 and a product 4·10^20. A `long long` ends at about 9·10^18. The sign of the cross product is then random. Up to 10^9 all is well; beyond that, compute the products in `__int128`.

> [!watch] Using it for one query
> There are 1000 corners and one single point. The binary search saves nothing: reading the corners already takes 1000 steps. A loop that tests every edge has five lines and fewer special cases. The logarithm pays off only with many questions for the same polygon.

### Check yourself

**1. Compute by hand.** The square 0..4 and the point (1, 3). Which wedge?

<details class="answer">
<summary>Answer</summary>

The rib to (4, 4): `4·3 − 4·1 = 8`, left. So the wedge 2–3 and the edge from (4, 4) to (0, 4): `(−4)(−1) − 0 = 4`: inside.

</details>

**2. Predict.** How many cross products per query for 1,000 corners?

<details class="answer">
<summary>Answer</summary>

About 10 in the search, 2 before and 1 after: 13.

</details>

**3. True or false.** Any corner can be the pivot.

<details class="answer">
<summary>Answer</summary>

True. The method only uses that the directions are in order, and that holds from every corner.

</details>

**4. Find the bug.** A program sets `hi = n` at the beginning.

<details class="answer">
<summary>Answer</summary>

Then `h[n]` can be read, one place behind the last corner. The fan has its last triangle at `n - 2` and `n - 1`.

</details>

**5. What changes if.** "strictly inside" is asked?

<details class="answer">
<summary>Answer</summary>

Three strict comparisons: left of the first rib, right of the last rib, left of the edge. Points on inner ribs are fine.

</details>

**6. Compute by hand.** The pentagon (0,0), (4,0), (6,3), (3,6), (0,4) and the point (4, 4)?

<details class="answer">
<summary>Answer</summary>

The ribs: (4,0) gives 16, (6,3) gives `6·4 − 3·4 = 12`, (3,6) gives `3·4 − 6·4 = −12`. The wedge between (6,3) and (3,6). The edge: `(−3)·1 − 3·(−2) = 3`: inside.

</details>

**7. Explain it back.** Why is a single edge test enough at the end?

<details class="answer">
<summary>Answer</summary>

Inside the wedge, only that edge separates the polygon from the rest.

</details>

### Change one thing

All query points are known in advance and `n` and `q` are both 10^5. Predict whether sorting them helps.

Sorted by angle around `h[0]`, the queries can be handled with one pointer that moves along the ribs. The time after sorting is linear. But sorting costs `O(q log q)`, so nothing is won. The binary search stays the simplest method.

### Quick recap

- A convex polygon is a fan of triangles around one corner.
- Two tests for the outer ribs, binary search for the wedge, one test for the edge.
- `O(log n)` per query, all in integers.
- Needs: convex, counter-clockwise, no three corners on a line.
- The chain version allows insertions.
