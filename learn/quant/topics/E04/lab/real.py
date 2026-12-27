"""Are exchange rates normally distributed? Real tails."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

from statistics import NormalDist

f = fx()
print("code   sd %   kurtosis  days beyond 3 sd (expected)  beyond 5 sd  largest in sd  tail exponent")
for code in ("USD", "JPY", "GBP", "AUD", "SEK", "CHF"):
    r = np.log(f[code]).diff().dropna().values
    z = (r - r.mean()) / r.std()
    n = len(z)
    expected = 2 * NormalDist().cdf(-3) * n
    top = np.sort(np.abs(z))[::-1][:101]
    alpha = 1 / np.mean(np.log(top[:100] / top[100]))
    print(f"{code}  {r.std() * 100:5.2f}  {np.mean(z ** 4):8.1f}  {np.sum(np.abs(z) > 3):8} ({expected:.0f})  "
          f"{np.sum(np.abs(z) > 5):16}  {np.abs(z).max():12.1f}  {alpha:12.1f}")
r = np.log(f.USD).diff().dropna().values
print("\nEUR/USD summed over k days: kurtosis")
for k in (1, 5, 21, 63):
    s = r[: len(r) // k * k].reshape(-1, k).sum(1)
    print(f"{k:3} days: {np.mean((s - s.mean()) ** 4) / s.var() ** 2:.1f}  ({len(s)} blocks)")
s = np.array([r[i - 60:i].std() for i in range(60, len(r))])
z = r[60:] / s
print(f"\nEUR/USD divided by its volatility of the 60 days before: kurtosis {np.mean((z - z.mean()) ** 4) / z.var() ** 2:.1f}")
