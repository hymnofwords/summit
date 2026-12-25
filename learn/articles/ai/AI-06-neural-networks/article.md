## The 60-second version

A **multilayer perceptron (MLP)** stacks simple linear layers ($z = Wx + b$) separated by nonlinear **activation functions** (like **ReLU** or **GELU**). Without nonlinearities, 100 stacked layers collapse to a single linear matrix! With just one hidden layer of enough width, MLPs are **universal function approximators** ([[AI-06.01]]).

**Backpropagation** is simply **reverse-mode automatic differentiation**—applying the calculus chain rule backwards through the computation graph once to compute the exact gradient of the loss with respect to *all* millions of weights in roughly the cost of two forward passes ([[AI-06.02]]).

Training runs mini-batch stochastic gradient descent. Adding **momentum** damps oscillations across ravines, and **Adam / AdamW** adapts per-parameter step sizes with bias-corrected moving averages of gradients and squared gradients ([[AI-06.03]]). Finally, **Xavier/He initialisation**, **BatchNorm / LayerNorm**, **dropout**, and **weight decay** keep gradients healthy and models generalising ([[AI-06.04]]).

## Use this when

**Learning rich internal representations automatically** from raw pixels, audio waveforms, text tokens, or high-dimensional continuous embeddings ([[AI-06.01]], [[AI-07]], [[AI-08]]).

**Writing custom differentiable layers** inside PyTorch/JAX—understanding backprop lets you debug vanishing/exploding gradients and NaNs fast ([[AI-06.02]]).

**Stabilising training runs** with AdamW, cosine LR decay, proper initialisation, and normalisation layers ([[AI-06.03]], [[AI-06.04]]).

**Not this topic:** small/medium tabular datasets often train faster and score higher with gradient-boosted trees ([[AI-05]]).

### From inputs to one prediction

A tiny unit gives two points for each completed exercise, one for each review and subtracts five. With two exercises and three reviews the score is two. What if you skip one exercise?

The score drops to zero because the exercise weight is two. A ReLU activation keeps positive scores and maps everything below zero to zero. Skip another exercise and the raw score becomes negative two, yet the output stays zero. The activation changes how a change in input travels through the network.

## When you're stuck on a problem like this

1. **Always sanity-check by overfitting a tiny batch of 8 examples to ~0 loss.** If it can't, you have a bug (wrong loss sign, detached gradient, bad learning rate, softmax applied twice!).
2. **Loss stays flat near random guessing?** Check learning rate (sweep $10^{-5}$ to $10^{-1}$), weight initialisation, dead ReLUs, and data normalisation ([[AI-06.04]]).
3. **Loss explodes to `NaN`?** Lower the LR, add **gradient norm clipping**, check for `log(0)` / division by zero, and inspect inputs for NaNs.
4. **Train loss plummeting while val loss climbs?** Add **weight decay (AdamW)**, **dropout**, data augmentation, or early stopping ([[AI-06.04]]).

### Three classic pitfalls

**Passing softmax probabilities into PyTorch's `CrossEntropyLoss`.** It already applies `log_softmax` internally! Pass raw **logits**, or gradients vanish and accuracy stalls.

**Forgetting `model.eval()` at validation/test time.** BatchNorm must switch to running mean/variance, and Dropout must turn off completely during inference!

**Confusing L2 regularisation with decoupled weight decay inside Adam.** Naive L2 gets rescaled by Adam's adaptive denominator; always use **AdamW** (decoupled weight decay)!

## Cheat card

| component | formula |
|---|---|
| ReLU | $\max(0, z)$ (derivative `1` if $z > 0$, `0` else) |
| GELU | $z \cdot \Phi(z)$ (smooth ReLU used in Transformers) |
| Backprop linear layer ($y = Wx + b$) | $\frac{\partial L}{\partial W} = \delta x^\top$, $\;\frac{\partial L}{\partial b} = \delta$, $\;\frac{\partial L}{\partial x} = W^\top \delta$ |
| SGD with momentum | $v \leftarrow \beta v + g$, $\;\theta \leftarrow \theta - \eta v$ |
| AdamW update | $\hat{m} = \frac{m}{1-\beta_1^t}$, $\;\hat{v} = \frac{v}{1-\beta_2^t}$, $\;\theta \leftarrow (1-\eta\lambda)\theta - \eta\frac{\hat{m}}{\sqrt{\hat{v}}+\epsilon}$ |
| He init (for ReLU) | $\text{Var}(W) = 2 / n_{\text{in}}$ |
| Xavier/Glorot init (tanh/sigmoid) | $\text{Var}(W) = 2 / (n_{\text{in}} + n_{\text{out}})$ |
| LayerNorm / BatchNorm | $\gamma \frac{x - \mu}{\sqrt{\sigma^2 + \epsilon}} + \beta$ (LayerNorm over features; BatchNorm over batch) |

**Check you have it.** You should be able to explain why XOR requires a hidden layer, backpropagate a 2-layer network by hand, derive Adam's bias correction, and contrast BatchNorm with LayerNorm at inference time.
