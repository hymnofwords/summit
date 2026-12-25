---
id: GFX-03.03
title: "Camera space and lookAt transform"
level: L4
hard: false
prereqs: ["GFX-03.01"]
cues: ["view matrix", "camera space", "lookAt matrix", "orthonormal basis", "eye center up", "inverse rigid transform", "world to view", "right-handed coordinate system"]
---

> [!story] The camera never moves—the universe does!
> Real film cameras walk around a fixed movie set. In a 3D rasteriser, it's vastly simpler to pin the camera permanently at the **origin `(0, 0, 0)` looking straight down `-Z`** (with `+X` right and `+Y` up)—and slide and spin the *entire rest of the universe* in the **opposite direction**!

### Building the camera basis (`lookAt`)

Given three vectors in world space:
- **`eye`** ($e$): where the camera sits,
- **`target`** ($c$): the point the camera is looking at,
- **`up_world`**: approximate "sky" direction (typically `(0, 1, 0)`).

Construct a right-handed orthonormal basis $(\hat{r}, \hat{u}, \hat{f})$ for the camera (with local `-Z` pointing *toward* the target, so $+\hat{f}$ points *backward* from target to eye!):

1. **Back / Forward axis:** $\hat{f} = \text{normalize}(e - c)$ *(points opposite the gaze direction)*
2. **Right axis:** $\hat{r} = \text{normalize}(\text{up\_world} \times \hat{f})$
3. **True Up axis:** $\hat{u} = \hat{f} \times \hat{r}$ *(guaranteed perpendicular to both $\hat{r}$ and $\hat{f}$!)*

### Inverting the camera's pose to get `V`

A camera-to-world matrix $C = T(e) \cdot R$ moves points *out* of camera space into the world:

$$C = \begin{pmatrix} r_x & u_x & f_x & e_x \\ r_y & u_y & f_y & e_y \\ r_z & u_z & f_z & e_z \\ 0 & 0 & 0 & 1 \end{pmatrix}$$

We want the **view matrix** $V = C^{-1} = R^{-1} T(-e)$! Because $R$ is **orthonormal**, its inverse is simply its **transpose $R^\top$**—no general matrix inversion needed!

$$V = \begin{pmatrix} r_x & r_y & r_z & -\hat{r} \cdot e \\ u_x & u_y & u_z & -\hat{u} \cdot e \\ f_x & f_y & f_z & -\hat{f} \cdot e \\ 0 & 0 & 0 & 1 \end{pmatrix}$$

Sanity-check by multiplying $V$ by the camera's own position $(e_x, e_y, e_z, 1)^\top$:
- Row 1: $\hat{r} \cdot e - \hat{r} \cdot e = \mathbf{0}$
- Row 2: $\hat{u} \cdot e - \hat{u} \cdot e = \mathbf{0}$
- Row 3: $\hat{f} \cdot e - \hat{f} \cdot e = \mathbf{0}$
- Row 4: $\mathbf{1}$!

The camera lands squarely at `(0, 0, 0)`. And multiplying by a point directly in front of the camera (`e - d * f`) gives `(0, 0, -d, 1)`—straight down the `-Z` axis!

```python
import numpy as np

def look_at(eye, target, up=(0.0, 1.0, 0.0)):
    eye, target, up = map(lambda v: np.asarray(v, float), (eye, target, up))
    f = eye - target
    f /= np.linalg.norm(f)
    r = np.cross(up, f)
    r /= np.linalg.norm(r)
    u = np.cross(f, r)
    V = np.eye(4)
    V[0, :3], V[0, 3] = r, -np.dot(r, eye)
    V[1, :3], V[1, 3] = u, -np.dot(u, eye)
    V[2, :3], V[2, 3] = f, -np.dot(f, eye)
    return V
```

> [!watch] Looking straight up or down breaks `cross(up, f)`!
> If the camera aims straight along `(0, 1, 0)`, `up × f` collapses to the zero vector `(0, 0, 0)` and `normalize` produces **`NaN`**! Guard against `|dot(up, f)| > 0.999` by swapping the fallback `up` vector (e.g. to `(0, 0, -1)`), or drive the camera with a **quaternion**!

> [!pause] Check your understanding
> Why can `lookAt` compute the inverse of the rotation matrix $R$ with a free **transpose** instead of calling Gaussian elimination?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because $(\hat{r}, \hat{u}, \hat{f})$ are mutually **perpendicular unit vectors** (an **orthonormal** basis), so $R$ is an orthogonal matrix satisfying $R^\top R = I \implies R^{-1} = R^\top$!
> </details>
