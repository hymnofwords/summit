---
id: AI-05.04
title: "AdaBoost, gradient boosting and XGBoost"
level: L5
hard: true
prereqs: ["AI-05.03", "AI-04.03"]
cues: ["boosting", "AdaBoost", "gradient boosting", "GBDT", "pseudo-residuals", "XGBoost", "LightGBM", "CatBoost", "second-order Taylor expansion", "shrinkage learning rate"]
---

> [!story] Turning weak students into a champion team
> Bagging trains strong experts independently in parallel and averages them. **Boosting** trains a relay race of **weak learners** (often tiny decision stumps or depth-3 trees) **sequentially**: learner 2 focuses obsessively on the exact mistakes learner 1 made; learner 3 fixes what learners 1 and 2 still missed. Combined, hundreds of humble trees build razor-sharp decision boundaries.

### AdaBoost: reweighting hard examples

In **Adaptive Boosting (Freund & Schapire, 1997)** for binary labels $y_i \in \{-1, +1\}$:
1. Start with uniform sample weights $w_i = 1/n$.
2. For rounds $t = 1 \dots T$:
   - Fit a weak learner $h_t(x) \in \{-1, +1\}$ minimising weighted error $\epsilon_t = \sum_{h_t(x_i) \neq y_i} w_i$.
   - Give $h_t$ a voting weight based on its accuracy:
     $$\alpha_t = \frac{1}{2} \ln\!\left(\frac{1 - \epsilon_t}{\epsilon_t}\right)$$
     (Better than random $\epsilon_t < 0.5 \implies \alpha_t > 0$.)
   - Update sample weights: **boost misclassified points**, shrink correct ones:
     $$w_i \leftarrow w_i \exp(-\alpha_t y_i h_t(x_i))$$
     then renormalise $\sum w_i = 1$.
3. Final prediction: $\hat{y}(x) = \text{sign}\!\left(\sum_{t=1}^T \alpha_t h_t(x)\right)$.

*(Mathematically, AdaBoost performs coordinate descent on **exponential loss** $\sum_i e^{-y_i F(x_i)}$—making it sensitive to mislabelled outliers, whose weights explode!)*

### Gradient Boosting (GBDT): gradient descent in function space

**Gradient Boosting (Friedman, 2001)** generalises boosting to **any differentiable loss** $L(y, F(x))$ (MSE, Huber, cross-entropy, Poisson, ranking loss):

1. Initialise constant model $F_0(x) = \arg\min_c \sum_{i=1}^n L(y_i, c)$.
2. For boosting rounds $m = 1 \dots M$:
   - Compute **pseudo-residuals** (the negative gradient of the loss with respect to current predictions!):
     $$r_{i,m} = -\left[\frac{\partial L(y_i, F(x_i))}{\partial F(x_i)}\right]_{F = F_{m-1}}$$
     *(Check: for MSE $L = \frac{1}{2}(y - F)^2$, the pseudo-residual is literally the residual $y_i - F_{m-1}(x_i)$! For log-loss, it is $y_i - \hat{p}_i$!)*
   - Fit a shallow regression tree $h_m(x)$ to predict the pseudo-residuals $r_{i,m}$.
   - Update with **shrinkage (learning rate $\eta \in (0, 1]$)**:
     $$F_m(x) = F_{m-1}(x) + \eta\, h_m(x)$$

Small $\eta$ (like `0.03`–`0.1`) slows learning, pairs with more trees $M$ (chosen by **early stopping** on validation loss), and strongly reduces overfitting!

### XGBoost: second-order Taylor gains & regularisation

**XGBoost** (Chen & Guestrin, 2016) takes Gradient Boosting to the next level using Newton's method (both **first** and **second** derivatives!):

For each row $i$, compute gradient $g_i = \partial_{\hat{y}} L(y_i, \hat{y})$ and Hessian $h_i = \partial_{\hat{y}}^2 L(y_i, \hat{y})$. Add explicit complexity regularisation $\Omega(f_t) = \gamma T + \frac{1}{2}\lambda \sum_{j=1}^T w_j^2$ ($T$ leaves, leaf score $w_j$).

For each leaf $j$ containing sample set $I_j$, let $G_j = \sum_{i \in I_j} g_i$ and $H_j = \sum_{i \in I_j} h_i$. Expanding loss to second order gives a **closed-form optimal leaf weight** and **exact split gain**:

$$w_j^* = -\frac{G_j}{H_j + \lambda}, \qquad \text{Gain} = \frac{1}{2}\left[\frac{G_L^2}{H_L + \lambda} + \frac{G_R^2}{H_R + \lambda} - \frac{(G_L + G_R)^2}{H_L + H_R + \lambda}\right] - \gamma$$

Modern siblings push speed and categoricals even further:
- **LightGBM:** **histogram binning** (255 bins per feature) + **leaf-wise** growth (splits the leaf with largest gain instead of level-by-level) for massive speed on large tables.
- **CatBoost:** **oblivious (symmetric) trees** (same split across an entire level, acting as strong regularisation) + ordered target encoding for categorical features without leakage.

> [!pause] Check your understanding
> In XGBoost, what does raising $\lambda$ do to the optimal leaf weight $w_j^* = -G_j / (H_j + \lambda)$ when a leaf contains only a few samples (small $H_j$)?
>
> <details class="answer">
> <summary>Show answer</summary>
> It shrinks $w_j^*$ strongly toward **`0`**, preventing small noisy leaves from making extreme predictions! Meanwhile leaves with lots of evidence (large $H_j$) are barely shrunk.
> </details>
