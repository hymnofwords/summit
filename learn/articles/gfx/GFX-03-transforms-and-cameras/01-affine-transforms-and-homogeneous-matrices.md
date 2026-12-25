---
id: GFX-03.01
title: "Affine transforms and homogeneous matrices"
level: L4
hard: false
prereqs: ["GFX-02.03"]
cues: ["homogeneous coordinates", "4x4 transformation matrix", "affine transform", "translation rotation scale", "matrix multiplication order", "column vector convention", "normal matrix", "inverse transpose", "scene graph"]
---

> [!story] Unifying translation with rotation and scale
> A 3×3 matrix can rotate a spaceship, double its size, or skew it sideways—yet no 3×3 matrix can **move** it 5 metres to the right, because $M \cdot \mathbf{0} = \mathbf{0}$ always! Stepping up one dimension into **4D homogeneous coordinates** turns *translation* into a 4D **shear**, uniting every rigid, affine, and perspective transform into a single **4×4 matrix multiply**!

![3D coordinate space pipeline from Local through World, View, Clip, and NDC to Screen space](img/overview.svg)

### Points vs vectors (`w = 1` vs `w = 0`)

Represent 3D coordinates using 4 components $(x, y, z, w)$:
- **Point (position):** $(x, y, z, 1)$ — affected by translation, rotation, and scale!
- **Vector (direction / velocity / normal):** $(x, y, z, 0)$ — **ignores translation** completely! (Check: subtracting two points gives $(p_2 - p_1, 1 - 1) = (\Delta, 0)$, a vector! Adding point + vector gives $(p + v, 1)$, a point!)
- **General projective point** ($w \neq 0$): corresponds to 3D Cartesian point $(x/w, y/w, z/w)$ after the **perspective divide**!

### The fundamental 4×4 matrices (column-vector convention)

*Scale* $(s_x, s_y, s_z)$ and *Translation* $(t_x, t_y, t_z)$:

$$S = \begin{pmatrix} s_x & 0 & 0 & 0 \\ 0 & s_y & 0 & 0 \\ 0 & 0 & s_z & 0 \\ 0 & 0 & 0 & 1 \end{pmatrix}, \qquad T = \begin{pmatrix} 1 & 0 & 0 & t_x \\ 0 & 1 & 0 & t_y \\ 0 & 0 & 1 & t_z \\ 0 & 0 & 0 & 1 \end{pmatrix}$$

Test $T \cdot (x, y, z, 1)^\top = (x + t_x, y + t_y, z + t_z, 1)^\top$, while $T \cdot (v_x, v_y, v_z, 0)^\top = (v_x, v_y, v_z, 0)^\top$!

*Principal axis rotation* (counter-clockwise looking down the axis toward the origin, right-handed):

$$R_z(\theta) = \begin{pmatrix} \cos\theta & -\sin\theta & 0 & 0 \\ \sin\theta & \cos\theta & 0 & 0 \\ 0 & 0 & 1 & 0 \\ 0 & 0 & 0 & 1 \end{pmatrix}$$

### Order matters (matrix multiplication is NOT commutative!)

With column vectors on the right (`M * v`), transforms apply **right to left**:
- **Standard object placement (`T * R * S * v`):**
  1. **Scale** around the object's local origin first.
  2. **Rotate** around the local origin second.
  3. **Translate** to the final world position last!
- Reversing to `R * T * v` **orbits** the object around the world origin instead of spinning it in place!

*(In a **scene graph / transform hierarchy**, e.g. shoulder $\to$ elbow $\to$ hand, simply multiply downward: $M_{\text{hand\_world}} = M_{\text{shoulder}} \cdot M_{\text{elbow}} \cdot M_{\text{hand}}$!)*

### Transforming surface normals: the inverse transpose!

> [!watch] Non-uniform scale breaks normals!
> Squash a sphere flat along Y (`scale = (1, 0.2, 1)`). If you transform a tilted $45^\circ$ normal $(1, 1, 0)$ by `M`, it flattens to $(1, 0.2, 0)$—pointing nearly *along* the surface instead of **perpendicular** to it!

For any tangent vector $t$ and normal $n$, orthogonality requires $n^\top t = 0$. After transforming $t' = Mt$, we need $(n')^\top (Mt) = 0$. Setting **$n' = (M^{-1})^\top n$** guarantees:

$$(n')^\top t' = n^\top M^{-1} M t = n^\top t = 0$$

So always pass the **normal matrix** `transpose(inverse(mat3(M)))` to shaders (and re-normalise!). *(For pure rotation + uniform scale, $M_{3\times 3}$ is orthogonal, so $(M^{-1})^\top = M$ and the shortcut works!)*

> [!pause] Check your understanding
> A model lies at local origin `(0, 0, 0)`. You want to spin it $90^\circ$ around its own Y-axis and *then* move it to `(10, 0, 0)`. In column-vector notation (`M * v`), which matrix product is correct: `R * T` or `T * R`?
>
> <details class="answer">
> <summary>Show answer</summary>
> **`T * R`**! With column vectors on the right, `(T * R) * v = T * (R * v)`—so `R` acts on `v` first (spinning in place at the origin), and `T` translates it to `(10, 0, 0)` second!
> </details>
