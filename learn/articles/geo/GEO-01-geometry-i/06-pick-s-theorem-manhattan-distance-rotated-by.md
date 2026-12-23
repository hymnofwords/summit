---
id: GEO-01.06
title: "Pick's theorem and Manhattan distance turned by 45°"
level: L5
hard: false
prereqs: [GEO-01.05]
cues: ["Pick's theorem", "lattice points inside a polygon", "boundary lattice points gcd", "Manhattan distance", "rotate by 45 degrees", "maximum Manhattan distance", "Chebyshev distance", "u = x+y v = x-y"]
---

> [!story] Nails in a board
> On a board with nails in a square pattern, you stretch a rubber band around some of them. How large is the area? A child counts the nails inside and those under the band, does a small calculation, and has the exact answer. No ruler, no angles.
>
> The second half of the section is about a taxi. In a city with a grid of streets, one cannot drive diagonally. If one turns the map by 45°, the strange taxi distance becomes something much more convenient.

Both ideas belong together: they use that the points lie on a **grid**.

### The picture: counting nails

> [!picture] Board, band and turned map
> Area becomes counting, and a sum becomes a maximum.
>
> | On the board and in the city | In the program |
> |---|---|
> | nails inside the band | `I`, the inner lattice points |
> | nails touched by the band | `B`, the boundary points |
> | from one nail to the next along an edge | `gcd(|dx|, |dy|)` steps |
> | driving along streets | `|x1 − x2| + |y1 − y2|` |
> | the map turned by 45° | `u = x + y`, `v = x − y` |

![A triangle with 12 boundary points and 4 interior points.](img/pick.svg)

### The idea in plain words

**Pick.** Each inner nail stands for one unit square of area. Each nail on the edge stands for half a square, since the other half of its surroundings is outside. At the corners, the band turns, and in one whole round this costs exactly one unit. So `A = I + B/2 − 1`.

**Manhattan.** `|a| + |b|` is the larger one of `|a + b|` and `|a − b|`. So the taxi distance is the **maximum** of two differences: that of `x + y` and that of `x − y`. Each of these can be treated on its own.

### A tiny example by hand

{{trace: GEO-01/pick.trace.md}}

The area is 9, and `4 + 12/2 − 1 = 9` ✓.

> [!pause] Predict first
> How many boundary points has the edge from (0, 0) to (6, 4), both ends included?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `gcd(6, 4) = 2` steps, so 3 points: (0, 0), (3, 2), (6, 4).
>
> </details>

Count the inside points yourself. On the height `y = 1` the slanted edge is at `x = 4`, so 1, 2 and 3 lie inside. On the height `y = 2` it is at `x = 2`, so only 1 lies inside. That makes 4 points, as the formula says.

### The precise version

**Pick's theorem.** For a simple polygon whose corners are all lattice points: `A = I + B/2 − 1`. Solved for `I`, with twice the area: `I = (2A − B + 2)/2`.

`B` is the sum of `gcd(|dx|, |dy|)` over all edges: each edge counts its start but not its end.

{{code: GEO-01/pick.teach.cpp region=solve}}

**Turned coordinates.** With `u = x + y`, `v = x − y`:

`|x1 − x2| + |y1 − y2| = max(|u1 − u2|, |v1 − v2|)`.

{{code: GEO-01/manhattan.teach.cpp region=solve}}

### Why it works

**The gcd.** The step (dx, dy) can be divided into `g = gcd` equal lattice steps, and into no more: with a smaller step, one coordinate would no longer be whole.

**Pick, in three stages.**
1. *Rectangle* `a × b`, parallel to the axes: `I = (a − 1)(b − 1)`, `B = 2a + 2b`. `I + B/2 − 1 = ab − a − b + 1 + a + b − 1 = ab` ✓.
2. *Joining.* If one puts two polygons together along a common edge with `k` inner points, these become inner points: `I = I1 + I2 + k`, and `B = B1 + B2 − 2k − 2` (the two ends were counted twice). So `I + B/2 − 1 = (I1 + B1/2 − 1) + (I2 + B2/2 − 1)`. The formula adds up like the area does. So it can be used for joining and for removing.
3. *Triangles.* A right-angled triangle is half a rectangle, and any triangle is a rectangle without right-angled pieces. And each simple polygon can be divided into triangles.

**Manhattan.** `|a| + |b|` is `±a ± b` with the best choice of signs. The four possibilities are `a + b`, `a − b` and their negatives. So the maximum of `|a + b|` and `|a − b|`. And with `a = x1 − x2`, `b = y1 − y2`: `a + b = u1 − u2`, `a − b = v1 − v2` ✓.

**In one breath.** Pick counts area in nails; the turned map makes a sum into a maximum.

**Check on the tiny example.** `(18 − 12 + 2)/2 = 4` ✓.

### What it costs

Pick: `O(n·log C)` for the gcds. The farthest pair: one pass, `O(n)`, in place of `n²/2` pairs.

### Example problem E1: inner points

> **Problem.** For a lattice polygon, print the number of interior lattice points.
>
> Limits: `3 ≤ n ≤ 10^5`, coordinates up to `10^6`.
>
> Example: the square `(0,0), (4,0), (4,4), (0,4)` has `9`.

**From first reading to a plan.** Up to 10^12 inner points: counting is impossible. Area and boundary are quickly found, and Pick connects them.

**Testing.** The count was compared with testing every grid point of the box on random small polygons. The farthest pair was compared with all pairs.

{{code: GEO-01/pick.contest.cpp region=snippet}}

{{code: GEO-01/manhattan.contest.cpp region=snippet}}

### Pick with a dent

The polygon of [[GEO-01.05]]: (0, 0), (6, 0), (6, 4), (3, 1), (0, 4), with twice the area 30. The boundary: `6 + 4 + 3 + 3 + 4 = 20`. So `I = (30 − 20 + 2)/2 = 6`.

Count: in the row `y = 1`: (1,1), (2,1), (4,1), (5,1), without the corner (3,1): four. In the row `y = 2`: (1,2) and (5,2), since (2,2) and (4,2) lie on the boundary: two. In the row `y = 3`: the inside goes from 0 to 1 and from 5 to 6, without whole points between. Six ✓.

**With holes:** `A = I + B/2 − 1 + h` for `h` holes that do not touch one another or the outer border. Each hole contributes one more round.

**All points, boundary included:** `I + B = A + B/2 + 1`.

> [!pause] Quick check
> A triangle with lattice corners has no other lattice point on its boundary or inside. Its area?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `0 + 3/2 − 1 = 1/2`. All such "empty" triangles have the same area, however long and thin they are.
>
> </details>

### Taxi distances in the turned map

The points (1, 1), (4, 2), (2, 5), (6, 6):

| point | `u = x + y` | `v = x − y` |
|:---:|:---:|:---:|
| (1, 1) | 2 | 0 |
| (4, 2) | 6 | 2 |
| (2, 5) | 7 | −3 |
| (6, 6) | 12 | 0 |

The spread of `u` is `12 − 2 = 10`, that of `v` is `2 − (−3) = 5`. So the farthest pair has the distance 10: (1, 1) and (6, 6) ✓.

**What becomes easy in the turned map?**

- **"All points at a taxi distance of at most `r`"** form a diamond. In the turned map it is an upright **square** with the side `2r`. So counting points in a diamond becomes counting in a rectangle ([[DS-10.06]]).
- **The farthest point from a given one:** only the four extreme values of `u` and `v` matter.
- **The best meeting place, so that the largest way becomes as small as possible:** the middle of the box in `u` and `v`. The answer is half of the larger spread, rounded up, with some care for whole points.
- **Growing diamonds that must meet:** squares meet if they meet in both directions.

**And if the sum of all ways is to be small?** Then the turned map is not needed. `Σ (|x − x_i| + |y − y_i|)` splits into an x-part and a y-part, and each is solved by the median ([[GRD-02]]).

**The way back:** `x = (u + v)/2`, `y = (u − v)/2`. Only pairs with `u` and `v` both even or both odd belong to whole points. In the turned map, half of the places are empty. This is the most frequent trap in this method.

**The other direction.** The "king's distance" `max(|dx|, |dy|)` becomes a taxi distance if one takes `(x + y)/2` and `(x − y)/2`. So "sum of king's distances" becomes two median or prefix-sum tasks.

### A meeting place by hand

Where should the four points of the table meet, so that the longest way is as short as possible? In the turned map, `u` runs from 2 to 12, `v` from −3 to 2. The middle: `u = 7`, `v = −0.5`. The half of the larger spread is 5. So nobody has to go further than 5, and less is impossible, since (1, 1) and (6, 6) are 10 apart.

For a whole point: `u = 7` forces `v` to be odd. In the `v`-direction, the limit 5 leaves room: `v` may lie between `2 − 5 = −3` and `−3 + 5 = 2`. Take `v = −1`: `x = (7 − 1)/2 = 3`, `y = (7 + 1)/2 = 4`. The ways: from (1, 1): 5, from (4, 2): 3, from (2, 5): 2, from (6, 6): 5 ✓.

If both spreads are equal and even, there is only one middle. If its parity is wrong, there is no whole point at this distance, and the answer rises by 1.

### In more dimensions

For three coordinates, there are four combinations: `x + y + z`, `x + y − z`, `x − y + z`, `x − y − z`. The taxi distance is the largest difference in one of them. So the farthest pair costs `O(n·2^{d−1})` for `d` dimensions: for `d = 5`, 16 passes.

### Where the picture breaks

> [!picture] Where board and city differ
> On a board you see at once which nails are inside. The program sees only the corners.
>
> | The picture suggests | What is true |
> |---|---|
> | Pick works for any polygon | only if **all corners** are lattice points and the border does not cross itself |
> | nails can be counted one by one | with 10^12 of them, only the formula helps |
> | a turned map is a turned picture | it is also stretched by `√2`; so the diamond with radius `r` becomes a square with the side `2r` |
> | every place of the turned map is a place in the city | only those with `u + v` even |

### Mistakes and misconceptions

> [!watch] Counting both ends of each edge
> A square of side 3 has 12 boundary points. `gcd + 1 = 4` per edge gives 16, because each corner belongs to two edges. The plain gcd counts one end only, and `4 · 3 = 12` is right.

> [!watch] The gcd of negative differences
> An edge from (4, 0) to (0, 2) has the difference (-4, 2). `std::gcd` returns 2. The older `__gcd` may return -2, and the boundary count is too small. Take the absolute values first.

> [!watch] Forgetting the sign of the area
> If the corners run clockwise, the formula gives `2A = -18`. Then `I = A - B/2 + 1` becomes negative. Take the absolute value before you put it into Pick's formula.

> [!watch] Pick for corners that are not whole
> The triangle (0, 0), (1.5, 0), (0, 1.5) contains lattice points, but the formula fails.

> [!watch] Using Pick in space
> The tetrahedron with the corners (0,0,0), (1,0,0), (0,1,0) and (1,1,k) has no other lattice points, for every `k`. But its volume is `k/6`. The number of points does not determine the volume, so no such formula exists.

> [!watch] `x - y` as an index
> For the point (0, 5), `v = -5`, and the array is read in front of its beginning. Add the largest possible `y` to every `v`. The distances between points do not change.

> [!watch] Turning back without testing the parity
> For `u = 3`, `v = 2` you get `x = 5 / 2`. Rounded to 2, the point is wrong, because no whole-number point has these coordinates. `u` and `v` must both be even or both odd. If not, try the neighbours.

### Check yourself

**1. Compute by hand.** `I` for the triangle (0, 0), (4, 0), (0, 4)?

<details class="answer">
<summary>Answer</summary>

`2A = 16`, `B = 4 + 4 + 4 = 12`: `I = 3`: (1,1), (1,2), (2,1) ✓.

</details>

**2. Compute by hand.** The taxi distance of (0, 0) and (2, 3) in the turned map?

<details class="answer">
<summary>Answer</summary>

`u`: 0 and 5, `v`: 0 and −1. Maximum 5 ✓.

</details>

**3. Predict.** Can a lattice polygon have an area of 2.25?

<details class="answer">
<summary>Answer</summary>

No: `I + B/2 − 1` is a multiple of 1/2.

</details>

**4. True or false.** Two lattice polygons with the same `I` and `B` have the same area.

<details class="answer">
<summary>Answer</summary>

True. The area is `I + B/2 − 1`, and nothing else about the shape occurs in it. The two polygons can still look completely different.

</details>

**5. Find the bug.** For the farthest pair, a program calculates `max(hiU − loU + hiV − loV)`.

<details class="answer">
<summary>Answer</summary>

Both spreads are added in place of taking the larger one. And the extremes can belong to different points.

</details>

**6. What changes if.** you look for the **nearest** pair in the taxi distance?

<details class="answer">
<summary>Answer</summary>

The extremes do not help. One needs a sweep or a grid, as in [[GEO-02.02]].

</details>

**7. Explain it back.** Why does a boundary point count only half?

<details class="answer">
<summary>Answer</summary>

Seen from a straight edge, half of its surroundings lies inside. At the corners, it is more or less, and over the whole round these deviations add up to exactly one unit.

</details>

### Change one thing

You want the number of whole points on or below the line from (0, 0) to (a, b), above the x-axis. Predict how to use Pick.

The triangle (0, 0), (a, 0), (a, b) has `2A = a·b` and `B = a + b + gcd(a, b)`. With `I + B`, one has all points of the triangle. This is a sum of the kind `Σ ⌊b·x/a⌋`, and Pick gives it directly for this special case. The general one is solved with the Euclidean algorithm ([[NT-07]]).

### Quick recap

- `A = I + B/2 − 1` for simple polygons with lattice corners.
- `B` = sum of the gcds of the edges.
- `|dx| + |dy| = max(|du|, |dv|)` with `u = x + y`, `v = x − y`.
- Diamonds become squares; only places with the same parity exist.
- Sum of ways: separately by medians, without turning.
