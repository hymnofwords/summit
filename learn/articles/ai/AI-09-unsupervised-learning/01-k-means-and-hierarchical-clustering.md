---
id: AI-09.01
title: "k-means and hierarchical clustering"
level: L4
hard: false
prereqs: ["AI-01"]
cues: ["k-means", "Lloyd algorithm", "k-means++", "WCSS inertia", "elbow method", "silhouette score", "hierarchical clustering", "agglomerative clustering", "dendrogram", "DBSCAN"]
---

> [!story] Grouping stars without a catalogue
> Give a computer ten thousand unlabelled coordinates on a map and ask *"find the natural neighbourhoods."* **k-means** drops $k$ pins onto the map and repeatedly nudges each pin to the centre of its closest points—like magnets settling into natural clusters.

![k-means centroids shifting toward cluster means inside Voronoi regions](img/overview.svg)

### k-means (Lloyd's algorithm)

Given points $x_1, \dots, x_n \in \mathbb{R}^d$ and target cluster count $k$, **k-means** minimises the **Within-Cluster Sum of Squares (WCSS / inertia)**:

$$J(C, \mu) = \sum_{j=1}^{k} \sum_{x_i \in C_j} \|x_i - \mu_j\|_2^2$$

Finding the exact global minimum is **NP-hard**, so **Lloyd's algorithm** alternates two coordinate-descent steps:
1. **Assign:** assign each point $x_i$ to its nearest centroid $\mu_j = \arg\min_j \|x_i - \mu_j\|_2^2$.
2. **Update:** recompute each centroid as the mean of its assigned points: $\mu_j = \frac{1}{|C_j|} \sum_{x_i \in C_j} x_i$.

Both steps strictly decrease (or hold constant) $J$, and there are finitely many partitions—so k-means **always converges** in finite steps (usually quickly, though only to a **local minimum**!).

#### k-means++ initialisation (critical upgrade!)

Randomly picking initial centroids often places two centroids inside the same cluster and leaves two distant clusters merged. **k-means++ (Arthur & Vassilvitskii, 2007)** spreads seeds cleanly:
1. Choose the first centroid uniformly at random from the data.
2. For each remaining centroid, pick point $x$ with probability proportional to **$D(x)^2$** (squared distance to the *nearest* already-chosen centroid).

This tiny upgrade guarantees $O(\log k)$-approximation to the global optimum in expectation and converges much faster!

### Choosing $k$: elbow vs silhouette

- **Elbow method:** Plot WCSS vs $k$. It *always* decreases (hitting `0` at $k = n$!), so look for the "bend" where adding another cluster stops giving big drops.
- **Silhouette score ($[-1, +1]$):** For each point $i$, compare mean distance to its own cluster ($a_i$) vs nearest *other* cluster ($b_i$):
  $$s_i = \frac{b_i - a_i}{\max(a_i, b_i)}$$
  Near `+1` = crisp, well-separated clusters; near `0` = overlapping; negative = likely assigned to the wrong cluster!

### Hierarchical clustering & DBSCAN

- **Agglomerative hierarchical clustering (bottom-up):** Start with $n$ singleton clusters and repeatedly merge the two closest clusters until 1 remains, plotting a **dendrogram** tree that lets you slice *any* $k$ afterwards! Linkage choices shape clusters:
  - *Single linkage* (min distance): handles chains, sensitive to noise bridges.
  - *Complete linkage* (max distance): tight compact blobs.
  - *Ward linkage*: merges the pair giving minimum increase in total variance (closest cousin to k-means!).
- **DBSCAN (density-based):** Groups regions with $\ge \text{minPts}$ neighbours within radius $\epsilon$, discovering **arbitrary curved shapes** and automatically labelling sparse outliers as **noise** (`-1`), with zero need to pick $k$!

> [!pause] Check your understanding
> What happens if a cluster in k-means handles two concentric rings (an inner circle and an outer ring surrounding it)?
>
> <details class="answer">
> <summary>Show answer</summary>
> k-means fails completely! Because it shares the exact same centroid (the origin) for both rings, it slices the rings right down the middle like a pie into two half-rings. Use **DBSCAN**, spectral clustering, or polar coordinates instead!
> </details>
