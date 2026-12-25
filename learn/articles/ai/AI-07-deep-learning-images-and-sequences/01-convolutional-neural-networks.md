---
id: AI-07.01
title: "Convolutional neural networks"
level: L5
hard: false
prereqs: ["AI-06.01", "AI-06.04"]
cues: ["CNN", "convolutional neural network", "convolution filter kernel", "stride padding", "receptive field", "max pooling", "translation equivariance", "depthwise separable convolution", "1x1 convolution"]
---

> [!story] Searching for a cat anywhere in the photograph
> A dense MLP connected to a modest $224 \times 224 \times 3$ colour image has $150{,}528$ inputs: just *one* hidden layer of 1,000 neurons burns **150 million weights**—and if a cat moves 3 pixels to the right, every weight sees a brand-new input! A **CNN** slides a tiny $3 \times 3$ detector across the whole image, reusing the *exact same 27 weights* everywhere.

![CNN sliding convolution kernel producing a pooled output alongside a ResNet skip connection](img/overview.svg)

### The convolution operation (actually cross-correlation!)

Given an input feature map of shape `(C_in, H, W)` and $C_{\text{out}}$ learned **filters (kernels)** each of shape `(C_in, K, K)`:
- Slide each filter across spatial positions with **stride** $S$ and zero-**padding** $P$ around borders.
- At every position, compute the elementwise dot product across *all* $C_{\text{in}}$ channels plus a bias term, producing one output pixel in that filter's output channel.

**Two essential formulas** (memorise these!):

$$H_{\text{out}} = \left\lfloor \frac{H + 2P - K}{S} \right\rfloor + 1$$

$$\text{Params} = (K \cdot K \cdot C_{\text{in}} + 1) \cdot C_{\text{out}}$$

*(Notice `H` and `W` never appear in `Params`! A single $3 \times 3$ layer mapping 64 $\to$ 64 channels uses just **36,928 parameters** regardless of image resolution!)*

**Two powerful inductive biases:**
1. **Locality:** Early pixels correlate tightly with immediate neighbours (edges, corners, textures).
2. **Weight sharing $\to$ translation equivariance:** Shifting the input image by `(dx, dy)` shifts the feature map by `(dx, dy)` identically.

### Pooling, receptive field, and 1×1 / depthwise tricks

- **Max Pooling (e.g. $2 \times 2$, stride 2):** Keeps the largest activation in each window, halving `H` and `W` (4× fewer values!), adding tiny local translation invariance, and rapidly growing deeper layers' **receptive fields** (the patch of original input pixels influencing one neuron). *(Modern ConvNets often replace pooling with **stride-2 convolutions**.)*
- **Two stacked $3 \times 3$ convs vs one $5 \times 5$ conv (VGG insight):** Both share the **same $5 \times 5$ receptive field**, yet two $3 \times 3$ layers use **28% fewer parameters** ($2 \times 9 = 18$ vs $25$) AND add an extra **nonlinear ReLU** in between!
- **$1 \times 1$ convolution:** Acts as a pointwise MLP across channels at every pixel—cheaply shrinking or expanding channel depth $C_{\text{in}} \to C_{\text{out}}$!
- **Depthwise separable convolution (MobileNet):** Factor a $K \times K$ conv into (1) one spatial $K \times K$ filter *per input channel* independently + (2) a $1 \times 1$ pointwise mix across channels, slashing compute by roughly **$8\text{–}9\times$**!

### What layers learn hierarchically

Early layers fire on simple **oriented edges and colour blobs**; middle layers combine edges into **textures, wheels, and eyes**; deep layers fire on whole **semantic concepts** (bicycles, dogs, faces)—learned automatically from backpropagation with zero hand-engineered filters!

> [!pause] Check your understanding
> An input tensor has shape `(32, 64, 64)` (`C=32, H=W=64`). You apply a Conv2D layer with `64` filters of size `K=3`, `stride=2`, `padding=1`. What is the output shape and parameter count (including biases)?
>
> <details class="answer">
> <summary>Show answer</summary>
> Spatial size: $\lfloor (64 + 2(1) - 3)/2 \rfloor + 1 = \lfloor 63/2 \rfloor + 1 = 31 + 1 = 32$. Output shape: **`(64, 32, 32)`**. Parameters: `(3 * 3 * 32 + 1) * 64 = 289 * 64 =` **`18,496`**.
> </details>
