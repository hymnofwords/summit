---
id: AI-07.02
title: "Modern vision architectures and ResNets"
level: L5
hard: false
prereqs: ["AI-07.01"]
cues: ["ResNet", "residual block", "skip connection", "identity mapping", "degradation problem", "Global Average Pooling", "bottleneck block", "U-Net", "transfer learning", "ConvNeXt"]
---

> [!story] The surprise when deeper became *worse*
> In 2015, researchers stacked 56 convolutional layers hoping to smash the 20-layer benchmark. Astonishingly, the 56-layer network got **worse training error** than the 20-layer network—not overfitting, pure optimisation failure! Even copying the 20-layer weights and setting the remaining 36 layers to the *identity function* should have tied—yet SGD struggled to learn $H(x) = x$ through stacked nonlinearities.

### ResNet: learn the *residual*, not the whole map

He et al. (2015) changed a single line of code. Instead of asking a block of layers to learn $H(x)$ directly, ask it to learn the **residual correction** $F(x) = H(x) - x$:

$$y = F(x) + x$$

```pseudo
function residual_block(x):
    h = ReLU(BatchNorm(Conv3x3(x)))
    h = BatchNorm(Conv3x3(h))
    return ReLU(h + x)    // if shape changes, project x with 1x1 stride-2 conv
```

> [!why] Why skip connections unlock 1,000+ layers
> 1. **Easy identity:** To skip an unneeded layer, SGD just pushes weights in $F$ toward `0`—far easier than tuning stacked ReLUs to imitate identity!
> 2. **Unimpeded gradient highway:** During backpropagation:
>    $$\frac{\partial L}{\partial x} = \frac{\partial L}{\partial y}\left(\frac{\partial F}{\partial x} + \mathbf{I}\right)$$
>    Even if $\frac{\partial F}{\partial x}$ shrinks toward zero, the **`+ I` term** carries the raw upstream gradient straight back to early layers undiminished!

*(In deep ResNet-50/101/152, a **bottleneck block** stacks `1x1` shrink $\to$ `3x3` spatial $\to$ `1x1` expand to slash FLOPs while keeping wide channel representations. Notice **Global Average Pooling (GAP)** replaces huge `Flatten -> FC` heads, averaging each final `(H, W)` feature map to a single number!)*

### Transfer learning & key vision milestones

| architecture | breakthrough | primary legacy |
|---|---|---|
| **AlexNet (2012)** | ReLU + Dropout + GPU training | ignited modern deep learning on ImageNet |
| **VGG (2014)** | uniform stacked $3\times 3$ convs | clean perceptual feature extractor |
| **ResNet (2015)** | identity skip connections + GAP | universal backbone; skips now power **Transformers**! |
| **U-Net (2015)** | encoder-decoder + cross-scale skip concats | gold standard for **segmentation & diffusion** |
| **ConvNeXt (2022)** | modernised ResNet (7×7 depthwise, LayerNorm, GELU) | matches Vision Transformers (ViT) cleanly |

**Transfer learning (the practical superpower):** Never train a vision backbone from scratch on 500 medical X-rays! Load **ImageNet-pretrained** weights, freeze early edge/texture layers (or use a smaller LR on them), replace the final classification head, and **fine-tune** on your dataset—often reaching peak accuracy in minutes!

> [!pause] Check your understanding
> In a ResNet block where `x` has shape `(64, 56, 56)` and the main branch downsamples to `(128, 28, 28)`, why can't you compute `h + x` directly, and what fixes it?
>
> <details class="answer">
> <summary>Show answer</summary>
> Channel count (`64` vs `128`) and spatial size (`56x56` vs `28x28`) mismatch! Add a **projection shortcut** (`1x1` convolution with `stride=2`, `128` filters + BatchNorm) on the skip branch so `proj(x)` matches `(128, 28, 28)` before elementwise addition.
> </details>
