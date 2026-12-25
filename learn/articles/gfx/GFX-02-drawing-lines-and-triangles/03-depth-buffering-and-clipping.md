---
id: GFX-02.03
title: "Depth buffering and clipping"
level: L4
hard: false
prereqs: ["GFX-02.02"]
cues: ["z-buffer", "depth buffer", "Painter's algorithm", "z-fighting", "reversed-Z", "early-Z", "clipping", "Sutherland-Hodgman", "homogeneous clip space", "transparency sorting"]
---

> [!story] Three triangles in an impossible loop
> Imagine laying three long playing cards on a table so Card A lies *over* Card B, B lies *over* C, and C slips *over* A! No matter how you sort them back-to-front (**Painter's Algorithm**), one overlap always renders backwards. Solving visibility **per pixel** instead of per triangle dissolves the paradox completely!

### The z-buffer (depth buffer) — Catmull, 1974

Alongside the colour buffer (`RGBA`), allocate a matching 2D **depth buffer** `depth[W][H]` (usually `24-bit int` or `32-bit float`). Clear every pixel to `far` (`1.0`, or `0.0` in reversed-Z) at the start of every frame.

Whenever rasterising a fragment at `(x, y)` with interpolated depth `z`:

```pseudo
if z < depth[x, y]:         // closer than anything drawn here so far!
    depth[x, y] = z
    colour[x, y] = shade(fragment)
```

Draw **opaque** triangles in *any arbitrary order*—even mutually intersecting meshes render cleanly! *(Hardware optimisations like **Early-Z / Hi-Z** reject occluded fragments **before** running expensive pixel shaders, and drawing roughly front-to-back maximises those savings!)*

> [!watch] Transparent objects break plain z-buffering!
> Suppose you draw a near pane of blue glass *first*: it writes its close `z` to the depth buffer. Then the solid red wall *behind* it fails the depth test and disappears! **Rule:** Draw all **opaque** objects first (z-write ON), then **sort translucent objects back-to-front** and draw them with **depth-test ON, depth-write OFF**!

### Depth precision, z-fighting, and reversed-Z

Perspective projection maps camera-space depth non-linearly:

$$z_{\text{ndc}} \propto \frac{1}{z_{\text{view}}}$$

With standard OpenGL mapping (`near -> 0`, `far -> 1`), **90%+ of all depth precision packs into the first few percent** right in front of the `near` plane—while distant walls share nearly identical depth values and flicker violently (**z-fighting**)!

**Two rock-solid fixes:**
1. **Push `near` plane out** as far as possible! Moving `near` from `0.001` to `0.1` boosts distant precision by **100×**!
2. **Reversed-Z (modern standard in AAA engines!):** Map `near -> 1.0` and `far -> 0.0` using a **`float32` depth buffer**! IEEE 754 floats naturally pack huge exponent precision *near `0.0`*—cancelling the $1/z$ non-linearity and giving nearly **uniform depth precision across kilometres**!

### Frustum clipping in 4D homogeneous clip space

Before dividing a projected vertex $(x, y, z, w)$ by $w$ to land in Normalized Device Coordinates (NDC), any triangle crossing *behind* the camera has vertices with $w \le 0$! Dividing by negative $w$ flips those points upside-down across infinity, turning the triangle inside-out!

**Solution:** Clip polygons against the 6 view-frustum planes **directly in 4D clip space** *before* the perspective divide:
- Left/Right: $-w \le x \le w$
- Bottom/Top: $-w \le y \le w$
- Near/Far: $-w \le z \le w$ (OpenGL) or $0 \le z \le w$ (DirectX / Vulkan / Metal)

Using **Sutherland–Hodgman clipping**, march around a polygon's edges against one plane at a time (e.g. $z + w \ge 0$), keeping inside points and inserting linear intersection vertices where an edge crosses the plane—then **re-triangulate** the clipped convex polygon into a triangle fan! *(Hardware often only truly clips the `near` plane and uses a huge **guard band** for left/right/top/bottom!)*

> [!pause] Check your understanding
> A camera has `near = 0.01` and `far = 1000`. Why does simply raising `near` to `0.5` dramatically cut z-fighting at distance `z = 200`, even though `far` didn't change at all?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because perspective depth spacing scales roughly like $\frac{\Delta z}{z^2} \cdot \text{near}$! Raising `near` by **50×** widens the separation between distant depth values by almost **50×**, giving distant surfaces far more distinct depth codes!
> </details>
