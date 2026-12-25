---
id: AI-05.02
title: "Pruning, bias-variance and bagging"
level: L4
hard: false
prereqs: ["AI-05.01", "AI-04.02"]
cues: ["pre-pruning", "post-pruning", "cost-complexity pruning", "alpha pruning", "bootstrap aggregating", "bagging", "variance reduction", "out-of-bag error", "OOB"]
---

> [!story] The wisdom of diverse crowds
> Ask one eccentric expert to guess the weight of an ox and their answer might swing wildly high or low. Ask 500 independent observers and average their guesses—individual errors cancel out, producing a remarkably accurate estimate. **Bagging** applies that exact statistical trick to unstable decision trees.

### Pruning single trees

Left unchecked, a tree keeps splitting until every leaf holds 1 sample (100% training accuracy, terrible test accuracy). Two remedies control complexity:

1. **Pre-pruning (early stopping):** Halt splitting when `max_depth` is hit, `min_samples_split` is too small, `min_samples_leaf` would be violated, or impurity decrease falls below a threshold. *Risk:* stops too early on an XOR-like feature pair where the *first* split looks useless until the *second* split separates classes cleanly!
2. **Post-pruning (cost-complexity pruning, CART):** Grow the full deep tree $T_0$ first, then prune back weak subtrees by minimising:
   $$R_\alpha(T) = \text{Error}(T) + \alpha \cdot |T|$$
   where $|T|$ is the number of leaves and $\alpha \ge 0$ is chosen by cross-validation. Larger $\alpha$ trims harder!

### Bootstrap aggregating (bagging)

Even pruned single trees remain high-variance estimators. Leo Breiman's **bagging** (1996) reduces variance dramatically:

1. Draw $B$ **bootstrap samples** $D_1, \dots, D_B$, each formed by sampling $n$ examples **with replacement** from the original training set $D$ of size $n$.
2. Train a separate **deep, unpruned** tree $h_b$ on each $D_b$.
3. Aggregate predictions:
   - **Regression:** average $\hat{f}(x) = \frac{1}{B} \sum_{b=1}^B h_b(x)$.
   - **Classification:** majority vote (or average predicted class probabilities).

### Why averaging cuts variance (the exact math)

Suppose $B$ identically distributed predictors each have variance $\sigma^2$ and pairwise correlation $\rho \in [0, 1]$. The variance of their average is:

$$\text{Var}\!\left(\frac{1}{B}\sum_{b=1}^B h_b\right) = \rho \sigma^2 + \frac{1 - \rho}{B}\, \sigma^2$$

Look closely at those two terms!
- The second term $\frac{1-\rho}{B}\sigma^2$ **shrinks to zero** as you add more trees ($B \to \infty$)!
- The first term **$\rho \sigma^2$ does NOT vanish**—it sets a hard floor determined by how correlated the trees are!

That formula immediately predicts the brilliant invention of Random Forests ([[AI-05.03]]): to crush variance further, **drive $\rho$ down!**

### Out-of-bag (OOB) validation: free cross-validation

When sampling $n$ items with replacement from $n$ rows, the probability a specific row $i$ is **never picked** in a given bootstrap sample is:

$$\left(1 - \frac{1}{n}\right)^n \xrightarrow{n \to \infty} \frac{1}{e} \approx \mathbf{0.368}$$

So roughly **36.8%** of training rows are left out (**out-of-bag**) for every tree! You can predict row $i$ using *only* the ~37% of trees that never saw row $i$ during training—yielding a nearly unbiased **OOB error estimate** with zero extra training runs!

> [!pause] Check your understanding
> In the ensemble variance formula $\rho\sigma^2 + \frac{1-\rho}{B}\sigma^2$, if $\sigma^2 = 1.0$ and $\rho = 0.5$, what is the minimum possible variance even with $B = 1{,}000{,}000$ bagged trees?
>
> <details class="answer">
> <summary>Show answer</summary>
> **$0.5$**! The second term vanishes, leaving the correlation floor $\rho\sigma^2 = 0.5 \times 1.0 = 0.5$. Adding even a billion identical trees cannot break through $\rho\sigma^2$.
> </details>
