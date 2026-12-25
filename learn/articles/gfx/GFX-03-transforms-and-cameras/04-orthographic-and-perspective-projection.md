---
id: GFX-03.04
title: "Orthographic and perspective projection"
level: L5
hard: false
prereqs: ["GFX-03.03"]
cues: ["orthographic projection", "perspective projection", "view frustum", "NDC", "normalized device coordinates", "perspective divide", "field of view", "aspect ratio", "OpenGL vs Vulkan NDC"]
---

> [!story] Squashing a pyramid into a unit cube
> A pinhole camera sees a **truncated pyramid** (a **view frustum**) expanding outward from the eye: distant trees appear tiny inside the far wall, while a nearby coffee cup fills the near wall. A **perspective projection matrix** mathematically stretches the wide far end down to match the narrow near end—turning the entire pyramid into a clean **cube (`[-1, 1]^3`)** ready for rasterisation!

### Orthographic projection (no foreshortening)

Used for CAD, blueprints, 2D games, isometric strategy, and directional sunlight **shadow maps**! It simply translates and scales an axis-aligned box `[l, r] × [b, t] × [-n, -f]` linearly into the canonical NDC cube (OpenGL convention: `x, y, z ∈ [-1, 1]`):

$$P_{\text{ortho}} = \begin{pmatrix} \frac{2}{r - l} & 0 & 0 & -\frac{r+l}{r-l} \\ 0 & \frac{2}{t - b} & 0 & -\frac{t+b}{t-b} \\ 0 & 0 & \frac{-2}{f - n} & -\frac{f+n}{f-n} \\ 0 & 0 & 0 & 1 \end{pmatrix}$$

Notice row 4 stays `(0, 0, 0, 1)`, so $w_{\text{clip}} = 1$ always—parallel lines stay strictly parallel, and distant objects keep exact true size!

### Perspective projection (the famous `-z` divide!)

By similar triangles, projecting a view-space point $(x, y, z)$ (with camera looking down `-Z`, so visible points have $z < 0$, near plane at $z = -n$, far plane at $z = -f$, $0 < n < f$) onto the projection plane $z = -n$ gives:

$$x' = \frac{n \cdot x}{-z}, \qquad y' = \frac{n \cdot y}{-z}$$

To sneak that division by **`-z`** into a linear 4×4 matrix multiply, put **`-1` at entry `(3, 2)`** (and `0` at `(3, 3)`) so the matrix writes **$w_{\text{clip}} = -z$**! Later, the hardware performs the **perspective divide** `(x/w, y/w, z/w)` automatically!

Given vertical field of view $\text{fov}_y$, aspect ratio $a = \text{width} / \text{height}$, and positive distances $n, f$ (let $t_{\text{fov}} = \tan(\text{fov}_y / 2)$):

$$P_{\text{persp}}^{\text{GL}} = \begin{pmatrix} \frac{1}{a \cdot t_{\text{fov}}} & 0 & 0 & 0 \\ 0 & \frac{1}{t_{\text{fov}}} & 0 & 0 \\ 0 & 0 & -\frac{f + n}{f - n} & -\frac{2fn}{f - n} \\ 0 & 0 & -1 & 0 \end{pmatrix}$$

**Verify the near and far planes!**
- Plug in view-space `z = -n`: $w = n$, $z_{\text{clip}} = \frac{n(f+n) - 2fn}{f-n} = \frac{-n(f-n)}{f-n} = -n$, so $z_{\text{ndc}} = \frac{-n}{n} = \mathbf{-1}$!
- Plug in view-space `z = -f`: $w = f$, $z_{\text{clip}} = \frac{f(f+n) - 2fn}{f-n} = \frac{f(f-n)}{f-n} = +f$, so $z_{\text{ndc}} = \frac{+f}{f} = \mathbf{+1}$!

### API conventions differ subtly (worth checking every time!)

| graphics API | NDC `z` range | NDC `Y` axis | clip test |
|---|---|---|---|
| **OpenGL / WebGL** | `[-1, +1]` | `+Y` up | $-w \le z \le w$ |
| **Direct3D / Metal** | `[0, +1]` | `+Y` up | $0 \le z \le w$ |
| **Vulkan** | `[0, +1]` | `+Y` **down** | $0 \le z \le w$ |

*(Remember for **Reversed-Z** with `[0, 1]` APIs: simply swap $n$ and $f$—mapping near $\to 1.0$ and far $\to 0.0$—for vastly better float32 depth precision!)*

### Viewport transform (NDC $\to$ pixel coordinates)

Finally, after clipping and dividing by $w$, map NDC `[-1, 1]` onto screen rectangle `(W, H)`:

$$x_{\text{px}} = \left(\frac{x_{\text{ndc}} + 1}{2}\right) W, \qquad y_{\text{px}} = \left(\frac{1 - y_{\text{ndc}}}{2}\right) H \quad (\text{if } Y \text{ down})$$

> [!pause] Check your understanding
> In a perspective projection matrix, if you double the vertical distance from a tree to the camera (`z` goes from `-10` to `-20`), what happens to its apparent height in pixels on screen?
>
> <details class="answer">
> <summary>Show answer</summary>
> It shrinks by exactly **half** ($1/2$)! Because $y_{\text{ndc}} = \frac{y}{t_{\text{fov}} \cdot (-z)}$, doubling `-z` halves $y_{\text{ndc}}$ (and halves pixel height).
> </details>
