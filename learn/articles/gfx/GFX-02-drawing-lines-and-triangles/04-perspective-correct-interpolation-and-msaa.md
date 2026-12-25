---
id: GFX-02.04
title: "Perspective-correct interpolation and MSAA"
level: L4
hard: false
prereqs: ["GFX-02.02", "GFX-02.03"]
cues: ["perspective-correct interpolation", "affine texture warping", "PS1 texture warping", "1/w interpolation", "MSAA", "SSAA", "FXAA", "TAA", "coverage mask", "centroid sampling"]
---

> [!story] Why PlayStation 1 walls swam and warped
> Remember classic PS1 games where floor tiles and brick walls visibly bent diagonally and wiggled whenever the camera turned? That iconic glitch happened because PS1 hardware interpolated texture coordinates **linearly in 2D screen space** instead of correcting for 3D depth!

### Why linear screen-space interpolation breaks

In 3D, a slanted triangle's equal-sized stripes appear **tightly compressed far away** and **wide up close** (foreshortening). Screen-space barycentric weights $(\alpha, \beta, \gamma)$ advance linearly across pixels, so they put UV `0.5` at the *screen midpoint* instead of the *3D midpoint*!

**The exact perspective-correct theorem:**
While attribute $A$ (like texture coordinate $u, v$, colour, or normal) is *not* affine in screen space, both **$\frac{A}{w}$** and **$\frac{1}{w}$** *ARE* strictly affine in screen space (where $w$ is the vertex's clip-space $w = -z_{\text{view}}$)!

Therefore, to interpolate **any** attribute $A$ cleanly across a 3D triangle:
1. At each vertex $i \in \{0, 1, 2\}$, precompute $A_i / w_i$ and $1 / w_i$.
2. Linearly interpolate those using screen-space barycentrics $(\alpha, \beta, \gamma)$:
   $$\left(\frac{A}{w}\right)_P = \alpha \frac{A_0}{w_0} + \beta \frac{A_1}{w_1} + \gamma \frac{A_2}{w_2}, \qquad \left(\frac{1}{w}\right)_P = \alpha \frac{1}{w_0} + \beta \frac{1}{w_1} + \gamma \frac{1}{w_2}$$
3. Divide at the pixel to recover the exact 3D value (and `w_P = 1 / (1/w)_P`!):
   $$A_P = \frac{\alpha (A_0 / w_0) + \beta (A_1 / w_1) + \gamma (A_2 / w_2)}{\alpha (1 / w_0) + \beta (1 / w_1) + \gamma (1 / w_2)}$$

*(Notice the classic shortcut for **screen-space depth** $z_{\text{ndc}}$: it is already affine in screen space, so no extra $w$-divide is needed for the z-buffer!)*

### Anti-aliasing the rasteriser: SSAA vs MSAA vs FXAA vs TAA

Testing only a single sample at the centre of each pixel produces jagged **stair-step geometry edges** ([[GFX-01.04]]). Four classic fixes trade speed against sharpness:

| technique | how it works | catches geometry edges? | catches shader/specular shimmer? | cost |
|---|---|---|---|---|
| **SSAA** (Supersampling) | render at $4\times$ resolution, downsample | Yes | Yes | **4× shading** (very expensive) |
| **MSAA** (Multisampling, 4×/8×) | depth/coverage at 4 sub-pixel samples; run fragment shader **once per pixel!** | Yes (crisp!) | No | moderate (high VRAM/bandwidth) |
| **FXAA / SMAA** (post-process) | detect high-contrast edges in final image and blur along them | mostly | No | very cheap (~0.5 ms), slightly soft |
| **TAA** (Temporal AA) | jitter camera sub-pixel each frame & blend history via motion vectors | Yes | Yes! | cheap, risk of **ghosting** on fast motion |

> [!why] Why MSAA works so brilliantly on triangles
> On a diagonal triangle edge passing through a pixel, `4× MSAA` checks all **4 sub-pixel sample positions** (using a **rotated grid** pattern—never aligned to horizontal/vertical axes!). If 3 of 4 samples land inside the triangle, the GPU runs the expensive lighting shader **just once** at the pixel centre, stores that colour into the 3 covered slots, and averages all 4 slots during **resolve** (`75% triangle + 25% background`)! *(Use `centroid` attribute interpolation so a pixel centre slightly *outside* the triangle doesn't extrapolate UVs off a texture atlas!)*

*(And note: **MSAA resolve must happen in linear light**—[[GFX-01.02]]—otherwise bright HDR highlights overwhelm dark neighbours or edges look jagged!)*

> [!pause] Check your understanding
> Two vertices of a 3D line segment have depth `w0 = 1` (close, `u0 = 0`) and `w1 = 4` (far, `u1 = 1`). At the exact **screen midpoint** ($\alpha = 0.5, \beta = 0.5$), what is the **perspective-correct** texture coordinate `u` (versus naive `0.5`)?
>
> <details class="answer">
> <summary>Show answer</summary>
> Numerator: $0.5(0/1) + 0.5(1/4) = 0.125$. Denominator: $0.5(1/1) + 0.5(1/4) = 0.625$. Divide: $u = \frac{0.125}{0.625} = \mathbf{0.20}$! The screen midpoint sits much closer to the near vertex (`u=0`) in 3D space—naive `0.5` is wildly wrong!
> </details>
