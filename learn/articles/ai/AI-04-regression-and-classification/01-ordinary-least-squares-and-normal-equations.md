---
id: AI-04.01
title: "Ordinary least squares and normal equations"
level: L4
hard: false
prereqs: ["AI-01", "PRB-01"]
cues: ["linear regression", "ordinary least squares", "OLS", "normal equations", "residual sum of squares", "gradient descent linear regression", "Gauss-Markov theorem", "R squared", "QR decomposition", "multicollinearity"]
---

> [!story] Fitting the cleanest line through noisy measurements
> Carl Friedrich Gauss invented least squares around 1795 to predict the orbit of the dwarf planet Ceres from a handful of noisy telescope sightings. His simple rule—**minimise the sum of squared vertical errors**—remains the bedrock of statistics and machine learning two centuries later.

![Linear regression residual fit beside logistic sigmoid decision boundary](img/overview.svg)

### Model and design matrix

Given $n$ training examples $\{(x_i, y_i)\}_{i=1}^n$ with $x_i \in \mathbb{R}^d$ and continuous target $y_i \in \mathbb{R}$, linear regression predicts:

$$\hat{y}_i = w_0 + w_1 x_{i,1} + \dots + w_d x_{i,d}$$

Stack a leading column of `1`s onto the feature matrix to form the **design matrix** $X \in \mathbb{R}^{n \times (d+1)}$, so predictions become the compact matrix-vector product $\hat{y} = Xw$.

*(Note: "linear" means linear in the **parameters $w$**! Including basis features like $x^2$, $\sin(x)$, or $x_1 x_2$ fits curved surfaces while remaining completely linear regression!)*

### Minimising squared error: the normal equations

The **residual sum of squares (RSS)** objective (proportional to Mean Squared Error, MSE) is:

$$L(w) = \|Xw - y\|_2^2 = (Xw - y)^\top (Xw - y) = w^\top X^\top X w - 2 y^\top X w + y^\top y$$

This is a **convex quadratic bowl**—any stationary point is guaranteed to be a global minimum! Taking the gradient with respect to $w$ and setting it to zero:

$$\nabla_w L(w) = 2 X^\top X w - 2 X^\top y = 0 \implies X^\top X w = X^\top y$$

These are the **normal equations**. If $X$ has full column rank (columns linearly independent, requiring $n \ge d+1$), then $X^\top X$ is symmetric positive definite and invertible:

$$\hat{w}_{\text{OLS}} = (X^\top X)^{-1} X^\top y$$

**Geometric view.** The fitted vector $\hat{y} = X\hat{w}$ is the **orthogonal projection** of $y$ onto the column space of $X$. Therefore the residual vector $r = y - X\hat{w}$ is perpendicular to every feature column: $X^\top r = 0$.

### Probabilistic interpretation & Gauss–Markov

- **Maximum likelihood:** If targets follow $y_i = w^\top x_i + \varepsilon_i$ with i.i.d. Gaussian noise $\varepsilon_i \sim \mathcal{N}(0, \sigma^2)$, maximising the log-likelihood of the data produces the **exact same OLS objective**!
- **Gauss–Markov theorem:** Whenever errors have zero mean, constant variance (homoscedasticity), and zero correlation (even without assuming Gaussianity!), $\hat{w}_{\text{OLS}}$ is the **BLUE** (Best Linear Unbiased Estimator)—no other linear unbiased estimator has smaller variance.

### Computing $\hat{w}$ in practice

> [!watch] Avoid forming $(X^\top X)^{-1}$ directly
> Computing $X^\top X$ and inverting it costs $O(nd^2 + d^3)$ and **squares the condition number** $\kappa(X^\top X) = \kappa(X)^2$, losing precision on correlated features. Use **QR decomposition** ($X = QR \implies Rw = Q^\top y$) or **SVD** (e.g. `np.linalg.lstsq`). When $d$ is huge ($d > 50{,}000$), solve with **stochastic gradient descent** instead: $w \leftarrow w - \eta \cdot \frac{2}{n} X^\top (Xw - y)$.

Measuring fit: **$R^2 = 1 - \frac{\sum (y_i - \hat{y}_i)^2}{\sum (y_i - \bar{y})^2}$** reports the fraction of target variance explained by the model (`1` = perfect, `0` = same as predicting the mean $\bar{y}$, negative = worse than predicting the mean on test data!). Remember $R^2$ *always* increases on training data when you add junk columns—only check **test $R^2$** or adjusted $R^2$!

> [!pause] Check your understanding
> What happens to $X^\top X$ if you include both `height_cm` and `height_m` (exact multiples of each other) in your feature matrix?
>
> <details class="answer">
> <summary>Show answer</summary>
> The columns become linearly dependent, making $X^\top X$ **singular** (determinant 0, non-invertible)! Infinitely many weight pairs give the exact same predictions. SVD (pseudoinverse) or Ridge regularisation ([[AI-04.02]]) resolves this cleanly.
> </details>
