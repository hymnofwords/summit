---
id: GEO-04.04
title: "Geometry with binary search, and Minkowski sums"
level: L8
hard: true
prereqs: [GEO-04.03]
cues: ["binary search on the answer in geometry", "largest inscribed circle", "extreme point of a convex polygon", "Minkowski sum", "distance between convex polygons", "shrink the polygon"]
---

> [!story] The round table
> A family wants the largest round table that fits inside their oddly shaped kitchen, whose walls are straight and never turn inwards. Designing the table directly is hard. Asking "would a table of this radius fit" is easy.
>
> They push every wall inwards on paper by the radius. If some floor is left, the centre of such a table can stand there. So they try a big radius, then a smaller one, halving the doubt each time.

When the best value is hard to compute but easy to **check**, search for it. In geometry the check is often a half-plane intersection, a **Minkowski sum** or a binary search around a convex polygon.

### The picture: push every wall inwards

> [!picture] Push every wall inwards
> The centre must stay at least r from every wall, which is the polygon with every side moved in by r.
>
> | In the kitchen | In the program |
> |---|---|
> | the walls | edges of a convex polygon |
> | a table of radius r | the value being tried |
> | walls pushed in by r | half-planes shifted along their normals |
> | floor still left | non-empty intersection |
> | trying another size | one step of binary search |

![A polygon and its shrunken copy](img/inscribed.svg)

### The idea in plain words

A circle of radius `r` fits exactly when some point is at distance at least `r` from every edge line. Each such condition is a half-plane. If radius `r` fits, every smaller radius fits, so the answers are "yes, yes, yes, no, no" and binary search finds the change.

### A tiny example by hand

A right triangle with legs 8 and 6. Its true largest circle has radius 2.

> [!pause] Before the table: predict
> Does radius 3.125 fit? Does radius 1.5625?

> [!pause] Predict first: how many steps
> Starting with the range 0 to 100, how many halvings give an error below `0.000001`?

<details class="answer">
<summary>Then check</summary>

About 27, since `100 / 2^27` is under a millionth. The code uses 60, which reaches the limit of double precision.

</details>

{{trace: GEO-04/inscribed.trace.md}}

3.125 does not fit and 1.5625 does, so the answer lies between them.

### The precise version

For a counter-clockwise edge from `a` with direction `d`, the inward unit normal is `(-d.y, d.x)` divided by its length. The point set allowed for radius `r` is the intersection of the half-planes through `a + r·n` with direction `d`. Binary search `r` between 0 and a bound no circle can exceed, testing emptiness by clipping.

{{code: GEO-04/inscribed.teach.cpp region=solve}}

Rules to remember:

1. **Prove monotonicity** before searching.
2. **Fix the number of iterations** instead of waiting for a tiny interval.
3. **Normalise the normal** so that shifting by `r` means distance `r`.
4. **Return the side that is known to work.**

### Why it works

**In one breath.** Feasibility only gets harder as the circle grows, so the boundary between yes and no can be bisected.

**In more detail.** A centre that works for radius `r` works for every smaller radius, since its distances to the edges do not change. So the feasible radii form an interval starting at 0. Its upper end is the answer. Each bisection step keeps `lo` feasible and `hi` infeasible, and halves their distance. For a convex polygon, a point inside every shifted half-plane is at distance at least `r` from every edge line, and therefore from the boundary.

**Check on the tiny example.** For the triangle, radius 1.95 leaves a small room and 2.34 leaves none, closing in on 2. ✓

### What it costs

Each test clips a polygon by `n` lines, `O(n²)` with the simple clip or `O(n)` with a presorted deque. Times about 60 iterations.

| corners | simple clip | deque |
|:---|:---|:---|
| 100 | 6·10^5 | 6·10^3 |
| 10,000 | 6·10^9 | 6·10^5 |

### Example problem E1: the largest table

> **Problem.** Given points, print the radius of the largest circle inside their convex hull.
>
> Limits: `n ≤ 9` in the tests; coordinates small.
>
> Example: collinear points give radius 0.

**Plan.** Binary search the radius, test by clipping.

**Testing.** Compared with solving every triple of edges for the circle touching all three and keeping the feasible ones.

**Contest version.**

{{code: GEO-04/inscribed.contest.cpp region=snippet}}

### Binary search inside a convex polygon

The second use of bisection is on the **corners themselves**. Which corner is farthest in a given direction `d`? The outward normals of the edges turn once around the circle in increasing order. The answer is the corner whose two neighbouring normals surround `d`, found by one `lower_bound` with an angle comparison that starts at the first normal.

{{code: GEO-04/tangent.teach.cpp region=solve}}

Build once in linear time and answer each query in `O(log n)`. This single routine decides whether a line misses a convex polygon (compare the maximum and minimum of the dot product with the normal of the line), finds the closest a moving line comes to a set of points, and solves "largest `a·x + b·y` over these points" for many `(a, b)`. It is the geometric form of the convex hull trick from dynamic programming.

### Minkowski sums and distances

The sum `A + B` holds every `a + b`, and for convex polygons it is built by merging edges in angle order, as in [[GEO-03.03]]. Its main use here is turning a question about two shapes into a question about one shape and one point. Negate `B`. Then `A` and `B` overlap exactly when `A + (-B)` contains the origin, and the distance between `A` and `B` is the distance from the origin to that sum. A robot of convex shape `B` collides with obstacle `A` when its reference point enters `A + (-B)`, so path planning for a shape becomes path planning for a point.

Sums can also be combined with search. "For how long can this shape move in direction `v` before touching that one" is the first time the ray from the origin enters the sum. "By how much must the shape shrink to fit" is a binary search whose test is an emptiness check.

### Choosing between bisection and a direct method

Bisection costs a factor of about 50 and saves a great deal of thought. A direct method exists for the largest circle, by removing edges in the order in which they vanish as the walls move, but it is long and easy to get wrong. In a contest, take the logarithm.

Ternary search is the sibling for functions with a single peak: the distance from a point moving along a segment to a convex set is convex in the position, so a ternary search finds its minimum. Nesting a ternary search over `x` and another over `y` works for any convex function of two variables, at the cost of a squared iteration count.

### Precision

A fixed iteration count never loops forever. A condition such as `while (hi - lo > 1e-12)` can, when the values are large enough that adjacent doubles differ by more than the threshold. The tolerance inside the clipping test must be smaller than the accuracy you want from the search.

### How many rounds does a bisection need?

Each round halves the interval. From a width of `10^6` down to `10^-7` it takes `log2(10^13)`, so 44 rounds. With 50 or 60 you are on the safe side. More than 100 bring nothing, because a `double` has only 53 binary digits.

If each test costs `O(n)`, you pay 60 passes. For `n = 10^5` that is 6 million steps with some divisions, and no reason for worry.

### Where the picture breaks

> [!picture] Where the kitchen differs from the program
> A real table can be nudged; the program only knows yes or no.
>
> | The picture says | What to remember |
> |---|---|
> | walls have some give | the boundary counts as fitting within a tolerance |
> | an inward corner changes the problem | convexity is required for half-planes |
> | the family tries sizes at random | bisection halves the doubt each time |
> | the answer is one table | the centre may not be unique |

### Mistakes and misconceptions

> [!watch] Bisecting a question that is not monotone
> "Is there a circle of radius **exactly** `r` that touches three walls?" may be yes at 2, no at 3 and yes at 5. Bisection then ends at one of the changes, and which one depends on the start values. Ask "does radius `r` fit?" instead: once it is no, it stays no.

> [!watch] Moving the walls outwards
> With the normal turned the wrong way, each wall steps back by `r` and the room grows. Every radius fits, and the search ends at the upper limit, 100. If your answer equals the limit, look at the sign first. For counter-clockwise order, the inward normal is `(-d.y, d.x)`.

> [!watch] Forgetting to divide by the length
> In the triangle with sides 6, 8 and 10 the walls then move by 6r, 8r and 10r. The search stops at 0.24 instead of 2. Divide the normal by its length, so that every wall moves by exactly `r`.

> [!watch] Looping until the gap is tiny
> Near 10^9 two neighbouring `double` values are about 10^-7 apart. The condition `hi - lo > 1e-12` can never become false, and the program hangs. Use a fixed number of rounds, such as 60 or 100.

> [!watch] An upper limit that is too small
> For a square of side 10^6 the answer is 500,000. With `hi = 100` every test says yes, and the program prints 100 without any complaint. Choose the limit from the largest coordinate in the statement, not from the sample.

> [!watch] Collinear corners in the tangent search
> The binary search goes by the direction of the edges. If three corners lie on a line, two edges have the same direction, and the comparison gives 0 where the search expects left or right. It may stop in the middle of a side. Remove such corners when you build the hull.

> [!watch] Adding instead of subtracting the second shape
> Two shapes overlap exactly if some difference `a - b` is 0. For two equal squares from (1,1) to (2,2) the sum lies between (2,2) and (4,4) and does not contain the origin, so you would report "no contact". Negate the second shape first, then add.

### Check yourself

**1. Predict.** Largest circle in a square of side 10.

<details class="answer">
<summary>Half</summary>

5. The centre is in the middle, and each side is half of 10 away.

</details>

**2. True or false.** The optimal centre is always unique.

<details class="answer">
<summary>Long box</summary>

False. In a long rectangle, a whole segment of centres gives the same largest distance.

</details>

**3. Find the bug.** Feasible sets `hi = r`.

<details class="answer">
<summary>Direction</summary>

If radius `r` fits, the answer is at least `r`, so `lo` must go up. The bug throws away the good half.

</details>

**4. What changes if....** the circle may cross one chosen wall?

<details class="answer">
<summary>Drop it</summary>

Leave that wall where it is, or drop its half-plane. The shift by the radius is what keeps the circle away from a wall.

</details>

**5. Compute by hand.** Extreme of the square `(0,0)..(2,2)` in direction `(1,1)`.

<details class="answer">
<summary>Corner</summary>

4, reached at the corner (2,2): `2·1 + 2·1`.

</details>

**6. Explain it back.** Why is the predicate monotone?

<details class="answer">
<summary>Same centre</summary>

A centre that is at least `r` away from every wall is also at least that far for a smaller radius. So "fits" never turns into "does not fit" when `r` shrinks.

</details>

**7. Cost.** `10^5` direction queries on a hull of `10^5`?

<details class="answer">
<summary>Log</summary>

About `1.7·10^6` steps: one binary search per query, and `log2(10^5)` is about 17.

</details>

### From statement to method

**A problem to read.** "Two ships sail from given positions with constant velocities. Each ship is a convex polygon. When do they first touch?" Look at the motion from the first ship. Only the relative velocity remains. Then replace the two ships by one polygon, the first plus the negated second, and one point moving in a straight line. The question becomes when a ray first enters a convex polygon, which is a small loop over its edges. No search is needed at all.

**A second problem to read.** "Find the smallest `T` such that all guards, each able to move `T` units, can meet at one point." Each guard reaches a disk of radius `T`, and the test is whether all disks share a point. It is monotone in `T`, so bisect. The test for disks is harder than for half-planes, which shows the general lesson: after choosing bisection, the whole difficulty moves into the check, so pick the form of the check you can trust.

**How to argue monotonicity.** Say what a witness is, then show that a witness for one value remains a witness for every larger or smaller value. Here the witness is a centre. A witness for radius `r` is a witness for smaller radii without moving it. If you cannot finish that sentence, do not bisect.

**Iteration counts.** Each step halves the range, so from a range of `10^6` down to `10^-6` takes about 40 steps. Sixty or a hundred costs little and removes all doubt. If each check costs `10^6` operations, that is still within a second or two, and it is worth reducing the range with a better upper bound, such as half the width of the polygon from the first section.

**Cross-checking.** The slow definition for the largest circle solves every triple of edges for a circle touching all three. It is slow and short, shares no idea with bisection, and therefore catches real mistakes, such as a normal pointing the wrong way.

### Change one thing

Ask for two equal circles that do not overlap, as large as possible. Predict. Shrink the polygon by `r`; the two centres must be `2r` apart, so compare `2r` with the diameter of the shrunken polygon, using the calipers of the first section.

### Variants and extensions

- **Smallest circle around points.** Ask "do all circles of radius `r` meet?" and halve the range of `r`, or use Welzl's method ([[GEO-03.05]]).
- **When do two shapes touch?** For a given time the test is "is 0 inside the Minkowski difference?". Moving a shape only moves the difference ([[GEO-03.03]]).
- **Convex distance.** The distance from a moving point to a convex set is convex in time, so ternary search works ([[SRC-08.02]]).
- **Best quotient.** "Is `A/B ≥ x` possible?" becomes "is `A − x·B ≥ 0` possible?" ([[SRC-05.07]]).

### What to practise next

- Trace the triangle search.
- Code the extreme-corner query.
- Continue with exact predicates.

### Quick recap

- Check is easier than compute.
- Fix iterations.
- Normals sorted allow bisection.
- Sum turns two shapes into one.
