---
id: GFX-01.02
title: "Gamma and sRGB linearity"
level: L2
hard: false
prereqs: ["GFX-01.01"]
cues: ["gamma correction", "sRGB", "linear light", "transfer function", "Stevens power law", "dark halo blurring", "sRGB framebuffer", "tone mapping"]
---

> [!story] Why `128` is NOT half brightness
> Turn a light dial halfway up from pitch black to blazing white and ask your brain *"does that look 50% bright?"* Surprisingly, it only needs about **21% of the physical photons** to look "middle grey"! Human vision is roughly logarithmic/power-law (**Weber–Fechner / Stevens' law**) so we can spot tiny details in moonlit shadows without going blind in sunlight.

### Why images store gamma-encoded values

With only 8 bits (`0..255`) per channel, storing **linear photon counts** wastes almost 200 codes on blinding highlights humans can barely tell apart, while starving dark shadows into ugly banded steps!

**sRGB** fixes this by applying a **gamma encoding** (compression curve) before quantising to 8 bits, allocating far more codes to dark tones and fewer to bright tones. A monitor/GPU then applies the inverse **gamma decoding** curve so emitted light matches the physical scene.

#### Exact sRGB transfer functions (piecewise!)

Approximated closely by $V_{\text{sRGB}} \approx L^{1/2.2}$ and $L \approx V_{\text{sRGB}}^{2.2}$, the exact IEC 61966-2-1 standard uses a tiny linear segment near zero (avoiding infinite slope at `0`):

- **sRGB $\to$ Linear ($V \in [0, 1]$):**
  $$L = \begin{cases} V / 12.92 & V \le 0.04045 \\ \left(\frac{V + 0.055}{1.055}\right)^{2.4} & V > 0.04045 \end{cases}$$
- **Linear $\to$ sRGB ($L \in [0, 1]$):**
  $$V = \begin{cases} 12.92\, L & L \le 0.0031308 \\ 1.055\, L^{1/2.4} - 0.055 & L > 0.0031308 \end{cases}$$

### The classic bug: doing math in sRGB space

**Light adds linearly!** Two identical lamps produce $1.0 + 1.0 = 2.0$ photons—never $1.0 + 1.0$ in gamma space!

Try **averaging pure red `(1, 0, 0)` and pure green `(0, 1, 0)`** (say, shrinking a 1-pixel red/green checkerboard):
- **Wrong (naive sRGB average):** `(0.5, 0.5, 0)`! When the monitor displays that, physical light emitted is `(0.5^{2.2}, 0.5^{2.2}, 0) ≈ (0.218, 0.218, 0)`—a **muddy dark olive brown** (less than half the energy that entered!).
- **Right (linear-space average):**
  1. Decode to linear: `(1, 0, 0)` and `(0, 1, 0)`.
  2. Average in linear: `(0.5, 0.5, 0)` physical energy!
  3. Re-encode to sRGB: `(0.5^{1/2.2}, 0.5^{1/2.2}, 0) ≈` **`(0.735, 0.735, 0)`**—a **bright, energy-preserving yellow**!

> [!watch] Every single pixel math step must be linear!
> The rule is absolute:
> - **Inputs (colour textures / hex codes):** mark as `sRGB` so hardware/code decodes to linear on sample.
> - **Data textures (normal maps, roughness, depth, alpha):** mark as **linear**—never gamma-decode raw math data!
> - **All math** (lighting, alpha blending, mipmaps, resizing, Gaussian blur): compute in **linear**!
> - **Final output:** encode linear $\to$ sRGB (or run **tone mapping** first if HDR values exceed `1.0`!).

```python
def srgb_to_linear(v):
    return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4

def linear_to_srgb(l):
    return 12.92 * l if l <= 0.0031308 else 1.055 * (l ** (1 / 2.4)) - 0.055
```

*(What about **tone mapping**? In 3D HDR rendering, sunlight might hit linear intensity `100.0`, while your display tops out at `1.0`. Tone-mapping curves like **Reinhard** $L/(1+L)$ or **ACES filmic** smoothly roll off highlights into `[0, 1]` before sRGB encoding so bright skies don't clip abruptly to flat white!)*

> [!pause] Check your understanding
> If you want a physical grey patch that emits **50% as many photons** as pure white `(255, 255, 255)`, roughly what 8-bit sRGB byte value should you write?
>
> <details class="answer">
> <summary>Show answer</summary>
> $0.5^{1/2.2} \approx 0.730$, and $0.730 \times 255 \approx$ **`186`–`188`** (exact sRGB formula gives `188`)—nowhere near `128`!
> </details>
