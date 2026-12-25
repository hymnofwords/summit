---
id: GFX-01.03
title: "Alpha compositing and blending"
level: L3
hard: false
prereqs: ["GFX-01.02"]
cues: ["alpha compositing", "Porter-Duff", "over operator", "premultiplied alpha", "associated alpha", "straight alpha", "black fringe bug", "blending modes", "coverage alpha"]
---

> [!story] Why PNG icons sometimes wear dark outlines
> Ever scaled down a crisp red logo on a transparent background and noticed an ugly faint **black halo** around every curved edge? That halo isn't a GPU glitch—it comes from averaging a red opaque pixel with a **transparent black** neighbour `(0, 0, 0, 0)` without **premultiplied alpha**!

### The `over` operator (Porter & Duff, 1984)

Each pixel carries a fourth channel **$\alpha \in [0, 1]$** representing coverage/opacity (`0` = fully transparent, `1` = fully opaque). Putting a **source** layer $(C_s, \alpha_s)$ **over** a **destination** layer $(C_d, \alpha_d)$ produces:

$$\alpha_{\text{out}} = \alpha_s + \alpha_d (1 - \alpha_s)$$

- **Straight (un-premultiplied) alpha:** RGB stores the unattenuated colour $C$ separately from $\alpha$:
  $$C_{\text{out}} = \frac{C_s \alpha_s + C_d \alpha_d (1 - \alpha_s)}{\alpha_{\text{out}}}$$
  *(Special case when background is opaque $\alpha_d = 1$: simplifies to standard lerp $C_{\text{out}} = C_s \alpha_s + C_d (1 - \alpha_s)$!)*

- **Premultiplied (associated) alpha:** Store **$C' = \alpha \cdot C$** directly in the RGB channels (so fully transparent pixels are always `(0, 0, 0, 0)`!). Now the `over` formula drops the division completely:
  $$C_{\text{out}}' = C_s' + C_d' (1 - \alpha_s), \qquad \alpha_{\text{out}} = \alpha_s + \alpha_d (1 - \alpha_s)$$

### Three huge wins of premultiplied alpha

1. **Zero dark fringes during bilinear filtering / resizing!**
   Test averaging opaque red `(1, 0, 0, 1)` with transparent black `(0, 0, 0, 0)`:
   - *Straight alpha:* average gives `(0.5, 0, 0, 0.5)` — when rendered over *white*, it blends 50% **dark maroon** `(0.5, 0, 0)` + 50% white = muddy pink-grey halo!
   - *Premultiplied alpha:* average gives `(0.5, 0, 0, 0.5)` — interpreted as premultiplied, its **true colour** is `(0.5/0.5, 0, 0) = (1, 0, 0)` (**pure bright red** at 50% opacity!), blending cleanly over white to pure bright pink!
2. **Strictly associative composition!** With straight alpha, `(A over B) over C` requires extra bookkeeping to stay correct when compositing translucent layers into an offscreen buffer first. Premultiplied alpha is **associative**—compositing groups into cached layers gives the *exact* same pixel values!
3. **Unifies normal blending AND additive glow!** In premultiplied form, `(R, G, B, 0)` represents **pure light emission** (sparks, fire, lens flares) that adds brightness onto the background *without* blocking what sits behind it—one single GPU blend state `(ONE, ONE_MINUS_SRC_ALPHA)` handles both opaque glass and glowing fire!

> [!watch] Remember to un-premultiply only if saving straight formats
> PNG files store **straight** alpha, while GPU pipelines, CoreGraphics, HTML Canvas compositors, and movie VFX (EXR) work internally in **premultiplied** alpha. Always convert once at load time (and in **linear** light for physically accurate edges!). Note too: never blend `(0,0,0)` divide-by-zero when converting back from premultiplied if `α == 0`—just output `(0,0,0,0)`.

### Other classic blend equations (per channel in linear `[0, 1]`)

| blend mode | formula | visual effect |
|---|---|---|
| **Normal (`over`)** | $s' + d'(1 - \alpha_s)$ | standard layered transparency |
| **Additive** | $s' + d'$ | glowing particles, light beams |
| **Multiply** | $s \cdot d$ | shadows, darkening, ink on paper |
| **Screen** | $1 - (1 - s)(1 - d)$ | inverse multiply; brightens softly |

> [!pause] Check your understanding
> You composite a premultiplied semi-transparent red `(0.5, 0.0, 0.0, 0.5)` over opaque blue `(0.0, 0.0, 1.0, 1.0)`. What is the resulting premultiplied RGBA?
>
> <details class="answer">
> <summary>Show answer</summary>
> $C_{\text{out}}' = (0.5, 0, 0) + (0, 0, 1) \cdot (1 - 0.5) = \mathbf{(0.5, 0.0, 0.5)}$, and $\alpha_{\text{out}} = 0.5 + 1.0 \cdot 0.5 = \mathbf{1.0}$. Result: **`(0.5, 0.0, 0.5, 1.0)`** (purple)!
> </details>
