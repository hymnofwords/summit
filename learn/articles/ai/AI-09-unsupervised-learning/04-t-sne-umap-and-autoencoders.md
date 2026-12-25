---
id: AI-09.04
title: "t-SNE, UMAP and autoencoders"
level: L5
hard: false
prereqs: ["AI-09.03", "AI-06.01"]
cues: ["t-SNE", "perplexity", "crowding problem", "Student t distribution", "UMAP", "autoencoder", "variational autoencoder", "VAE", "reparameterisation trick", "latent space"]
---

> [!story] Unrolling a Swiss roll onto a flat table
> Linear PCA crushes a rolled-up Swiss roll like a steamroller, mashing distant layers together. **Nonlinear dimensionality reduction** (t-SNE, UMAP) preserves who lives next to whom along the *surface* of the sheet—while **autoencoders** train a neural network to squeeze data through a narrow bottleneck and rebuild it faithfully.

### t-SNE: preserving local neighbourhoods

**t-Distributed Stochastic Neighbor Embedding (van der Maaten & Hinton, 2008)** converts distances into **neighbour probabilities**:
1. **In high dimensions:** Place a Gaussian centred on each point $x_i$ to get conditional probability $p_{j|i} \propto \exp(-\|x_i - x_j\|^2 / 2\sigma_i^2)$ (bandwidth $\sigma_i$ tuned per point to match a target effective neighbour count called **perplexity**, typically 5–50). Symmetrise $p_{ij} = \frac{p_{j|i} + p_{i|j}}{2n}$.
2. **In 2D/3D low dimensions:** Use a **heavy-tailed Student-$t$ distribution** (1 degree of freedom — Cauchy!):
   $$q_{ij} \propto \left(1 + \|y_i - y_j\|^2\right)^{-1}$$
   *Why heavy tails?* To solve the **crowding problem**! A sphere in 100D has vastly more volume than a circle in 2D, so moderately distant points would crush together. The Student-$t$ heavy tail lets moderately distant points sit comfortably far apart while keeping true close neighbours tight!
3. **Optimise** 2D coordinates $y_i$ by gradient descent to minimise **KL divergence** $D_{\text{KL}}(P \| Q) = \sum_{i \neq j} p_{ij} \log \frac{p_{ij}}{q_{ij}}$.

> [!watch] Four rules for reading t-SNE plots honestly
> 1. **Cluster sizes mean nothing** (perplexity equalises local densities!).
> 2. **Distances *between* separated clusters mean nothing.**
> 3. **Random noise can look like islands** at low perplexity—always try multiple perplexities (e.g. 5, 30, 50)!
> 4. **No parametric transform:** you can't cheaply project brand-new test points into an existing t-SNE plot (unlike PCA or autoencoders).

### UMAP (Uniform Manifold Approximation and Projection)

**UMAP (McInnes et al., 2018)** builds a fuzzy nearest-neighbour graph in high dimensions and optimises a low-D graph using cross-entropy loss (`n_neighbors`, `min_dist`). It is **dramatically faster** than t-SNE on large datasets ($10^5$+ points), supports `.transform()` on new points, and typically preserves slightly more global layout—though still primarily a **visualisation** tool!

### Autoencoders & Variational Autoencoders (VAEs)

An **autoencoder** trains an MLP/CNN **encoder** $z = f_\theta(x)$ that compresses input $x \in \mathbb{R}^d$ into a low-dimensional **bottleneck latent code** $z \in \mathbb{R}^k$ ($k \ll d$), paired with a **decoder** $\hat{x} = g_\phi(z)$ minimising reconstruction loss $\|x - \hat{x}\|_2^2$. *(A linear autoencoder learns the exact same subspace as PCA!)*

Plain autoencoders leave awkward "holes" in latent space—picking a random $z$ produces nonsense. A **Variational Autoencoder (VAE, Kingma & Welling 2013)** makes the latent space smooth and **generative**:
- The encoder outputs a **distribution** $\mathcal{N}(\mu(x), \sigma^2(x))$ rather than a single point.
- **Reparameterisation trick** (keeps gradients flowing through random sampling!):
  $$z = \mu(x) + \sigma(x) \odot \varepsilon, \qquad \varepsilon \sim \mathcal{N}(0, I)$$
- **ELBO loss** balances faithful reconstruction against a KL leash pulling posteriors toward the standard Gaussian prior $\mathcal{N}(0, I)$:
  $$\mathcal{L}_{\text{VAE}} = \|x - \hat{x}\|^2 + \beta\, D_{\text{KL}}\bigl(\mathcal{N}(\mu, \sigma^2) \,\|\, \mathcal{N}(0, I)\bigr)$$

Sampling fresh $z \sim \mathcal{N}(0, I)$ and running the decoder now generates smooth, novel samples!

> [!pause] Check your understanding
> In a VAE, why can't you just call `z = sample_normal(mu, sigma)` directly inside backpropagation without the reparameterisation trick `z = mu + sigma * eps`?
>
> <details class="answer">
> <summary>Show answer</summary>
> A random sampling node has **no derivative** with respect to $\mu$ and $\sigma$, blocking backpropagation! Moving the randomness into an external parameter-free noise variable $\varepsilon \sim \mathcal{N}(0, I)$ makes $z$ a plain smooth differentiable function of $\mu$ and $\sigma$ ($\partial z/\partial \mu = 1$, $\partial z/\partial \sigma = \varepsilon$)!
> </details>
