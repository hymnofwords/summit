# Lab · Exact against Euler

Parameters: initial price `S0 = 100`, horizon `T = 1` year, volatility `σ = 0.80`, drift `μ = 0.08` (also compare `μ = 0.00`), `N = 50,000` paths, fixed seed `3`, and **common Gaussian shocks** `Z` across exact and Euler steps.

1. Derive the drift of `ln S` with Itô's lemma on paper.
2. Simulate GBM by both exact and Euler methods with identical shocks, `σ = 0.80`, and step sizes `dt = 1`, `1/12`, and `1/252`.
3. Count negative prices (distinguishing a single negative step from hitting a negative price at *any* step on a multi-step path). Compare exact single-step probability `Φ(−(1 + μ)/σ)` at `μ = 0.08` and `μ = 0.00`, and compare sample mean and median with theoretical formulas.
4. Check the OU exact step's long-run variance, then run Euler with `κ = 5` and `dt = 0.5`.
