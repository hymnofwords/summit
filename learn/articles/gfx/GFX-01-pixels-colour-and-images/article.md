## The 60-second version

A digital image is a 2D array (**raster**) of discrete **pixels**, each encoding light intensity across channels (typically RGB, 8 bits per channel = 16.7M codes, or HDR floats). Because human vision perceives lightness nonlinearly and detects green brightness far better than red or blue, **luminance** uses weighted sums (Rec. 709: $0.2126R + 0.7152G + 0.0722B$) and perceptual spaces separate brightness from colour (**HSL**, **CIE Lab**, **YCbCr**) ([[GFX-01.01]]).

**sRGB** stores pixel values **gamma-encoded** ($\approx L^{1/2.2}$) to pack extra precision into dark shadows. If you blur, resize, blend, or shade directly in sRGB bytes instead of **linear light**, results turn visibly dark and muddy! ([[GFX-01.02]]).

Transparency uses **Porter–Duff alpha compositing** (`over` operator). Storing **premultiplied alpha** (`(αR, αG, αB, α)`) makes blending associative and stops dark black fringes from bleeding across transparent edges during texture filtering ([[GFX-01.03]]). Finally, pixels are point **samples** of a continuous world: sampling below the **Nyquist rate** causes **aliasing** (jaggies, moiré), while video codecs save half the bandwidth via **4:2:0 chroma subsampling** ([[GFX-01.04]]).

## Use this when

**Writing image resizers, blenders, shaders, or renderers** and wondering why midtones look too dark or edges show dark halos ([[GFX-01.02]], [[GFX-01.03]]).

**Choosing image/video formats or pixel buffers** (RGBA8 vs sRGB vs float16 HDR, PNG vs JPEG vs 4:2:0 YCbCr) ([[GFX-01.01]], [[GFX-01.04]]).

**Debugging shimmering patterns, moiré, or jagged diagonal edges** caused by undersampling ([[GFX-01.04]]).

**Not this topic:** rasterising lines and triangles belongs to [[GFX-02]]; 3D camera projections belong to [[GFX-03]]; physical light transport belongs to [[GFX-04]]–[[GFX-05]].

### How much space does a picture need?

Draw a grid 100 pixels wide and 50 high. Give each pixel one byte each for red, green and blue. How much room do you need before compression or extra file information?

There are 5,000 pixels and each uses three bytes, for 15,000 bytes. A separate one-byte opacity channel raises that to 20,000. Now double both dimensions. Each old pixel covers the space of four new ones, so the raw storage also grows by a factor of four.

## When you're stuck on a problem like this

1. **Decode sRGB $\to$ linear before ANY arithmetic** (blending, lighting, blurring, resizing), and re-encode linear $\to$ sRGB *only* at final display output! ([[GFX-01.02]]).
2. **Use premultiplied alpha inside compositors and mipmaps** (`out = src + dst * (1 - src.a)`) ([[GFX-01.03]]).
3. **Never average raw RGB `(R+G+B)/3` for greyscale!** Use perceptual luminance weights (Rec. 709) ([[GFX-01.01]]).
4. **Prevent aliasing before downsampling** by applying a low-pass (Gaussian/Lanczos/box) filter first—never skip pixels blindly! ([[GFX-01.04]]).

### Three classic pitfalls

**Thinking `sRGB(128)` is half brightness.** In linear light, $(128/255)^{2.2} \approx \mathbf{0.216}$—barely 22% as bright as white! Half physical brightness is `sRGB(188)`!

**Un-premultiplied black fringing.** Blending `(0, 0, 0, 0)` (transparent black) next to opaque red `(1, 0, 0, 1)` during bilinear texture filtering produces dark red halos unless RGB is premultiplied by alpha!

**Assuming `4:2:0` subsampling loses half the sharpness.** Human eyes have far fewer colour-sensitive cones than luminance rods, so quarter-resolution chroma looks nearly identical on natural photos—yet looks fuzzy on sharp coloured text on dark backgrounds!

## Cheat card

| concept | formula / rule |
|---|---|
| Uncompressed RGB8 size | $W \times H \times 3$ bytes (4 with alpha) |
| Rec. 709 luminance (linear) | $Y = 0.2126 R + 0.7152 G + 0.0722 B$ |
| Gamma encode / decode (approx) | $V_{\text{sRGB}} \approx L^{1/2.2}$, $\quad L \approx V_{\text{sRGB}}^{2.2}$ |
| Straight alpha `over` | $C_{\text{out}} = \frac{C_s \alpha_s + C_d \alpha_d (1 - \alpha_s)}{\alpha_{\text{out}}}$, $\;\alpha_{\text{out}} = \alpha_s + \alpha_d(1 - \alpha_s)$ |
| Premultiplied alpha `over` | $C_{\text{out}}' = C_s' + C_d'(1 - \alpha_s)$, $\;\alpha_{\text{out}} = \alpha_s + \alpha_d(1 - \alpha_s)$ |
| Nyquist sampling theorem | $f_s > 2 f_{\max}$ to avoid aliasing |
| Chroma 4:2:0 | full $Y$ res; $C_b, C_r$ at $\frac{1}{2}W \times \frac{1}{2}H$ (50% size of 4:4:4) |

**Check you have it.** You should be able to explain why `sRGB(128)` is ~22% linear brightness, derive the premultiplied `over` formula, explain why blurring in sRGB darkens edges, and explain why 4:2:0 cuts video size in half.
