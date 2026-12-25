---
id: AI-06.02
title: "Backpropagation and automatic differentiation"
level: L4
hard: true
prereqs: ["AI-06.01"]
cues: ["backpropagation", "chain rule", "automatic differentiation", "reverse-mode autodiff", "forward-mode autodiff", "computation graph", "vanishing gradient", "exploding gradient", "gradient checking"]
---

> [!story] The one-pass miracle behind deep learning
> Suppose a network has 1 billion weights ($W$) and outputs a single scalar loss $L$. Estimating every partial derivative $\partial L / \partial w_i$ by finite differences requires **1 billion forward passes** per training step—completely impossible! **Backpropagation** computes *all 1 billion exact gradients simultaneously* in roughly **two forward passes** of compute.

### Reverse-mode automatic differentiation

Every neural network forward pass builds a directed acyclic **computation graph** of primitive ops (`+`, `*`, `matmul`, `ReLU`, `exp`, `log`). Each node $v$ only needs to know its **local derivative** $\frac{\partial v}{\partial u}$ with respect to each direct input $u$.

Define the **upstream gradient (adjoint)** of node $v$ as $\bar{v} = \frac{\partial L}{\partial v}$.
- **Seed at output:** $\bar{L} = \frac{\partial L}{\partial L} = 1$.
- **Walk graph in reverse topological order:** For each node $v$ that uses input $u$, add the chain-rule contribution:
  $$\bar{u} \;\mathrel{+}=\; \bar{v} \cdot \frac{\partial v}{\partial u}$$

> [!why] Why `+=` (accumulate), never `=`!
> If a variable $u$ feeds into **two** branches (like a residual skip connection or a shared weight in an RNN/Transformer), the multivariable chain rule sums all paths from $L$ back to $u$. Overwriting with `=` instead of accumulating with `+=` is the #1 bug when implementing autodiff by hand!

### Three essential local backward rules

| forward op | backward rule (given upstream $\bar{z}$) | intuition |
|---|---|---|
| `z = x + y` | $\bar{x} \mathrel{+}= \bar{z}$, $\;\bar{y} \mathrel{+}= \bar{z}$ | **gradient distributor** (copies upstream equally) |
| `z = x * y` | $\bar{x} \mathrel{+}= \bar{z} \cdot y$, $\;\bar{y} \mathrel{+}= \bar{z} \cdot x$ | **swapper** (multiplies by the *other* input) |
| `z = max(0, x)` | $\bar{x} \mathrel{+}= \bar{z}$ if $x > 0$ else `0` | **gradient router/gate** |

#### Vectorised dense layer backward pass

For a mini-batch matrix $X \in \mathbb{R}^{B \times d_{\text{in}}}$, weights $W \in \mathbb{R}^{d_{\text{in}} \times d_{\text{out}}}$, bias $b \in \mathbb{R}^{d_{\text{out}}}$, and forward $Z = XW + b$, given upstream $\delta = \frac{\partial L}{\partial Z} \in \mathbb{R}^{B \times d_{\text{out}}}$:

$$\frac{\partial L}{\partial W} = X^\top \delta, \qquad \frac{\partial L}{\partial b} = \sum_{i=1}^{B} \delta_i, \qquad \frac{\partial L}{\partial X} = \delta W^\top$$

Notice the shapes check out automatically! And notice **caching activations** $X$ from the forward pass is what eats GPU VRAM during training (inference never needs to cache them!).

*(Reverse-mode autodiff shines when `num_inputs >> num_outputs`—like 1B weights $\to$ 1 scalar loss! When `num_inputs << num_outputs`, **forward-mode** autodiff wins instead.)*

### Vanishing and exploding gradients

During backprop through $L$ layers, the gradient multiplies together a chain of $L$ Jacobians:

$$\frac{\partial L}{\partial h^{(1)}} = \frac{\partial L}{\partial h^{(L)}} \prod_{\ell=2}^{L} \frac{\partial h^{(\ell)}}{\partial h^{(\ell-1)}}$$

- If those Jacobian factors have typical norm **$< 1$** (e.g. saturated sigmoids where max $\sigma'(z) = 0.25$!), $0.25^{20} \approx 10^{-12}$: **vanishing gradients**—early layers freeze!
- If they have norm **$> 1$**, $2^{20} \approx 10^6$: **exploding gradients**—weights blow up to `NaN`!

**Debugging check:** Verify any custom backward pass numerically using central finite differences on a tiny float64 tensor:
$$\frac{f(\theta + \epsilon) - f(\theta - \epsilon)}{2\epsilon} \approx \nabla_\theta f \qquad (\epsilon \approx 10^{-5},\text{ rel error} < 10^{-7})$$

> [!pause] Check your understanding
> In a tiny scalar graph `a = x * y; L = a + x` with `x = 2, y = 3`, what is $\frac{\partial L}{\partial x}$ computed by reverse-mode autodiff?
>
> <details class="answer">
> <summary>Show answer</summary>
> Forward: `a = 6, L = 8`. Seed $\bar{L} = 1$. Through `+`: $\bar{a} = 1$, $\bar{x} = 1$. Through `*`: $\bar{x} \mathrel{+}= \bar{a} \cdot y = 1 + 3 = \mathbf{4}$, $\bar{y} = \bar{a} \cdot x = 2$. Check analytically: $L = xy + x \implies \partial L/\partial x = y + 1 = 4$!
> </details>
