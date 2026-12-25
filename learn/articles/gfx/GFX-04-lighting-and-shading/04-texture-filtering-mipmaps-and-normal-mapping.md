---
id: GFX-04.04
title: "Texture filtering, mipmaps and normal mapping"
level: L5
hard: false
prereqs: ["GFX-04.02", "GFX-01.04"]
cues: ["mipmaps", "trilinear filtering", "anisotropic filtering", "UV wrapping", "normal mapping", "tangent space", "TBN matrix", "bump mapping", "parallax occlusion"]
---

> [!story] Turning a distant checkerboard highway into smooth calm grey
> Stand on a textured brick road running toward the horizon. One distant pixel on your monitor covers **fifty bricks** at once! Fetching a single random texel produces violent sparkling TV static as you walk. **Mipmaps** pre-blur a pyramid of half-size textures so the GPU looks up the exact averaged colour of those fifty bricks in **O(1) time**!

### Mipmaps, trilinear, and anisotropic filtering

A **mip chain** precomputes repeatedly halved versions of a texture (`1024×1024`, `512×512`, `256×256`, ..., `1×1`). Total extra VRAM is remarkably tiny—a geometric series:

$$\frac{1}{4} + \frac{1}{16} + \frac{1}{64} + \dots = \mathbf{\frac{1}{3} \approx +33.3\%}$$

*(Generate colour mipmaps in **linear light**—[[GFX-01.02]]—otherwise distant trees turn dark!)*

| filter mode | samples | quality & speed |
|---|---|---|
| **Bilinear (single mip)** | 4 | smooth, visible seam where mip levels jump |
| **Trilinear** | 8 (2 adjacent mips) | seamless mip blending, **blurry** at steep grazing angles! |
| **Anisotropic (4×–16×)** | up to 16 along screen footprint | razor-sharp distant roads & floors at grazing angles! |

Why does trilinear blur roads? A screen pixel on a shallow road stretches into a **long skinny trapezoid** in UV space (say 2 texels wide × 32 texels long). Trilinear picks the `32×32` mip level—blurring sideways **16× too much**! Anisotropic filtering takes several taps along the *long* axis using the smaller mip level!

### Normal mapping: 10 million details on 2 triangles

Instead of modelling every brick crevice and leather stitch with millions of triangles, **bake** the fine surface orientation vectors into a RGB **normal map** (stored strictly in **linear** space—never sRGB!).

Each texel stores a unit normal $(\hat{n}_x, \hat{n}_y, \hat{n}_z) \in [-1, 1]^3$ packed into `[0, 1]` bytes via:

$$c = \frac{\hat{n} + 1}{2} \quad \iff \quad \hat{n} = \text{normalize}(2 c - 1)$$

That's why normal maps look unmistakably **lavender-blue**: a flat surface normal pointing straight out `(0, 0, +1)` packs to **`(0.5, 0.5, 1.0)`** = `#8080FF`!

**Why Tangent Space?** Storing normals in *world* space breaks the moment a character bends an arm or rotates a rock! **Tangent space** expresses every perturbed normal relative to the triangle's own local frame:
- **`T` (Tangent):** points along increasing `+u` texture direction,
- **`B` (Bitangent):** points along increasing `+v` direction ($B = N \times T$),
- **`N` (Normal):** geometric interpolated vertex normal.

Inside the fragment shader, unpack `n_ts = normalize(2.0 * sample(normalMap, uv) - 1.0)` and rotate it into world space via the **$3\times 3$ TBN matrix** `[T, B, N]`:

```pseudo
n_world = normalize(TBN * n_ts)    // Gram-Schmidt orthogonalise T against N!
```

*(Limit of normal mapping: it alters **lighting** inside the surface brilliantly, yet the **silhouette outline** stays flat! **Parallax occlusion mapping** or **displacement mapping / nanite micropolygons** go further when silhouettes matter.)*

> [!pause] Check your understanding
> Why does an ordinary unmodified brick normal map look predominantly **light blue-purple** (`#8080FF`)?
>
> <details class="answer">
> <summary>Show answer</summary>
> Most pixels point roughly straight out along the tangent-space `+Z` normal `(0, 0, +1)`. Remapping `[-1, 1]` to `[0, 1]` via `0.5 * n + 0.5` maps `(0, 0, 1)` directly to `(0.5, 0.5, 1.0)` = RGB `(128, 128, 255)` = **lavender-blue**!
> </details>
