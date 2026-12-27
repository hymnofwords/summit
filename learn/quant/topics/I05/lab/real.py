"""Volatility of EUR/USD: clustering, GARCH, and which forecast wins."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

r = np.log(fx().USD).diff().dropna() * 100
x = r.values - r.mean()


def acf(v, lags):
    v = v - v.mean()
    return [float(v[k:] @ v[:-k] / (v @ v)) for k in lags]


lags = (1, 5, 10, 21, 63)
print("autocorrelation at lag      ", lags)
print("returns         ", " ".join(f"{a:+.3f}" for a in acf(x, lags)))
print("squared returns ", " ".join(f"{a:+.3f}" for a in acf(x ** 2, lags)), f"(noise band +-{1.96 / len(x) ** 0.5:.3f})")


def garch_path(a, b, v0, long_run, data):
    v = np.empty(len(data))
    v[0] = v0
    w = long_run * (1 - a - b)
    for t in range(1, len(data)):
        v[t] = w + a * data[t - 1] ** 2 + b * v[t - 1]
    return v


split = int((r.index < "2015-01-01").sum())
train = x[:split]
best = min(((np.mean(np.log(v) + train ** 2 / v), a, b)
            for a in np.arange(0.01, 0.10, 0.01) for b in np.arange(0.88, 0.99, 0.01) if a + b < 0.9995
            for v in [garch_path(a, b, train.var(), train.var(), train)]))
_, a, b = best
print(f"\nGARCH fitted up to 2014: alpha {a:.2f}, beta {b:.2f}, half-life {np.log(0.5) / np.log(a + b):.0f} days")

forecasts = {"constant (up to 2014)": np.full(len(x), train.var()),
             "last 21 days": np.array([np.nan] * 21 + [np.mean(x[t - 21:t] ** 2) for t in range(21, len(x))]),
             "last 250 days": np.array([np.nan] * 250 + [np.mean(x[t - 250:t] ** 2) for t in range(250, len(x))]),
             "EWMA 0.94": garch_path(0.06, 0.94, train.var(), 0.0, x),
             "GARCH": garch_path(a, b, train.var(), train.var(), x)}
print("\nfrom 2015 on, one day ahead       QLIKE    mean forecast vol   real vol")
for name, v in forecasts.items():
    v, z = v[split:], x[split:]
    print(f"{name:28} {np.mean(np.log(v) + z ** 2 / v):9.4f} {np.sqrt(v.mean()):12.3f} {z.std():14.3f}")
d = (np.log(forecasts["last 250 days"]) + x ** 2 / forecasts["last 250 days"] - np.log(forecasts["GARCH"]) - x ** 2 / forecasts["GARCH"])[split:]
blocks = d[: len(d) // 63 * 63].reshape(-1, 63).mean(1)
print(f"GARCH better than 250 days by {d.mean():.4f}, t from quarterly blocks {blocks.mean() / (blocks.std(ddof=1) / len(blocks) ** 0.5):.1f}")
year = r.groupby(r.index.year).std() * 252 ** 0.5
print("\nyearly volatility %:", " ".join(f"{k}:{v:.1f}" for k, v in year.items()))
