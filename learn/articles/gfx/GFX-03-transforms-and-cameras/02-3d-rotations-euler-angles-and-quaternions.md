---
id: GFX-03.02
title: "3D rotations, Euler angles and quaternions"
level: L4
hard: false
prereqs: ["GFX-03.01"]
cues: ["3D rotation", "Euler angles", "gimbal lock", "axis-angle", "Rodrigues rotation formula", "quaternions", "unit quaternion", "slerp", "double cover"]
---

> [!story] The Apollo 11 nightmare: gimbal lock
> Three nested rotating rings (yaw, pitch, roll) feel effortlessly intuitive—until you pitch straight up **$90^\circ$**! Suddenly the inner roll ring aligns flat on top of the outer yaw ring: spinning either ring rotates the spacecraft in the **exact same direction**. You just lost a degree of freedom (**gimbal lock**)—a famous engineering hazard on Apollo guidance computers that **quaternions** eliminate forever!

### Euler angles & gimbal lock

Euler angles store three sequential rotations around fixed axes (e.g. `R_y(yaw) * R_x(pitch) * R_z(roll)`).
- **Pros:** compact (3 floats), intuitive for artists/sliders, easy FPS camera (`yaw` + clamped `pitch ∈ [-89°, +89°]`).
- **Cons:**
  1. **Order-dependent:** `XYZ` $\neq$ `YXZ` $\neq$ `ZYX`!
  2. **Gimbal lock:** when the middle rotation hits $\pm 90^\circ$, the first and third axes become collinear!
  3. **Awkward interpolation:** lerping Euler triples sweeps along weird, curving, uneven-speed paths.

### Axis–angle & Rodrigues' formula

By Euler's rotation theorem, **every** 3D rotation is a single twist by angle $\theta$ around some unit axis $\hat{u}$. **Rodrigues' formula** rotates any vector $v$:

$$v' = v \cos\theta + (\hat{u} \times v)\sin\theta + \hat{u}(\hat{u} \cdot v)(1 - \cos\theta)$$

Clean, gimbal-lock-free, yet awkward to *compose* two axis-angle rotations directly!

### Unit quaternions (Hamilton, 1843)

A **quaternion** extends complex numbers with three imaginary units $i, j, k$ satisfying $i^2 = j^2 = k^2 = ijk = -1$ (so $ij = k, jk = i, ki = j$ and **non-commutative** $ji = -k$):

$$q = w + xi + yj + zk = (w, \mathbf{v})$$

A rotation by angle $\theta$ around unit axis $\hat{u}$ is encoded by the **unit quaternion** ($\|q\| = 1$):

$$q = \left(\cos\frac{\theta}{2},\;\; \hat{u} \sin\frac{\theta}{2}\right)$$

*(Notice the **half-angle** $\theta/2$! That gives **double cover**: $q$ and $-q$ represent the **exact same 3D rotation**—rotating by $\theta$ vs $\theta - 360^\circ$!)*

**Key operations:**
- **Composition:** simply multiply quaternions! $q_{\text{total}} = q_2 \otimes q_1$ applies $q_1$ then $q_2$ (only 16 multiplies vs 27 for 3×3 matrices!).
- **Inverse (unit quaternion):** simply negate the vector part (conjugate): $q^{-1} = q^* = (w, -\mathbf{v})$!
- **Rotating a 3D vector $v$:** embed $p = (0, v)$ and sandwich-multiply:
  $$p' = q\, p\, q^{-1}$$
  *(Or use the fast vector form: $t = 2(\mathbf{v}_q \times v)$, $\;v' = v + w t + (\mathbf{v}_q \times t)$!)*

### Smooth interpolation: SLERP

To smoothly blend between two unit orientations $q_0$ and $q_1$ at constant angular velocity for $t \in [0, 1]$, use **Spherical Linear Interpolation (slerp)**:

$$\text{slerp}(q_0, q_1, t) = \frac{\sin((1-t)\Omega)}{\sin\Omega}\, q_0 + \frac{\sin(t\Omega)}{\sin\Omega}\, q_1, \qquad \cos\Omega = q_0 \cdot q_1$$

> [!watch] Take the shortest arc on the 4D sphere!
> Because $q_1$ and $-q_1$ are the *same* 3D rotation, if the dot product **$q_0 \cdot q_1 < 0$**, **negate $q_1$** before slerping! Otherwise the object spins the long way around ($350^\circ$ instead of $10^\circ$)! (And when $\Omega \approx 0$, fall back to normalised lerp `nlerp` to avoid dividing by $\sin(0) = 0$!)

> [!pause] Check your understanding
> What unit quaternion encodes a **$180^\circ$ ($\pi$ radians) rotation** around the unit Z-axis `(0, 0, 1)`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Half-angle is $\theta/2 = \pi/2 = 90^\circ$! So $w = \cos 90^\circ = 0$ and $\sin 90^\circ = 1$, giving **`q = (0, 0, 0, 1)`** (pure imaginary quaternion `k`)!
> </details>
