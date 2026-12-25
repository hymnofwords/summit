---
id: AI-04.04
title: "Support vector machines and kernels"
level: L5
hard: true
prereqs: ["AI-04.03"]
cues: ["support vector machine", "SVM", "maximum margin", "support vectors", "hinge loss", "soft margin", "kernel trick", "RBF kernel", "dual formulation", "Mercer theorem"]
---

> [!story] Drawing the widest possible road between two towns
> When two classes are linearly separable, infinitely many straight lines separate them. Which one generalises best to unseen test points? The line that stays **as far away as possible** from the nearest points of *both* classes—painting the widest possible street between them. The points sitting right on the curb hold up the entire boundary: they are the **support vectors**.

### Hard-margin SVM: geometry

Label binary classes as $y_i \in \{-1, +1\}$. A hyperplane $w^\top x + b = 0$ separates the data with margin width $\frac{1}{\|w\|}$ on each side (**total street width $\frac{2}{\|w\|}$**) if we scale $(w, b)$ so that the closest points satisfy $|w^\top x_i + b| = 1$.

Maximising the street width $\frac{2}{\|w\|}$ is equivalent to solving a convex quadratic program:

$$\min_{w, b}\; \frac{1}{2} \|w\|_2^2 \qquad \text{subject to } y_i (w^\top x_i + b) \ge 1 \;\;\forall i$$

### Soft-margin SVM and hinge loss

Real data is noisy and rarely strictly separable. Introduce **slack variables** $\xi_i \ge 0$ allowing points inside the street (or misclassified) for a penalty $C > 0$:

$$\min_{w, b}\; \frac{1}{2}\|w\|_2^2 + C \sum_{i=1}^{n} \max\bigl(0,\; 1 - y_i(w^\top x_i + b)\bigr)$$

The term $\max(0, 1 - y_i f(x_i))$ is **hinge loss**:
- Correctly classified **outside** the margin ($y_i f(x_i) \ge 1$): loss = **0** (and zero gradient—these points are *completely ignored* by the solution!).
- Inside the margin or wrong ($y_i f(x_i) < 1$): loss grows linearly.

The points with $y_i f(x_i) \le 1$ are the **support vectors**—the *only* training points that determine $(w, b)$! Small $C$ tolerates violations for a wider, simpler margin; large $C$ forces tight fit on outliers (risking overfitting).

### The dual form and the kernel trick

Using Lagrange multipliers $\alpha_i \in [0, C]$, the optimal weight vector satisfies $w = \sum_{i=1}^n \alpha_i y_i x_i$ (with $\alpha_i = 0$ for non-support vectors!), and the optimisation depends on input vectors **solely through inner products $x_i^\top x_j$**:

$$\max_{\alpha}\; \sum_{i=1}^n \alpha_i - \frac{1}{2} \sum_{i,j=1}^n \alpha_i \alpha_j y_i y_j (x_i^\top x_j) \qquad \text{s.t. } 0 \le \alpha_i \le C,\; \sum_i \alpha_i y_i = 0$$

And prediction on a new point $x$ is $f(x) = \sum_{i} \alpha_i y_i (x_i^\top x) + b$.

> [!why] The kernel trick: free infinite dimensions
> Suppose data isn't linearly separable in $\mathbb{R}^d$, so you map points to a higher-dimensional feature space $\phi(x)$ (e.g. all degree-2 monomials, or even infinite-dimensional space!). Instead of ever computing $\phi(x)$ explicitly, replace every dot product with a **kernel function** $K(x, z) = \langle \phi(x), \phi(z) \rangle$!

Common valid (positive semidefinite / Mercer) kernels:

| kernel | formula $K(x, z)$ | effect |
|---|---|---|
| **Linear** | $x^\top z$ | straight hyperplane |
| **Polynomial** | $(x^\top z + c)^p$ | all feature interactions up to degree $p$ |
| **RBF (Gaussian)** | $\exp(-\gamma \|x - z\|_2^2)$ | smooth local bumps; implicit **$\infty$-dim** feature map! |

In the RBF kernel, large $\gamma$ makes bumps tiny and spiky (overfitting); small $\gamma$ makes bumps broad and smooth (underfitting). Because kernel SVMs compute an $n \times n$ Gram matrix, they shine on small-to-medium datasets ($n \le 50{,}000$) and slow down sharply for millions of rows!

> [!pause] Check your understanding
> If you delete a training point that sits far away from the decision boundary on the correct side of the margin ($y_i f(x_i) = 5$) and retrain a hard/soft-margin SVM, what happens to the decision boundary?
>
> <details class="answer">
> <summary>Show answer</summary>
> **Nothing changes!** That point is not a support vector ($\alpha_i = 0$, hinge loss and gradient both equal zero). Only moving or deleting a support vector alters the SVM boundary.
> </details>
