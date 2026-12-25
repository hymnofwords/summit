---
id: QT-I07.FRAME
title: "Dynamic factors and covariance"
---

You hold 100 shares. To know your risk you need how each one moves **and** how each pair moves together: 5,050 numbers. You have two years of daily data, about 500 days.

That is not nearly enough. Many of the estimates are mostly noise, and an optimiser will seek out exactly the noisy ones, finding "riskless" combinations that are nothing of the kind.

The way out is to notice that most shares move for a few shared reasons.

![Many asset returns connected to two common factors, each with its own leftover part.](figures/factors.svg)

### The five steps

1. **Principal components.** Finding the shared directions.
2. **Statistical or economic factors.** Two ways to name the drivers.
3. **Residuals.** What is left for each asset.
4. **Changing correlations.** They rise when you least want.
5. **Shrinkage and repair.** Making the matrix trustworthy.
