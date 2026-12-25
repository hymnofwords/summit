---
id: AI-04.03
title: "Logistic regression and cross-entropy"
level: L4
hard: false
prereqs: ["AI-04.01", "PRB-01"]
cues: ["logistic regression", "sigmoid function", "log-odds", "logit", "binary cross-entropy", "log loss", "softmax regression", "multinomial logistic regression", "convex classification", "decision boundary"]
---

> [!story] Turning any score into a probability
> A linear score $z = w^\top x + b$ ranges from $-\infty$ to $+\infty$—awkward when you want to report *"probability this email is spam."* The **sigmoid function** gracefully squashes the entire real line into $(0, 1)$, giving a clean probabilistic classifier with a globally convex loss.

### Model: sigmoid and log-odds

Despite its name, **logistic regression** is a **classification** algorithm. It maps input $x \in \mathbb{R}^d$ to predicted probability $\hat{p} = P(y = 1 \mid x)$ via:

$$\hat{p} = \sigma(w^\top x + b), \qquad \text{where } \sigma(z) = \frac{1}{1 + e^{-z}}$$

Useful properties of the sigmoid:
- $\sigma(0) = 0.5$, $\sigma(z) \to 1$ as $z \to +\infty$, $\sigma(z) \to 0$ as $z \to -\infty$.
- **Symmetry:** $\sigma(-z) = 1 - \sigma(z)$.
- **Clean derivative:** $\sigma'(z) = \sigma(z)\bigl(1 - \sigma(z)\bigr)$.
- **Log-odds (logit) interpretation:** $\log \frac{\hat{p}}{1 - \hat{p}} = w^\top x + b$. So each unit increase in feature $x_j$ adds $w_j$ to the log-odds (multiplying the odds by $e^{w_j}$!).

Predicting class `1` when $\hat{p} \ge 0.5$ corresponds to $w^\top x + b \ge 0$—a **linear hyperplane decision boundary**! (Adjusting the threshold from $0.5$ trades precision against recall without retraining.)

### Why cross-entropy (log loss) instead of MSE?

If you plug $\hat{p} = \sigma(w^\top x + b)$ into Mean Squared Error, the objective becomes **non-convex** with flat plateaus where gradients vanish. Instead, maximise the **Bernoulli log-likelihood** of the labels $y_i \in \{0, 1\}$ (equivalently, minimise negative log-likelihood, called **binary cross-entropy**):

$$L(w, b) = -\frac{1}{n} \sum_{i=1}^{n} \Bigl[y_i \log \hat{p}_i + (1 - y_i) \log(1 - \hat{p}_i)\Bigr]$$

Look at how fiercely cross-entropy punishes *confident mistakes*: if true $y = 1$ and the model predicts $\hat{p} = 0.001$, loss is $-\log(0.001) \approx 6.9$!

### The remarkably clean gradient

Differentiating cross-entropy with respect to $w$ and $b$ cancels $\sigma'(z)$ completely, yielding the exact same residual shape as linear regression:

$$\nabla_w L = \frac{1}{n} \sum_{i=1}^{n} (\hat{p}_i - y_i)\, x_i, \qquad \frac{\partial L}{\partial b} = \frac{1}{n} \sum_{i=1}^{n} (\hat{p}_i - y_i)$$

Moreover, the Hessian $H = \frac{1}{n} X^\top D X$ (where $D_{ii} = \hat{p}_i(1 - \hat{p}_i) > 0$) is **positive semidefinite everywhere**, so binary cross-entropy is **globally convex**—gradient descent (or Newton's method / L-BFGS) always finds the unique global minimum (add $L_2$ penalty $\frac{\lambda}{2}\|w\|_2^2$ so weights can't diverge to $\pm\infty$ on linearly separable data!).

### Multi-class extension: Softmax regression

For $K$ mutually exclusive classes, learn $K$ weight vectors $w_1, \dots, w_K$ producing **logits** $z_k = w_k^\top x + b_k$, and normalise with **softmax**:

$$P(y = k \mid x) = \frac{e^{z_k}}{\sum_{j=1}^{K} e^{z_j}}$$

(In code, always subtract $\max_j z_j$ from every logit before calling `exp` to prevent overflow!) Minimise categorical cross-entropy $-\frac{1}{n}\sum_i \log P(y = y_i \mid x_i)$. Notice softmax with $K = 2$ reduces cleanly to the sigmoid!

> [!pause] Check your understanding
> On a linearly separable dataset, why must you add $L_2$ regularisation to logistic regression if you run gradient descent for many epochs?
>
> <details class="answer">
> <summary>Show answer</summary>
> Without regularisation, scaling any separating $(w, b)$ up by $t \to +\infty$ pushes predicted probabilities strictly closer to `0` and `1`, driving cross-entropy asymptotically to `0`! So no finite minimiser exists—weights diverge to infinity and probabilities become dangerously overconfident.
> </details>
