---
id: GEO-02.07
title: "Quadratic equations and circle intersection done stably"
level: L6
hard: false
prereqs: [GEO-02.06]
cues: ["quadratic formula stability", "catastrophic cancellation", "circle circle intersection", "circle line intersection", "discriminant", "numerically stable roots"]
---

> [!story] The vanishing difference
> A clerk is asked for the difference between two nearly equal sums of money, each known only to the nearest pound. The sums are in millions; the true difference is a few pence.
>
> The subtraction returns nothing but rounding noise. A better clerk finds the difference another way, from figures that are added rather than subtracted.

The school formula `(−b ± sqrt(b² − 4ac)) / 2a` loses almost all accuracy for one of the roots when `b²` is much larger than `4ac`. This is **catastrophic cancellation**: subtracting two nearly equal rounded numbers. The same care applies to the geometry of circles and lines, which leads to quadratics.

### The picture: add, never subtract

> [!picture] Get the large root first
> Compute the root where the signs agree, then get the other from the product of the roots.
>
> | For the clerk | In the program |
> |---|---|
> | two nearly equal sums | b and sqrt(d) |
> | their difference | the small root, computed badly |
> | adding instead | q = −(b + sign(b) sqrt(d)) / 2 |
> | the other figure | c / q |

![The product of the roots is c / a, so one good root gives the other.](img/quadratic.svg)

### The idea in plain words

Compute `d = b² − 4ac` **exactly** with integers: its sign decides whether there are zero, one or two real roots, with no tolerance. Then form `q` by adding the square root with the same sign as `b`, so nothing cancels. The roots are `q / a` and `c / q`.

For two circles, do the same: decide the number of intersection points from integers, and only then compute coordinates.

### A tiny example by hand

`x² − 100000000 x + 1 = 0`.

> [!pause] Before the table: predict
> Roughly what are the roots?

> [!pause] Predict the damage
> Using the school formula in double precision, how many digits of the small root are right?

<details class="answer">
<summary>Then check</summary>

None: it gives about 7.45e-09 instead of 1.00e-08.

</details>

{{trace: GEO-02/quadratic.trace.md}}

One near `10^8` and one near `10^-8`, since their product is 1.

### The precise version

**Quadratic.** With `a ≠ 0`: if `d < 0` there are no roots; if `d = 0` the double root is `−b / 2a`; otherwise `q = −(b + s)/2` when `b ≥ 0` and `−(b − s)/2` when `b < 0`, with `s = sqrt(d)`, and the roots are `q/a` and `c/q`, sorted.

**Circles** with centres `A`, `B` and radii `r`, `s`, squared centre distance `d2`. Identical circles give infinitely many points. If `d2 > (r+s)²` or `d2 < (r−s)²` there are none. Otherwise the foot of the common chord is `A + t(B − A)` with `t = (d2 + r² − s²) / (2 d2)`, and the two points are the foot moved by `±h` times the perpendicular of `B − A`, where `h = sqrt(((r+s)² − d2)(d2 − (r−s)²)) / (2 d2)`.

{{code: GEO-02/quadratic.teach.cpp region=solve}}

Rules to remember:

1. **Discriminant in integers** when the coefficients are integers.
2. **Add equal signs** to form q.
3. **Second root as c / q.**
4. **Factor differences of squares** before rounding.

### Why it works

**In one breath.** Cancellation happens only when nearly equal numbers are subtracted; rearranging so that only like signs are added removes it.

**In more detail.** **Roots.** `q` adds two numbers of equal sign, so its relative error stays at rounding level. `q/a` is then accurate. By Viète, the two roots multiply to `c/a`, so the other root is `(c/a)/(q/a) = c/q`, again a single accurate division. `q` is zero only if `b = 0` and `d = 0`, which the separate branch handles. **Circles.** A point `P` on both circles satisfies `|P − A|² − |P − B|² = r² − s²`, which is linear in `P`: it is the line of the common chord, crossing `AB` at fraction `t`. The half chord then follows from Pythagoras, `h_len² = r² − t² d2`, and that expression factors into the product above, computed from integers before the square root.

**Check on the tiny example.** Circles at `(0,0)` and `(8,0)` of radius 5: `t = 1/2`, foot `(4,0)`, points `(4,3)` and `(4,−3)`. ✓

### What it costs

`O(1)`. With integer coefficients up to `10^9` the discriminant needs about 63 bits or more, so compute it in 128 bits. The product under the circle square root can reach `C^4`; multiply in double after forming each factor exactly.

### Example problem E1: counting and finding roots

> **Problem.** Given integers `a ≠ 0, b, c`, print the number of real roots and the roots in increasing order.
>
> Limits: small in the random tests, up to `10^8` in the edge cases; answers are checked to a relative 10^-6.
>
> Example: `1 0 -4` gives 2 roots, −2 and 2.

**Plan.** Exact discriminant, then the stable formula.

**Testing.** Compared with bisection in long double on each side of the vertex, an independent method that does not use the formula.

**Contest version.**

{{code: GEO-02/quadratic.contest.cpp region=snippet}}

### Two circles

Take two circles of radius 5 with the centres (0, 0) and (8, 0). First walk from one centre to the foot, the point where the line through the crossings cuts the line of centres. Then step sideways by the half chord. The right triangle with the sides 4, 3 and 5 gives both steps.

![Two circles of radius 5 with centres 8 apart: the foot is half way, and the crossings are 3 above and 3 below it.](img/circle.svg)

{{code: GEO-02/circle.teach.cpp region=solve}}

The first returned point lies to the left of the direction from the first centre to the second. Tangent circles are detected exactly, so they give one point, not two almost equal ones. This code was tested on all the cases of apart, nested, tangent inside, tangent outside, crossing and identical, against a second method that uses angles.

### Circle and line

Parametrise the line as `P + t·v` and substitute: `|v|² t² + 2 (P − C)·v t + |P − C|² − r² = 0`. That is a quadratic in `t`, so use the stable solver. For a segment keep only roots with `0 ≤ t ≤ 1`.

### Why not just use atan2 and acos

The angle method works, but `acos` is extremely sensitive near ±1, exactly at tangency: an error of `10^-16` in the argument becomes about `10^-8` in the angle. The chord method takes a square root of an exactly computed product instead.

### Worked example: cancellation

For `b = −10^8`, `a = c = 1`, `d = 10^16 − 4`. Its square root in double is `10^8` minus about one unit in the last place. `−b − s` is then that single unit, `1.49e-8`, and half of it is `7.45e-9`: the right answer is `1.0e-8`. The stable method forms `q = (10^8 + s)/2 ≈ 10^8` and returns `c/q = 1.0e-8` to full precision.

### Summing the same way

The same danger appears in the triangle area by Heron for thin triangles, in the variance formula `E[x²] − E[x]²`, and in the difference of two nearly equal squares. Rewrite as `(a − b)(a + b)`, or with a mean updated incrementally.

### Worked example: tangents from a point

A circle of radius 6 lies around the origin, and a point `P` is at distance 10. Where do the tangents touch?

The radius to the touching point is perpendicular to the tangent. So there is a right triangle with hypotenuse 10 and one leg 6, and the tangent has length `√(100 − 36) = 8`.

Put `P` at `(10, 0)`. The touching points lie at `6² / 10 = 3.6` along the axis, and `6 · 8 / 10 = 4.8` beside it: `(3.6, 4.8)` and `(3.6, −4.8)`. Check: `3.6² + 4.8² = 12.96 + 23.04 = 36`. ✓

No angle was calculated. The formula in general: with `d²` the squared distance, go `r² / d²` of the way from the centre to `P`, and then `r · √(d² − r²) / d²` times the perpendicular vector to both sides. The only root is of a number whose **sign** you test beforehand in whole numbers: is `d² < r²`, equal or larger? These are the cases with no tangent, one and two.

### Worked example: how do two circles lie?

Many tasks need only the case, not the points. Then no root is needed at all. With whole centres and radii compare `d²` with two squares:

| comparison | position |
|:---|:---|
| `d² > (r₁ + r₂)²` | apart |
| `d² = (r₁ + r₂)²` | touching from outside |
| in between | two crossing points |
| `d² = (r₁ − r₂)²`, not both 0 | touching from inside |
| `d² < (r₁ − r₂)²` | one inside the other |
| `d = 0` and equal radii | the same circle |

For centres `(0,0)` and `(3,4)`, `d² = 25`. With radii 2 and 3 they touch, since `5² = 25`. With a `double` root a slip in the last digit could turn that into 0 or 2 points. In whole numbers it cannot happen.

So split the work: **decide** with whole numbers, **then** calculate the points for output.

The same habit helps with a line and a circle: compare the squared cross product with `r²` times the squared length of the direction. Only when that says "two points" does the program take a root.

### Where the picture breaks

> [!picture] Where the clerk differs
> Money is exact; doubles are not.
>
> | The picture says | What to remember |
> |---|---|
> | figures known to the pound | doubles known to 16 digits |
> | another ledger gives the answer | Viète gives the second root |
> | one subtraction is harmless | it can erase every digit |
> | zero is zero | decide zero with integers |

### Mistakes and misconceptions

> [!watch] The school formula for both roots
> For `x² - 10^8 x + 1 = 0`, the small root is `10^8` minus a number that agrees in almost all digits. What remains is rounding error: 7.45e-09 instead of 1.00e-08. Compute the large root, and get the small one as `c / q`.

> [!watch] The discriminant as `double`
> Take `a = 94906265`, `b = 189812532`, `c = 94906267`. The true discriminant is 4, so there are two roots. In `double` both products round to the same value, and the difference is 0: one root. Compute it in `__int128`.

> [!watch] Dividing by `q` when it is 0
> For `x² = 0` we have `b = 0` and `d = 0`, so `q = 0`, and `c / q` is 0/0, "not a number". It then spreads through all later results. Treat `d = 0` first: the only root is `-b / (2a)`.

> [!watch] Assuming that `q / a` is the smaller root
> For `x² - 3x + 2`, `q / a` is 2 and `c / q` is 1. For `x² + 3x + 2` it is -2 and then -1. Which one is smaller depends on the signs. Sort the two values before printing.

> [!watch] `acos` without a limit
> Two circles that touch give an argument that should be 1. Rounding makes it 1.0000000002, and `acos` returns "not a number". Limit it first to the range from -1 to 1: `max(-1.0, min(1.0, x))`.

> [!watch] Forgetting identical circles
> If both circles have the same centre and radius, the distance is 0, and the formula divides by it. In truth they share infinitely many points. Equal centres with different radii share none. Decide both cases before you compute.

> [!watch] Printing `-0.00`
> A root such as `-0 / 1` is negative zero in a `double`. The value is right, but the output reads `-0.00`, and a strict judge compares text. Add `0.0` to the result, which turns it into plain 0.

### Check yourself

**1. Predict.** Number of roots of `x² + 2x + 1`.

<details class="answer">
<summary>Discriminant</summary>

One, because `x² + 2x + 1 = (x + 1)²`. The value under the root is `4 − 4 = 0`. In `double` it may come out slightly negative, and the root would be lost.

</details>

**2. True or false.** The two roots multiply to c / a.

<details class="answer">
<summary>Viète</summary>

True. That is why `c / q` works: `(q / a) · (c / q) = c / a`.

</details>

**3. Find the bug.** `q = -(b + s) / 2` for every b.

<details class="answer">
<summary>Sign</summary>

For a negative `b`, `b + s` subtracts two nearly equal numbers, and most digits are lost. Give the root the same sign as `b`, so that the two amounts are added.

</details>

**4. What changes if....** a = 0?

<details class="answer">
<summary>Linear</summary>

Then it is a line: solve `b x + c = 0` separately. The formula would divide by `2a = 0`. If `b` is 0 as well, there is no solution or every `x` is one.

</details>

**5. Compute by hand.** Circles radius 5, centres 10 apart.

<details class="answer">
<summary>Tangent</summary>

One point, the middle between the centres: `5 + 5 = 10`, so the circles touch.

</details>

**6. Explain it back.** Why does adding equal signs help?

<details class="answer">
<summary>Relative error</summary>

No leading digits cancel, so the relative error stays small.

</details>

**7. Range.** Size of b² for b = 10^9?

<details class="answer">
<summary>Square</summary>

10^18, which still fits into 64 bits (up to about `9.2 · 10^18`). But `4ac` can be `4 · 10^18` with a negative sign, and the sum comes near the limit. Use 128 bits for safety.

</details>

### Checking an answer after the fact

A cheap habit is to substitute. For a root `x`, evaluate `a·x² + b·x + c` and compare it with the size of the largest term, not with zero: for roots near `10^8` the terms are near `10^16`, and a residue of 1 is excellent. For an intersection point, compute its squared distance to each centre and compare with the squared radius, again relative to its size. This check is not a proof of accuracy, but it catches sign errors and swapped formulas at once.

### When two answers coincide

Near tangency the two roots are close together, and no formula can separate them reliably if the inputs themselves are only approximate: a tiny change in a coefficient moves them by a much larger amount. That is a property of the problem, called poor conditioning, and it is different from cancellation, which is a property of one particular formula and can be removed by rearranging. With integer inputs the exact discriminant tells the two apart: zero means tangent, anything else does not.

### Change one thing

The coefficients are real numbers, not integers. Predict. The discriminant cannot be exact; use a tolerance scaled by the size of b² and 4ac, and accept that near-tangent cases are ambiguous by nature.

### Variants and extensions

- **Line and circle.** Put the line into the circle's equation. The sign of the discriminant tells whether they meet in 0, 1 or 2 points ([[GEO-03.04]]).
- **Thin triangles.** Sort `a ≥ b ≥ c` and use `¼√((a+(b+c))(c−(a−b))(c+(a−b))(a+(b−c)))`. The brackets matter.
- **Variance in one pass.** Welford updates the mean first and then adds `(x − old mean)(x − new mean)`. No large squares are subtracted.
- **Long sums.** Kahan keeps the lost low digits in a second variable and adds them in the next step.

### What to practise next

- Reproduce the bad root in a few lines.
- Intersect five pairs of circles and check by substitution.
- Then take the practice pack.

### Quick recap

- Exact discriminant.
- q with equal signs.
- c / q for the other.
- Decide in integers, measure in doubles.
