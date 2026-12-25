---
id: GFX-01.04
title: "Sampling, aliasing, filtering and chroma"
level: L3
hard: false
prereqs: ["GFX-01.01", "GFX-01.02"]
cues: ["aliasing", "Nyquist theorem", "band-limiting", "jaggies", "moire pattern", "low-pass filter", "resampling kernels", "bilinear bicubic Lanczos", "chroma subsampling", "4:2:0", "Bayer filter"]
---

> [!story] The wagon wheel spinning backwards
> Watch a movie of a fast stagecoach wheel and it suddenly appears to slow down, freeze, or spin **backwards**. The camera only snaps 24 photos per second—too slow for the spokes' rotation speed. That exact temporal illusion has a spatial twin in computer graphics: **aliasing**, where fine stripes and crisp edges shatter into staircases ("jaggies") and swirling **moiré** patterns!

### A pixel is a *sample*, not a little square

As Alvy Ray Smith famously emphasised, **a pixel is not a little square**—it is a point **sample** of a continuous light signal reconstructed on a display.

**Nyquist–Shannon sampling theorem:** To reconstruct a continuous signal containing maximum spatial frequency $f_{\max}$ without aliasing, your sampling rate $f_s$ must satisfy:

$$f_s > 2\, f_{\max}$$

Frequencies above the **Nyquist limit** $f_s / 2$ fold back down into *fake low-frequency patterns* (moiré shimmer on distant brick walls, striped shirts on TV, jagged stair-stepped triangle edges)!

### Preventing aliasing: pre-filtering (low-pass) + reconstruction

You cannot sample faster than your monitor's pixel grid, so **remove frequencies above Nyquist *before* sampling** (blur/low-pass filter first, then sample!):

| resampling kernel | support width | visual character |
|---|---|---|
| **Nearest neighbour** | 1×1 | sharp & pixelated (pixel art), severe aliasing |
| **Bilinear** | 2×2 | fast, smooth, slightly soft; standard GPU default |
| **Bicubic (Catmull–Rom / Mitchell)** | 4×4 | crisp edges, tiny ringing possible |
| **Lanczos / windowed sinc** | 6×6 (3-lobe) | approximates ideal low-pass filter; gold standard for downsampling photos |

*(When downsampling an image by $4\times$, never skip 3 out of 4 pixels with bilinear—always average over the full footprint or walk down **mipmaps**!)*

### Image convolution filters in 2D

Many spatial effects (blurring, sharpening, edge detection) slide a tiny weight matrix (**kernel**) over the image—the exact same operation used in CNNs ([[AI-07.01]])!
- **Box / Gaussian blur:** positive weights summing to 1 (low-pass, removes high-frequency noise).
- **Unsharp mask (sharpen):** `original + α * (original - blur(original))`.
- **Sobel edge detector:** horizontal/vertical derivative kernels `[-1, 0, +1]` highlighting strong luminance gradients.

*(Remember separable kernels! A 2D $K \times K$ Gaussian blur splits into a 1D horizontal pass + 1D vertical pass, cutting work from $O(K^2)$ to **$O(2K)$** per pixel!)*

### Chroma subsampling (`4:4:4`, `4:2:2`, `4:2:0`)

In JPEG, H.264, H.265, and AV1, RGB is first converted to **YCbCr** (luma $Y$, chroma $C_b, C_r$). Because human eyes detect fine detail far better in brightness than in colour, encoders **downsample chroma** while keeping luma at full resolution:

| notation | per 4×2 block: Y, Cb, Cr samples | relative size vs 4:4:4 | common use |
|---|---|---|---|
| **4:4:4** | full, full, full | 100% | UI, text, VFX masters |
| **4:2:2** | full, $\frac{1}{2}$ horiz, $\frac{1}{2}$ horiz | 67% | broadcast TV, pro video |
| **4:2:0** | full, $\frac{1}{2}$ horiz & $\frac{1}{2}$ vert | **50%** | JPEG, Blu-ray, YouTube, streaming |

*(Camera sensors pull a matching trick with the **Bayer filter** mosaic: 50% green pixels, 25% red, 25% blue, reconstructed via **demosaicing**!)*

> [!pause] Check your understanding
> An image contains alternating 1-pixel-wide black and white vertical stripes (`0.5` cycles/pixel). If you downsample it to half width by keeping only **every even column** (no low-pass blur!), what does the output image look like?
>
> <details class="answer">
> <summary>Show answer</summary>
> A **solid flat black (or solid flat white) rectangle**! The stripe frequency exceeded the new Nyquist limit, aliasing completely into a zero-frequency constant colour instead of averaging to 50% grey!
> </details>
