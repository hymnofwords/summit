"""Does the slope of the yield curve forecast bond returns? Overlap, honestly treated."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

y = yields()[["1y", "2y", "10y"]].dropna().resample("ME").last()
h = 12
slope = (y["10y"] - y["1y"]).values


def price(c, r, years):
    n = np.arange(1, int(years * 2) + 1)
    d = (1 + r / 200) ** -n
    return c / 2 * d.sum() + 100 * d[-1]


ten, one = y["10y"].values, y["1y"].values
# Return of a 10-year par bond over a year (9 years left, read at the 10-year yield), above the 1-year yield
excess = np.array([price(ten[t], ten[t + h], 9) + ten[t] - 100 - one[t] for t in range(len(ten) - h)])
x = slope[: len(excess)]


def regression(x, e, lag):
    X = np.column_stack([np.ones(len(x)), x])
    A = np.linalg.inv(X.T @ X)
    b = A @ X.T @ e
    u = e - X @ b
    s = X * u[:, None]
    S = s.T @ s
    for k in range(1, lag + 1):
        g = s[k:].T @ s[:-k]
        S = S + (1 - k / (lag + 1)) * (g + g.T)
    r2 = 1 - u.var() / e.var()
    naive = np.sqrt(u @ u / (len(x) - 2) * A[1, 1])
    return b[1], b[1] / naive, b[1] / np.sqrt((A @ S @ A)[1, 1]), r2


b, t0, t1, r2 = regression(x, excess, 18)
print(f"{len(x)} overlapping months: slope coefficient {b:.2f}, R2 {r2:.0%}")
print(f"naive t {t0:.1f}   Newey-West t (18 lags) {t1:.1f}")
print("\nonly one start month per year (no overlap):")
ts = []
for m in range(12):
    b1, t, _, _ = regression(x[m::12], excess[m::12], 0)
    ts.append(t)
print("t values of the 12 choices:", " ".join(f"{t:.1f}" for t in ts), f"| years in each {len(x[0::12])}")

rng = np.random.default_rng(1)
rho = np.corrcoef(slope[1:], slope[:-1])[0, 1]
false = [0, 0]
trials = 1000
for _ in range(trials):
    s = np.zeros(len(slope))
    for t in range(1, len(s)):
        s[t] = rho * s[t - 1] + rng.standard_normal()
    monthly = rng.standard_normal(len(slope))
    e = np.array([monthly[t + 1:t + 1 + h].sum() for t in range(len(slope) - h)])
    _, a0, a1, _ = regression(s[: len(e)], e, 18)
    false[0] += abs(a0) > 1.96
    false[1] += abs(a1) > 1.96
print(f"\nworthless predictor, same overlap: 'significant' at 5% in {false[0] / trials:.0%} (naive), {false[1] / trials:.0%} (Newey-West)")
up = excess[x > np.median(x)].mean(), excess[x <= np.median(x)].mean()
print(f"average excess return after a steep curve {up[0]:+.1f}%, after a flat one {up[1]:+.1f}%")
