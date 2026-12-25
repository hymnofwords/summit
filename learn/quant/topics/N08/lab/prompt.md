# Lab · A small surface

Inputs (spot `S = 100`, forward `F = 100`, zero rate and dividend yield, expiry `T = 1.0` year unless stated):
- **1-year smile quotes:** strike **90** at **24%**, strike **100** at **20%**, strike **110** at **18%** implied volatility.
- **Term-structure quotes (ATM):** `T = 0.25` year at **20%** (`w = 0.0100`), `T = 1.0` year at **25%** (`w = 0.0625`).

1. Price calls from the three 1-year volatilities (`90/100/110` at `24/20/18%`) and run the three strike-arbitrage tests (bounds, monotonicity, butterfly convexity).
2. Fit a quadratic in `ln(K/F)` and check convexity of call prices on an integer strike grid from 70 to 140.
3. Interpolate in **total variance** `w(T) = σ² T` linearly between `T = 0.25` (`20%`) and `T = 1.0` (`25%`) to find total variance and implied volatility at `T = 0.50` year.
4. Move the share from 100 to 90 and revalue a 100-strike 1-year call under both **sticky strike** and **sticky delta** rules.
