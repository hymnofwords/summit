## The 60-second version

A 3×3 matrix can scale, rotate, and shear—yet **cannot translate**! Adding a fourth **homogeneous coordinate $w$** (`(x, y, z, 1)` for **points**, `(x, y, z, 0)` for **direction vectors**) lets a single **4×4 matrix** compose translation, rotation, scaling, and perspective projection into one multiply (**`P * V * M`**) ([[GFX-03.01]]).

**Euler angles** are intuitive for UI sliders yet suffer **gimbal lock** (losing a rotational degree of freedom) and wobbly interpolation. **Unit quaternions** $q = (w, \mathbf{v})$ encode any 3D axis-angle rotation cleanly in 4 floats with smooth **slerp** interpolation and zero gimbal lock ([[GFX-03.02]]).

Moving the world into **camera (view) space** builds an orthonormal basis `(r, u, f)` using **`lookAt`** and inverts the camera's pose ([[GFX-03.03]]). Finally, **orthographic** projection maps a box directly to NDC (no foreshortening), while **perspective projection** copies `-z` into **`w`** so the perspective divide shrinks distant objects naturally ([[GFX-03.04]]).

## Use this when

**Building a 3D scene graph, camera controller, or vertex shader** (`gl_Position = P * V * M * vec4(pos, 1.0)`) ([[GFX-03.01]], [[GFX-03.03]]).

**Smoothly animating 3D camera orbits or skeletal joints** without gimbal lock or twisting artifacts ([[GFX-03.02]]).

**Transforming surface normals** under non-uniform scaling—use the **inverse transpose** $(M_{3\times 3}^{-1})^\top$! ([[GFX-03.01]]).

**Not this topic:** pixel-level rasterisation belongs to [[GFX-02]]; lighting equations in world/view space belong to [[GFX-04]].

### Why order changes the picture

Place a dot at (1, 0). Move it two units right and then rotate it a quarter turn anticlockwise around the origin. It lands at (0, 3). Can you get there by reversing the steps?

Rotating first puts the dot at (0, 1). Moving it right then gives (2, 1). The first sequence rotated the displacement too. This is the difference between moving an object out and swinging it around a centre, and rotating it locally before placing it in a scene.

## When you're stuck on a problem like this

1. **Always check the coordinate-space pipeline in order:**
   `Model (local) → World → View (camera) → Clip (4D) → NDC (÷w) → Screen (viewport)` ([[GFX-03.03]], [[GFX-03.04]]).
2. **Remember matrix multiplication order (column vectors):** right-to-left! `T * R * S * v` scales FIRST, rotates SECOND, translates LAST ([[GFX-03.01]]).
3. **Check handedness and depth range convention:** OpenGL uses `z ∈ [-1, 1]` (RH); Vulkan/DirectX/Metal use `z ∈ [0, 1]` (and Vulkan flips Y!) ([[GFX-03.04]]).
4. **Never transform normals by `M` when scaling is non-uniform**—multiply by `transpose(inverse(mat3(M)))`! ([[GFX-03.01]]).

### Three classic pitfalls

**Setting `w = 1` on direction vectors (normals, light rays).** Translating a direction vector shifts its tip and destroys both its direction and unit length—always set `w = 0` for vectors!

**Storing camera rotation as Euler angles for 6-DoF flight.** At `±90°` pitch, yaw and roll collapse onto the same axis (**gimbal lock**)—store a **quaternion**!

**Forgetting to re-normalise quaternions periodically.** Floating-point drift slowly pulls $\|q\|$ away from `1.0`, scaling rotated vectors awkwardly; call `q = normalize(q)` regularly.

## Cheat card

| concept | formula / key property |
|---|---|
| Homogeneous point vs vector | point: $(x, y, z, 1)$; direction vector: $(x, y, z, 0)$ |
| Translation 4×4 matrix | identity with $(t_x, t_y, t_z)$ in rightmost column (col-vector) |
| Normal matrix | $N = (M_{3\times 3}^{-1})^\top$ |
| Unit quaternion rotation | $v' = q v q^{-1}$, $\;q = (\cos\frac{\theta}{2},\; \hat{u}\sin\frac{\theta}{2})$ |
| Quaternion `slerp` | $\frac{\sin((1-t)\Omega)}{\sin\Omega} q_0 + \frac{\sin(t\Omega)}{\sin\Omega} q_1$ (flip $q_1$ if $q_0 \cdot q_1 < 0$!) |
| `lookAt` basis (RH, cam looks `-z`) | $f = \text{norm}(\text{eye} - \text{target})$, $\;r = \text{norm}(\text{up} \times f)$, $\;u = f \times r$ |
| Perspective projection | sets $w_{\text{clip}} = -z_{\text{view}}$; divide by $w$ gives foreshortening! |

**Check you have it.** You should be able to compose a `T * R * S` matrix, explain why normals need the inverse transpose, construct a `lookAt` matrix from eye/target/up, and explain why `w_clip = -z` creates realistic perspective.
