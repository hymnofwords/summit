---
id: AI-06.03
title: "Optimisers: SGD, momentum and Adam"
level: L5
hard: false
prereqs: ["AI-06.02"]
cues: ["SGD", "stochastic gradient descent", "mini-batch", "momentum", "Nesterov momentum", "RMSProp", "Adam optimiser", "AdamW", "decoupled weight decay", "cosine learning rate schedule", "warmup"]
---

> [!story] Rolling a heavy bowling ball down a narrow canyon
> Picture a loss surface shaped like a long, narrow canyon: steep cliff walls left-to-right, gentle slope running forward toward the minimum. Plain gradient descent bounces frantically back and forth across the steep walls while crawling forward at a snail's pace. **Momentum** lets a heavy ball cancel out the side-to-side oscillations and accelerate smoothly down the canyon floor!

### Mini-batch stochastic gradient descent (SGD)

Full-batch gradient descent averages the gradient over all $n$ training examples per step—far too slow for millions of samples! Instead, sample a random **mini-batch** $\mathcal{B}$ of size $B$ (e.g. 32 to 2048):

$$g_t = \frac{1}{B} \sum_{i \in \mathcal{B}} \nabla_\theta L(f_\theta(x_i), y_i), \qquad \theta_{t+1} = \theta_t - \eta\, g_t$$

The mini-batch noise isn't merely tolerable—it acts as implicit **regularisation**, helping escape sharp saddle points and narrow minima!

### Momentum (heavy ball) & RMSProp

- **SGD with momentum ($\beta \approx 0.9$):** Keep an exponential moving average (velocity) of past gradients:
  $$v_t = \beta v_{t-1} + g_t, \qquad \theta_{t+1} = \theta_t - \eta\, v_t$$
  Opposite oscillations cancel; consistent downhill directions build speed up to $\frac{1}{1-\beta} = 10\times$!
- **RMSProp (adaptive per-parameter LR):** Different parameters have wildly different gradient magnitudes (rare words vs frequent words!). Track a moving average of **squared** gradients $s_t = \beta_2 s_{t-1} + (1 - \beta_2) g_t^2$, and divide the step by $\sqrt{s_t} + \epsilon$: big-gradient coordinates slow down, tiny-gradient coordinates speed up!

### Adam and AdamW (the modern default)

**Adam (Adaptive Moment Estimation, Kingma & Ba 2015)** combines **both** momentum ($m_t$, first moment) and RMSProp ($v_t$, second moment)—plus **bias correction** because both start at `0`!

$$m_t = \beta_1 m_{t-1} + (1 - \beta_1) g_t, \qquad v_t = \beta_2 v_{t-1} + (1 - \beta_2) g_t^2$$

$$\hat{m}_t = \frac{m_t}{1 - \beta_1^t}, \qquad \hat{v}_t = \frac{v_t}{1 - \beta_2^t}$$

$$\theta_{t+1} = \theta_t - \eta \frac{\hat{m}_t}{\sqrt{\hat{v}_t} + \epsilon}$$

Standard defaults: $\beta_1 = 0.9$, $\beta_2 = 0.999$ (often $0.95$ in LLM pretraining), $\epsilon = 10^{-8}$.

> [!watch] Use AdamW, not naive L2 inside Adam!
> Adding $\frac{\lambda}{2}\|\theta\|^2$ directly to the loss makes `Adam` shrink weights proportionally to $1/\sqrt{\hat{v}_t}$—giving *weak* regularisation to parameters with large gradients! **AdamW (Loshchilov & Hutter, 2019)** decouples weight decay from the adaptive step:
> $$\theta_{t+1} = (1 - \eta \lambda)\, \theta_t - \eta \frac{\hat{m}_t}{\sqrt{\hat{v}_t} + \epsilon}$$

*(Memory trade-off: AdamW stores **2 extra float32 state tensors** $m, v$ per parameter—triple the parameter memory!)*

### Learning-rate schedules & gradient clipping

A fixed learning rate rarely gives the best final score:
- **Linear warmup:** Ramp $\eta$ from `0` to $\eta_{\max}$ over the first 1–5% of steps (crucial for Transformers so early large gradients don't destabilise LayerNorm/attention!).
- **Cosine decay:** Smoothly decay $\eta$ from $\eta_{\max}$ down to $\approx 0.1\eta_{\max}$ along a cosine curve.
- **Global gradient clipping:** If $\|g\|_2 > c$ (commonly `c = 1.0`), rescale $g \leftarrow g \cdot \frac{c}{\|g\|_2}$ to survive sudden spike batches without blowing up weights!

> [!pause] Check your understanding
> Without bias correction in Adam, what happens on step $t = 1$ with $m_0 = 0, v_0 = 0, \beta_1 = 0.9, \beta_2 = 0.999$?
>
> <details class="answer">
> <summary>Show answer</summary>
> $m_1 = 0.1 g_1$ and $v_1 = 0.001 g_1^2$, so $\frac{m_1}{\sqrt{v_1}} = \frac{0.1}{\sqrt{0.001}} \approx 3.16 \cdot \text{sign}(g_1)$—a badly skewed **3×** step bias (and tiny $m_1$ compared to $g_1$)! Dividing by $1 - \beta_1^1 = 0.1$ and $1 - \beta_2^1 = 0.001$ restores unbiased $\hat{m}_1 = g_1$ and $\hat{v}_1 = g_1^2$.
> </details>
