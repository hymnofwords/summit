---
id: GEO-01.01
title: "Points, vectors and complex numbers"
level: L5
hard: false
prereqs: [GR-03]
cues: ["points and vectors", "integer coordinates", "complex numbers as points", "rotate a point by 90 degrees", "avoid floating point in geometry", "translate and subtract points"]
---

> [!story] Directions for a treasure
> "The treasure lies at the old oak." That is a **place**. "From here, three steps east and one step north." That is a **movement**. A movement can be carried out from anywhere. A place is only one.
>
> On paper, both look the same: two numbers. Whoever keeps them apart in their head makes only half as many mistakes in geometry. And whoever learns to **multiply** movements can turn pictures without a single sine.

### The picture: arrows that can be moved

> [!picture] Places and movements
> A point says where. A vector says how far and in which direction.
>
> | On the treasure map | In the program |
> |---|---|
> | the oak | a point `(x, y)` |
> | "three east, one north" | a vector `(3, 1)` |
> | the movement from A to B | `B − A` |
> | carrying out a movement at A | `A + v` |
> | first one movement, then another | `v + w` |
> | the same direction, twice as far | `2·v` |

![The vector (3,1) turned by ninety degrees becomes (-1,3).](img/vectors.svg)

### The idea in plain words

"From A to B" is the difference of the coordinates. That is the most important line in all of geometry: nearly every test begins with `B − A`.

A quarter turn to the left makes "3 east, 1 north" into "3 north, 1 west". So `(x, y)` becomes `(−y, x)`. No rounding, only exchanging and one minus sign. And if one reads the vector as a complex number `x + yi`, this turn is a multiplication by `i`.

### A tiny example by hand

{{trace: GEO-01/vectors.trace.md}}

After four quarter turns, everything is as before.

> [!pause] Predict first
> Which vector do you get if you turn (2, 5) by a quarter turn to the **right**?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `(5, −2)`. To the right: `(x, y)` becomes `(y, −x)`.
>
> </details>

### The precise version

**Vectors.** `(x1, y1) + (x2, y2) = (x1 + x2, y1 + y2)`, and `k·(x, y) = (k·x, k·y)`. The length of `(x, y)` is `√(x² + y²)`. The **squared** length `x² + y²` is a whole number if the coordinates are. For comparisons it is enough.

**Complex numbers.** `i² = −1`. The point `(x, y)` is `x + yi`. The product:

`(a + bi)·(c + di) = (ac − bd) + (ad + bc)i`

The lengths are multiplied, and the angles are added. So multiplying by a number of the length 1 is a pure turn.

**Turning around a centre `C`:** first move `C` to the origin, then turn, then move back: `P' = C + (P − C)·u`.

{{code: GEO-01/rotate.teach.cpp region=solve}}

The code multiplies by hand. For `complex<long long>`, the standard does not promise a useful multiplication: it is only specified for `float`, `double` and `long double`.

### Why it works

**The quarter turn.** `(x + yi)·i = xi + yi² = −y + xi`. That is the point `(−y, x)` ✓.

**The angles are added.** Write a number as length and angle: `r·(cos α + i·sin α)`. If one multiplies two of them out, `cos α·cos β − sin α·sin β` appears in front, and that is `cos(α + β)`. Behind stands `sin(α + β)`. So the product has the angle `α + β` and the length `r·s`.

**Turning around `C`.** Relative to `C`, the point is the vector `P − C`. The turn changes only this vector.

**In one breath.** Multiplying complex numbers means stretching and turning.

**Check on the tiny example.** Twice by `i` is once by −1: (3, 1) becomes (−3, −1) ✓.

### What it costs

Every operation costs a few additions and multiplications. More important is the **size**: with coordinates up to 10^9, differences reach 2·10^9 (too large for `int`) and squares 4·10^18. A squared length of two such differences is up to 8·10^18 and just fits into `long long`.

### Example problem E1: quarter turns

> **Problem.** A point `P` is turned by `k` quarter turns counter-clockwise around `C`. Print its new position.
>
> Limits: coordinates up to `10^9` in absolute value, `-10^9 ≤ k ≤ 10^9`.
>
> Example: turning `(1,0)` once around the origin gives `0 1`.

**From first reading to a plan.** Four quarter turns do nothing, so only `k mod 4` counts, made non-negative. Subtract, multiply by the right unit, add back.

**Testing.** The program was compared with applying the single turn step repeatedly, with negative `k` and huge coordinates.

{{code: GEO-01/rotate.contest.cpp region=snippet}}

### Any angle

For an angle `α`, multiply by `cos α + i·sin α`. In coordinates:

`x' = x·cos α − y·sin α`, `y' = x·sin α + y·cos α`.

**Example.** Turn (2, 0) by 60° around (1, 1). The vector is (1, −1). `cos 60° = 0.5`, `sin 60° ≈ 0.8660`. `x' = 0.5 + 0.8660 = 1.3660`, `y' = 0.8660 − 0.5 = 0.3660`. Plus the centre: about (2.3660, 1.3660).

Here rounding begins. So first ask whether you need the angle at all. Often a turning direction is given by a vector `(p, q)`. Then multiply by `p + qi` and accept that everything is stretched by `√(p² + q²)`. All numbers remain whole.

**In C++,** `complex<double>` brings the tools with it: `abs(z)` (length), `arg(z)` (angle from −π to π), `norm(z)` (squared length), `conj(z)` (mirror image at the x-axis), `polar(r, α)` (from length and angle).

### The four movements of the plane

| Movement | Vectors | Complex |
|---|---|---|
| shift by `v` | `P + v` | `p + v` |
| stretch by `k` from `C` | `C + k·(P − C)` | `c + k·(p − c)` |
| turn by `α` around `C` | formula above | `c + (p − c)·u` with the length of `u` equal to 1 |
| mirror at the x-axis | `(x, −y)` | `conj(p)` |

One after another, they can be combined into one: `z ↦ a·z + b`, or with `conj(z)` if a mirror is involved. This is useful if 10^5 movements are to be applied to 10^5 points: combine them first, and then each point needs only one calculation.

**Two points determine such a movement.** "`P` goes to `P'` and `Q` to `Q'`." Then `a = (Q' − P')/(Q − P)` and `b = P' − a·P`. With this, any further point can be mapped. **Example.** 0 goes to 1 + i, and 1 goes to 1 + 3i. Then `a = 2i` (a quarter turn and twice as long) and `b = 1 + i`. So 2 goes to `4i + 1 + i = 1 + 5i`.

> [!pause] Quick check
> Turning by 180° around `C`: which formula without any product?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `P' = 2C − P`. For `C` is then the midpoint of `P` and `P'`.
>
> </details>

### Division as a question about angles

`w/v` has the angle "from `v` to `w`". And `conj(v)·w` has the same angle, without a division. Multiply it out for `v = (a, b)` and `w = (c, d)`:

`(a − bi)·(c + di) = (ac + bd) + (ad − bc)i`

In front stands the **dot product**, behind the **cross product**. These are the two tools of the next section ([[GEO-01.02]]), and here you see that they are two halves of one and the same product.

**Example.** `v = 1 + 2i`, `w = 3 + 4i`: `(1 − 2i)(3 + 4i) = 3 + 4i − 6i + 8 = 11 − 2i`. The dot product is 11, the cross product −2. So `w` lies slightly to the right of `v`.

### Combining movements, an example

First a quarter turn to the left around (1, 0), then a shift by (2, 3). What does the combined movement do?

- The turn: `z ↦ 1 + (z − 1)·i = i·z + 1 − i`.
- The shift adds `2 + 3i`: `z ↦ i·z + 3 + 2i`.

So the combination is again a quarter turn, plus a shift. Test with the point (2, 0): the turn gives (1, 1), the shift (3, 4). By the formula: `2i + 3 + 2i = 3 + 4i` ✓.

**Which point stays where it is?** Solve `z = i·z + 3 + 2i`. That is `z·(1 − i) = 3 + 2i`, so `z = (3 + 2i)/(1 − i)`. Multiply numerator and denominator by `1 + i`: `(3 + 2i)(1 + i)/2 = (1 + 5i)/2`. So the fixed point is (0.5, 2.5). The combined movement is a single quarter turn around **this** point. Every turn followed by a shift is a turn around another centre. Two turns after one another are also one turn, by the sum of the angles, or a pure shift if the angles add up to a full round.

This can be used in problems with 10^5 movements and 10^5 questions "where is the point `P` after the movements `l` to `r`?". Each movement is a pair `(a, b)` for `z ↦ a·z + b`. Two pairs are combined by `(a2·a1, a2·b1 + b2)`. That is an associative operation, so a segment tree or prefix products with an inverse can do it ([[DS-08]]).

### Lattice points and directions

A vector with whole coordinates can be shortened to its **smallest** whole version: divide both by `gcd(|x|, |y|)`. (12, −8) has the same direction as (3, −2). Two vectors have the same direction exactly if their shortened versions agree. If opposite directions are to count as equal, fix the sign as well: `x > 0`, or `x = 0` and `y > 0`.

With this, directions can be keys in a set or a map, without any slope as a decimal number. This solves "how many different directions?", "how many points can one see from `P`?" and "do three points lie on one line?" for many points at once. (0, 0) has no direction: treat equal points separately.

### An own point type or `complex`?

| | own `struct P` | `complex<double>` |
|---|---|---|
| whole numbers | yes | not reliably |
| turning | write it yourself | `*` |
| changing one coordinate | `p.x = 3` | `p.real(3)` |
| sorting | write a comparison | not available |
| readability for others | good | medium |

For contests with whole coordinates, an own small `struct` with `+`, `−` and `*` is the best base. All sections of this article use one.

### Where the picture breaks

> [!picture] Where the treasure map differs
> On a map, east is right and north is up. On a screen, `y` runs downwards.
>
> | The picture suggests | What is true |
> |---|---|
> | "turn left" is always counter-clockwise | with a `y`-axis pointing down, everything is mirrored |
> | points can be added | A + B has no meaning as a place; `(A + B)/2` has: the midpoint |
> | a movement is tied to its start | the same vector fits everywhere |
> | turning by 45° is as harmless as by 90° | only multiples of 90° keep whole coordinates; for 45° see [[GEO-01.06]] |

### Mistakes and misconceptions

> [!watch] Overwriting while turning
> `x = -y; y = x;` uses the **new** `x`. For (3, 1) one gets (−1, −1) in place of (−1, 3).

> [!watch] Turning around the wrong point
> A quarter turn of (3, 1) around (2, 1) must give (2, 2). Without shifting first you get (−1, 3). Subtract the centre, turn, add it again. A quick test: the centre itself must stay where it is.

> [!watch] `k % 4` for negative `k`
> In C++, `−1 % 4 = −1`. As an index that is an access outside the array. Take `((k % 4) + 4) % 4`.

> [!watch] Degrees instead of radians
> `cos(90)` is about -0.448, not 0, because the function takes 90 as radians. A quarter turn then moves the point somewhere else entirely. Convert first: `angle * PI / 180`. For quarter turns use `(-y, x)`, which is exact.

> [!watch] Differences in `int`
> `10^9 − (−10^9) = 2·10^9` just fits, but its square does not. Use `long long` from the beginning.

> [!watch] Comparing lengths by their roots
> 10^18 and 10^18 + 1 are different squared lengths, but the rounded roots are the same `double`. "Which one is longer?" is then answered wrongly. Compare the whole-number squares. You need the root only for printing.

> [!watch] `complex<int>` with `abs`
> For (1, 1) the length should be 1.414…, and you get 1, or a compile error. The class is made only for `float`, `double` and `long double`. For whole-number points write a small struct.

### Check yourself

**1. Compute by hand.** The vector from (4, −1) to (1, 3) and its length?

<details class="answer">
<summary>Answer</summary>

(−3, 4), length 5.

</details>

**2. Compute by hand.** `(2 + i)·(3 + i)`? What does the result tell about the angles of (2, 1) and (3, 1)?

<details class="answer">
<summary>Answer</summary>

`6 + 2i + 3i − 1 = 5 + 5i`: an angle of 45°. So the two angles together are 45°.

</details>

**3. Predict.** Turning (1, 0) by a quarter turn around (1, 1)?

<details class="answer">
<summary>Answer</summary>

The vector (0, −1) becomes (1, 0). So the point (2, 1).

</details>

**4. True or false.** First shift and then turn (around the origin) gives the same as the other way round.

<details class="answer">
<summary>Answer</summary>

False. (0, 0), shifted by (1, 0) and turned: (0, 1). The other way round: (1, 0).

</details>

**5. Find the bug.** A program computes the midpoint as `(A.x + B.x)/2` with whole numbers.

<details class="answer">
<summary>Answer</summary>

Whole-number division cuts off: for (0, 0) and (1, 0) the middle is (0.5, 0), and you get (0, 0). Use doubled coordinates, `A.x + B.x`, or `double`.

</details>

**6. What changes if.** one turns clockwise by `k` quarter turns?

<details class="answer">
<summary>Answer</summary>

Take `−k`. A clockwise quarter turn is the same as three quarter turns the other way, and `((−k) % 4 + 4) % 4` gives just this number.

</details>

**7. Explain it back.** Why is a turn around `C` done in three steps?

<details class="answer">
<summary>Answer</summary>

The multiplication turns around the origin. So first bring `C` there, and move everything back at the end.

</details>

### Change one thing

You know two neighbouring corners `A` and `B` of a square, in counter-clockwise order. Predict the other two.

`v = B − A`, and turned to the left, `w = (−v.y, v.x)`. Then `C = B + w` and `D = A + w`. For A = (0, 0), B = (3, 1): C = (2, 4), D = (−1, 3). All whole, without a root.

### Quick recap

- Point = place, vector = movement; `B − A` leads from A to B.
- Quarter turn to the left: `(x, y)` to `(−y, x)`.
- Complex product: lengths are multiplied, angles added.
- Around a centre: subtract, turn, add.
- Compare squared lengths; `long long` from the start.
