# Lab solution

### Scores (seed `105`, percent-squared units)

| Forecast | Eval `60..2999` QLIKE | Eval `60..2999` MSE | Final `2400..2999` QLIKE | Final `2400..2999` MSE |
|---|---:|---:|---:|---:|
| `rolling_60` | 1.9582 | 82.61 | 1.6708 | 33.99 |
| `ewma_0.94` | 1.8905 | 77.44 | 1.5948 | 30.04 |
| `garch(0.05, 0.08, 0.90)` | 1.8774 | 76.62 | 1.5657 | 28.90 |
| **`true_gjr`** | **1.8576** | **73.42** | **1.5382** | **28.29** |
| *Bug: update before scoring* | *1.7513* | *64.85* | *1.4487* | *24.08* |

The ranking matches the design on both windows: `true_gjr` best, then plain GARCH, then EWMA, then 60-day rolling variance. The lookahead bug drops QLIKE by over `0.10` and MSE by `8.6` points, artificially beating even the true data-generating process.

Daily squared returns are extremely noisy (`r²` has huge kurtosis), so one short window or seed can flip rankings by chance and let extreme outliers dominate MSE. QLIKE compares ratios rather than fourth moments, making it far steadier for ranking variance forecasts.

Step 5 is left open for your own run.
