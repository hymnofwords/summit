# Lab solution

```python
import random, numpy as np

rng = random.Random(6)
n, L = 12000, 20
eps = [1.0]
for _ in range(n - 1):
    eps.append(eps[-1] if rng.random() > 0.2 else -eps[-1])

# Surprise-driven price changes have ~0 lag-1 autocorrelation when E[eps_t] = 0.6 * eps_{t-1}
moves = [eps[t] - 0.6 * eps[t - 1] for t in range(1, len(eps))]
def corr1(x):
    m = sum(x) / len(x)
    return sum((a - m) * (b - m) for a, b in zip(x, x[1:])) / sum((a - m) ** 2 for a in x)
print("corr1(eps):", round(corr1(eps), 3), "corr1(moves):", round(corr1(moves), 3))

# Two noisy kernel regressions (seed 6, noise sd=0.05, lags 1..L, 50/50 train/holdout split)
nr = np.random.default_rng(6)
def fit_and_score(kernel_fn, name):
    G = np.array([kernel_fn(k) for k in range(1, L + 1)])
    e = np.array(eps, dtype=float)
    # Build prices using truncated kernel sum_{k=1..L} G(k)*eps[t-k] + noise (dropped tail term is -G(L)*eps[t-L-1])
    dp = np.zeros(n)
    for t in range(L + 1, n):
        d = G[0] * e[t - 1] + sum((G[k] - G[k - 1]) * e[t - 1 - k] for k in range(1, L)) - G[-1] * e[t - 1 - L]
        dp[t] = d + nr.normal(0, 0.05)
    X = np.column_stack([e[L - k : n - 1 - k] for k in range(L + 1)])
    y = dp[L + 1 :]
    mid = len(y) // 2
    coef, *_ = np.linalg.lstsq(X[:mid], y[:mid], rcond=None)
    pred_tr, pred_ho = X[:mid] @ coef, X[mid:] @ coef
    rmse_ho = float(np.sqrt(np.mean((y[mid:] - pred_ho) ** 2)))
    g_hat = np.cumsum(coef[:-1])
    print(f"{name}: holdout_RMSE={rmse_ho:.4f}, tail_coef={coef[-1]:.3f} (true -G(L)={-G[-1]:.3f}), G_hat[0..2]={np.round(g_hat[:3], 3)}")

fit_and_score(lambda k: k ** -0.25, "power_law")
fit_and_score(lambda k: 0.9 ** k, "exponential")
```

- **One-trade impulse trace:** A `+1` trade at `t = 0` pushes price up by `+G(1)` immediately, then changes by `G(k+1) − G(k)` at lag `k`, and drops the truncated tail term **`−G(L)`** at lag `L + 1`.
- **Two regressions & holdout scoring:** Both the power-law (`k^{−0.25}`) and exponential (`0.9^k`) kernels are estimated on the first half and scored by holdout RMSE on the second half.
- **Surprise model:** Trade signs correlate near **`+0.6`**, while surprise-driven price changes (`eps_t − 0.6 eps_{t−1}`) correlate near **`0.0`**.
