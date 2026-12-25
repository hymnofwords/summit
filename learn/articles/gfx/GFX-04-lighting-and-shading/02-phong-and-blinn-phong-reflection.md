---
id: GFX-04.02
title: "Phong and Blinn-Phong reflection"
level: L5
hard: false
prereqs: ["GFX-04.01"]
cues: ["Phong reflection model", "Blinn-Phong", "Lambertian diffuse", "specular highlight", "halfway vector", "ambient lighting", "shininess exponent", "inverse square falloff"]
---

> [!story] Three quick terms that launched 3D graphics
> In 1975, Bui Tuong Phong realised you could fake almost any everyday surface—matte chalk, glossy apples, shiny plastic—by adding just **three simple terms**: a gentle constant glow (**ambient**), soft matte shading (**diffuse**), and a bright mirror-like glint (**specular**).

Assume all direction vectors point **away from the surface point $p$** and are **unit length**:
- $\hat{n}$: surface normal
- $\hat{\ell}$: direction toward the light source
- $\hat{v}$: direction toward the camera (eye)

### 1. Diffuse (Lambert's cosine law)

A matte surface scatters light equally in all directions regardless of where you stand. Its brightness depends purely on how directly the beam hits the surface (foreshortening of light energy per unit area!):

$$L_d = k_d\, I\, \max(0, \hat{n} \cdot \hat{\ell})$$

Straight overhead ($\hat{n}\cdot\hat{\ell} = 1$) gives maximum brightness; grazing angle ($0$) or facing away ($< 0$, clamped to `0`) gives black!

### 2. Specular: Phong vs Blinn–Phong

- **Classic Phong (1975):** Reflect the light direction around $\hat{n}$ to get ideal mirror ray $\hat{r} = 2(\hat{n}\cdot\hat{\ell})\hat{n} - \hat{\ell}$, and raise alignment with $\hat{v}$ to the shininess power $s$ (`16` = satin, `128` = glossy plastic):
  $$L_s = k_s\, I\, \max(0, \hat{r} \cdot \hat{v})^s$$
  *Bug:* at grazing view angles where the angle between $\hat{r}$ and $\hat{v}$ crosses **$90^\circ$**, `dot(r, v)` slams to `0`, slicing off the bright highlight with a harsh sharp edge!

- **Blinn–Phong (1977 — strictly better!):** Compute the **halfway vector** $\hat{h}$ sitting halfway between light and view:
  $$\hat{h} = \text{normalize}(\hat{\ell} + \hat{v}), \qquad L_s = k_s\, I\, \max(0, \hat{n} \cdot \hat{h})^{s'}$$
  When $\hat{h} = \hat{n}$, the surface acts as an exact mirror bouncing $\hat{\ell}$ straight into $\hat{v}$! Because the angle between $\hat{n}$ and $\hat{h}$ never exceeds $90^\circ$ on the lit hemisphere, the harsh cutoff disappears—and `s' ≈ 4 * s` gives matching tightness!

### 3. Ambient & light attenuation

Add a tiny constant floor $k_a I_a$ so shadowed backsides aren't pitch-black voids, and attenuate point lights physically with **inverse-square distance falloff** $\frac{1}{d^2}$ (in linear HDR light!).

```pseudo
function blinn_phong(n, l, v, albedo, spec_color, shininess, light_color):
    n_dot_l = max(dot(n, l), 0.0)
    h = normalize(l + v)
    diffuse  = albedo * n_dot_l
    specular = spec_color * pow(max(dot(n, h), 0.0), shininess) * (n_dot_l > 0 ? 1 : 0)
    return ambient + light_color * (diffuse + specular)
```

> [!watch] Why Blinn–Phong looks "plasticky"
> Empirical Blinn–Phong isn't **energy-conserving**: you can easily set `k_d = 0.8` and `k_s = 0.8` and have a surface bounce back **160%** of the light hitting it! It also ignores the **Fresnel effect** (even rough plastic turns mirror-shiny at grazing angles!). **PBR** ([[GFX-04.03]]) fixes both completely.

> [!pause] Check your understanding
> When a directional sun points straight down `l = (0, 1, 0)` and a camera views from directly above `v = (0, 1, 0)`, what is the halfway vector `h`, and which surface normal orientation shows the brightest Blinn–Phong glint?
>
> <details class="answer">
> <summary>Show answer</summary>
> `h = normalize((0, 2, 0)) = (0, 1, 0)`. The highlight peaks wherever `n = h = (0, 1, 0)` (flat upward-facing surfaces)!
> </details>
