---
id: GFX-01.01
title: "Rasters, bit depth and colour spaces"
level: L2
hard: false
prereqs: ["ARC-01"]
cues: ["raster image", "pixel", "bit depth", "stride pitch", "RGB", "HSL HSV", "CIE XYZ", "CIE Lab", "luminance Rec. 709", "YCbCr", "HDR floating point"]
---

> [!story] How three numbers fool the human eye
> Visible light spans a continuous spectrum of wavelengths from 380 nm (violet) to 700 nm (red). Yet the human retina has only **three** types of colour-sensitive cone cells (**L**, **M**, **S** — roughly red, green, blue). Two completely different light spectra that trigger the same three cone responses look *indistinguishable* (**metamerism**)—the biological miracle that lets screens recreate millions of colours using just three tiny subpixels!

![Linear light versus sRGB gamma encoding curve marking mid-grey at 0.214 linear and 0.50 sRGB](img/overview.svg)

### Raster memory layout & bit depth

A **raster image** stores pixels as a contiguous 2D grid (usually row-major, top-to-bottom). Note the distinction between **width** (pixels per row) and **stride / pitch** (bytes per row, often padded to a 4-, 16-, or 256-byte boundary for SIMD/GPU alignment!).

| format | bytes/pixel | dynamic range & use case |
|---|---|---|
| `R8` (greyscale) | 1 | 256 shades; masks, glyphs |
| `RGB8` / `RGBA8` | 3 / 4 | 256 codes/channel (16.7M colours); standard photos/UI |
| `RGB10A2` | 4 | 10-bit colour (1024 shades/ch); HDR10 displays (reduces banding) |
| `RGBA16F` (half float) | 8 | HDR linear lighting buffers (values $> 1.0$, e.g. bright sun!) |
| `RGBA32F` | 16 | scientific imaging, offline renderers |

At $1920 \times 1080$ (`1080p`), a single uncompressed `RGBA8` framebuffer consumes `1920 * 1080 * 4 ≈ 8.3 MB`. At `60 fps`, that's `~500 MB/s`—and `4K` quadruples it to `~2 GB/s`!

*(Note: **banding**—ugly visible staircases across smooth sunset gradients—appears when 8-bit precision isn't enough; **dithering** adds tiny imperceptible noise to break up bands!)*

### Colour spaces: why RGB isn't always best

- **RGB (additive hardware space):** Matches display emitters (red + green = yellow, all 3 = white). Awkward for human editing—how do you make a colour "slightly warmer and brighter"?
- **HSL / HSV (artist cylindrical spaces):** Reparameterise RGB into **Hue** (colour angle $0^\circ\text{–}360^\circ$), **Saturation** (vividness), and **Lightness / Value**. Great for colour pickers, *not* perceptually uniform (pure blue `hsl(240, 100%, 50%)` looks far darker than pure yellow `hsl(60, 100%, 50%)`!).
- **CIE 1931 XYZ (device-independent standard):** Mathematically maps all human-visible colours (the **spectral locus** horseshoe) into positive coordinates. A **colour gamut** (like sRGB vs wider Display-P3 or Rec. 2020) is simply a triangle inside XYZ whose corners are its three primary emitters!
- **CIE Lab / Oklab (perceptually uniform):** Designed so equal Euclidean distances correspond roughly to equal *perceived* colour differences—ideal for gradients, palettes, and colour-difference metrics ($\Delta E$)!
- **Luminance (Rec. 709 / sRGB):** Human cones are vastly more sensitive to green than blue! Never average `(R+G+B)/3` for greyscale; use **linear luminance**:
  $$Y = 0.2126 R + 0.7152 G + 0.0722 B$$
- **YCbCr (video & JPEG):** Separates brightness ($Y$, luma) from blue-difference ($C_b$) and red-difference ($C_r$) chroma—unlocking **chroma subsampling** ([[GFX-01.04]])!

> [!pause] Check your understanding
> An uncompressed `3840 × 2160` (4K) image is stored as `RGBA16F` (4 channels × 2 bytes per half-float). Roughly how many megabytes does one frame occupy?
>
> <details class="answer">
> <summary>Show answer</summary>
> `3840 * 2160 * 8 bytes = 66,355,200 bytes` $\approx$ **`63.3 MiB`** (`66.4 MB` decimal)! That's why modern GPUs rely heavily on bandwidth compression and mipmaps.
> </details>
