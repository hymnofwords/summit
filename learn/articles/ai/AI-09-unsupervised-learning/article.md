## The 60-second version

Unsupervised learning finds structure in **unlabelled** data. **k-means** partitions points into $k$ spherical clusters by alternating nearest-centroid assignment and mean updates (seeded well with **k-means++**), while **hierarchical clustering** builds a full nested dendrogram without pre-choosing $k$ ([[AI-09.01]]).

When clusters are elongated ovals or overlap softly, **Gaussian Mixture Models (GMMs)** assign soft probabilities using the **Expectation–Maximisation (EM)** algorithm—guaranteed never to decrease data log-likelihood ([[AI-09.02]]).

For shrinking high-dimensional data, **PCA** finds orthogonal directions of maximum variance via **SVD** / eigendecomposition of the covariance matrix ([[AI-09.03]]). For *visualising* curved manifolds in 2D, **t-SNE** and **UMAP** preserve local neighbourhoods, while **autoencoders / VAEs** learn compressed nonlinear latent representations via neural bottlenecks ([[AI-09.04]]).

## Use this when

**Segmenting customers, documents, or sensor regimes** with no ground-truth labels ([[AI-09.01]], [[AI-09.02]]).

**Compressing correlated features, denoising, or speeding up downstream models** with **PCA** ([[AI-09.03]]).

**Exploring high-dimensional embeddings visually in 2D** with **t-SNE** or **UMAP**—always checking global claims carefully! ([[AI-09.04]]).

**Detecting anomalies** by scoring low GMM likelihood or high autoencoder reconstruction error ([[AI-09.02]], [[AI-09.04]]).

**Not this topic:** predicting a known category or number uses supervised learning ([[AI-04]]–[[AI-08]]).

### When the units choose the groups

You group readers by books finished and minutes spent reading. Two readers differ by three books and sixty minutes. Which difference dominates ordinary straight-line distance?

Sixty contributes far more than three once you square both differences. Convert minutes to hours and the same gap becomes one. The people stayed the same, yet their apparent similarity changed. Scaling each feature by its typical spread is one way to make the choice of units less influential before clustering.

## When you're stuck on a problem like this

1. **Always standardise features before k-means, PCA, and t-SNE!** Unscaled dollar values completely drown out binary or percentage features ([[AI-09.01]], [[AI-09.03]]).
2. **Always run k-means with `k-means++` and multiple random restarts**—plain random init gets trapped in bad local minima ([[AI-09.01]]).
3. **Never measure cluster sizes or inter-cluster distances on a t-SNE plot!** Only *local* neighbourhoods carry meaning in t-SNE ([[AI-09.04]]).
4. **Fit PCA on training data only** (to avoid leakage), and pick $k$ components by cumulative **explained variance** (e.g. 95%) ([[AI-09.03]]).

### Three classic pitfalls

**Using k-means on non-convex shapes (concentric rings, moons).** k-means draws straight Voronoi boundaries; use **DBSCAN** or spectral clustering instead!

**Forgetting to centre data ($X - \mu$) before PCA.** Without centring, PC1 points straight at the dataset's mean instead of its direction of maximum variance!

**Singularity collapse in unregularised GMMs.** A Gaussian shrinking onto a single data point drives variance $\to 0$ and log-likelihood $\to +\infty$; always add a small diagonal floor $\epsilon I$ to covariances!

## Cheat card

| method | objective / key formula | notes |
|---|---|---|
| k-means | $\min \sum_{j=1}^k \sum_{x \in C_j} \|x - \mu_j\|_2^2$ | hard, spherical, $O(nkd \cdot \text{iters})$ |
| k-means++ | pick next centre $\propto D(x)^2$ | $O(\log k)$-approx in expectation |
| GMM / EM | E: responsibilities $\gamma_{ik}$; M: update $\pi_k, \mu_k, \Sigma_k$ | soft, elliptical; monotonic log-likelihood |
| PCA | top-$k$ eigenvectors of $\Sigma = \frac{1}{n-1} X_c^\top X_c$ (via SVD) | linear, orthogonal, max variance |
| t-SNE | $\min D_{\text{KL}}(P \| Q)$ (Gaussian high-D, Student-$t$ low-D) | local structure only; perplexity 5–50 |
| VAE loss | $\mathbb{E}[\log p(x \mid z)] - D_{\text{KL}}(q(z \mid x) \,\|\, \mathcal{N}(0, I))$ | generative latent space + reparam trick |

**Check you have it.** You should be able to trace one iteration of k-means, write the EM E-step and M-step for a 1D GMM, connect PCA eigenvectors to SVD singular vectors, and explain the VAE reparameterisation trick.
