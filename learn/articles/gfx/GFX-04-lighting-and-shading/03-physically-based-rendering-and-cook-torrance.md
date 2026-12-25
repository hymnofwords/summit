---
id: GFX-04.03
title: "Physically based rendering and Cook-Torrance"
level: L6
hard: true
prereqs: ["GFX-04.02", "GFX-01.02"]
cues: ["PBR", "physically based rendering", "Cook-Torrance", "microfacet theory", "GGX", "Smith geometry term", "Fresnel Schlick", "metallic roughness workflow", "energy conservation", "IBL"]
---

> [!story] Why modern games stopped looking like painted plastic
> Under old Phong shaders, artists had to retweak every single material whenever a scene moved from noon sunlight into a dim cave—because the math broke conservation of energy! **Physically Based Rendering (PBR)** models real microscopic surface physics, so *one* gold bar or brick material looks effortlessly convincing under **any** light rig automatically.

### Microfacet theory

Zoom in on brushed steel or rough concrete under a microscope and it isn't flat—it is a rugged mountain range of millions of tiny mirror **microfacets**. Only microfacets whose microscopic normal aligns with the **halfway vector $\hat{h}$** reflect light $\hat{\ell}$ straight into camera $\hat{v}$!

The **Cook–Torrance specular BRDF** quantifies that exact physics (summing with Lambertian diffuse $\frac{\text{albedo}}{\pi}$):

$$f_r(\hat{\ell}, \hat{v}) = k_d \frac{\text{albedo}}{\pi} + \underbrace{\frac{D(\hat{h})\, G(\hat{\ell}, \hat{v})\, F(\hat{v}, \hat{h})}{4\,(\hat{n}\cdot\hat{\ell})(\hat{n}\cdot\hat{v})}}_{\text{Cook–Torrance specular } f_s}$$

### The three microfacet terms ($D, G, F$)

Let $\alpha = \text{roughness}^2$ (Disney/UE4 perceptual remapping makes roughness `0.5` feel genuinely halfway smooth!).

1. **$D$ — Normal Distribution Function (GGX / Trowbridge–Reitz):** What fraction of microfacets point along $\hat{h}$?
   $$D_{\text{GGX}}(\hat{n}, \hat{h}, \alpha) = \frac{\alpha^2}{\pi \bigl((\hat{n}\cdot\hat{h})^2 (\alpha^2 - 1) + 1\bigr)^2}$$
   *(GGX replaced Beckmann because its **longer shimmering tail** matches real rough metals and plastics far better!)*

2. **$G$ — Geometry / Masking–Shadowing (Smith–Schlick):** Accounts for tall microfacet peaks blocking incoming light (**shadowing**) or blocking outgoing rays to the eye (**masking**). Without $G$, rough surfaces bounce impossibly bright rims (>100% energy!).

3. **$F$ — Fresnel Reflectance (Schlick's approximation):** Every real material—even water, wood, and asphalt—becomes nearly a **100% mirror at grazing angles** ($\hat{v}\cdot\hat{h} \to 0$)!
   $$F(\hat{v}, \hat{h}, F_0) = F_0 + (1 - F_0)\bigl(1 - (\hat{v}\cdot\hat{h})\bigr)^5$$
   Here $F_0$ is reflectance looking straight on ($0^\circ$):
   - **Dielectrics (non-metals: plastic, stone, skin, water):** nearly colourless **$F_0 \approx 0.04$** (4% reflected head-on!).
   - **Metals (gold, copper, iron):** **tinted by `albedo`**, typically `0.5–1.0`!

### Energy conservation & the metallic–roughness workflow

In the ubiquitous Disney/glTF **metallic–roughness** workflow, artists paint just three intuitive maps:
1. **`albedo` (`baseColor`, sRGB):** surface tint (diffuse colour for non-metals, specular $F_0$ tint for metals!).
2. **`metallic` (`0..1`, linear):** `0` = dielectric, `1` = bare metal. Set $F_0 = \text{lerp}((0.04, 0.04, 0.04),\; \text{albedo},\; \text{metallic})$.
3. **`roughness` (`0..1`, linear):** `0` = mirror smooth, `1` = chalky rough (clamp $\ge 0.04$ to avoid division by zero!).

Light either **reflects** specularly ($k_s = F$) or **refracts** inside to scatter diffusely ($1 - F$). Metals absorb refracted light instantly, so they have **zero diffuse term**:

$$k_d = (1 - F) \cdot (1 - \text{metallic})$$

Because $k_d + F \le 1$, the surface can **never** emit more light than hits it! *(And pairing Cook–Torrance with **Image-Based Lighting (IBL)**—prefiltered cubemaps of the sky—adds lush realistic reflections across every roughness level!)*

> [!pause] Check your understanding
> In metallic–roughness PBR, what colour is the **diffuse** term of pure gold (`metallic = 1.0`)? And why?
>
> <details class="answer">
> <summary>Show answer</summary>
> **Zero (`black`)!** Pure metals have free electrons that absorb refracted light instantly—so `k_d = (1 - F) * (1 - 1.0) = 0`. All of gold's warm yellow colour comes purely from its **Fresnel-tinted specular reflection** ($F_0 = \text{gold albedo}$)!
> </details>
