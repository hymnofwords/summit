## The 60-second version

How bright a surface looks depends on its **normal vector $\hat{n}$**, light direction $\hat{\ell}$, and view direction $\hat{v}$. Evaluating lighting once per triangle (**flat**), once per vertex (**Gouraud**), or once per pixel with interpolated normalised normals (**Phong shading**) trades cost against silky-smooth highlights ([[GFX-04.01]]).

The classic empirical **Phong / Blinn–Phong** model sums ambient, Lambertian **diffuse** ($\max(0, \hat{n}\cdot\hat{\ell})$), and **specular** highlight terms (Blinn–Phong uses the cheaper, artifact-free **halfway vector** $\hat{h} = \text{norm}(\hat{\ell} + \hat{v})$) ([[GFX-04.02]]).

Modern engines replace ad-hoc Phong with **physically based rendering (PBR)** using the energy-conserving **Cook–Torrance microfacet BRDF**: GGX normal distribution ($D$), Smith geometry shadowing ($G$), and **Schlick Fresnel** ($F$)—driven by intuitive **albedo, metallic, and roughness** textures ([[GFX-04.03]]). Finally, **mipmaps** (trilinear / anisotropic filtering) eliminate distant texture shimmer, and **tangent-space normal mapping** fakes millions of tiny bumps on flat low-poly triangles ([[GFX-04.04]]).

## Use this when

**Writing real-time 3D shaders** (games, web WebGL/WebGPU apps, visualisers) that look convincing under any lighting rig ([[GFX-04.02]], [[GFX-04.03]]).

**Adding crisp micro-detail (bricks, leather, rivets) without inflating triangle count** using normal maps ([[GFX-04.04]]).

**Fixing shimmering distant textures or blurry angled roads** using mipmaps and anisotropic filtering ([[GFX-04.04]]).

**Not this topic:** physically exact soft shadows, bounce indirect light, mirrors, and caustics belong to **ray tracing / path tracing** ([[GFX-05]]).

### Why a ball looks round

A matte white ball is lit from the left. The paint is the same everywhere. Why does the brightness fade as you look towards the right edge?

Imagine shining a narrow beam onto a card. Tilt the card and the same light spreads over a larger patch. On the ball each tiny patch has its own tilt, described by its surface normal. A diffuse shading calculation uses the angle between that normal and the light direction to estimate the brightness.

## When you're stuck on a problem like this

1. **ALWAYS re-normalise interpolated normals in the fragment shader!** Linear interpolation across a triangle shrinks vector length $< 1$, darkening highlights awkwardly ([[GFX-04.01]]).
2. **Switch Phong to Blinn–Phong** (or straight to Cook–Torrance GGX) to kill sharp cutoffs when $\hat{r} \cdot \hat{v} < 0$ ([[GFX-04.02]]).
3. **Never gamma-decode normal, roughness, or metallic maps!** They store linear math data, not colours—only **albedo/baseColor** is sRGB! ([[GFX-01.02]], [[GFX-04.04]]).
4. **Always compute lighting in linear HDR space**, then tone-map + encode sRGB at the very end! ([[GFX-01.02]]).

### Three classic pitfalls

**Forgetting `max(dot(n, l), 0.0)`.** Negative dot products subtract light from the dark side of an object (or blow up when multiplied)!

**Confusing *Phong shading* (interpolating normals per pixel) with the *Phong reflection model* (specular $\max(0, r\cdot v)^s$).** They are orthogonal choices!

**Using `roughness = 0.0` in GGX PBR.** Zero denominator creates NaN sparks on mirror edges—clamp `roughness >= 0.04`!

## Cheat card

| model / tool | key formula |
|---|---|
| Lambertian diffuse | $k_d\, \frac{c}{\pi}\, \max(0, \hat{n}\cdot\hat{\ell})$ |
| Blinn–Phong specular | $\hat{h} = \text{norm}(\hat{\ell} + \hat{v})$, $\;k_s \max(0, \hat{n}\cdot\hat{h})^s$ |
| Cook–Torrance specular BRDF | $f_s = \frac{D(\hat{h})\, G(\hat{\ell}, \hat{v})\, F(\hat{v}, \hat{h})}{4(\hat{n}\cdot\hat{\ell})(\hat{n}\cdot\hat{v})}$ |
| Fresnel (Schlick) | $F = F_0 + (1 - F_0)(1 - (\hat{v}\cdot\hat{h}))^5$ ($F_0 \approx 0.04$ non-metals, albedo for metals) |
| PBR diffuse weight | $k_d = (1 - F)(1 - \text{metallic})$ (metals have zero diffuse!) |
| Normal map unpack | $\hat{n}_{\text{ts}} = \text{normalize}(2 \cdot \text{rgb} - 1)$ |
| Mipmap memory overhead | $+\frac{1}{3}$ (+33.3%) of base texture (`1 + 1/4 + 1/16 + ... = 4/3`) |

**Check you have it.** You should be able to contrast flat, Gouraud, and Phong shading, compute Blinn–Phong halfway vector $\hat{h}$, list the three Cook–Torrance terms ($D, G, F$) and explain metallic vs dielectric energy conservation, and explain why mipmaps cost only +33% VRAM.
