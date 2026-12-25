---
id: AI-06.04
title: "Regularisation, initialisation and BatchNorm"
level: L5
hard: false
prereqs: ["AI-06.03"]
cues: ["Xavier initialisation", "Glorot init", "He initialisation", "Kaiming init", "BatchNorm", "batch normalisation", "LayerNorm", "RMSNorm", "dropout", "label smoothing", "data augmentation"]
---

> [!story] Keeping the signal alive through fifty layers
> Imagine passing a whispered sentence down a line of 50 people. If each person speaks at 80% volume, by person 50 the message is silent ($0.8^{50} \approx 0.00001$). If each speaks at 120% volume, by person 50 it's a deafening roar ($1.2^{50} \approx 9{,}100$). Deep networks live on that exact knife-edge: **proper initialisation** and **normalisation layers** keep activation variance steady at `1.0` from layer 1 to layer 100!

### Weight initialisation

Never initialise all weights to `0` (**symmetry breaking failure**: every neuron computes the exact same output and gets the exact same gradient forever!). Instead, draw random zero-mean weights whose variance matches the layer width:

For $z = \sum_{i=1}^{n_{\text{in}}} w_i x_i$ with unit-variance independent inputs, $\text{Var}(z) = n_{\text{in}} \text{Var}(w)$:
- **Xavier / Glorot init (for `tanh` / `sigmoid`):** Balances forward and backward variance:
  $$\text{Var}(W) = \frac{2}{n_{\text{in}} + n_{\text{out}}}$$
- **He / Kaiming init (for `ReLU`):** Because ReLU zeroes out the negative half of the distribution (cutting variance in half!), double the numerator:
  $$\text{Var}(W) = \frac{2}{n_{\text{in}}}$$

### Normalisation layers: BatchNorm vs LayerNorm vs RMSNorm

Even with good init, activations drift during training. Normalisation layers re-centre and re-scale activations to mean `0`, variance `1`, then apply learned scale $\gamma$ and shift $\beta$ so the network keeps full expressive power:

$$\hat{x} = \frac{x - \mu}{\sqrt{\sigma^2 + \epsilon}}, \qquad y = \gamma \hat{x} + \beta$$

| method | normalises across... | inference mode | best suited for |
|---|---|---|---|
| **BatchNorm** | batch dimension `(N, H, W)` per channel | uses saved **running mean/var** | CNNs & computer vision (large batches) |
| **LayerNorm** | **feature dimension `D`** per single token/example | **identical** to training! | Transformers, RNNs, variable-length/small batches |
| **RMSNorm** | feature RMS only (skips mean subtraction!) | identical to training | modern LLMs (LLaMA, Gemma — faster!) |

> [!watch] BatchNorm breaks on tiny batches!
> With batch size 1 or 2, batch mean and variance are wildly noisy (and zero variance divides by $\epsilon$!). Use **GroupNorm** or **LayerNorm** whenever batch sizes are small or sequence lengths vary.

### Regularisation techniques for neural networks

1. **Dropout (Srivastava et al., 2014):** During training, randomly zero each hidden activation independently with probability $p$ (typically `0.1`–`0.5`), and **scale surviving activations by $\frac{1}{1-p}$** (**inverted dropout**). At test time, turn dropout *off* with zero scaling needed! Dropout prevents neurons from co-adapting and approximates averaging an exponential ensemble of thinned sub-networks.
2. **Weight decay (AdamW):** Shrinks weights gently toward zero ([[AI-06.03]]).
3. **Data augmentation:** Random crops, flips, colour jitter (images) or noise—often the highest-ROI regulariser of all because it effectively multiplies training data!
4. **Early stopping:** Save the checkpoint with the **lowest validation loss**, stopping before memorisation climbs.
5. **Label smoothing:** Replace hard one-hot targets `[0, 1, 0]` with soft `[0.03, 0.94, 0.03]` (e.g. $\epsilon = 0.1$) to curb overconfident logits and improve calibration.

> [!pause] Check your understanding
> In **inverted dropout** with drop probability $p = 0.2$, what constant factor multiplies the surviving 80% of neurons during training, and why?
>
> <details class="answer">
> <summary>Show answer</summary>
> Multiply by $\frac{1}{1 - 0.2} = \mathbf{1.25}$! That keeps the *expected* activation magnitude $\mathbb{E}[\tilde{a}] = 0.8 \times 1.25 a + 0.2 \times 0 = a$ identical between training and inference—so test-time inference runs unmodified!
> </details>
