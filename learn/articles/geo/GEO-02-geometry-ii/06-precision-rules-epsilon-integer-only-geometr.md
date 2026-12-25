---
id: GEO-02.06
title: "Precision rules (epsilon, integer-only geometry)"
level: L6
hard: false
prereqs: [GEO-02.05]
cues: ["precision in geometry", "epsilon", "integer only geometry", "sort by polar angle", "compare fractions exactly", "avoid floating point"]
---

> [!story] The two surveyors
> Two surveyors measure the same three posts and argue. One says they stand in a straight line. The other, with more decimal places, says the middle post is out by a hair.
>
> Both are reading rounded numbers. A third surveyor counts in whole units on a grid, multiplies instead of dividing, and gets an exact answer: in line, or not.

Most wrong answers in geometry come from **rounding at a decision**: is it zero, which is larger, left or right. The cure is to make decisions with **integers** whenever the input is integral, and to use a tolerance only when the problem itself is defined with real numbers.

### The picture: count in whole units

> [!picture] Multiply, do not divide
> Replace a comparison of quotients or angles by the sign of a product.
>
> | For the surveyor | In the program |
> |---|---|
> | a reading in decimals | a double |
> | a count of grid squares | an integer |
> | which side of the line | sign of a cross product |
> | which direction comes first | half plane, then cross product |
> | allowed error | an epsilon |

![A sign computed exactly never flips.](img/angle.svg)

### The idea in plain words

Rewrite every test so that it is a comparison of integers. `a/b < c/d` with positive denominators becomes `a·d < c·b`. "Is the angle of u smaller than the angle of v" becomes: first compare which half of the plane each is in, then look at the sign of `cross(u, v)`. "Is the distance smaller than r" becomes: compare squared distance with `r²`.

Sorting directions by angle is the showcase, because the tempting version calls `atan2` and the exact one is just as short.

### A tiny example by hand

Directions `(1,1)`, `(0,-1)`, `(-1,0)`, `(1,0)`.

> [!pause] Before the table: predict
> What order do they take from angle 0?

> [!pause] Predict the trap
> Why is the half plane test needed before the cross product?

<details class="answer">
<summary>Then check</summary>

The cross product only says which of two directions is counter-clockwise by less than half a turn. Across the whole circle it is not transitive, so a sort using it alone is broken.

</details>

{{trace: GEO-02/angle.trace.md}}

`(1,0)`, `(1,1)`, `(-1,0)`, `(0,-1)`.

### The precise version

Half 0 holds angles from 0 up to but not including 180 degrees: `y > 0`, or `y = 0` and `x > 0`. Half 1 holds the rest. Within one half, `a` is before `b` if `cross(a, b) > 0`. If the cross product is zero the two point the same way, and a second rule, here the shorter one first, makes the order complete. The zero vector has no angle and must not be in the input.

{{code: GEO-02/angle.teach.cpp region=solve}}

Rules to remember:

1. **Half plane first, then cross product.**
2. **Comparators must be strict and transitive.**
3. **Use 128 bits** when products can exceed 64.
4. **Use an epsilon only for real-valued input,** and only one, documented.

### Why it works

**In one breath.** Within a half plane all angle differences are below 180 degrees, where the sign of the cross product orders directions consistently.

**In more detail.** The cross product of `a` and `b` equals `|a||b| sin(t)`, where `t` is the angle from `a` to `b`. For two directions in the same half, `t` lies strictly between −180 and 180 degrees, so its sine is positive exactly when `t > 0`. That gives a consistent order inside each half, and every direction in half 0 comes before every one in half 1. Ties are exactly equal directions, broken by length, so the comparator is a strict order, which `std::sort` requires. No rounding occurs anywhere.

**Check on the tiny example.** `(1,1)` and `(1,0)` are both in half 0, with `cross((1,0), (1,1)) = 1 > 0`. ✓

### What it costs

One comparison is a few multiplications, much cheaper than two calls of `atan2`. Sorting is `O(n log n)`.

| quantity | largest size with coordinates up to C |
|:---|:---|
| difference | `2C` |
| cross or dot product | `8C²` |
| squared distance | `8C²` |
| orientation of three circle centres, lifted | about `C^4` |

### Example problem E1: order the directions

> **Problem.** Given `n` non-zero integer vectors, print them sorted by angle from the positive x axis; equal directions by length.
>
> Limits: `n ≤ 12` in the tests.
>
> Example: the four axis directions come out east, north, west, south.

**Plan.** Half test, then cross product.

**Testing.** Compared with a bubble sort that uses long double angles on small coordinates, where distinct directions are far enough apart to be told apart safely.

**Contest version.**

{{code: GEO-02/angle.contest.cpp region=snippet}}

### When there is no way around floating point

Some answers are irrational: a length, an angle, an intersection of circles. Then:

- Decide the **structure** with integers, such as whether the circles meet at all, and compute only the **values** with doubles.
- Compare with a tolerance suited to the size of the numbers: an absolute `1e-9` is meaningless for values near `10^18`, where doubles are spaced by more than 100.
- Never use a tolerance inside a sort comparator. "Equal within epsilon" is not transitive, and `std::sort` may then read out of bounds.

### What a double can hold

A double has 53 bits of mantissa, so it holds integers exactly up to about `9·10^15`. A cross product of coordinates near `10^9` needs 62 bits, so converting to double loses the low bits, and a tiny non-zero value can become zero. `long double` on common judges has 64 bits, which is often enough but not guaranteed on all compilers.

### Comparing fractions

Slopes, ratios and event times in kinetic problems are fractions. Keep numerator and denominator, make the denominator positive, and cross multiply in 128 bits. If the values themselves are products, check the bound again: it may need 256 bits, and then a continued fraction comparison is the safe route.

### Worked example: a wrong tolerance

Points `(0,0)`, `(100000000, 1)`, `(200000000, 1)`. The cross product is `10^8·1 − 1·2·10^8 = −10^8`: a clear right turn. Now `(0,0)`, `(10^9, 10^9 − 1)`, `(10^9 − 1, 10^9 − 2)`. The cross product is exactly −1. In double arithmetic each product is near `10^18`, where neighbouring doubles are 128 apart, so the difference comes out as 0: collinear, wrongly. Integers give −1.

### Reading input with decimals

If the input has exactly three decimals, multiply by 1000 and round to an integer once, at reading time. From then on everything is exact.

### Worked example: a crossing point without division

Two lines cross at a point that is usually not whole. You can still store it exactly, with **three** whole numbers: `(X, Y, W)` stands for the point `(X/W, Y/W)`.

Write a line as `a·x + b·y + c = 0`. The crossing of two lines is the cross product of their number triples. Take `x − 3y = 0` and `x + 3y − 3 = 0`, so the triples `(1, −3, 0)` and `(1, 3, −3)`:

- `X = (−3)(−3) − 0 · 3 = 9`
- `Y = 0 · 1 − 1 · (−3) = 3`
- `W = 1 · 3 − (−3) · 1 = 6`

The point is `(9/6, 3/6) = (1.5, 0.5)`. ✓ If `W = 0`, the lines are parallel. No special case is needed to notice it.

On which side of a third line does this point lie? Compute `a·X + b·Y + c·W` and look at the sign. If `W` is negative, turn the sign round. Nothing was divided, so nothing was rounded.

**How large does it get?** With coordinates up to `C`, `a` and `b` are up to `2C`, `c` up to `2C²`, `W` up to `8C²`, and the final test up to about `48C⁴`. For `C = 10⁴` that is `5 · 10¹⁷` and fits into 64 bits. For `C = 10⁶` you need 128 bits. Do this calculation before writing, because no small test will show the overflow.

### Worked example: comparing sums of roots

Is `√2 + √8` larger than 4? Both sides are positive, so you may square: `2 + 8 + 2√16` against 16. Move the whole numbers to one side: `2√16` against `16 − 10 = 6`. Square again: `4 · 16 = 64` against 36. So the left side is larger. ✓ (It is about 4.24.)

Before each squaring check the signs. If the right side had been negative, the answer would have been clear at once, and squaring would have hidden it.

### Where the picture breaks

> [!picture] Where counting differs
> Not every problem is on a grid.
>
> | The picture says | What to remember |
> |---|---|
> | the grid is exact | irrational results still need floating point |
> | multiplying is free | products can overflow |
> | one comparison rule | ties need a second rule |
> | epsilon fixes rounding | it moves the problem to the boundary |

### Mistakes and misconceptions

> [!watch] Relying on rounded angles
> The directions `(10^9, 10^9 - 1)` and `(10^9 + 1, 10^9)` are different, but their angles differ by less than a `double` can show. `atan2` returns the same number for both, and two directions are counted as one. Compare with the cross product: here it is 1, not 0.

> [!watch] Sorting by the cross product alone
> Take `a = (1,0)`, `b = (-1,2)`, `c = (-1,-2)`. Then `a` comes before `b`, `b` before `c`, and `c` before `a`: a circle. A sort needs a first element, and the result is random or a crash. Split into upper and lower half first.

> [!watch] An epsilon in the comparator
> With a tolerance of 1, 0 equals 0.6 and 0.6 equals 1.2, but 0 is smaller than 1.2. `std::sort` demands that "equal" carries over. Otherwise it may even read outside the array. Compare exactly in the sort, and use tolerances only in final decisions.

> [!watch] A fixed epsilon for large numbers
> Near 10^9, neighbouring `double` values are about 10^-7 apart. A tolerance of 10^-9 is then no tolerance at all. Near 10^-12 it calls everything equal. Scale it with the size of the numbers, or stay with whole numbers.

> [!watch] Widening after the overflow
> `(__int128)(a * b)` multiplies in 64 bits, loses the upper part, and stores the wrong result in a wide type. With coordinates of 10^10 this happens at once. Write `(__int128)a * b`.

> [!watch] Computing slopes by division
> A vertical line divides by zero. And `1/3` and `333333333/1000000000` are different slopes that lie very close together. Write "slope a < slope b" as a cross product: `dy1 · dx2 < dy2 · dx1` for positive `dx`.

> [!watch] Letting the zero vector into the sort
> (0, 0) has the cross product 0 with every direction. So it "equals" (1, 0) and also (0, 1), although these two differ. The order breaks. It appears when a point is compared with itself: remove it first.

### Check yourself

**1. Predict.** Which half is `(-5, 0)`?

<details class="answer">
<summary>West</summary>

Half 1, the lower one: it takes the angles from 180° up to, but not including, 360°.

</details>

**2. True or false.** A double holds every 64-bit integer exactly.

<details class="answer">
<summary>Mantissa</summary>

False, only up to 2^53 without gaps.

</details>

**3. Find the bug.** `(ll)((__int128)0 + a.first * b.second)`

<details class="answer">
<summary>Order</summary>

Only the finished product is converted. The multiplication itself still runs in 64 bits and may overflow. Convert a factor: `(__int128)a.first * b.second`.

</details>

**4. What changes if....** the sort must start from north?

<details class="answer">
<summary>Rotate</summary>

Rotate each vector by −90 degrees in the comparison, or redefine the halves.

</details>

**5. Compute by hand.** Is `2/3 < 3/5`?

<details class="answer">
<summary>Cross multiply</summary>

False. `2/3 < 3/5` means `2 · 5 < 3 · 3`, so `10 < 9`.

</details>

**6. Explain it back.** Why is the comparator transitive?

<details class="answer">
<summary>Halves</summary>

Within one half all angles differ by less than 180 degrees. There the sign of the cross product says exactly which angle is smaller, and angles are ordinary numbers with an order.

</details>

**7. Range.** Cross product bound for C = 10^6?

<details class="answer">
<summary>8C²</summary>

The differences are up to `2 · 10^6`, a product up to `4 · 10^12`, and two of them give `8 · 10^12`. That is far below `9 · 10^18`.

</details>

### A checklist for any predicate

For each comparison in a geometric program, ask four questions. What are the types of the two sides? What is the largest value either can take? Is any side computed by division, a root or a trigonometric function? What happens when they are exactly equal? If the sides are integers that fit their type, and equality has a stated meaning, the test is done. If a root appears, try squaring both sides, having first checked their signs. If a division appears, multiply through by a positive denominator.

### Where exactness usually leaks away

The leak is rarely in the obvious predicate. It is in a helper that returns a double, such as a distance used to sort, or an intersection point stored and later tested for being on a segment. Keep derived points as pairs of fractions when they must be tested again, or restructure so that the later test refers to the original input points instead. The original points are exact; anything computed from them may not be.

### Testing for precision faults

Random tests on small coordinates will never expose an overflow or a lost digit. Add hand-made cases at the largest coordinates, in particular three points that are one unit away from being in line, as in the worked example above.

### Change one thing

Coordinates are real numbers with up to nine decimals and ranges up to 10^6. Predict. Scaling by 10^9 gives integers up to 10^15, so products need 128 bits, 8·10^30, which fits. The exact method still works.

### Variants and extensions

- **Comparing fractions exactly.** Compare `a·d` with `c·b` instead of dividing. Mind the signs of the denominators.
- **128 bits.** With coordinates up to `10⁹`, a cross product can reach about `8·10¹⁸`. The next multiplication needs `__int128`.
- **Decimal input.** "12.34" becomes 1234. Read it as text, so that no rounding happens on the way.
- **Exact only when needed.** Compute with `double` and a bound for the error. Only if the result is too close to 0, compute again exactly.

### What to practise next

- Sort eight directions by hand.
- Break the version without the half test and find a failing input.
- Continue with quadratics and circles.

### Quick recap

- Decide with integers.
- Half, then cross.
- Watch product sizes.
- Epsilon last, never in a sort.
