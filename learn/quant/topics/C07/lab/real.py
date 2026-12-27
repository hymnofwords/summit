"""Real yield curves: price, duration, and the bond market of 2020 to 2023."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

def price(coupon, y, years):
    """Price per 100 face; half-yearly coupons and compounding, all rates in percent."""
    n = np.arange(1, int(round(years * 2)) + 1)
    d = (1 + y / 200) ** -n
    return coupon / 2 * d.sum() + 100 * d[-1]


def duration_convexity(coupon, y, years, h=0.01):
    p, up, down = (price(coupon, y + k, years) for k in (0, h, -h))
    return -(up - down) / (2 * h / 100) / p, (up - 2 * p + down) / (h / 100) ** 2 / p


curve = yields()
low, high = curve.loc["2020-08-04"], curve.loc["2023-10-19"]
print("            2y     5y    10y    30y")
print("2020-08-04", *(f"{low[c]:6.2f}" for c in ("2y", "5y", "10y", "30y")))
print("2023-10-19", *(f"{high[c]:6.2f}" for c in ("2y", "5y", "10y", "30y")))

c = low["10y"]
D, C = duration_convexity(c, c, 10)
dy = (high["10y"] - c) / 100
print(f"\n10-year bond of August 2020: coupon {c}%, duration {D:.2f}, convexity {C:.1f}")
print(f"yield +{dy * 100:.2f} points at once: exact {price(c, high['10y'], 10) - 100:.1f}, "
      f"duration only {-D * dy * 100:.1f}, with convexity {(-D * dy + C * dy * dy / 2) * 100:.1f}")
# In October 2023 the bond has about 6.8 years left; read its yield between 5 and 7 years.
left = 7.0
print(f"three years later (7 years left, yield {high['7y']}%): price {price(c, high['7y'], left):.1f}")
c30 = low["30y"]
print(f"30-year bond, coupon {c30}%: price at {high['30y']}% with 27 years left {price(c30, high['30y'], 27):.1f}")

print("\nBootstrap of 2023-10-19 (yearly payments, a simplification)")
d = {}
for t, y in ((1, high["1y"]), (2, high["2y"]), (3, high["3y"])):
    d[t] = (1 - y / 100 * sum(d.values())) / (1 + y / 100)
    before = d.get(t - 1, 1.0)
    print(f"{t} years: par {y:.2f}%  discount factor {d[t]:.4f}  zero {(d[t] ** (-1 / t) - 1) * 100:.2f}%  forward {(before / d[t] - 1) * 100:.2f}%")
