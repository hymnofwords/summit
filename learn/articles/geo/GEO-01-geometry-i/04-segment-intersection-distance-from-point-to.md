---
id: GEO-01.04
title: "Segment intersection and distance from a point to a segment"
level: L5
hard: false
prereqs: [GEO-01.03]
cues: ["do two segments intersect", "distance from point to segment", "closest point on a segment", "touching endpoints", "collinear overlap", "cross product segment test"]
---

> [!story] Two paths on the map
> Two hiking paths are drawn on a map. Do they cross? Seen as endless lines, they nearly always would. But paths have a beginning and an end. Perhaps one of them stops three metres before the other.
>
> The second question of this section is similar: how far is it from the hut to the path? Straight across, if the foot of the perpendicular lies on the path. But if the path ends before that, one has to go to its end.

In both cases, the difference between **line** and **segment** makes the work.

### The picture: walls and their ends

> [!picture] Crossing and nearest place
> A segment separates only what lies beside it, not what lies in its extension.
>
> | On the map | In the program |
> |---|---|
> | path 1 separates the start and end of path 2 | `C` and `D` lie on different sides of the line `AB` |
> | path 2 separates the ends of path 1 | `A` and `B` lie on different sides of the line `CD` |
> | both are true | the segments cross |
> | one path ends exactly on the other | an orientation of 0, and the point lies in the box of the segment |
> | the hut lies "beside" the path | the foot of the perpendicular falls between `A` and `B` |

![Segment AB from (0,0) to (4,4) crosses segment CD from (0,4) to (4,0).](img/segments.svg)

### The idea in plain words

**Crossing.** If `C` and `D` lie on different sides of the line `AB`, the segment `CD` crosses this **line** somewhere. But perhaps outside `AB`. So also ask the other way round. If both separate one another, the crossing point lies on both segments.

**Distance.** Stand at `A` and look towards `B`. If the point lies behind you (dot product at most 0), `A` is nearest. Do the same at `B`. Otherwise the shortest way is the perpendicular, and its length is area divided by base.

### A tiny example by hand

{{trace: GEO-01/segments.trace.md}}

Both pairs have different signs: the segments cross, at (2, 2).

> [!pause] Predict first
> Shorten CD to the part from (0, 4) to (1, 3). Which pair of signs changes?
>
> <details class="answer">
> <summary>Answer</summary>
>
> (1, 3) is on the same side of AB as (0, 4): `4·3 − 4·1 = 8 > 0`. So the first pair now has equal signs: no crossing.
>
> </details>

### The precise version

**Intersection.** With `o1, o2` = orientation of `C` and `D` to `AB`, and `o3, o4` = of `A` and `B` to `CD`:

- `o1·o2 < 0` and `o3·o4 < 0`: a proper crossing.
- If one of the orientations is 0, the point lies on the **line** of the other segment. If it also lies in the bounding box of this segment, it lies on the segment itself: they touch.
- Otherwise: no common point.

{{code: GEO-01/segments.teach.cpp region=solve}}

**Distance of `p` from the segment `AB`:**

- `(B − A)·(p − A) ≤ 0`: `|p − A|`.
- `(B − A)·(p − B) ≥ 0`: `|p − B|`.
- Otherwise: `|(B − A) × (p − A)| / |B − A|`.

{{code: GEO-01/distance.teach.cpp region=solve}}

### Why it works

**Why both separations?** `CD` meets the line `AB` in exactly one point `S` if its ends are on different sides. `S` also lies on the line `CD`. In the same way, `AB` meets the line `CD` in one point. Two lines that are not parallel have only one common point. So both are `S`, and it lies on both segments.

**Why the box is enough.** A point on the line `AB` lies on the segment exactly if both coordinates lie between those of `A` and `B`. On a line, "between" in `x` and `y` means "between" on the line.

**All on one line.** Then all four orientations are 0. If the segments have a common piece, at least one end of one of them lies on the other. So the four tests are enough.

**Distance.** On a line, the distance to `p` first falls and then rises, with the minimum at the foot of the perpendicular. If the foot lies before `A`, the distance only rises on the segment: `A` is best. The same for `B`.

**In one breath.** Two walls cross if each one separates the ends of the other.

**Check on the tiny example.** 16 and −16, −16 and 16 ✓.

### What it costs

Four cross products or a few dot products: `O(1)`. The intersection is exact in whole numbers. For the products of signs, first take the sign, then multiply. The product of two cross products themselves would overflow.

### Example problem E1: two tasks

> **Problem.** Do segments `AB` and `CD` share a point? Separately, print the distance from `p` to segment `AB`.
>
> Limits: coordinates up to `10^9` in absolute value.
>
> Example: `(0,0)-(2,0)` and `(2,0)-(4,0)` touch: `YES`.

**From first reading to a plan.** Clarify whether touching counts. Here it does.

**Testing.** Intersection was compared with solving the two parametric equations exactly, on tiny coordinates that produce many touching and collinear cases. Distance was compared with a numerical search along the segment.

{{code: GEO-01/segments.contest.cpp region=snippet}}

{{code: GEO-01/distance.contest.cpp region=snippet}}

### All positions of two segments

Let `AB` run from (0, 0) to (4, 0).

| `CD` | `o1, o2` | `o3, o4` | result |
|---|:---:|:---:|---|
| (1, −1) to (2, 3) | −, + | +, − | crossing |
| (5, −1) to (6, 3) | −, + | +, + | none: beyond the end |
| (2, 0) to (3, 5) | 0, + | | touches: `C` lies on `AB` |
| (4, 0) to (6, 2) | 0, + | | touch at an end |
| (5, 0) to (7, 0) | 0, 0 | 0, 0 | on one line, but apart |
| (3, 0) to (7, 0) | 0, 0 | 0, 0 | overlap from 3 to 4 |
| (0, 2) to (4, 2) | +, + | | parallel, no point |

Keep this table as a test list. Many programs fail in lines 5 and 6.

### Where do they cross?

With `v = B − A` and `w = D − C`: the point is `A + t·v` with `t = ((C − A) × w)/(v × w)`.

**Example.** A = (0, 0), B = (4, 4), C = (0, 4), D = (4, 0). `v = (4, 4)`, `w = (4, −4)`. `v × w = −16 − 16 = −32`. `(C − A) × w = 0·(−4) − 4·4 = −16`. `t = 0.5`: the point (2, 2) ✓.

If you need the point exactly, keep it as a fraction: numerator and denominator are whole numbers. If you only need to know **whether** there is one, do not calculate it at all.

**If the segments overlap,** there is no single point but a common piece. Sort the four ends along the line. The common piece lies between the second and the third.

### Distances by hand

`AB` from (0, 0) to (4, 0):

- `p = (−3, 4)`: `(4, 0)·(−3, 4) = −12 ≤ 0`: before `A`. Distance `√(9 + 16) = 5`.
- `p = (2, 3)`: 8 > 0, and `(4, 0)·(−2, 3) = −8 < 0`: beside it. `|4·3 − 0·2|/4 = 3`.
- `p = (7, 4)`: `(4, 0)·(3, 4) = 12 ≥ 0`: behind `B`. Distance 5.

An oblique one: `AB` from (1, 1) to (4, 5), `p = (0, 5)`. `(3, 4)·(−1, 4) = 13 > 0`, `(3, 4)·(−4, 0) = −12 < 0`. The cross product: `3·4 − 4·(−1) = 16`. The length is 5. So the distance is 3.2.

> [!pause] Quick check
> Which formula goes wrong if one forgets the two end cases: for which of the points above would the result be too small?
>
> <details class="answer">
> <summary>Answer</summary>
>
> For (−3, 4) and (7, 4): the height above the line is 4, but the true distance is 5.
>
> </details>

### The same in one formula

Many programs calculate the nearest point with a limited parameter: `t = ((B − A)·(p − A))/|B − A|²`, cut off to the range from 0 to 1. Then `A + t·(B − A)` is the nearest point. For `p = (7, 4)`: `t = 28/16 = 1.75`, cut to 1: the point (4, 0), distance 5 ✓. This form is short and gives the place as well. But it divides and rounds. So for decisions, the three cases with whole numbers are better, and for output this form.

### More from the same tools

**Distance between two segments:** 0 if they intersect. Otherwise the minimum of four distances: each end from the other segment. Reason: if they do not meet, the shortest connection starts at an end of at least one of them.

**Rays and lines.** For a ray from `A` through `B`, drop the test at `B`. For a whole line, drop both.

**Comparing distances without a root:** the squared distance is either a whole number (at the ends) or a fraction `cross²/|v|²`. To compare, multiply crosswise, with `__int128`.

**Does a segment meet a rectangle?** Yes if one end lies inside, or if it crosses one of the four sides.

**Does a segment meet a circle?** Exactly if its distance from the centre is at most `r` and at least one end has a distance of at least `r` (if only the rim counts).

**Many segments:** testing all pairs costs `O(n²)`. With a sweep line it costs `O(n·log n)` to find one crossing pair ([[GEO-02.03]]).

### Where the picture breaks

> [!picture] Where the hiking paths differ
> A real path has a width. A segment has none.
>
> | The picture suggests | What is true |
> |---|---|
> | "nearly touching" is touching | exact calculation knows only yes or no |
> | two paths meet at one point | they can also share a whole piece |
> | the shortest way always runs straight across | only if the foot of the perpendicular lies on the segment |
> | crossing paths can be seen from one side | both separations must be tested |

### Mistakes and misconceptions

> [!watch] Only one of the two separations tested
> For `AB` from (0, 0) to (4, 0) and `CD` from (5, −1) to (6, 3), the program would report a crossing.

> [!watch] Multiplying the two cross products
> "Different signs" is often written as `c1 * c2 < 0`. With values up to 8 · 10^18 the product overflows, and its sign is random. Reduce each value to -1, 0 or 1 first, and multiply those.

> [!watch] Touching not considered
> With `< 0`, touching is missing; with `<= 0` for all, segments on one line that lie apart are reported as well.

> [!watch] The box test without the orientation 0
> The point (1, 3) lies in the box of (0, 0) to (4, 4), but not on the segment.

> [!watch] Taking the height above the line as the distance
> The point (10, 1) and the segment from (0,0) to (4,0): the height above the line is 1, but the nearest point of the segment is its end (4,0), at the distance √37. First test with dot products whether the foot of the height lies on the segment.

> [!watch] A segment consisting of one point
> `A = B`. Then `|B − A| = 0`. In the code, the first condition catches this case: `0 ≤ 0`, and the distance to `A` is returned.

> [!watch] The crossing point calculated and then tested with `==`
> (2.0000000001, 2) does not lie exactly on anything. Make the decision with whole numbers.

### Check yourself

**1. Compute by hand.** Do (0, 0)–(3, 3) and (1, 0)–(3, 1) meet?

<details class="answer">
<summary>Answer</summary>

`o1 = 3·0 − 3·1 = −3`, `o2 = 3·1 − 3·3 = −6`: the same side. No.

</details>

**2. Compute by hand.** The distance of (5, 1) from the segment (1, 1)–(4, 5)?

<details class="answer">
<summary>Answer</summary>

`(3, 4)·(4, 0) = 12 > 0`; `(3, 4)·(1, −4) = −13 < 0`; cross product `3·0 − 4·4 = −16`; `16/5 = 3.2`.

</details>

**3. Predict.** Two segments with a common end, otherwise different directions: result?

<details class="answer">
<summary>Answer</summary>

They touch: one orientation is 0, and the end lies in the box.

</details>

**4. True or false.** If the bounding boxes of two segments do not meet, the segments do not meet either.

<details class="answer">
<summary>Answer</summary>

True. A segment lies completely in its box, so a common point would lie in both boxes. The test is quick, and it excludes many pairs before the cross products.

</details>

**5. Find the bug.** A program uses only `o1 != o2 && o3 != o4` as the condition for "meet".

<details class="answer">
<summary>Answer</summary>

For four orientations of 0 it says no, even with an overlap. That case needs the box test. For the other cases it is a well-known short form that works, touching included.

</details>

**6. What changes if.** only proper crossings count, no touching?

<details class="answer">
<summary>Answer</summary>

Only the first condition: `o1·o2 < 0 && o3·o4 < 0`.

</details>

**7. Explain it back.** Why is the minimum of four end distances enough for two segments that do not meet?

<details class="answer">
<summary>Answer</summary>

If the shortest connection had both feet in the interior, it would be perpendicular to both. Then the segments would be parallel, and one can move the connection until it reaches an end, without getting longer.

</details>

### Change one thing

A robot moves from `A` to `B`, and a circular pillar with the centre `M` and the radius `r` stands in the way. The robot itself is a disc with the radius `s`. Predict the test.

Let the robot shrink to a point, and let the pillar grow to the radius `r + s`. The way is free exactly if the distance of `M` from the segment `AB` is at least `r + s`.

### Quick recap

- Crossing: each segment separates the ends of the other.
- Orientation 0 and in the box: touching.
- Multiply signs, never the products.
- Distance: test both ends with dot products, otherwise area by base.
- Two segments apart: the minimum of four end distances.
