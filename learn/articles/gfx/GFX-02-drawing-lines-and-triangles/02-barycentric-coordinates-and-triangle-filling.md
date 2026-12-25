---
id: GFX-02.02
title: "Barycentric coordinates and triangle filling"
level: L3
hard: false
prereqs: ["GFX-02.01"]
cues: ["edge function", "barycentric coordinates", "triangle rasterisation", "top-left fill rule", "winding order", "backface culling", "Pineda algorithm", "signed area"]
---

> [!story] Why GPUs love triangles above all else
> Why aren't 3D worlds built out of pentagons, quads, or curves? Because a **triangle** is guaranteed to be **planar** (any 3 points lie on one flat plane), **convex** (no weird notches), and has **unique linear interpolation** across its interior. Master filling *one* triangle fast, and you can draw an entire photorealistic city!

### The 2D edge function (Pineda, 1988)

Given directed edge from $A = (a_x, a_y)$ to $B = (b_x, b_y)$ and test pixel centre $P = (p_x, p_y)$, define the **edge function** (simply the 2D cross product $(P - A) \times (B - A)$):

$$E(A, B, P) = (p_x - a_x)(b_y - a_y) - (p_y - a_y)(b_x - a_x)$$

*(Note: sign flips depending on whether $Y$ points up or down! With **Y-down** screen coords, check consistent sign across all three edges `AB`, `BC`, `CA`.)*

Geometrically, $E(A, B, P)$ equals **twice the signed area** of triangle $\triangle ABP$! It is positive on one side of the infinite line $AB$, negative on the other, and `0` exactly on the line.

A point $P$ lies inside triangle $\triangle ABC$ (wound consistently) **if and only if all three edge tests share the same sign** ($\ge 0$)!

### Barycentric coordinates $(\alpha, \beta, \gamma)$ for free!

Divide each sub-triangle's signed area by the **total** triangle signed area $A_{\text{total}} = E(A, B, C)$:

$$\alpha = \frac{E(B, C, P)}{A_{\text{total}}}, \qquad \beta = \frac{E(C, A, P)}{A_{\text{total}}}, \qquad \gamma = \frac{E(A, B, P)}{A_{\text{total}}} = 1 - \alpha - \beta$$

Notice the beauty of barycentrics:
- Inside triangle $\iff \alpha \ge 0,\; \beta \ge 0,\; \gamma \ge 0$ (and always $\alpha + \beta + \gamma = 1$!).
- Exact position recovery: $P = \alpha A + \beta B + \gamma C$.
- **Linear interpolation** of *any* vertex attribute (colour, normal, depth): $f(P) = \alpha f_A + \beta f_B + \gamma f_C$!
- **Massively parallel:** Every pixel inside the triangle's **bounding box** $[\min x, \max x] \times [\min y, \max y]$ is tested independently—perfect for GPU SIMD warps and **hierarchical $8\times 8$ tile rejection**!
- **Incremental:** Stepping `x += 1` simply adds constant `Δy` to each edge function; stepping `y += 1` adds constant `-Δx`!

### Winding order, backface culling, and the top-left rule

- **Backface culling:** For any closed 3D mesh (like a solid sphere or building), triangles wound **clockwise** (negative signed area, facing *away* from the camera) sit behind the solid front shell—discard them instantly, skipping **~50% of all triangles** for free!
- **Top-left fill rule (watertight meshes!):** When two adjacent triangles share an edge and a pixel centre lands *exactly* on that edge ($E = 0$), drawing **both** creates double-blending/overdraw; drawing **neither** leaves a sparkling 1-pixel pinhole!
  - Rule: a pixel on an edge ($E = 0$) is owned **only if** the edge is a **top edge** (horizontal, going left-to-right for CCW Y-up / exact edge vector convention) or a **left edge** (going down on the left side). Every shared edge is a top/left edge of *exactly one* triangle—**zero cracks, zero double-draws**!

```python
def edge(ax, ay, bx, by, px, py):
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax)

def rasterise_triangle(buf, v0, v1, v2, c0, c1, c2):
    minx = max(0, int(min(v0[0], v1[0], v2[0])))
    maxx = min(buf.w - 1, int(max(v0[0], v1[0], v2[0])))
    miny = max(0, int(min(v0[1], v1[1], v2[1])))
    maxy = min(buf.h - 1, int(max(v0[1], v1[1], v2[1])))
    area = edge(v0[0], v0[1], v1[0], v1[1], v2[0], v2[1])
    if area <= 0:
        return  # backface / degenerate
    for y in range(miny, maxy + 1):
        for x in range(minx, maxx + 1):
            px, py = x + 0.5, y + 0.5   # sample at pixel CENTRE!
            w0 = edge(v1[0], v1[1], v2[0], v2[1], px, py)
            w1 = edge(v2[0], v2[1], v0[0], v0[1], px, py)
            w2 = edge(v0[0], v0[1], v1[0], v1[1], px, py)
            if w0 >= 0 and w1 >= 0 and w2 >= 0:
                a, b, g = w0 / area, w1 / area, w2 / area
                buf.set(x, y, a * c0 + b * c1 + g * c2)
```

> [!pause] Check your understanding
> If a point `P` sits exactly halfway along the edge connecting vertices `A` and `B` of triangle `ABC`, what are its barycentric coordinates `(\alpha, \beta, \gamma)`?
>
> <details class="answer">
> <summary>Show answer</summary>
> **`(0.5, 0.5, 0.0)`**! It sits opposite vertex `C` ($\gamma = 0$), splitting `A` and `B` equally.
> </details>
