---
id: AI-09.02
title: "Gaussian mixtures and EM"
level: L5
hard: true
prereqs: ["AI-09.01", "PRB-01"]
cues: ["GMM", "Gaussian mixture model", "EM algorithm", "Expectation-Maximisation", "soft clustering", "responsibilities", "latent variables", "BIC AIC", "covariance collapse"]
---

> [!story] Soft membership when clouds overlap
> In k-means, every point belongs 100% to *one* cluster, and every cluster is forced to be an equal-sized sphere. What if your data comes from two overlapping oval clouds—one wide and tilted, one small and dense? A **Gaussian Mixture Model (GMM)** says each point carries a **probability** of belonging to each oval (say 70% cluster A, 30% cluster B).

### The GMM generative model

Assume each data point $x_i \in \mathbb{R}^d$ was drawn from one of $K$ multivariate Gaussian components with mixing weights $\pi_k$ ($\sum_k \pi_k = 1$), means $\mu_k$, and covariance matrices $\Sigma_k$:

$$p(x_i \mid \theta) = \sum_{k=1}^{K} \pi_k\, \mathcal{N}(x_i \mid \mu_k, \Sigma_k)$$

We want parameters $\theta = \{\pi_k, \mu_k, \Sigma_k\}$ maximising the data **log-likelihood**:

$$\ell(\theta) = \sum_{i=1}^{n} \log\!\left(\sum_{k=1}^{K} \pi_k\, \mathcal{N}(x_i \mid \mu_k, \Sigma_k)\right)$$

Because the `log` wraps around a **sum**, taking derivatives yields no closed-form solution! If we *knew* which hidden component $z_i \in \{1 \dots K\}$ generated each point, MLE would be trivial (just sample mean, covariance, and fraction!).

### Expectation–Maximisation (EM)

**EM (Dempster–Laird–Rubin, 1977)** handles latent variables $z_i$ by alternating two simple closed-form steps:

1. **E-step (compute soft responsibilities $\gamma_{i,k} = P(z_i = k \mid x_i, \theta)$):**
   Apply Bayes' rule to every point $i$ and cluster $k$:
   $$\gamma_{i,k} = \frac{\pi_k\, \mathcal{N}(x_i \mid \mu_k, \Sigma_k)}{\sum_{j=1}^{K} \pi_j\, \mathcal{N}(x_i \mid \mu_j, \Sigma_j)}$$
   Notice each row sums to `1.0`.

2. **M-step (weighted MLE updates using responsibilities):**
   Let $N_k = \sum_{i=1}^{n} \gamma_{i,k}$ be the effective number of points in cluster $k$:
   $$\pi_k^{\text{new}} = \frac{N_k}{n}, \qquad \mu_k^{\text{new}} = \frac{1}{N_k} \sum_{i=1}^{n} \gamma_{i,k}\, x_i, \qquad \Sigma_k^{\text{new}} = \frac{1}{N_k} \sum_{i=1}^{n} \gamma_{i,k}\, (x_i - \mu_k^{\text{new}})(x_i - \mu_k^{\text{new}})^\top$$

> [!why] Why EM *never* decreases log-likelihood
> By **Jensen's inequality**, the E-step constructs a tight **lower bound (ELBO)** touching the true log-likelihood $\ell(\theta)$ at the current parameters $\theta^{(t)}$. The M-step maximises that exact lower bound—forcing $\ell(\theta^{(t+1)}) \ge \ell(\theta^{(t)})$ monotonically on *every single iteration* until reaching a local maximum!

### k-means as a special limit of GMM

Fix every covariance matrix to $\Sigma_k = \sigma^2 I$ (equal spheres) and let $\sigma^2 \to 0$. The responsibilities $\gamma_{i,k}$ harden into crisp `0/1` assignments to the closest mean, and EM becomes **literally identical to k-means**!

### Practical traps & choosing $K$

- **Covariance collapse (singularity):** If a single Gaussian parks onto one point $x_i$, shrinking $\Sigma_k \to 0$ sends its density peak to $+\infty$! Fix: add a small regularisation floor $\Sigma_k \leftarrow \Sigma_k + \epsilon I$ (default `reg_covar=1e-6`).
- **Choosing $K$:** Unlike k-means inertia, GMM gives a real probabilistic likelihood, so use **BIC** ($\text{BIC} = p \ln n - 2\ell(\hat{\theta})$) or **AIC** ($2p - 2\ell(\hat{\theta})$) to penalise extra components (lower is better; BIC penalises complexity harder!).

> [!pause] Check your understanding
> During the M-step of a GMM with $n = 100$ points, cluster 2 gets responsibilities summing to $N_2 = 25$. What is the updated mixing weight $\pi_2^{\text{new}}$?
>
> <details class="answer">
> <summary>Show answer</summary>
> $\pi_2^{\text{new}} = \frac{N_2}{n} = \frac{25}{100} = \mathbf{0.25}$! And note all mixing weights automatically sum to `1.0` because $\sum_k N_k = \sum_i \sum_k \gamma_{i,k} = n$.
> </details>
