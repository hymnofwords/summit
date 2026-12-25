---
id: GEO-03.04
title: "Circles (circle–line, circle–circle, tangents, circumcircle)"
level: L7
hard: false
prereqs: [GEO-03.03]
cues: ["circle line intersection", "circle circle intersection", "tangent", "circumcircle", "radical line"]
---

> [!story] Two transmitters and one shipwreck
> A lighthouse hears an emergency call and measures: the ship is 5 miles away. A second lighthouse, 6 miles to the east, also measures 5 miles. On the chart, the officer draws a circle around each of them. The circles meet at two points. One of them is on land. The ship is at the other.
>
> Circles enter problems wherever a distance is fixed. Nearly all questions about them can be reduced to one: where does a **line** meet a circle?

### The picture: first to the foot, then to both sides

> [!picture] From the centre to the line
> Drop a perpendicular from the centre onto the line. The two crossing points lie at equal distances on both sides of its foot.
>
> | On the chart | In the program |
> |---|---|
> | the perpendicular | the direction `(a, b)` |
> | its foot | `(fx, fy)` |
> | half the chord | the root of `r² − d²` |
> | the step along the line | the direction `(−b, a)` |
> | two circles | the line through their common points |

![Foot of the perpendicular, then step along the line.](img/circle.svg)

### The idea in plain words

Radius, distance and half chord form a right-angled triangle: `d² + (half chord)² = r²`. That gives the number of points at once: `d > r` none, `d = r` one, `d < r` two. For two circles, subtract their equations. The squares disappear, and what remains is a line.

### A tiny example by hand

{{trace: GEO-03/circle.trace.md}}

The circles: `x² + y² = 25` and `(x − 6)² + y² = 25`. The difference: `12x − 36 = 0`, so `x = 3`. Then `y² = 25 − 9 = 16`, and `y = ±4`.

> [!pause] Predict first
> Both radii are 3 in place of 5. How many common points are there?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One, (3, 0). The distance 6 is exactly the sum of the radii.
>
> </details>

### The precise version

**Circle and line.** The circle has the centre (0, 0) and the radius `r`, the line is `a·x + b·y = c`. Let `n = a² + b²`.

- The foot: `(a·c/n, b·c/n)`, at the squared distance `c²/n`.
- `h² = r² − c²/n`. Negative: no point. Zero: the foot touches. Positive: foot ± `h/√n · (−b, a)`.

**Circle and circle.** The second one has the centre `(x, y)` and the radius `s`. The common points lie on the line `2x·X + 2y·Y = r² − s² + x² + y²`.

{{code: GEO-03/circle.teach.cpp region=solve}}

If the first centre is not the origin, move everything there first and back at the end.

### Why it works

**The foot** lies on the line, since `a·(ac/n) + b·(bc/n) = c`. And it has the direction `(a, b)`, which is perpendicular to the line. So it is the nearest point.

**The step.** `(−b, a)` has the length `√n` and runs along the line. After the step `k·(−b, a)` with `k = √(h²/n)`, the distance from the foot is `h`. By Pythagoras, the distance from the centre is `r`.

**The difference of the circles.** A point on both circles satisfies both equations and so their difference. Conversely, if a point is on the first circle and on the line, it is also on the second one.

**In one breath.** Pythagoras for the line, subtraction for the second circle.

**Check on the tiny example.** `a = 12`, `b = 0`, `c = 36`: foot (3, 0), `h² = 25 − 9 = 16`. ✓

**A second example with a shifted centre.** Circle A: centre (2, 1), `r = 5`. Circle B: centre (9, 2), `s = 5`. Move A to the origin: B is at (7, 1). The line: `14X + 2Y = 25 − 25 + 49 + 1 = 50`, so `7X + Y = 25`. The foot: `n = 50`, `(7·25/50, 25/50) = (3.5, 0.5)`. The squared distance is `625/50 = 12.5`, so `h² = 12.5`. The step: `√(12.5/50) = 0.5` times `(−1, 7)`. That gives (3, 4) and (4, −3). Moved back: (5, 5) and (6, −2). Test for B: `4² + 3² = 25` ✓ and `3² + 4² = 25` ✓.

### Counting exactly with integers

With floating-point numbers, "touches" is a matter of luck. If all data are whole numbers, decide the **number** of points exactly. Let `D = x² + y²` be the squared distance of the centres:

| Condition | Common points |
|---|---|
| `D = 0` and `r = s` | all |
| `D > (r + s)²` | 0, apart |
| `D = (r + s)²` | 1, touching from outside |
| `(r − s)² < D < (r + s)²` | 2 |
| `D = (r − s)²`, `D > 0` | 1, touching from inside |
| `D < (r − s)²` | 0, one inside the other |

For a line: compare `c²` with `r²·(a² + b²)`.

### What it costs

`O(1)` per pair. The real price is precision. Near the point of contact, `h² ≈ 0`, and a small error in `h²` becomes a large one in `h`: an error of 10^(−12) in `h²` means up to 10^(−6) in the position ([[GEO-02.07]]).

### Example problem E1: common points

> **Problem.** Given two circles with whole-number data, print the number of common points and the points.
>
> Limits in the local tests: radii up to 8, distances up to 9.
>
> Example: the same circle twice gives −1.

**From first reading to a plan.** Look for the special cases first: same circle, one inside the other, contact. Then compute.

**Testing.** A second solution with angles: the cosine rule gives the angle at the first centre. The number is checked with the exact table.

{{code: GEO-03/circle.contest.cpp region=snippet}}

For the second example above: `D = 50`, `(5 + 5)² = 100`, `(5 − 5)² = 0`. So `0 < 50 < 100`: two points, without a single root.

### Tangents from a point

From a point `P` at the distance `d > r` from the centre `O`, two tangents touch the circle. At the point of contact `T`, the radius is perpendicular to the tangent. So `OT² + PT² = OP²`, and `PT = √(d² − r²)`.

**To find T:** it is a common point of the given circle and the circle around `P` with the radius `√(d² − r²)`. So the function above does it.

**Example.** The circle around the origin with `r = 3`, `P = (5, 0)`: `PT = 4`. The line: `10·X = 9 − 16 + 25 = 18`, `X = 1.8`, `Y = ±2.4`. Check: `1.8² + 2.4² = 9` ✓.

**Tangents to two circles.** Outer tangents: shrink both radii by the smaller one. Then the small circle is a point, and you have the case above. Move the result back by the smaller radius. Inner tangents: shrink one and enlarge the other. Up to four tangents exist.

> [!pause] Quick check
> How many common tangents do two circles have that touch from outside?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Three: two outer ones and one through the point of contact.
>
> </details>

### The circle through three points

The centre has the same distance to `A`, `B` and `C`. It lies on the perpendicular bisectors. With `A` as the origin, and `B`, `C` relative to it:

`2·(B × C)·u_x = C_y·|B|² − B_y·|C|²`, `2·(B × C)·u_y = B_x·|C|² − C_x·|B|²`.

If `B × C = 0`, the points are on a line and there is no circle. You will find this formula in the code of [[GEO-03.05]].

**In a triangle** with the sides `a, b, c`, half the perimeter `s` and the area `F`: Heron's formula `F = √(s(s − a)(s − b)(s − c))`, the circumradius `R = abc/(4F)`, the inradius `r = F/s`. For the sides 3, 4, 5: `s = 6`, `F = √(6·3·2·1) = 6`, `R = 60/24 = 2.5`, `r = 1`. The centre of the inscribed circle is `(a·A + b·B + c·C)/(a + b + c)`, where `a` is the side opposite to `A`. It lies on the angle bisectors, and each of them divides the opposite side in the ratio of the neighbouring sides.

### Two points and a radius

Now `A`, `B` and the radius `r` are given, and the centre is wanted. It has the distance `r` from both points. So it is a common point of the two circles with radius `r` around `A` and around `B`, and the function above finds it.

There is also a direct way. The centre lies on the perpendicular bisector. Let `d` be the distance from `A` to `B`. Start at the middle of `A` and `B` and go `√(r² − d²/4)` to either side. If `d > 2r`, there is no such circle. If `d = 2r`, there is one. If `A = B`, there are endlessly many.

**Example.** `A = (0, 0)`, `B = (6, 0)`, `r = 5`: the middle is (3, 0), and `√(25 − 9) = 4`. The centres are (3, 4) and (3, −4).

**What it is good for.** "Place a disk of radius `r` over as many points as possible." Some best disk has two points on its edge, or it covers only one place. So trying the two centres for each pair is enough: `n²` centres with `n` tests each, for `n` up to about 300. For more points use the angle sweep in [[GEO-04.03]].

### The common area of two circles

If they cross at two points, the area consists of two circular segments. With the angle `2α` that the chord takes at the first centre: the segment has the area `r²·(α − sin α·cos α)`, where `cos α = (d² + r² − s²)/(2dr)`. The same for the second circle. For the two circles of the tiny example: `cos α = 36/60 = 0.6`, `α = 0.9273`, a segment of `25·(0.9273 − 0.48) = 11.18`, twice that is 22.36.

**Power of a point.** If a line through `P` meets a circle at `U` and `V`, the product `PU·PV` is the same for every line: `|d² − r²|`. In the tangent example that is 16: the tangent gives `4·4`, the line through the centre gives `2·8`. The line through the common points of two circles contains all points that have the same power with respect to both.

### Where the picture breaks

> [!picture] Where the chart differs
> A pencil line has a width, numbers have rounding errors.
>
> | The picture suggests | What is true |
> |---|---|
> | one sees whether circles touch | with `double`, contact becomes 0 or 2 points at random; decide with integers |
> | the two points are far apart | near contact they merge, and their position becomes imprecise |
> | the line through the common points exists only if they meet | the equation gives a line for all pairs with different centres |
> | a circle is drawn once | the same circle twice has infinitely many common points |

### Mistakes and misconceptions

> [!watch] The root of a small negative number
> For contact, `h²` may be −10^(−15), and `sqrt` returns NaN. Use `max(0, h²)` after you have decided the number.

> [!watch] Forgetting "one inside the other"
> The test `D > (r + s)²` alone is not enough. Radii 5 and 1, distance 2: no common point.

> [!watch] `acos` with a value slightly above 1
> Rounding can give 1.0000000000000002, and the result is NaN. Limit it to the range −1 to 1.

> [!watch] The line not brought to the centre
> The formulas hold for the centre (0, 0). For another centre, `c` changes to `c − a·x0 − b·y0`.

> [!watch] The same eps for lengths and squares
> `h²` and `h` have different scales. A tolerance of 10^(−9) for `h²` means 3·10^(−5) for `h`.

> [!watch] Dividing by the distance of equal centres
> Two circles with the same centre have `D = 0`, and the formula divides by it. You get "not a number", and all later comparisons are false. Treat it first: equal radii mean infinitely many common points, different radii mean none.

> [!watch] Degrees where radians are expected
> `sin(30)` in C++ is about -0.988, not 0.5, because 30 is read as radians. Convert with `x * acos(-1.0) / 180`. And do not forget the way back if the answer is asked in degrees.

### Check yourself

**1. Compute by hand.** The circle `r = 5` and the line `3x + 4y = 25`?

<details class="answer">
<summary>Answer</summary>

`n = 25`, `c²/n = 25 = r²`: contact at (3, 4).

</details>

**2. Compute by hand.** `r = 13` and the line `y = 5`?

<details class="answer">
<summary>Answer</summary>

Foot (0, 5), `h = 12`: (−12, 5) and (12, 5).

</details>

**3. Predict.** Circles with the radii 4 and 9 and the distance 5: how many common points?

<details class="answer">
<summary>Answer</summary>

One. The distance 5 is exactly the difference `9 − 4`, so the small circle touches the large one from inside.

</details>

**4. True or false.** Three circles in general have a common point.

<details class="answer">
<summary>Answer</summary>

False. Two circles fix at most two points, and the third one usually passes neither.

</details>

**5. Find the bug.** A program computes the tangent length as `sqrt(r*r - d*d)`.

<details class="answer">
<summary>Answer</summary>

The order is wrong: `d² − r²`. For an outer point it takes the root of a negative number.

</details>

**6. What changes if.** you need the area of a circle inside a polygon?

<details class="answer">
<summary>Answer</summary>

Split the polygon into triangles with the centre as one corner. For each one, add a triangle or a sector or both, with signs.

</details>

**7. Explain it back.** Why does the difference of two circle equations give a line?

<details class="answer">
<summary>Answer</summary>

Both begin with `x² + y²`. In the difference the squares cancel, and only linear terms remain.

</details>

### Change one thing

You want to know whether many circles have a **common area**. Predict which points have to be tested.

If a common region exists, it is either a whole circle, or it has a corner where two circles cross. So test the centres (of the smallest circles) and all common points of pairs: `O(n²)` candidates with `O(n)` tests each. For large `n`, use binary search on the coordinates.

### Quick recap

- Foot of the perpendicular, then half the chord to both sides.
- Two circles: subtract the equations and get a line.
- Decide the number of points with integers, compute their position with `double`.
- Tangents: `√(d² − r²)`; the point of contact is a common point of two circles.
- Triangle: `F` by Heron, `R = abc/(4F)`, `r = F/s`.
