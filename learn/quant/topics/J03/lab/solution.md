# Lab solution

```python
import numpy as np

L = np.array([[1, 0], [0.9, 0.2], [0, 1], [0.1, 0.9]])      # loadings on F1, F2
C = L @ L.T + 0.2 * np.eye(4)
w = np.full(4, 0.25)
print("covariance matrix:\n", C.round(2))

vol = np.sqrt(w @ C @ w)
component = w * (C @ w) / vol
print("volatility", vol.round(3), " components", component.round(4), " sum", component.sum().round(3))
print("shares", (100 * component / vol).round(1))
print("factor exposures", (w @ L).round(3))

own = 0.2 * (w ** 2).sum()
print("variance from F1, F2 and the assets themselves:", ((w @ L) ** 2).round(4), round(own, 4))

sd = np.sqrt(np.diag(C))
print("all correlations 1:", (w @ sd).round(3))
```

```text
covariance matrix:
 [[1.2  0.9  0.   0.1 ]
 [0.9  1.05 0.2  0.27]
 [0.   0.2  1.2  0.9 ]
 [0.1  0.27 0.9  1.02]]
volatility 0.759  components [0.1812 0.1994 0.1895 0.1886]  sum 0.759
shares [23.9 26.3 25.  24.9]
factor exposures [0.5   0.525]
variance from F1, F2 and the assets themselves: [0.25   0.2756] 0.05
all correlations 1: 1.056
```

1. A natural guess is 25% each, because each asset gets the same money. Here it is nearly right, but only because the four volatilities are almost equal.
2. The volatility is **0.759**.
3. The components add up to 0.759, and the shares are 23.9%, 26.3%, 25.0% and 24.9%. B carries a little more, because it leans on both drivers.
4. This table tells you more than the shares do.

| Source | Variance | Share |
|---|---|---|
| driver F1 | 0.250 | 43% |
| driver F2 | 0.276 | 48% |
| the assets' own noise | 0.050 | 9% |

Four names, but **two bets** make up 91% of the variance. A list by name looks nicely spread. A list by driver shows what you really own.

5. With every correlation at 1 the volatilities simply add up, weighted: **1.056**, about 39% more. That is the amount of help you were getting from the assets not moving together, and it can shrink just when markets fall.
