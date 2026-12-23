---
id: GEO-03.08
title: "3D basics (products, planes, lines, volumes)"
level: L7
hard: false
prereqs: [GEO-03.07]
cues: ["3D vectors", "cross product in space", "triple product volume", "coplanarity test", "distance to a plane"]
---

> [!story] The cardboard box that leans
> A cardboard box without a top and bottom can be pushed sideways. It leans, and its corners are no longer right angles. How much fits in now? The edges are as long as before, but the volume shrinks. When the box is pressed completely flat, it is zero.
>
> One number tells everything: the volume with its sign. It answers whether four points lie in a plane, on which side of a plane a point is, and how large a body is. It is the cross product of the third dimension.

### The picture: base times height

> [!picture] The leaning box
> Three edges start at one corner. Two of them form the base, the third one rises.
>
> | With cardboard | In the mathematics |
> |---|---|
> | the two base edges | the vectors `u` and `v` |
> | a pole that stands straight on the base | the cross product `u × v` |
> | the area of the base | the length of `u × v` |
> | the volume of the box | `(u × v)·w` |
> | the flat box | the value 0: four points in one plane |

![(u × v) · w is the signed volume of the box.](img/space.svg)

### The idea in plain words

In the plane, the cross product gives a number: an area with a sign. In space it gives a **vector**. It stands perpendicular to both edges, and its length is the area of the base. The scalar product with the third edge measures how far this edge rises in the direction of the pole. Base times height is the volume.

### A tiny example by hand

The corner of a cube with the edge 1: `u = (1, 0, 0)`, `v = (0, 1, 0)`, `w = (0, 0, 1)`.

{{trace: GEO-03/space.trace.md}}

The box has the volume 1. The tetrahedron with the same three edges has a sixth of it.

> [!pause] Predict first
> What is the value if `u` and `v` are exchanged?
>
> <details class="answer">
> <summary>Answer</summary>
>
> −1. The pole points downwards.
>
> </details>

### The precise version

For `u = (u1, u2, u3)` and `v = (v1, v2, v3)`:

- scalar product: `u·v = u1v1 + u2v2 + u3v3`; 0 means perpendicular;
- cross product: `u × v = (u2v3 − u3v2, u3v1 − u1v3, u1v2 − u2v1)`;
- six times the signed volume of the tetrahedron `abcd`: `((b − a) × (c − a))·(d − a)`.

{{code: GEO-03/space.teach.cpp region=solve}}

**Remember the pattern:** for each component, leave out its own index and go on in a circle 1, 2, 3, 1, 2.

**Example.** `(1, 2, 3) × (4, 5, 6) = (12 − 15, 12 − 6, 5 − 8) = (−3, 6, −3)`. Test: `(1, 2, 3)·(−3, 6, −3) = −3 + 12 − 9 = 0` ✓. Always do this test: it finds a wrong sign in the middle component at once.

### Why it works

**Perpendicular.** Multiply out `u·(u × v)`. Each product such as `u1·u2·v3` appears once with plus and once with minus. The sum is 0. The same holds for `v`.

**The length.** By multiplying out one sees `|u × v|² + (u·v)² = |u|²·|v|²`. As `u·v = |u||v|·cos α`, `|u × v| = |u||v|·sin α` remains, the area of the parallelogram.

**The volume.** The scalar product of `w` and the pole is (length of the pole) × (height of `w` in this direction). That is base times height.

**A sixth.** The base of the tetrahedron is half the parallelogram, and a pyramid has a third of base times height.

**In one breath.** The cross product packs the base into a vector, and the scalar product multiplies it by the height.

**Check on the tiny example.** `(0, 0, 1)·(0, 0, 1) = 1` ✓.

### What it costs

Nine multiplications for the cross product and scalar product together. The danger is the size: with coordinates up to `C`, differences are up to `2C`, cross products up to `8C²`, and the volume up to `48C³`. For `C = 10^5` that is `4.8·10^16`, fine. Up to about `C = 5·10^5`, 64 bits are safe.

### Example problem E1: the tetrahedron

> **Problem.** Given four points, print six times the signed volume.
>
> Limits in the local tests: coordinates up to `10^5`.
>
> Example: four equal points give 0.

**From first reading to a plan.** "Six times" is a kindness: the result is a whole number, and no rounding is needed.

**Testing.** The 4 by 4 determinant with a column of ones, computed as a sum over all 24 permutations.

{{code: GEO-03/space.contest.cpp region=snippet}}

### Planes

A plane through `a`, `b`, `c` has the normal `n = (b − a) × (c − a)`. Its equation is `n·x = n·a`.

- **On which side is `d`?** The sign of `n·(d − a)`: the same number as above.
- **Distance of `d`:** `|n·(d − a)|/|n|`.
- **The foot of the perpendicular:** `d − (n·(d − a)/|n|²)·n`.
- **Where does the line `p + t·v` meet it?** `t = n·(a − p)/(n·v)`. If `n·v = 0`, the line is parallel.
- **The angle between two planes** is the angle between their normals.
- **The line common to two planes** has the direction `n1 × n2`.

**Example.** The plane through (1, 0, 0), (0, 1, 0), (0, 0, 1): `n = (−1, 1, 0) × (−1, 0, 1) = (1, 1, 1)`. The equation is `x + y + z = 1`. The distance of the origin is `1/√3`.

### A pyramid from all sides

Take the square pyramid with the base (0,0,0), (2,0,0), (2,2,0), (0,2,0) and the top (1, 1, 3).

- **Volume.** Base times height over 3: `4·3/3 = 4`. With triangles seen from the origin, only the two side faces that do not contain the origin count. The face (2,0,0), (2,2,0), top: `u × v = (0, 0, 4)`, times (1, 1, 3) gives 12. The face (2,2,0), (0,2,0), top: `(0, 0, 4)` again, 12. Together `24/6 = 4` ✓.
- **A side plane.** Through (2,0,0), (2,2,0) and the top: `n = (0, 2, 0) × (−1, 1, 3) = (6, 0, 2)`. The equation is `6x + 2z = 12`, or `3x + z = 6`. The top satisfies it: `3 + 3` ✓.
- **The distance of the origin** from this plane: `6/√10 ≈ 1.90`.
- **Euler.** 5 corners, 8 edges, 5 faces: `5 − 8 + 5 = 2` ✓.

### Lines in space

Two lines `p + s·u` and `q + t·v` are usually **skew**: neither parallel nor crossing. Their distance is `|(q − p)·(u × v)|/|u × v|`. If `u × v = 0`, they are parallel. Then the distance is that from a point to a line: `|(q − p) × u|/|u|`.

They cross exactly when they are not parallel and `(q − p)·(u × v) = 0`.

> [!pause] Quick check
> The x-axis and the line through (0, 0, 5) in the y-direction: the distance?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `u × v = (0, 0, 1)`, `(q − p) = (0, 0, 5)`: 5.
>
> </details>

### Bodies with flat faces

**The volume** of a polyhedron: choose any point, for example the origin. Add the signed volumes of the tetrahedra over all triangular faces, with corners counter-clockwise as seen from outside. That is the shoelace formula in space. Parts outside the body cancel.

**The surface:** add half of `|(b − a) × (c − a)|` over the triangles.

**Counting faces.** For each convex polyhedron, Euler's formula holds: corners − edges + faces = 2. A cube: `8 − 12 + 6 = 2`. If all faces are triangles, each edge belongs to two of them, so `2E = 3F`. That gives `F = 2V − 4` and `E = 3V − 6`. So the hull of `n` points has at most `2n − 4` faces: linear, although there are `n³/6` triples.

**Only five regular bodies.** Let `p`-sided faces meet, `q` of them at each corner. Then `pF = 2E = qV`, and with Euler `1/p + 1/q = 1/2 + 1/E`. So `1/p + 1/q > 1/2`. Only (3,3), (3,4), (4,3), (3,5), (5,3) are possible: tetrahedron, octahedron, cube, icosahedron, dodecahedron.

**Solid angle.** In the plane an angle is an arc of the unit circle. In space it is an **area** on the unit sphere. The whole sphere has `4π`. The corner of a cube takes an eighth of it, `π/2`. A triangle on the sphere with the angles `α, β, γ` has the area `α + β + γ − π`. For the corner of the cube, that is `3·π/2 − π = π/2` ✓. More about the sphere: [[GEO-04.06]].

**The hull in space.** For small `n`: a triple is a face if all other points are on one side. That is `O(n⁴)`. Adding points one by one costs `O(n²)`: [[GEO-04.06]].

### Where the picture breaks

> [!picture] Where the cardboard differs
> Cardboard has no direction, a cross product has one.
>
> | The picture suggests | What is true |
> |---|---|
> | a volume is positive | the sign tells the orientation; use the absolute value for the size |
> | the pole has the length of an edge | its length is an **area**; for a unit normal, divide by it |
> | two lines cross somewhere | in space they usually miss each other |
> | turning by 90° is unique | in space there are infinitely many perpendiculars to one vector |

### Mistakes and misconceptions

> [!watch] The sign of the middle component
> Written as `u1v3 − u3v1` it is wrong. For (1,2,3) and (4,5,6) this gives (−3, −6, −3), and the test with the scalar product gives −24 in place of 0.

> [!watch] The order of the factors
> For `u = (1, 0, 0)` and `v = (0, 1, 0)`, `u × v` is `(0, 0, 1)`, but `v × u` is `(0, 0, −1)`. The length is the same, only the direction turns round. For a solid, a wrong order lets one normal point inwards, and its volume is subtracted. Fix one order for all faces, seen from outside.

> [!watch] Overflow in the volume
> With coordinates up to 10^6 in absolute value, the number can reach `1.6·10^19`. That is above the limit of `9.2·10^18`. Use `__int128`.

> [!watch] Reading "cross product 0" as "equal"
> (1, 2, 3) and (−2, −4, −6) have the cross product (0, 0, 0), but point in opposite directions. The zero vector gives 0 with everything as well. The test says "parallel". For "same direction" the scalar product must be positive too.

> [!watch] The distance without dividing by `|n|`
> `n·(d − a)` alone is the distance only for a normal of length 1.

> [!watch] A tolerance on the volume
> "Smaller than 10^(−9)" says nothing if the edges are 10^(−4) long: every volume is tiny then. With whole numbers compare with 0; otherwise divide by the lengths.

> [!watch] Four points for a plane without a test
> The first three points are (0,0,0), (1,1,1) and (2,2,2). They lie on one line, and the normal is `n = 0`. Then `n · (d − a) = 0` for **every** d, and the program says that all points lie in one plane. Test `n ≠ 0` first, and otherwise take another third point.

### Check yourself

**1. Compute by hand.** `(1, 0, 2) × (0, 3, 1)`.

<details class="answer">
<summary>Answer</summary>

`(0·1 − 2·3, 2·0 − 1·1, 1·3 − 0) = (−6, −1, 3)`.

</details>

**2. Compute by hand.** The volume of the tetrahedron with the corners (0,0,0), (2,0,0), (0,3,0), (0,0,4)?

<details class="answer">
<summary>Answer</summary>

4. The box spanned by the three edges has the volume `2·3·4 = 24`, and the tetrahedron is a sixth of it.

</details>

**3. Predict.** By what factor does the volume grow if all coordinates are doubled?

<details class="answer">
<summary>Answer</summary>

By 8. Each of the three lengths doubles, and `2 · 2 · 2 = 8`.

</details>

**4. True or false.** The number `volume6` is always divisible by 6.

<details class="answer">
<summary>Answer</summary>

False. For the corner of the unit cube it is 1. `volume6` is six times the volume, and here the volume is 1/6.

</details>

**5. Compute by hand.** A football has 12 pentagons and 20 hexagons. How many corners?

<details class="answer">
<summary>Answer</summary>

`E = (60 + 120)/2 = 90`, `F = 32`, `V = 2 + 90 − 32 = 60`.

</details>

**6. Find the bug.** A program for the volume of a polyhedron adds the **absolute values** of the tetrahedra.

<details class="answer">
<summary>Answer</summary>

If the chosen point is outside, parts are added that should cancel. The sign must stay, and the absolute value comes only at the end.

</details>

**7. Explain it back.** Why is `(u × v)·w = 0` exactly when the three vectors lie in one plane?

<details class="answer">
<summary>Answer</summary>

Then `w` has no part in the direction of the normal. The height is 0. If `u × v = 0`, the base already has no area.

</details>

### Change one thing

You want to know whether a segment `pq` passes through a triangle `abc` in space. Predict which signs you need.

Five volumes. `p` and `q` must lie on different sides of the plane: the signs of `abcp` and `abcq` differ. And seen along the segment, it must pass on the same side of all three edges: `pqab`, `pqbc` and `pqca` have equal signs. No division is needed.

### Quick recap

- The cross product is perpendicular to both vectors; its length is an area.
- `(u × v)·w`: volume with a sign, side of a plane, test for "in one plane".
- Plane: normal and `n·x = n·a`; all distances divide by `|n|`.
- Lines are usually skew.
- Euler: `V − E + F = 2`; a hull in space has at most `2n − 4` faces.
