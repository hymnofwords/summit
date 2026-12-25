---
id: GFX-04.01
title: "Surface normals and shading frequencies"
level: L5
hard: false
prereqs: ["GFX-03.01"]
cues: ["surface normal", "vertex normal", "flat shading", "Gouraud shading", "Phong shading", "shading frequency", "interpolating normals", "hard edge vs smooth edge"]
---

> [!story] Making a 64-triangle sphere look like polished marble
> A low-poly sphere looks chunky and faceted because each flat triangle tilts at a different angle. Simply averaging vertex normals and interpolating them **smoothly across every pixel** tricks the human eye into seeing a seamless curved marble ball—even though the silhouette edges are still jagged polygons!

![Phong and Blinn-Phong surface vectors N, L, V, R, and H on a tangent plane](img/overview.svg)

### Computing face normals and smooth vertex normals

- **Face normal** of CCW triangle $(A, B, C)$:
  $$\hat{n}_{\text{face}} = \text{normalize}\bigl((B - A) \times (C - A)\bigr)$$
  (Ensure vertex winding order is consistent—flipping two indices reverses the normal inside-out!)
- **Smooth vertex normal:** At a shared vertex $v$, sum (or area-weight / angle-weight!) the face normals of every incident triangle and normalise.

### The vertex-splitting pitfall on hard edges

On a GPU, every vertex index selects a complete tuple `(position, normal, uv)`. You cannot attach three different normals to a single shared index. Consider a simple cube:

- Geometrically, a cube has **8 corners** and 12 triangles.
- For crisp flat shading, each corner belongs to three mutually perpendicular faces (for example `+X`, `+Y`, and `+Z`). If you reuse only 8 vertices and average their normals, every corner normal tilts diagonally as $\frac{1}{\sqrt{3}}(\pm 1, \pm 1, \pm 1)$—turning a rigid box into a puffy pillow!
- To preserve hard **creases**, you must **duplicate (split) the vertex** at each crease so the cube stores **24 vertices** (8 corners × 3 perpendicular normals), keeping each face crisp. Conversely, blindly splitting every triangle on a curved mesh destroys smooth interpolation and ruins index-buffer vertex-cache reuse, tripling vertex-shader invocations.

### Transforming normals with the normal matrix

Positions and tangent vectors transform correctly by a model matrix $M$, but **normals do not** whenever $M$ includes non-uniform scaling or shear. Suppose a tangent vector $\mathbf{t}$ and unit normal $\hat{n}$ start perpendicular ($\hat{n}^\top \mathbf{t} = 0$). After applying $M$, we need a transformed normal $\mathbf{n}' = G\hat{n}$ that stays perpendicular to $\mathbf{t}' = M\mathbf{t}$:

$$(G\hat{n})^\top (M\mathbf{t}) = \hat{n}^\top (G^\top M)\mathbf{t} = 0 \implies G^\top M = I \implies G = (M^{-1})^\top$$

Here $G = (M_{3\times 3}^{-1})^\top$ is the **normal matrix** (for pure rotations or uniform scales, $G$ collapses to a scalar multiple of $M_{3\times 3}$, so naive multiplication works only in that special case).

**Worked example:** Take tangent $\mathbf{t} = (1, 1, 0)^\top$ and normal $\mathbf{n} = \frac{1}{\sqrt{2}}(-1, 1, 0)^\top$ ($\mathbf{n}^\top \mathbf{t} = 0$). Apply non-uniform scale $M = \operatorname{diag}(2, 0.5, 1)$, flattening the surface vertically and stretching it horizontally:

- Transformed tangent: $\mathbf{t}' = M\mathbf{t} = (2, 0.5, 0)^\top$.
- **Wrong** (naive $M\mathbf{n}$): $M\mathbf{n} = \frac{1}{\sqrt{2}}(-2, 0.5, 0)^\top$. Dot product: $(M\mathbf{n})^\top \mathbf{t}' = \frac{1}{\sqrt{2}}(-4 + 0.25) = -\frac{3.75}{\sqrt{2}} \neq 0$ — the normal leans visibly sideways!
- **Right** (normal matrix $G = (M^{-1})^\top = \operatorname{diag}(0.5, 2, 1)$): $G\mathbf{n} = \frac{1}{\sqrt{2}}(-0.5, 2, 0)^\top$. Dot product: $(G\mathbf{n})^\top \mathbf{t}' = \frac{1}{\sqrt{2}}(-1 + 1) = 0$ — exact perpendicularity! After re-normalising, $\hat{n}' = \frac{1}{\sqrt{4.25}}(-0.5, 2, 0)^\top \approx (-0.243, 0.970, 0)^\top$.

### Three shading frequencies

| method | where lighting runs | normal source | visual result |
|---|---|---|---|
| **Flat shading** | once per **triangle** | face normal | crisp faceted crystal / low-poly art style |
| **Gouraud shading** | once per **vertex**, then **lerp final colour** | vertex normal | cheap, yet completely misses sharp specular highlights sitting *inside* a big triangle! |
| **Phong shading** | once per **pixel (fragment)** | **interpolated vertex normal** (re-normalised!) | crisp smooth highlights & curved appearance — modern GPU standard! |

### Barycentric normal interpolation inside a triangle

During rasterisation, each pixel inside triangle $(A, B, C)$ receives barycentric weights $(\alpha, \beta, \gamma)$ with $\alpha, \beta, \gamma \ge 0$ and $\alpha + \beta + \gamma = 1$. The rasteriser interpolates the three unit vertex normals linearly:

$$\mathbf{n}_p = \alpha \hat{n}_A + \beta \hat{n}_B + \gamma \hat{n}_C, \qquad \hat{n}_p = \frac{\mathbf{n}_p}{\|\mathbf{n}_p\|}$$

> [!watch] Always `normalize(N)` inside the fragment shader!
> Even when all three vertex normals have exact unit length `1.0`, their convex combination lies on the flat triangle **inside** the unit sphere, so $\|\mathbf{n}_p\| < 1$. For instance, if three orthogonal normals $\hat{n}_A = (1,0,0)$, $\hat{n}_B = (0,1,0)$, and $\hat{n}_C = (0,0,1)$ are interpolated at the triangle centroid ($\alpha = \beta = \gamma = \tfrac{1}{3}$), the un-normalised vector $\mathbf{n}_p = (\tfrac{1}{3}, \tfrac{1}{3}, \tfrac{1}{3})$ has length $\|\mathbf{n}_p\| = \tfrac{\sqrt{3}}{3} \approx 0.577$—dimming diffuse lighting by 42% and shrinking specular terms dramatically!

*(Also note the naming trap: **Phong shading** means *per-pixel normal interpolation*. You can evaluate Blinn–Phong or full Cook–Torrance PBR using Phong shading!)*

> [!pause] Check your understanding
> Why does **Gouraud shading** fail badly on a large flat floor lit by a tight spotlight aimed squarely at the *middle* of a triangle?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because Gouraud only evaluates the lighting equation at the three **distant corners** (where spotlight intensity is nearly zero!) and interpolates black across the interior—completely erasing the bright spotlight sitting in the middle of the triangle! Per-pixel Phong shading catches it cleanly.
> </details>
