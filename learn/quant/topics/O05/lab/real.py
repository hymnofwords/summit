"""A steepener on real yields: result, carry, and the trap of waiting."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

y = yields()[["3m", "2y", "10y"]].dropna()


def dv01(rate, years):
    """Per 1,000,000 face of a par bond, for one basis point."""
    n = np.arange(1, 2 * years + 1)
    p = lambda r: rate / 2 * ((1 + r / 200) ** -n).sum() + 100 * (1 + r / 200) ** (-2.0 * years)
    return (p(rate - 0.005) - p(rate + 0.005)) * 1e4


def steepener(start, end):
    """Long 2-year, short 10-year, 10,000 per basis point each side, rebalanced every day."""
    d = y.loc[start:end]
    curve = 1e4 * ((d["10y"] - d["2y"]).iloc[-1] - (d["10y"] - d["2y"]).iloc[0]) * 100
    carry = 0.0
    for t in range(len(d) - 1):
        a, b, f = d["2y"].iloc[t], d["10y"].iloc[t], d["3m"].iloc[t]
        n2, n10 = 1e4 / dv01(a, 2) * 1e6, 1e4 / dv01(b, 10) * 1e6
        carry += (n2 * (a - f) - n10 * (b - f)) / 100 / 252
    return curve, carry, 1e4 / dv01(d["2y"].iloc[0], 2), 1e4 / dv01(d["10y"].iloc[0], 10)


s = (y["10y"] - y["2y"]) * 100
print("10y minus 2y, basis points, end of year:")
print(" ".join(f"{k}:{v:.0f}" for k, v in s.groupby(s.index.year).last().items()))
print(f"lowest {s.min():.0f} on {s.idxmin().date()}, highest {s.max():.0f} on {s.idxmax().date()}, daily sd {s.diff().std():.1f} bp")
print("\nsteepener with 10,000 a basis point        curve       carry       total   millions 2y / 10y")
for a, b, label in (("2007-06-01", "2008-12-31", "2007 to 2008"), ("2022-07-15", "2023-07-03", "2022: 'it cannot invert further'"),
                    ("2023-07-03", "2024-12-31", "from the lowest point"), ("2022-07-15", "2024-12-31", "held through")):
    c, k, n2, n10 = steepener(a, b)
    print(f"{label:34} {c:12,.0f} {k:12,.0f} {c + k:12,.0f}   {n2:.0f} / {n10:.0f}")
first = s.loc["2022-07-01":].index[0]
under = s.loc["2022-07-06":]
back = under[under >= 0].index
print("\ninverted from July 2022 until", back[0].date(), f"= {len(under.loc[:back[0]])} trading days")
