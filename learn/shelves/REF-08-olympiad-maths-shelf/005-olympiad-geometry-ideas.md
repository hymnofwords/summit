---
id: REF-08.005
title: "Ideas from olympiad geometry"
level: L6
book: ENG
pages: [291, 350]
---

Theorems that replace long calculations. For calculating with coordinates: [[GEO-01]] to [[GEO-03]].

### Triangles

| Theorem | Statement |
|---|---|
| angle sum | 180°; an outer angle is the sum of the two others |
| law of sines | `a/sin α = b/sin β = c/sin γ = 2R` |
| law of cosines | `c² = a² + b² − 2ab·cos γ` |
| area | `½·ab·sin γ = r·s = abc/(4R)`, Heron: `√(s(s−a)(s−b)(s−c))` |
| centroid | `(A + B + C)/3`, divides the medians 2 : 1 |
| bisector | divides the opposite side in the ratio of the neighbouring sides |
| **Ceva** | `AD, BE, CF` meet in one point ⇔ `(BD/DC)·(CE/EA)·(AF/FB) = 1` |
| **Menelaus** | `D, E, F` on one line ⇔ the same product is `−1` (directed) |

(`s` half the perimeter, `r` incircle, `R` circumcircle.)

*Ceva by areas.* `BD/DC` is the ratio of the areas `ABP : APC`. In the product of the three, everything cancels.

### Circles

- **Inscribed angle:** half of the central angle. All angles over the same chord on the same side are equal. Over the diameter: 90°.
- **Four points on a circle** ⇔ opposite angles add up to 180° ⇔ equal angles over one side.
- **Power of a point:** for every line through `P`, `PA·PB` is the same, `= |PM² − r²|`. For a tangent: `PT²`.
- **Ptolemy:** in a cyclic quadrilateral, `AC·BD = AB·CD + BC·DA`. Otherwise `<`.
- **Radical axis:** points with the same power to two circles form a line. The three axes of three circles meet in one point.

### Movements as tools

| Movement | When |
|---|---|
| reflection | shortest way over a line: reflect one end |
| rotation by 60° or 90° | equilateral triangles and squares in the figure |
| shift | parallel lines, two fixed segments |
| **homothety** (stretching from a point by a factor `k`) | parallels, tangent circles, midpoints |
| inversion | many circles through one point become lines ([[GEO-03]]) |

*Homothety.* The triangle of the midpoints is the original one, stretched from the centroid by `−1/2`. So centroid, circumcentre and orthocentre lie on one line (Euler), with `GH = 2·GO`.

### Worked example 1: shortest way

A = (0, 3), B = (8, 3), and the way must touch the x-axis. Reflect B to (8, −3): the direct way has the length `√(64 + 36) = 10`, and touches the axis at (4, 0) ✓: `5 + 5`.

### Worked example 2: Fermat's point

For which point `P` is `PA + PB + PC` smallest? Turn the triangle `ABP` by 60° around `B`. Then `PA + PB + PC` becomes a path of three pieces from a fixed point `A'` to `C`. It is shortest if it is straight. Then all angles at `P` are 120° (if no angle of the triangle is larger than 120°). In programs: a nested ternary search or annealing, as the function is convex ([[GEO-04]]).

### Worked example 3: power of a point

From `P`, at the distance 13 from the centre of a circle with `r = 5`: `PT² = 169 − 25 = 144`, the tangent has the length 12. Every secant from `P` has `PA·PB = 144`.

### Areas on grids and lattices

- **Pick:** `A = I + B/2 − 1` ([[GEO-01.06]]).
- There is no equilateral triangle with whole coordinates in the plane: its area would be `a²·√3/4` with whole `a²`, irrational, but the shoelace formula gives a multiple of 1/2.

> [!watch] Relying on the drawing
> A drawing shows one case. Whether a point lies inside or outside, or which angle is obtuse, can change the proof. Draw a second, ugly one.
