---
id: QT-E11.FRAME
title: "Likelihoods, transforms and tail dependence"
---

Two risk models. Each gives every asset the same behaviour on its own. Each gives about the same correlation between them, near 0.5.

In a very bad moment for the first asset (its worst 1 in 100), how often is the second also in **its** worst 1 in 100?

Under one model, about **13%** of the time. Under the other, about **28%**. Same correlation, more than twice the chance of both collapsing together. A risk report built on correlation alone cannot see the difference.

![Two clouds with similar correlation. One has many more points in the joint bottom-left corner.](figures/corner.svg)

### The five steps

1. **Convolution and transforms.** What sums look like.
2. **Joint densities and changing coordinates.** Reshaping two variables at once.
3. **Rank dependence.** Association that ignores the units and the curve.
4. **Copulas and tails.** Separating the margins from the link.
5. **Likelihood comparisons.** Choosing between models that are all wrong.
