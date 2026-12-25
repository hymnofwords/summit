---
id: GFX-05.01
title: "Ray casting and primitive intersections"
level: L5
hard: false
prereqs: ["GFX-03.03", "GEO-01"]
cues: ["ray casting", "Whitted ray tracing", "ray-sphere intersection", "Möller-Trumbore", "ray-triangle intersection", "slab method", "ray-AABB intersection", "shadow acne", "Snell law refraction"]
---

> [!story] Turning the camera inside out
> In the real world, a light bulb fires trillions of photons—99.9999% never enter your eye. **Ray tracing** flips time backwards: shoot rays *out* of the camera through each pixel, find the first surface hit, and trace shadow, reflection, and refraction rays toward the lights!

![Ray tracing diagram tracing a primary ray from camera through a pixel to shadow and reflection rays](img/overview.svg)

### Rays and camera ray generation

A ray is a half-line parameterised by distance $t > 0$:

$$\mathbf{r}(t) = \mathbf{o} + t\mathbf{d}$$

Generate one ray per pixel `(x, y)` from the camera origin `o = eye` through pixel `(x + u, y + v)` (random sub-pixel jitter `(u, v) ∈ [0, 1]^2` gives free anti-aliasing!) on a virtual image plane spanning the camera's orthonormal basis $(\hat{r}, \hat{u}, \hat{f})$ ([[GFX-03.03]]).

### 1. Ray–sphere intersection

A sphere centred at $\mathbf{c}$ with radius $R$ satisfies $\|\mathbf{p} - \mathbf{c}\|^2 = R^2$. Plugging in $\mathbf{p} = \mathbf{o} + t\mathbf{d}$ yields a clean quadratic equation in $t$ (let $\mathbf{oc} = \mathbf{o} - \mathbf{c}$ and **half-$b$** $h = \mathbf{oc} \cdot \mathbf{d}$):

$$a = \mathbf{d}\cdot\mathbf{d}, \qquad h = \mathbf{oc}\cdot\mathbf{d}, \qquad c = \mathbf{oc}\cdot\mathbf{oc} - R^2$$

- Discriminant $\Delta = h^2 - ac$: if $\Delta < 0$, **miss**!
- Otherwise roots are $t = \frac{-h \pm \sqrt{\Delta}}{a}$. Take the **smallest root inside $[t_{\min}, t_{\max}]$**!
- Unit outward normal at hit point $\mathbf{p}$: $\hat{n} = (\mathbf{p} - \mathbf{c}) / R$.

### 2. Ray–triangle intersection: Möller–Trumbore (1997)

Instead of intersecting the triangle's plane first and then running a separate 2D inside-triangle test, **Möller–Trumbore** solves for hit distance $t$ and barycentric coordinates $(u, v)$ in **one linear 3×3 system**:

$$\mathbf{o} + t\mathbf{d} = (1 - u - v)\mathbf{v}_0 + u\mathbf{v}_1 + v\mathbf{v}_2 \;\iff\; \begin{pmatrix} -\mathbf{d} & \mathbf{e}_1 & \mathbf{e}_2 \end{pmatrix} \begin{pmatrix} t \\ u \\ v \end{pmatrix} = \mathbf{o} - \mathbf{v}_0$$

where $\mathbf{e}_1 = \mathbf{v}_1 - \mathbf{v}_0$ and $\mathbf{e}_2 = \mathbf{v}_2 - \mathbf{v}_0$. Solving directly with **Cramer's rule** (sharing cross products!) yields the fastest standard triangle test:

```python
def moller_trumbore(o, d, v0, v1, v2, eps=1e-7):
    e1 = v1 - v0
    e2 = v2 - v0
    pvec = cross(d, e2)
    det = dot(e1, pvec)
    if abs(det) < eps:           # ray parallel to triangle
        return None
    inv_det = 1.0 / det
    tvec = o - v0
    u = dot(tvec, pvec) * inv_det
    if u < 0.0 or u > 1.0:
        return None
    qvec = cross(tvec, e1)
    v = dot(d, qvec) * inv_det
    if v < 0.0 or u + v > 1.0:
        return None
    t = dot(e2, qvec) * inv_det
    return (t, u, v) if t > eps else None
```

*(Bonus: $(1 - u - v, u, v)$ immediately interpolate vertex normals and UVs!)*

### 3. Ray–AABB intersection (the slab method)

An axis-aligned bounding box (AABB) is the intersection of 3 pairs of parallel planes ("slabs") along X, Y, Z. For each axis $i \in \{x, y, z\}$, compute entry/exit $t$-intervals using precomputed **`inv_d = 1.0 / d`** (avoiding slow division inside inner loops!):

$$t_0 = \frac{b_{\min,i} - o_i}{d_i}, \qquad t_1 = \frac{b_{\max,i} - o_i}{d_i}$$

Swap `(t0, t1)` if `inv_d < 0`, then intersect the 3 intervals: `t_enter = max(t_enter, t0)`, `t_exit = min(t_exit, t1)`. The ray hits the box **iff `t_enter <= t_exit` and `t_exit >= t_min` and `t_enter <= t_max`**!

> [!watch] Stop shadow acne with `t_min = 1e-4`
> When spawning a shadow or bounce ray from hit point `p`, floating-point rounding often places `p` slightly *inside* the triangle it just struck, so `t ≈ 1e-8` hits **itself**! Always set **`t_min = 1e-4`** (or offset origin along the geometric normal by `ε * n`).

*(Whitted ray tracing recursively spawns **shadow rays**, mirror **reflection rays** $\mathbf{r} = \mathbf{d} - 2(\mathbf{d}\cdot\hat{n})\hat{n}$, and glass **refraction rays** via **Snell's law** $\eta_1 \sin\theta_1 = \eta_2 \sin\theta_2$—handling **total internal reflection** when $\sin\theta_2 > 1$!)*

> [!pause] Check your understanding
> In Möller–Trumbore, if we get `u = 0.6` and `v = 0.5`, should we continue computing `t`?
>
> <details class="answer">
> <summary>Show answer</summary>
> **No—early exit immediately!** Because `u + v = 1.1 > 1.0`, the ray pierces the triangle's infinite plane strictly *outside* the triangle! Skipping `t` saves work on misses.
> </details>
