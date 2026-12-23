---
id: GEO-01.03
title: "Sides of a line and line representations"
level: L5
hard: false
prereqs: [GEO-01.02]
cues: ["line equation ax+by+c=0", "which side of a line", "normalise a line", "are two lines the same", "count distinct lines", "parallel lines", "group collinear points"]
---

> [!story] The boundary stone
> Two neighbours argue about their boundary. One says: "It runs from the oak to the well." The other: "It is the line on which twice the steps to the north exceed the steps to the east by three." Both mean the same line. With the first description, one can walk along it. With the second one, one can stand anywhere in the field and calculate at once on whose land one is.
>
> A line has several descriptions, and each is good for something else. This section shows how to change between them without losing accuracy.

### The picture: a scale for the whole plane

> [!picture] The neighbours and the scale
> The equation gives a number to each point of the plane. On the line it is 0.
>
> | In the field | In the program |
> |---|---|
> | the boundary | all points with `a·x + b·y + c = 0` |
> | my land | points with a positive value |
> | the neighbour's land | points with a negative value |
> | "how far is it to the boundary?" | value divided by `√(a² + b²)` |
> | the direction across the boundary | the vector `(a, b)` |

![The line x - 2y + 3 = 0, negative above and positive below.](img/line.svg)

### The idea in plain words

You know from [[GEO-01.02]]: the cross product `(Q − P) × (X − P)` is 0 exactly if `X` lies on the line through `P` and `Q`. Multiply this out for `X = (x, y)`. You get something times `x` plus something times `y` plus a number. That is the equation of the line. So it is nothing but a cross product calculated in advance.

### A tiny example by hand

{{trace: GEO-01/line.trace.md}}

A test with the second point (5, 4): `5 − 8 + 3 = 0` ✓.

> [!pause] Predict first
> On which side of the line `x − 2y + 3 = 0` does the origin lie? And (0, 5)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 3 > 0 and `−10 + 3 = −7 < 0`: on different sides.
>
> </details>

Where does the first line come from? The way from (1, 2) to (5, 4) is (4, 2). So `a = 2 − 4 = −2` and `b = 5 − 1 = 4`. The value at (1, 2) must be 0, which gives `c = −(−2·1 + 4·2) = −6`.

Dividing by the gcd and fixing the sign does not move the line. It only makes sure that the same line always gets the same three numbers. Then you can compare lines or put them into a map.

### The precise version

For two different points `(x1, y1)` and `(x2, y2)`:

- `a = y1 − y2`, `b = x2 − x1`, `c = −(a·x1 + b·y1)`.

The same line has many equations: `2x − 4y + 6 = 0` is the same as `x − 2y + 3 = 0`. For a **unique** form with whole numbers:

1. Divide by the greatest common divisor of `a`, `b`, `c`.
2. Fix the sign: `a > 0`, or `a = 0` and `b > 0`.

{{code: GEO-01/line.teach.cpp region=solve}}

`gcd` returns a non-negative number in C++. So dividing does not change the sign.

### Why it works

**Both points fulfil the equation.** For `P`: `c` was chosen just so. For `Q`: `a·(x2 − x1) + b·(y2 − y1) = (y1 − y2)(x2 − x1) + (x2 − x1)(y2 − y1) = 0` ✓.

**The value measures the side.** Along the line, the value does not change. Across it, in the direction `(a, b)`, it grows evenly, by `√(a² + b²)` per unit of length. So it is positive on one side and negative on the other.

**Unique.** Two equations describe the same line exactly if one is a multiple of the other. After dividing by the gcd, only the factor −1 is left, and the sign rule decides about it.

**In one breath.** The equation is the cross product, prepared for all points at once.

**Check on the tiny example.** `gcd(2, 4, 6) = 2`, then the sign: `1 −2 3` ✓.

### What it costs

`O(1)`, and `O(log)` for the gcd. The size: with coordinates up to 10^9, `a` and `b` go up to 2·10^9 and `c` up to 4·10^18: just within `long long`. The value `a·x + b·y + c` can then become larger than that. For such limits, use the cross product of differences, or `__int128`.

### Example problem E1: the standard form

> **Problem.** Given two points, print the canonical `a b c` of the line through them.
>
> Limits: coordinates up to `10^4` in absolute value, the points differ.
>
> Example: `(0,0)` and `(1,0)` give `0 1 0`.

**From first reading to a plan.** Build, divide, fix the sign.

**Testing.** The program was compared with a search over small coefficients for the first triple that fits both points and obeys the sign rule.

{{code: GEO-01/line.contest.cpp region=snippet}}

### Four descriptions

| Form | Good for | Weak point |
|---|---|---|
| `y = m·x + n` | drawing, hull trick | vertical lines do not exist; `m` is a fraction |
| `a·x + b·y + c = 0` | side, distance, intersection, comparing lines | the walking direction is hidden |
| point and direction: `P + t·v` | moving along the line, segments, rays | testing a point needs a calculation |
| two points | input, orientation tests | the same line has endlessly many pairs |

**Changing over:** from the equation, the direction is `v = (b, −a)` (or the opposite one). It stands across `(a, b)`: `a·b + b·(−a) = 0`. From a direction `v`, the equation is `a = −v.y`, `b = v.x`, `c = v.y·P.x − v.x·P.y`.

### The intersection of two lines

`a1·x + b1·y + c1 = 0` and `a2·x + b2·y + c2 = 0`. Two equations, two unknowns. With `D = a1·b2 − a2·b1`:

- `x = (b1·c2 − b2·c1)/D`, `y = (a2·c1 − a1·c2)/D`.
- `D = 0`: parallel. Then the lines are equal if the standard forms agree. Otherwise there is no intersection.

**Example.** `x − 2y + 3 = 0` and `x + y − 5 = 0`. `D = 1·1 − 1·(−2) = 3`. `x = ((−2)·(−5) − 1·3)/3 = 7/3`. `y = (1·3 − 1·(−5))/3 = 8/3`. Test in the second: `7/3 + 8/3 = 5` ✓.

`D` is the cross product of `(a1, b1)` and `(a2, b2)`. So "nearly parallel" lines have a small `D`, and small errors in the input become large ones in the intersection.

**With points and directions:** the line `P + t·v` meets the line `Q + s·w` at `t = ((Q − P) × w)/(v × w)`. This form fits segments better, since `t` between 0 and 1 means "within the segment".

> [!pause] Quick check
> Which line is perpendicular to `x − 2y + 3 = 0` and goes through (1, 2)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Exchange the coefficients and change one sign: `2x + y + c = 0`. With the point: `c = −4`. So `2x + y − 4 = 0`.
>
> </details>

### Distance and shifting

**Distance of a point:** `|a·x + b·y + c| / √(a² + b²)`. For the origin and `x − 2y + 3 = 0`: `3/√5 ≈ 1.342`.

**Shifting by the distance `d`** towards the positive side: `c' = c − d·√(a² + b²)`. Why minus? The points on the new line have the value `d·√(a² + b²)` in the old equation.

**The bisectors of two lines** are the points with equal distances: `(a1·x + b1·y + c1)/r1 = ± (a2·x + b2·y + c2)/r2`, with the two roots `r`. The two signs give the two bisectors, and these are perpendicular to each other.

### Many lines

**How many different lines through pairs of points?** Compute the standard form for each pair and put them into a set. For `n = 1000`, that is half a million triples.

**Most points on one line:** for each point `P`, reduce the direction to every other one (divide by the gcd, fix the sign) and count equal ones: `O(n² log)`. In contrast to slopes as `double`, two directions are equal here only if they really are.

**Are two points on the same side?** The product of the signs of the two values is positive. That is the basic question for segments ([[GEO-01.04]]).

### Counting lines, by hand

The points A = (0, 0), B = (1, 1), C = (2, 2), D = (0, 2). The six pairs and their standard forms:

| pair | standard form |
|---|---|
| A B, A C, B C | `1 −1 0` |
| A D | `1 0 0` |
| B D | `1 1 −2` |
| C D | `0 1 −2` |

Four different lines. Three points on one line give three pairs with the same triple. In general, a line with `k` points appears `k(k − 1)/2` times. So the number of points on it can be found from the frequency: 3 appearances mean `k = 3`.

Watch the row C D: from `a = 2 − 2 = 0`, `b = 0 − 2 = −2`, `c = −(0 + (−2)·2) = 4`. Divided by 2: `0 −1 2`. Now `a = 0` and `b < 0`: change the signs: `0 1 −2` ✓. Without the second half of the sign rule, the same line could appear in two forms.

### A line as a border: left is allowed

For half-planes and cuts, the direction matters. Agree on one rule for the whole program: "the allowed side is **left** of the way from `P` to `Q`". In the equation with `a = y1 − y2`, `b = x2 − x1`, left is exactly the positive side. Test: P = (0, 0), Q = (1, 0), so `a = 0`, `b = 1`, `c = 0`, and the value is `y`. Points above the x-axis are positive, and above is left of the way to the right ✓.

So the raw equation, before normalising, contains the direction. Dividing by the positive gcd does not hurt it. Only the change of the signs destroys it.

### Slopes without division

Comparing `dy1/dx1 < dy2/dx2` without rounding: for positive `dx` it is `dy1·dx2 < dy2·dx1`. If the denominators can be negative, first turn the fraction so that they are positive. In doing so, the comparison is again a cross product.

### Where the picture breaks

> [!picture] Where the boundary differs
> A boundary has an end. A line in the sense of this section has none.
>
> | The picture suggests | What is true |
> |---|---|
> | "my side" is a fixed name | if the equation is multiplied by −1, the sides change their signs |
> | the value is the distance | only after dividing by `√(a² + b²)` |
> | three numbers describe three freedoms | only two: multiples mean the same line |
> | every line has a slope | vertical ones do not; that is why `y = mx + n` is dangerous |

### Mistakes and misconceptions

> [!watch] Slopes as decimals
> `999999999/1000000000` and `1000000000/1000000001` are different slopes. They differ by only 10^-18, and as `double` they are the same number. Two different lines then count as parallel. Compare `dy1 · dx2` with `dy2 · dx1` in whole numbers.

> [!watch] Division by 0 for vertical lines
> `m = dy/dx` with `dx = 0`. The form with `a, b, c` has no exception.

> [!watch] The gcd only of `a` and `b`
> `2x + 4y + 3 = 0` would become `x + 2y + 1.5`. Whole numbers need the gcd of all three.

> [!watch] The two sign rules mixed
> Whoever only makes `a` positive forgets `a = 0`: `−y + 2 = 0` and `y − 2 = 0` would count as different.

> [!watch] A line through two equal points
> For `P = Q` both `a` and `b` are 0, and so is `c`. The gcd is 0, and dividing by it crashes. Two equal points do not fix a line at all. Test for it, and decide what the task wants in this case.

> [!watch] The sides compared after making the form unique
> The sign change may have swapped the sides. For "left of the way from P to Q", use the cross product directly.

> [!watch] Testing decimals for exactly 0
> If the coordinates were computed before, parallel lines may give `D = 1e-13` instead of 0. The crossing point then lies 10^13 away. With whole numbers `D == 0` is right. With decimals use a tolerance that fits the size of the numbers ([[GEO-02.06]]).

### Check yourself

**1. Compute by hand.** The standard form through (0, 2) and (4, 0)?

<details class="answer">
<summary>Answer</summary>

`a = 2`, `b = 4`, `c = −8`; divided by 2: `1 2 −4`.

</details>

**2. Compute by hand.** The distance of (4, 3) from this line?

<details class="answer">
<summary>Answer</summary>

`(4 + 6 − 4)/√5 = 6/√5 ≈ 2.683`.

</details>

**3. Predict.** The standard form of a vertical line through (3, 0) and (3, 7)?

<details class="answer">
<summary>Answer</summary>

`1 0 -3`, that is, `x - 3 = 0`.

</details>

**4. True or false.** Two lines with the same `a` and `b` in the standard form are parallel or equal.

<details class="answer">
<summary>Answer</summary>

True. But the converse fails: `x + 2y + 1 = 0` and `2x + 4y + 1 = 0` are parallel, and both are in standard form.

</details>

**5. Find the bug.** A program tests for parallelism by comparing `a` and `b` of the standard forms.

<details class="answer">
<summary>Answer</summary>

Parallel lines have proportional pairs `(a, b)`, not always equal ones: a common factor may be pulled out because of `c`. For `2x + 4y + 1 = 0` and `x + 2y = 0` the pairs differ. Test `a1·b2 = a2·b1`.

</details>

**6. What changes if.** the line is to be used as the border of a half-plane?

<details class="answer">
<summary>Answer</summary>

Then the sign has a meaning and must not be normalised. Keep the direction, and for example "left is allowed".

</details>

**7. Explain it back.** Why is `(a, b)` perpendicular to the line?

<details class="answer">
<summary>Answer</summary>

Along the line, the value does not change: for two points on it, the difference `v` fulfils `a·v.x + b·v.y = 0`. That is the dot product 0.

</details>

### Change one thing

The point (3, 4) is to be mirrored at the line `x − 2y = 0`. Predict the calculation with the equation.

The value is `3 − 8 = −5`. Go in the direction `(a, b)` until the value is +5: the change is `−2·value/(a² + b²) = 10/5 = 2` times (1, −2). So `(3, 4) + (2, −4) = (5, 0)`, as in [[GEO-01.02]] ✓.

### Quick recap

- `a = y1 − y2`, `b = x2 − x1`, `c = −(a·x1 + b·y1)`.
- Unique form: divide by the gcd of all three, first coefficient positive.
- The sign of the value tells the side; divided by `√(a² + b²)`, it is the distance.
- Intersection with `D = a1·b2 − a2·b1`; `D = 0` means parallel.
- No slopes as `double`.
