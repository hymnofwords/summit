---
id: GEO-01.02
title: "Dot product, cross product and orientation"
level: L5
hard: false
prereqs: [GEO-01.01]
cues: ["cross product", "dot product", "orientation test", "turn left or right", "are three points collinear", "angle between vectors", "clockwise or counter-clockwise"]
---

> [!story] Left or right?
> You ride a bicycle along a straight road and look for a church tower. Is it to the left or to the right of the road? You know at once. But how would you explain it to a blind computer that knows only coordinates? With angles, tangents and special cases it takes half a page. With one multiplication crosswise it takes a line.
>
> This line is the heart of geometry in programming. Hulls, intersections, areas, points in polygons: everything asks "left or right?".

### The picture: two ways to multiply

> [!picture] Together and across
> Two arrows can point in the same direction or stand across one another. For each of the two there is a product.
>
> | On the road | In the program |
> |---|---|
> | your direction | the vector `u = b − a` |
> | the direction to the tower | the vector `v = c − a` |
> | "is it ahead or behind me?" | the sign of the **dot product** `u·v` |
> | "is it to the left or to the right?" | the sign of the **cross product** `u × v` |
> | exactly on the road | cross product 0 |

![Walking from (0,0) to (4,1), a third point is on the left, right or straight ahead.](img/orient.svg)

### The idea in plain words

Turn your own direction `u = (x1, y1)` by a quarter to the left: `(−y1, x1)`. This arrow points to the left side. Now ask: does `v` point rather towards this arrow, or away from it? That is the dot product of the two: `−y1·x2 + x1·y2`. This number is the cross product. Positive means left, negative right.

### A tiny example by hand

{{trace: GEO-01/orient.trace.md}}

(3, 3) lies high above the line, (6, 0) below it, and (8, 2) exactly in its extension.

> [!pause] Predict first
> On which side of the way from (0, 0) to (0, 5) does (−1, 2) lie?
>
> <details class="answer">
> <summary>Answer</summary>
>
> You are looking upwards. `−1` is to the left. `0·2 − 5·(−1) = 5 > 0` ✓.
>
> </details>

### The precise version

For `u = (x1, y1)` and `v = (x2, y2)`:

- **Dot product:** `u·v = x1·x2 + y1·y2 = |u|·|v|·cos φ`
- **Cross product:** `u × v = x1·y2 − y1·x2 = |u|·|v|·sin φ`

Here `φ` is the angle from `u` to `v`, counter-clockwise.

| Sign | dot product | cross product |
|---|---|---|
| positive | angle below 90° | `v` is to the left of `u` |
| 0 | right angle | the same or the opposite direction |
| negative | above 90° | `v` is to the right of `u` |

**Orientation** of three points: the sign of `(b − a) × (c − a)`.

{{code: GEO-01/orient.teach.cpp region=solve}}

### Why it works

**The formulas with angles.** Let `u` have the angle `α` and `v` the angle `β`. Then `x1 = |u|·cos α`, `y1 = |u|·sin α`, and so on. So `x1·y2 − y1·x2 = |u||v|(cos α·sin β − sin α·cos β) = |u||v|·sin(β − α)`. In the same way, the cosine of the difference appears in the dot product.

**The sign of the sine** is positive for angles between 0° and 180°: left. Negative between 180° and 360°: right.

**The meaning as an area.** `|u|·|v|·sin φ` is base times height of the **parallelogram** formed by the two arrows. Half of it is the triangle. So the cross product is **twice the signed area** of the triangle `a b c`.

**In one breath.** The dot product measures "along", the cross product "across".

**Check on the tiny example.** `4·3 − 1·3 = 9 > 0`: left ✓.

### What it costs

Two multiplications and a subtraction, all exact for whole numbers. With coordinates up to 10^9, the differences are up to 2·10^9 and the products up to 4·10^18. The difference of two products is at most 8·10^18, below the limit of `long long` (9.2·10^18). It just fits. For larger coordinates, use `__int128`.

### Example problem E1: turn

> **Problem.** Given `a, b, c`, print `1` for a left turn, `-1` for a right turn, `0` for straight.
>
> Limits: coordinates up to `10^9` in absolute value.
>
> Example: `(0,0), (1,0), (0,1)` gives `1`.

**From first reading to a plan.** One cross product.

**Testing.** The program was compared with the expanded three-point determinant evaluated in 128-bit integers, on small coordinates with many repeated points and on a huge, nearly straight case where floating-point angles give the wrong answer.

{{code: GEO-01/orient.contest.cpp region=snippet}}

### What the two products can do

**The angle between two vectors:** `φ = atan2(u × v, u·v)`. This works in all four quarters and never divides by 0. For (3, 1) and (1, 2): both products are 5. `atan2(5, 5) = 45°`. The way over `acos` loses digits for small angles, and can fail through rounding (an argument of 1.0000000002).

**Is an angle right?** `u·v = 0`. That is the best test for rectangles and right-angled triangles, without roots.

**Is `c` between `a` and `b`?** All three on one line (cross product 0) **and** `(a − c)·(b − c) ≤ 0`: the arrows to the two ends point in opposite directions, or one of them is 0.

**Area of a triangle:** `|(b − a) × (c − a)| / 2`. For (0, 0), (4, 1), (3, 3): `9/2 = 4.5`.

**The height above a line:** area through base: `|u × v| / |u|` ([[GEO-01.04]]).

**The shadow (projection).** How far does `v` reach along `u`? `t = (u·v)/(u·u)`. The point `a + t·u` is the foot of the perpendicular. For `u = (4, 2)` and the point (3, 4) seen from the origin: `t = (12 + 8)/20 = 1`. So the foot is (4, 2). The mirror image lies just as far on the other side: `2·(4, 2) − (3, 4) = (5, 0)`.

**Sorting along a direction:** by the dot product with it. **Sorting by angle:** by half-planes and cross product ([[GEO-03.06]]).

> [!pause] Quick check
> What is `(b − a) × (c − a)` if you exchange `b` and `c`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The same number with the opposite sign. Left becomes right.
>
> </details>

### An example: is the quadrilateral convex?

Go round the corners and calculate the orientation at each one. If all have the same sign, the polygon is convex (every turn goes in the same direction).

The corners (0, 0), (6, 0), (6, 4), (3, 1), (0, 4). The cross products of successive edges: 24, 12, −18, 12, 24. The negative one is at the corner (3, 1): there the way turns to the right, a dent. So it is not convex. (For polygons that cross themselves, one must also check that the way goes round only once.)

### Two rules for triangles

Sometimes a statement gives side lengths and no coordinates. Then two rules from school help. Let the sides be `a, b, c`, and let `A` be the angle opposite `a`.

- **Cosine rule:** `a² = b² + c² − 2·b·c·cos A`. It is the dot product in disguise: `a` is the difference of the vectors along `b` and `c`. Use it to get an angle from three sides, or the third side from two sides and the angle between them.
- **Sine rule:** `a / sin A = b / sin B = c / sin C = 2R`, where `R` is the radius of the circle through all three corners.

Try the sides 7, 5 and 8. The angle opposite 7 has `cos A = (25 + 64 − 49) / (2·5·8) = 40/80 = 0.5`, so it is 60°. The circle has `R = 7 / (2·sin 60°) ≈ 4.04`.

To test the **kind** of an angle you need no cosine at all: compare `a²` with `b² + c²`. Equal means a right angle, larger means obtuse, smaller means acute. That stays in whole numbers.

### How bad are angles really?

Take three points that lie nearly on a line: a = (0, 0), b = (10^9, 10^9 − 1), c = (10^9 − 1, 10^9 − 2). The cross product is

`10^9·(10^9 − 2) − (10^9 − 1)·(10^9 − 1) = −1`.

So `c` lies to the right of the line, by a hair. The angles of `b` and `c`, seen from `a`, differ by about 5·10^−19. But a `double` near 0.785 has steps of about 1.1·10^−16. So both angles are the **same** number for the computer, and it reports "straight". The cross product in whole numbers has no difficulty at all.

This is no artificial fear: test data for hulls and polygon problems often contain exactly such points. So the rule is: decide with whole numbers, and use angles only for output.

### Which triangle is acute?

For a triangle with whole corners, all questions about its type can be answered with dot products. At each corner, look at the two edges that begin there.

**Example.** A = (0, 0), B = (4, 0), C = (1, 3). At A: `(4, 0)·(1, 3) = 4 > 0`. At B: `(−4, 0)·(−3, 3) = 12 > 0`. At C: `(−1, −3)·(3, −3) = −3 + 9 = 6 > 0`. All positive: acute. With C = (1, 1), it would be `(−1, −1)·(3, −1) = −2 < 0` at C: obtuse there.

At most one of the three can be 0 or negative, since the angles add up to 180°. The three dot products together also give the squared side lengths: at A plus at B is `|AB|²`: `4 + 12 = 16` ✓.

### Three points on one line

Cross product 0 can mean several things: `c` lies between the two, before `a`, behind `b`, or two of the points are the same. Many mistakes come from treating all these alike. The dot product distinguishes them:

| `(b − a)·(c − a)` | Position |
|---|---|
| negative | before `a` |
| 0 | `c = a` |
| between 0 and `|b − a|²` | between the two |
| equal to `|b − a|²` | `c = b` |
| larger | behind `b` |

**Example.** a = (0, 0), b = (4, 2), `|b − a|² = 20`. For c = (2, 1): 10, in between. For (6, 3): 30, behind. For (−2, −1): −10, before.

### With floating-point numbers

If the coordinates are already inexact, the cross product is hardly ever exactly 0. Then one needs a tolerance `eps` that fits the size of the numbers: compare with `eps·|u|·|v|`, not with a fixed 10^−9. More on this in [[GEO-02.06]]. As long as you can, stay with whole numbers. If the input has at most two digits after the point, multiply everything by 100.

### In space

In three dimensions, the dot product stays a number: `x1x2 + y1y2 + z1z2`. But the cross product becomes a **vector** that stands perpendicular to both ([[GEO-03.08]]). Our plane version is its third component.

### Where the picture breaks

> [!picture] Where the cyclist differs
> You see left and right at a glance, even for a tower at the horizon. The program sees only numbers.
>
> | The picture suggests | What is true |
> |---|---|
> | "left" depends on the viewer | it depends on the order of `a` and `b`; from b to a, it is reversed |
> | a point far away is far to the left | the size of the cross product depends on the length of the road section too |
> | straight is a rare exception | in tests with whole numbers it is the most frequent trap |
> | on a map, up is north | with the `y`-axis downwards, positive means right |

### Mistakes and misconceptions

> [!watch] The wrong starting point
> `cross(b, c)` in place of `cross(b − a, c − a)` measures as seen from the origin. It is right only for `a = (0, 0)`.

> [!watch] Mixing the two products
> For (1, 0) and (0, 1), `x1·x2 − y1·y2` gives 0, which means neither "right angle" nor "parallel". The cross product goes **crosswise**: `x1·y2 − y1·x2 = 1`. The dot product goes straight and has a plus: `x1·x2 + y1·y2`.

> [!watch] Computing the products in `int`
> For the vectors (50000, 0) and (0, 50000) the product is 2.5 · 10^9, more than an `int` holds. The sign flips, and left becomes right. Use `long long`; up to coordinates of 10^9 that is enough.

> [!watch] Returning the value in place of the sign
> As a comparison function with `int`, a value of 4·10^18 is cut off. Return −1, 0 or 1.

> [!watch] Taking the cross product for a distance
> From the base (10, 0) the point (0, 1) gives 10, from the base (1, 0) the point (0, 5) gives 5. The first one is closer to its line, although the number is larger. It is height times base: divide by the length of the base.

> [!watch] Not deciding about "straight on"
> `if (cross > 0) left; else right;` calls three points on a line a right turn. In a hull, points on the edge then vanish or stay by chance. Write three branches, and decide what the task wants for 0.

> [!watch] `acos` for angles
> For two equal directions, the argument can be 1.0000000000000002, and the result is "not a number".

### Check yourself

**1. Compute by hand.** Dot and cross product of (2, 3) and (4, −1)?

<details class="answer">
<summary>Answer</summary>

`8 − 3 = 5` and `2·(−1) − 3·4 = −14`: an acute angle, to the right.

</details>

**2. Compute by hand.** The area of the triangle (1, 1), (5, 2), (2, 6)?

<details class="answer">
<summary>Answer</summary>

`(4, 1) × (1, 5) = 20 − 1 = 19`, half of it 9.5.

</details>

**3. Predict.** What is `u × u`?

<details class="answer">
<summary>Answer</summary>

0: a vector spans no area with itself.

</details>

**4. True or false.** If the dot product is 0, one of the vectors is the zero vector or they stand at right angles.

<details class="answer">
<summary>Answer</summary>

True. `a · b = |a| |b| cos θ` is 0 only if a length is 0 or `cos θ = 0`, that is, 90 degrees. So test for zero vectors first if right angles are asked.

</details>

**5. Find the bug.** A test for "between": `cross == 0 && dot(b − a, c − a) >= 0`.

<details class="answer">
<summary>Answer</summary>

Points **behind** `b` are accepted as well: the test only says that `c` lies in the direction of `b`. Also demand that `dot(b − a, c − a)` is at most `dot(b − a, b − a)`.

</details>

**6. What changes if.** all three points are shifted by the same vector?

<details class="answer">
<summary>Answer</summary>

Nothing. Only differences are used.

</details>

**7. Explain it back.** Why does the cross product measure an area?

<details class="answer">
<summary>Answer</summary>

It is `|u|·|v|·sin φ`, and `|v|·sin φ` is the height of the tip of `v` above the line of `u`. Base times height is the parallelogram.

</details>

### Change one thing

Given are a triangle `a b c` and a point `p`. Predict a test for "inside" with nothing but orientations.

`p` lies inside if it is on the same side of all three edges `ab`, `bc`, `ca`: three orientations with the same sign. If one is 0 and the others do not contradict each other, `p` lies on the edge. This is the smallest case of [[GEO-03.02]].

### Quick recap

- Dot product: along (positive: ahead). Cross product: across (positive: left).
- `orient(a, b, c)` = sign of `(b − a) × (c − a)`.
- The cross product is twice the signed area of the triangle.
- Angle: `atan2(cross, dot)`; right angle: dot = 0.
- Exact in `long long` for coordinates up to 10^9.
