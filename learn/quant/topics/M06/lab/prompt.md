# Lab · Two fits and a callable

Smile quotes (spot `S = 100`, expiry `T = 1` year, rate `r = 0.05`, quoted in implied volatility %):
- Strike **90**: **24%**
- Strike **100**: **20%**
- Strike **110**: **18%**

Specify your moneyness coordinate explicitly: use `x = K/S − 1` (and note how it differs from `ln(K/F)` with `F = S e^{rT}`).

1. Fit `σ(x) = a + b x + c x²` to the three quotes (`90/100/110` at `24/20/18%`). Fit a second linear model with `c = 0` by least squares.
2. Check both fits against quotes of half-width 1.2 volatility points.
3. Evaluate implied volatilities at strikes 70 and 130 under each fit and report the spread (and price the corresponding calls).
4. Simulate paths for a **4-exercise-date Bermudan put** (`S0 = 100, K = 100, r = 0.05, σ = 0.20, T = 1.0`). Fit the exercise regression on one independent path set (`seed 1`, `50,000` paths) and value on two separate held-out sets (`seed 2` and `seed 3`, `50,000` paths each), reporting standard errors.
5. Compare both Monte Carlo estimates against a binomial tree allowing exercise at **only those same four dates**.
