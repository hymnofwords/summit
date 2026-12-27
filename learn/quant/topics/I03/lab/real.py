"""Do real exchange rates and yields wander like random walks?"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx, yields

def variance_ratio(r, q):
    """Overlapping q-day variance against q one-day variances, with the robust z of Lo and MacKinlay."""
    r = r - r.mean()
    n = len(r)
    s = np.convolve(r, np.ones(q), "valid")
    ratio = (s @ s) / (q * (n - q + 1) * (1 - q / n)) / (r @ r / (n - 1))
    delta = [(r[k:] ** 2 @ r[:-k] ** 2) / (r @ r) ** 2 for k in range(1, q)]
    se = np.sqrt(sum((2 * (q - k) / q) ** 2 * d for k, d in enumerate(delta, 1)))
    return ratio, (ratio - 1) / se


def dickey_fuller(x):
    """t value of b in dx = a + b x(-1) + c dx(-1) + noise."""
    dx = np.diff(x)
    X = np.column_stack([np.ones(len(dx) - 1), x[1:-1], dx[:-1]])
    y = dx[1:]
    b, *_ = np.linalg.lstsq(X, y, rcond=None)
    e = y - X @ b
    se = np.sqrt(e @ e / (len(y) - 3) * np.linalg.inv(X.T @ X)[1, 1])
    return b[1], b[1] / se


f, y = fx(), yields()
print("variance ratio (robust z)     5 days        21 days       Dickey-Fuller t (5% limit -2.86)")
for code in ("USD", "JPY", "GBP", "AUD", "NOK", "SEK", "PLN"):
    x = np.log(f[code].dropna().values)
    a, b = variance_ratio(np.diff(x), 5), variance_ratio(np.diff(x), 21)
    print(f"EUR/{code}                  {a[0]:7.2f} ({a[1]:+.1f})  {b[0]:7.2f} ({b[1]:+.1f})  {dickey_fuller(x)[1]:10.2f}")
for name, s in (("10-year yield", y["10y"]), ("10y minus 2y", y["10y"] - y["2y"]), ("butterfly 2-5-10", 2 * y["5y"] - y["2y"] - y["10y"])):
    x = s.dropna().values
    a, b = variance_ratio(np.diff(x), 5), variance_ratio(np.diff(x), 21)
    slope, t = dickey_fuller(x)
    half = np.log(0.5) / np.log(1 + slope)
    print(f"{name:22} {a[0]:7.2f} ({a[1]:+.1f})  {b[0]:7.2f} ({b[1]:+.1f})  {t:10.2f}   half-life {half:.0f} days")
x = np.log(f["USD"].values)
for start, end in ((0, 2400), (2400, 4800), (4800, len(x))):
    a = variance_ratio(np.diff(x[start:end]), 5)
    print(f"EUR/USD {f.index[start].date()} to {f.index[end - 1].date()}: ratio over 5 days {a[0]:.2f} ({a[1]:+.1f})")
