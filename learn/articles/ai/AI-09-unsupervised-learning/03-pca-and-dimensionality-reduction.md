---
id: AI-09.03
title: "PCA and dimensionality reduction"
level: L4
hard: false
prereqs: ["AI-01", "PRB-01"]
cues: ["PCA", "principal component analysis", "covariance matrix", "eigenvectors eigenvalues", "SVD", "explained variance ratio", "scree plot", "dimensionality reduction", "whitening"]
---

> [!story] Photographing a 3D sculpture from the most informative angle
> Imagine photographing a bicycle to fit it onto a flat postcard. Shot straight from the front, the wheels and frame overlap into an unreadable vertical stick. Shot from the **side**, you immediately see the full length, wheels, and handlebars—the single 2D angle preserving the **maximum spread (variance)** of the 3D object! **PCA** finds those exact best camera angles mathematically in any number of dimensions.

### Two equivalent goals of PCA

Given mean-centred data $X \in \mathbb{R}^{n \times d}$ (subtract column mean $\mu_j$ from every column first—and **standardise** variances if features have different units!), **Principal Component Analysis** seeks a $k$-dimensional orthonormal basis $W = [v_1, \dots, v_k] \in \mathbb{R}^{d \times k}$ ($W^\top W = I_k$):

1. **Maximum variance view:** Projecting onto $v_1$ maximises sample variance $v_1^\top \Sigma v_1$, where $\Sigma = \frac{1}{n-1} X^\top X$ is the sample covariance matrix. Each subsequent $v_j$ maximises remaining variance **orthogonal** to all earlier components.
2. **Minimum reconstruction error view:** Reconstructing $\hat{X} = X W W^\top$ minimises the squared Frobenius error $\|X - \hat{X}\|_F^2$!

Remarkably, both goals produce the **exact same solution**: the **top $k$ unit eigenvectors** of $\Sigma$, ranked by descending eigenvalues $\lambda_1 \ge \lambda_2 \ge \dots \ge \lambda_d \ge 0$!

### Computing PCA via SVD (never form $X^\top X$!)

In code, compute the **Singular Value Decomposition** of the centred matrix $X = U S V^\top$:
- The columns of $V$ (rows of $V^\top$) are the exact **principal component directions** (eigenvectors of $X^\top X$)!
- The singular values $s_j$ give the exact eigenvalues: $\lambda_j = \frac{s_j^2}{n - 1}$.
- The projected coordinates are simply $Z = X V_{:, 1:k} = U_{:, 1:k} S_{1:k}$!

Using SVD avoids squaring the condition number of $X$ ([[AI-04.01]]) and runs cleanly even when $d \gg n$!

### Explained variance ratio & choosing $k$

The fraction of total variance captured by component $j$ is:

$$\text{EVR}_j = \frac{\lambda_j}{\sum_{i=1}^{d} \lambda_i}$$

Plot cumulative $\sum_{j=1}^k \text{EVR}_j$ (**scree plot**) and pick the smallest $k$ retaining e.g. **90%–99%** of variance.

### What PCA can and cannot do

- **Great for:** removing multicollinearity, denoising, compressing 1000-D embeddings, speeding up k-NN/SVMs, visualising global linear structure in 2D/3D.
- **Blind spot 1 (unsupervised!):** Max variance $\neq$ most discriminative for classification! If class separation lives along a tiny-variance axis, PCA can throw away the exact signal you needed!
- **Blind spot 2 (strictly linear!):** On curved manifolds like a rolled-up Swiss roll, linear projections squash distinct layers on top of each other—motivating nonlinear embeddings ([[AI-09.04]]).

> [!pause] Check your understanding
> If a 10-feature standardised dataset has eigenvalues `[4.2, 2.8, 1.0, 0.5, 0.4, 0.3, 0.3, 0.2, 0.2, 0.1]`, what fraction of total variance is kept by the first **2** principal components?
>
> <details class="answer">
> <summary>Show answer</summary>
> The eigenvalues sum to `10.0` (always equal to $d$ for standardised features!). The first two sum to `4.2 + 2.8 = 7.0`, so they retain **`70%`** of total variance.
> </details>
