---
id: GEO-03.09
title: "Simpson's rule: areas and volumes by numbers"
level: L7
hard: false
prereqs: [GEO-01.05, SRC-08.01]
cues: ["Simpson's rule", "numerical integration", "adaptive Simpson", "area under a curve", "volume of the common part", "integral without a formula", "answer with error 1e-6"]
---

> [!story] How much water is in the ditch?
> A farmer wants to know the cross-section of a ditch. The ground is curved, and nobody has a formula for it. But a stick can be put into the water at any place, and it shows the depth.
>
> With depths at the left bank, in the middle and at the right bank, how good can an estimate be? With straight lines between the three points, it is poor. With a **curve** through the three points it is surprisingly good.

### The picture

> [!picture] A bent ruler through three points
> Take three measurements at equal distances. Bend a ruler so that it passes through all three tips. The area below the ruler is the estimate.
>
> | At the ditch | In the program |
> |---|---|
> | putting in the stick at `x` | one call `f(x)` |
> | the bent ruler | the parabola through three points |
> | area below the ruler | `(b - a) / 6 · (f(a) + 4 f(m) + f(b))` |
> | more sticks where the ground is rough | adaptive splitting |
> | the two estimates agree | stop here |

![A parabola through three points follows the curve much better than two straight lines](img/simpson.svg)

### The idea in plain words

Some answers are areas or volumes, and no formula is in sight. If you can compute the height at each place `x`, you can still add up thin strips. Strips with flat tops need millions of pieces for six digits. Strips with a parabola as the top need only a few dozen.

The weights are always 1, 4, 1, divided by 6. The middle counts four times as much as each end.

### A tiny example by hand

Take `f(x) = x³` from 0 to 2. The heights are `f(0) = 0`, `f(1) = 1`, `f(2) = 8`.

$$\frac{2}{6}\,(0 + 4 \cdot 1 + 8) = \frac{12}{3} = 4.$$

The exact area is `2⁴/4 = 4` ✓. A parabola gave the exact area below a cubic curve! This is no accident: the error on the left half and the error on the right half cancel out.

For `f(x) = x⁴` from 0 to 1 the rule gives `(0 + 4/16 + 1)/6 = 5/24 = 0.2083`, while the truth is 0.2. So from degree 4 on there is an error.

### The precise version

Cut `[a, b]` into `2k` strips of width `h`, and use the rule on each pair of neighbouring strips:

$$\int_a^b f \approx \frac{h}{3}\,\bigl(f_0 + 4f_1 + 2f_2 + 4f_3 + \dots + 4f_{2k-1} + f_{2k}\bigr).$$

{{code: GEO-03/simpson.main.cpp region=fixed}}

The error is at most `(b - a) · h⁴ / 180` times the largest fourth derivative. So twice as many strips give a 16 times smaller error. For `sin` from 0 to π, whose exact area is 2:

| strips | result | error |
|:---:|---|---|
| 2 | 2.0943951024 | 0.094 |
| 4 | 2.0045597550 | 0.0046 |
| 8 | 2.0002691699 | 0.00027 |
| 16 | 2.0000165910 | 0.000017 |
| 100 | 2.0000000108 | 0.00000001 |

> [!pause] How can you see the factor 16 in the table?
>
> <details class="answer">
> <summary>Answer</summary>
>
> From 8 to 16 strips: `0.00027 / 0.000017 ≈ 16`. From 4 to 8: `0.0046 / 0.00027 ≈ 17`. The finer the strips, the closer the factor is to 16.
>
> </details>

### Let the program choose the strips

A curve can be calm in one place and steep in another. The **adaptive** version compares one big step with two half steps. If they agree, it stops. If not, it splits and repeats on both halves.

By the factor 16, the error of the two half steps is about 1/15 of the difference between the two estimates. So the test is `|difference| ≤ 15 · eps`, and adding `difference / 15` even improves the result for free.

{{code: GEO-03/simpson.main.cpp region=adaptive}}

Two safety nets are in the code. The first four levels are always split, and the depth is limited. The reasons follow below.

### Why it works

**Why the weights 1, 4, 1?** Look for weights `u, v, u` on `[-1, 1]` that are exact for `1` and for `x²`. The first says `2u + v = 2`. The second says `2u = 2/3`. So `u = 1/3` and `v = 4/3`. The functions `x` and `x³` are odd: their area is 0, and `u · (-1) + u · 1 = 0` as well. So the rule is exact up to degree 3.

**Why does splitting help so much?** On a short piece each smooth curve looks like a cubic plus a small rest of the size `h⁴`. The rule is exact for the cubic part. Only the small rest causes an error.

**In one breath.** Exact for cubics, and each smooth curve is nearly a cubic from close up.

### What it costs

Fixed: `2k + 1` calls of `f`. Adaptive: it depends on the curve. For the sine and `eps = 10^-9` my program made 241 calls. For a quarter circle, with its vertical end, 625 calls.

If one call of `f` costs `O(n)`, for example "total length of the vertical line inside `n` shapes", then 1,000 to 10,000 calls are fine for `n` up to about 10,000.

### Example problem E1: the crossing pipes

> **Problem.** Two round bars with the radii `r` and `R` cross at a right angle, and their axes meet. What is the volume of the part that belongs to both? The error may be `10^-6`.

**From first reading to a plan.** A solid in space looks frightening. Cut it into thin slices, perpendicular to a clever direction. Take `x` as the direction that is perpendicular to **both** axes. At distance `x`, the first bar leaves a strip of width `2√(r² - x²)`, the second one a strip of width `2√(R² - x²)`. The strips cross at a right angle, so the slice is a rectangle.

{{code: GEO-03/simpson.main.cpp region=pipes}}

For `r = R = 1` the slice is the square `4(1 - x²)`, and the volume is `16/3 = 5.333…` ✓. For different radii there is no simple formula, but the program does not care: `r = 2, R = 3` gives 70.936110.

**The lesson.** The work lies in finding a direction in which each slice is easy. The integral itself is a library call.

### Example: a step in the wrong place

What if the curve has a corner or a vertical end? For a quarter circle `√(1 - x²)` from 0 to 1, the fixed rule converges slowly:

| strips | error |
|:---:|---|
| 4 | 0.0145 |
| 8 | 0.0051 |
| 100 | 0.00011 |
| 1000 | 0.0000036 |

Twice as many strips give only a factor of about 2.8, and not 16. The slope is infinite at `x = 1`, so the fourth derivative has no bound. Three ways out:

1. **Adaptive splitting.** It puts nearly all its strips at the end `x = 1`. The error was about `5 · 10^-13`.
2. **A change of variable.** With `x = sin t` the integrand becomes `cos² t`, which is smooth.
3. **Cut at the corners.** If you know where the function has a corner, start a new integral there. For shapes made of circles and lines, these are the ends and the crossing points.

> [!pause] The adaptive program integrates `sin²(8πx)` from 0 to 1. The true value is 0.5. What would it say without the rule "the first levels are always split"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The function is 0 at 0, 1/4, 1/2, 3/4 and 1. Both estimates are 0, so they agree perfectly, and the program stops with 0. This is why the first levels are always split.
>
> </details>

### Example: a narrow spike

A function is 1 on a short piece of the length `w` around `x = 0.3` and 0 elsewhere. The forced levels look at 129 places in `[0, 1]`. For `w = 0.02` the program found the spike and gave 0.02. For `w = 0.002` it gave 0: no stick ever touched the spike.

No numerical method can see what it never touches. So use what you know: cut the range at the places where shapes begin and end, and integrate each piece on its own.

### When to use it, and when not

| Situation | Better tool |
|---|---|
| a polygon | the cross-product formula, exact ([[GEO-01.05]]) |
| circles only | arcs along the outline ([[GEO-04.07]]) |
| a polynomial | the formula, or one Simpson step up to degree 3 |
| mixed shapes, volumes, odd curves | Simpson |
| an answer modulo a prime, or as a fraction | an exact method; Simpson is useless |

In a contest the sign is a tolerance such as `10^-4` or `10^-6` together with a shape for which no formula is at hand. On modern sites such problems are rare; in older ICPC sets you will meet them more often.

### A quick self-test for any such program

Before you hand in, integrate three things whose answers you know: a constant, a straight line and the quarter circle with the result `π/4 = 0.785398`. Then compare `eps` with `eps / 100` on the real input. If the digits that you print do not change, the tolerance is small enough. If they do change, look for a corner or a spike.

### Where the picture breaks

> [!picture] Where the ruler misleads
>
> | The picture suggests | What is true |
> |---|---|
> | the ruler follows the ground | it only touches three points; between them anything can happen |
> | more sticks are always better | with millions of strips, rounding errors add up |
> | a ruler can go below the ground | it can: the parabola may be negative where `f` is not, and that is no problem |

### Mistakes and misconceptions

> [!watch] An odd number of strips
> For `x²` from 0 to 3 with three strips, the weights 1, 4, 2, 1 give `(0 + 4 + 8 + 9)/3 = 7`. The right value is 9. Simpson's rule joins the strips in **pairs**, and here one strip has no partner. In this lesson the parameter is the number of pairs, so the mistake cannot happen.

> [!watch] Trusting an early agreement
> Take `sin²(πx)` from 0 to 4. At 0, 1, 2, 3 and 4 the function is 0. The first two estimates are both 0, they agree, and the program stops. The right value is 2. The function was looked at only in its zeros. Force a few levels of halving before you compare.

> [!watch] A tolerance below the machine's precision
> With `eps = 10^-17` the test can never succeed for values around 1, and only the depth limit stops the recursion.

> [!watch] A square root of a tiny negative number
> At the end of a circle, `r² - x²` can be `-10^-17`. Use `max(0.0, …)`, or one `nan` spoils the entire sum.

> [!watch] Calling the function too often
> A lazy version computes `f(a)`, `f(m)` and `f(b)` again on each level. Pass the values on, as the code does. It saves more than half of the calls.

> [!watch] Integrating across a corner
> `|x − 1/4|` from 0 to 1 has the area 0.3125. One step of the rule gives 0.3333, because no parabola fits a kink. More strips help only slowly. Cut at 1/4 and add the two parts: on each the function is a straight line, and the rule is exact.

> [!watch] Absolute or relative error
> `eps` is absolute. If the answer is about `10^9`, an `eps` of `10^-9` asks for 18 digits. Scale it.

### Check yourself

**1. Compute by hand.** Use one Simpson step for `x²` from 0 to 3.

<details class="answer">
<summary>Answer</summary>

`3/6 · (0 + 4 · 2.25 + 9) = 0.5 · 18 = 9`. Exact.

</details>

**2. Predict.** With 10 strips the error is `10^-3`. How many strips do you need for `10^-7`, if the curve is smooth?

<details class="answer">
<summary>Answer</summary>

A factor of `10^4` in the error is a factor of 10 in the number: 100 strips.

</details>

**3. True or false.** Simpson's rule is exact for `5x³ - 2x + 7`.

<details class="answer">
<summary>Answer</summary>

True. The rule is exact up to degree 3, and this polynomial has degree 3.

</details>

**4. Find the bug.** A program uses the weights 1, 2, 4, 2, 4, …, 1.

<details class="answer">
<summary>Answer</summary>

The odd places have the weight 4, starting at place 1: 1, 4, 2, 4, …, 4, 1.

</details>

**5. Explain it back.** Where does the 15 in the stopping test come from?

<details class="answer">
<summary>Answer</summary>

Let the error of the half steps be `E`. Then the error of the big step is about `16E`. The difference of the two estimates is `15E`.

</details>

**6. What changes if.** you need the length of a curve instead of an area?

<details class="answer">
<summary>Answer</summary>

Only the function. Integrate `√(1 + f'(x)²)`. If `f` is steep, describe the curve by a time `t` and integrate the speed.

</details>

**7. Transfer.** How do you get the volume of a vase whose radius at the height `y` is known?

<details class="answer">
<summary>Answer</summary>

The slice at the height `y` is a disc with the area `π r(y)²`. Integrate it over `y`.

</details>

### Change one thing

The two bars now cross at an angle of 60 degrees. Predict what happens to the slices.

They become parallelograms with the same two widths. The area of such a parallelogram is the product of the widths divided by `sin 60°`. So the volume is the old one divided by `sin 60°`.

### Quick recap

- One step: `(b - a)/6 · (f(a) + 4f(m) + f(b))`, exact up to degree 3.
- Twice as many strips: 16 times smaller error, if the curve is smooth.
- Adaptive: compare one step with two half steps, stop at `15 · eps`, always split the first levels.
- Cut at corners and at the ends of shapes. A spike that is never touched is never seen.
- For solids: find a direction with easy slices.
