# Lab solution

```python
from math import log, sqrt
from statistics import NormalDist
N = NormalDist()

def call(S, K, s, T=1.0):
    d1 = (log(S / K) + s * s * T / 2) / (s * sqrt(T))
    return S * N.cdf(d1) - K * N.cdf(d1 - s * sqrt(T))

xs = [log(k / 100) for k in (90, 100, 110)]
vs = [0.24, 0.20, 0.18]

def smile(K, S=100):
    x = log(K / S)
    return sum(v * (x - xs[(i + 1) % 3]) * (x - xs[(i + 2) % 3]) /
               ((xs[i] - xs[(i + 1) % 3]) * (xs[i] - xs[(i + 2) % 3]))
               for i, v in enumerate(vs))

strikes = list(range(70, 141))
grid = [call(100, k, smile(k)) for k in strikes]
butterflies = [(strikes[i + 1], grid[i] - 2 * grid[i + 1] + grid[i + 2]) for i in range(len(grid) - 2)]
worst_strike, worst = min(butterflies, key=lambda pair: pair[1])

# Step 3: Total-variance interpolation from T=0.25 (20%) to T=1.0 (25%) at T=0.50
w_025 = 0.25 * 0.20 ** 2   # 0.0100
w_100 = 1.00 * 0.25 ** 2   # 0.0625
frac = (0.50 - 0.25) / (1.00 - 0.25)
w_050 = w_025 + frac * (w_100 - w_025)   # 0.0275
sigma_050 = sqrt(w_050 / 0.50)           # 0.23452 (23.45%)

sticky_strike = call(90, 100, smile(100))
# Fixed-moneyness (ln(K/S)) approximation to sticky-delta
sticky_moneyness = call(90, 100, smile(100, S=90))
print(f"worst_strike={worst_strike} worst_butterfly={worst:.6f} w_050={w_050:.4f} sigma_050={sigma_050*100:.2f}% sticky_strike={sticky_strike:.4f} sticky_moneyness={sticky_moneyness:.4f}")
```

- On this `70..140` strike grid, the smallest butterfly occurs at **strike `139`** (`worst_butterfly = 0.001920`, still positive, so no static butterfly arbitrage on `70..140`); any value below zero flags a butterfly violation and names the offending strike.
- **Step 3:** Linear interpolation in total variance gives `w(0.50) = 0.0100 + (1/3)(0.0625 − 0.0100) =` **`0.0275`**, so implied volatility at `T = 0.50` is `√(0.0275 ÷ 0.50) =` **`23.45%`**.
- The two revaluations at `S = 90` differ only because of the assumed surface behaviour: **sticky strike** keeps implied vol fixed at `K = 100`, whereas `smile(100, S=90)` uses the **fixed-moneyness (`ln(K/S)`) sticky-delta approximation** (distinct from exact Black-Scholes delta invariance, which also adjusts for `σ√T`).
