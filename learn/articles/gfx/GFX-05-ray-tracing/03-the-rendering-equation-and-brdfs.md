---
id: GFX-05.03
title: "The rendering equation and BRDFs"
level: L6
hard: true
prereqs: ["GFX-05.01", "GFX-04.03"]
cues: ["rendering equation", "Kajiya 1986", "radiance", "irradiance", "solid angle", "steradian", "BRDF", "Helmholtz reciprocity", "energy conservation", "global illumination"]
---

> [!story] One equation describing every photo ever taken
> Shadows, soft penumbrae, warm red light bouncing off a brick wall onto a white shirt, glossy car paint, glowing neon signs—in 1986, James Kajiya showed **all** of it (in non-participating media) is governed by **one single integral equation**. Every physically based renderer from Pixar's RenderMan to Blender Cycles simply solves this equation!

### Radiometry essentials (in plain language)

- **Solid angle ($\omega$, steradians):** The 2D angle of a cone cutting a patch on the unit sphere (a full sphere = $4\pi$ sr; a hemisphere $\Omega$ = $2\pi$ sr).
- **Radiance $L(\mathbf{x}, \omega)$** (`W / (sr · m²)`): The fundamental quantity measured by **a camera pixel and a ray**! Crucial miracle: **in a vacuum, radiance stays strictly constant along a ray** (distance attenuation emerges automatically from shrinking solid angle!).

### Kajiya's rendering equation (1986)

The outgoing radiance leaving surface point $\mathbf{x}$ toward viewer direction $\omega_o$ equals its **own emitted light** plus **all incoming light arriving from the upper hemisphere $\Omega$**, scaled by how the surface reflects it (**BRDF**) and foreshortened by the cosine angle ($\hat{n}\cdot\omega_i$):

$$L_o(\mathbf{x}, \omega_o) = \underbrace{L_e(\mathbf{x}, \omega_o)}_{\text{emission}} + \int_{\Omega} \underbrace{f_r(\mathbf{x}, \omega_i, \omega_o)}_{\text{BRDF}}\; \underbrace{L_i(\mathbf{x}, \omega_i)}_{\text{incoming radiance}}\; \underbrace{(\hat{n} \cdot \omega_i)}_{\text{cosine term}}\; d\omega_i$$

Notice the breathtaking **recursion**: incoming radiance $L_i(\mathbf{x}, \omega_i)$ arriving from direction $\omega_i$ is simply the outgoing radiance $L_o(\mathbf{x}', -\omega_i)$ leaving whatever surface $\mathbf{x}'$ that ray hits next! That recursion produces **multi-bounce global illumination** (colour bleeding, soft indirect fill light, reflections inside reflections) automatically!

### Properties of a physically valid BRDF

The **Bidirectional Reflectance Distribution Function** $f_r(\omega_i, \omega_o) = \frac{dL_o(\omega_o)}{dE(\omega_i)}$ describes how a material scatters incoming light from $\omega_i$ into outgoing $\omega_o$. To obey physics, every valid BRDF must satisfy three laws:

1. **Non-negativity:** $f_r(\omega_i, \omega_o) \ge 0$.
2. **Helmholtz reciprocity (symmetry):** Swapping incoming light and viewer leaves reflectance unchanged:
   $$f_r(\omega_i, \omega_o) = f_r(\omega_o, \omega_i)$$
3. **Energy conservation:** Total reflected energy cannot exceed incoming energy for any outgoing direction $\omega_o$:
   $$\int_{\Omega} f_r(\omega_i, \omega_o)\, (\hat{n}\cdot\omega_i)\, d\omega_i \le 1$$

*(Quick check on **Lambertian diffuse**: for constant $f_r = c$, $\int_\Omega c \cos\theta\, d\omega = c \cdot \pi \le 1 \implies f_r = \frac{\rho}{\pi}$, where albedo $\rho \in [0, 1]$! That's the exact origin of the famous **`/ π`** in PBR shaders from [[GFX-04.03]]!)*

*(For glass/transmissive materials, extend the domain from the upper hemisphere $\Omega$ to the **full sphere** to get a **BSDF = BRDF + BTDF**!)*

> [!pause] Check your understanding
> If a pure white matte Lambertian wall has albedo $\rho = 1.0$, what is the exact numeric value of its BRDF $f_r(\omega_i, \omega_o)$? Why isn't it `1.0`?
>
> <details class="answer">
> <summary>Show answer</summary>
> **`1 / π ≈ 0.3183`**! If $f_r$ were `1.0`, integrating `1.0 * cos(θ)` over the hemisphere would yield `π ≈ 3.14`—creating **314% energy out of thin air** and making white walls glow brighter than the sun!
> </details>
