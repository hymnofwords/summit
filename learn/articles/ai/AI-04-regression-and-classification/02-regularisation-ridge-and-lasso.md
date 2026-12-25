---
id: AI-04.02
title: "Regularisation: ridge and lasso"
level: L4
hard: false
prereqs: ["AI-04.01"]
cues: ["ridge regression", "lasso regression", "L2 regularisation", "L1 regularisation", "elastic net", "bias-variance tradeoff", "sparsity", "feature scaling", "soft thresholding", "MAP estimation"]
---

> [!story] Taming runaway weights
> Fit a degree-15 polynomial through 16 noisy data points and the curve hits *every* dot with zero training error—while swinging wildly between $+1000$ and $-1000$ everywhere in between. Those insane swings happen because the learned weights grew huge to cancel each other out. **Regularisation** charges a tax on large weights so the model stays smooth unless the data truly demands complexity.

### Bias–variance tradeoff

Expected test error on a new example decomposes into three pieces:

$$\mathbb{E}\bigl[(y - \hat{f}(x))^2\bigr] = \underbrace{\text{Bias}[\hat{f}(x)]^2}_{\text{underfitting}} + \underbrace{\text{Var}[\hat{f}(x)]}_{\text{overfitting}} + \underbrace{\sigma^2}_{\text{irreducible noise}}$$

OLS has zero bias (if the true model is linear), but with many features or collinear columns its **variance** explodes. Adding a penalty $\lambda > 0$ introduces a tiny bit of bias to slash variance massively—lowering total test error!

### Ridge regression ($L_2$ regularisation)

**Ridge** penalises the squared Euclidean norm of the weights (excluding the intercept $w_0$!):

$$L_{\text{ridge}}(w) = \|Xw - y\|_2^2 + \lambda \sum_{j=1}^{d} w_j^2$$

Taking the gradient and setting to zero yields a **clean closed-form solution**:

$$\hat{w}_{\text{ridge}} = (X^\top X + \lambda I')^{-1} X^\top y$$

where $I'$ is the identity matrix with a `0` in entry `(0, 0)` so the intercept is unpenalised. Notice adding $\lambda > 0$ lifts every eigenvalue of $X^\top X$ by $\lambda$, making the matrix **always invertible** even when $d > n$ or features are collinear!

*(Bayesian view: Ridge is exactly **MAP estimation** with a zero-mean Gaussian prior $w_j \sim \mathcal{N}(0, \tau^2)$, where $\lambda = \sigma^2 / \tau^2$!)*

### Lasso regression ($L_1$ regularisation)

**Lasso** (*Least Absolute Shrinkage and Selection Operator*) penalises the sum of **absolute values**:

$$L_{\text{lasso}}(w) = \|Xw - y\|_2^2 + \lambda \sum_{j=1}^{d} |w_j|$$

Lasso is still convex, though $|w_j|$ has a sharp kink at $0$—so there is no general closed form (solvers use **coordinate descent** with soft-thresholding, or proximal gradient descent).

> [!picture] Why Lasso produces *exact zeros* and Ridge does not
> Rewrite regularised regression as minimising MSE subject to a budget constraint:
> - **Ridge** constrains $w$ inside a smooth **circle/sphere** $\|w\|_2^2 \le t$. The expanding elliptical MSE contours almost always touch the circle at a point *away* from the coordinate axes—so weights shrink small, rarely reaching exact `0`.
> - **Lasso** constrains $w$ inside a pointy **diamond/octahedron** $\|w\|_1 \le t$ whose sharp **corners sit directly on the coordinate axes**! Expanding MSE ellipses hit those corners constantly, snapping irrelevant weights to **exact `0.0`**!

Thus Lasso performs **automatic feature selection**, yielding compact, sparse, interpretable models.

### Elastic Net & practical rules

| property | Ridge ($L_2$) | Lasso ($L_1$) | Elastic Net ($\alpha L_1 + (1-\alpha) L_2$) |
|---|---|---|---|
| exact zeros (sparsity) | No | Yes | Yes |
| correlated feature groups | shares weight smoothly | picks one arbitrarily | keeps/drops groups together |
| closed-form solution | Yes | No | No |
| Bayesian prior | Gaussian | Laplace | mixture |

**Always standardise features** (mean 0, std 1) before applying Ridge, Lasso, or Elastic Net! Otherwise measuring house size in square millimetres vs square kilometres produces wildly different penalty scales. Choose $\lambda$ (and $\alpha$) via $k$-fold cross-validation.

> [!pause] Check your understanding
> What does Ridge regression return in the two extreme limits $\lambda = 0$ and $\lambda \to \infty$?
>
> <details class="answer">
> <summary>Show answer</summary>
> At $\lambda = 0$, Ridge reduces to ordinary least squares ($\hat{w}_{\text{OLS}}$). As $\lambda \to \infty$, the penalty crushes every slope weight $w_1 \dots w_d \to 0$, leaving only the unpenalised intercept $w_0 = \bar{y}$ (always predicting the training mean).
> </details>
