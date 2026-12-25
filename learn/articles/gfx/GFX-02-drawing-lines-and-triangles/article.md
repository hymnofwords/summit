## The 60-second version

**Rasterisation** turns geometric primitives (lines, triangles) into discrete pixel fragments at blazing speed. **Bresenham's algorithm** draws crisp lines and circles using **pure integer addition**—no floating-point division or rounding per pixel ([[GFX-02.01]]).

GPUs build *everything* from **triangles** (always flat, always convex, always 3 points!). Using 2D cross-product **edge functions**, GPUs test pixels inside a triangle's bounding box in parallel, obtaining **barycentric coordinates $(\alpha, \beta, \gamma)$** for free—and apply the **top-left fill rule** so shared edges never double-draw or leak pinholes ([[GFX-02.02]]).

Visibility across overlapping 3D triangles is solved per-pixel with a **z-buffer (depth buffer)**—after **clipping** triangles against the camera frustum in 4D homogeneous clip space ([[GFX-02.03]]). Finally, attributes like UV textures warp wrongly under linear screen-space interpolation unless divided by clip-space **$w$** (**perspective-correct interpolation**), and **MSAA** smooths jagged edges by multisampling coverage inside each pixel ([[GFX-02.04]]).

## Use this when

**Writing a software rasteriser** to truly understand how GPUs turn vertices into pixels ([[GFX-02.01]]–[[GFX-02.04]]).

**Debugging warped/swimming textures** on large angled quads (missing $1/w$ perspective correction!) ([[GFX-02.04]]).

**Fixing z-fighting shimmer** between coplanar walls/decals (finite depth precision, reversed-Z!) ([[GFX-02.03]]).

**Understanding GPU pipeline stages** (clipping, culling, early-Z, MSAA vs FXAA/TAA).

**Not this topic:** computing curved shadows, reflections, and global illumination naturally belongs to **ray tracing** ([[GFX-05]]).

### Who owns the diagonal?

Split a square into two triangles along a diagonal. Suppose a pixel's sample point sits exactly on that line. What happens if both triangles exclude points on their edges?

A thin crack can appear. Including the edge twice can also cause trouble when blending translucent colours. A consistent rule gives a shared boundary to just one triangle. For example, a rasteriser can include top and left edges while excluding their opposite partners. The neighbours then agree without talking to each other.

## When you're stuck on a problem like this

1. **Always check triangle winding order!** Consistently CCW (counter-clockwise) triangles give positive signed areas; CW backfaces can be culled immediately, cutting work in half! ([[GFX-02.02]]).
2. **Double-check near/far plane ratio for depth buffers.** Set `near` as large as safely possible (e.g. `0.1`, never `0.0001`!) and consider **reversed-Z** (`near -> 1.0, far -> 0.0` in float32) for rock-solid precision across kilometres! ([[GFX-02.03]]).
3. **Never interpolate UVs directly in screen space**—interpolate `u/w, v/w, 1/w`, then divide at the pixel! ([[GFX-02.04]]).
4. **Apply the top-left tie-breaking rule** when a pixel centre lands squarely on a shared triangle edge ([[GFX-02.02]]).

### Three classic pitfalls

**Using Painter's Algorithm (sorting triangles back-to-front) for 3D games.** Three cyclically overlapping triangles have *no* valid back-to-front order—always use a **z-buffer** for opaque geometry (sort *only* transparent glass!).

**Forgetting transparent objects must NOT write to the depth buffer** (they still *test* against it!).

**Confusing perspective divide clipping order.** Clipping against `z_near` *after* dividing by $w$ flips vertices behind the camera to giant positive coordinates—always clip in **4D clip space** *before* dividing by $w$!

## Cheat card

| technique | core formula / idea |
|---|---|
| Bresenham error update | integer decision `d`; if `d >= 0`: step minor axis, `d -= 2dx`; always `d += 2dy` |
| Edge function | $E(a, b, p) = (p_x - a_x)(b_y - a_y) - (p_y - a_y)(b_x - a_x)$ |
| Barycentrics | $\alpha = \frac{E(b, c, p)}{E(b, c, a)}$, $\;\beta = \frac{E(c, a, p)}{E(c, a, b)}$, $\;\gamma = 1 - \alpha - \beta$ |
| Z-buffer test | draw fragment iff `z < depth[x, y]` (or `>` for reversed-Z) |
| Clip-space frustum | $-w \le x, y, z \le w$ (OpenGL) or $0 \le z \le w$ (DirectX/Vulkan/Metal) |
| Perspective-correct attr | $A = \frac{\alpha (A_0 / w_0) + \beta (A_1 / w_1) + \gamma (A_2 / w_2)}{\alpha (1 / w_0) + \beta (1 / w_1) + \gamma (1 / w_2)}$ |

**Check you have it.** You should be able to step Bresenham's line algorithm by hand from `(0, 0)` to `(5, 2)`, compute barycentric weights of a point inside a triangle, explain why 4D clipping precedes the $w$-divide, and explain why `u/w` fixes warped quad textures.
