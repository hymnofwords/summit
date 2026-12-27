"""Value at risk on real currencies, and what it said about the franc on 14 January 2015."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

from statistics import NormalDist

f = fx()
window, level = 500, 0.99
z99 = NormalDist().inv_cdf(level)
print("99% daily VaR, 500 days back, from 2001")
print("code   breaches  expected   worst loss / VaR of that day   historical: breaches")
for code in ("USD", "JPY", "GBP", "AUD", "CHF", "ZAR"):
    r = -np.log(f[code]).diff().dropna()  # long the currency
    r = -r if code == "CHF" else r        # long euro against francs
    x = r.values
    hits = hist = 0
    worst = 0.0
    n = 0
    for t in range(window, len(x)):
        past = x[t - window:t]
        normal = z99 * past.std()
        n += 1
        hits += x[t] < -normal
        hist += x[t] < np.quantile(past, 1 - level)
        worst = max(worst, -x[t] / normal)
    print(f"{code}  {hits:8} {n * (1 - level):9.0f} {worst:20.1f} {hist:26}")

chf = np.log(f.CHF).diff().dropna()
past = chf.loc[:"2015-01-14"].iloc[-window:]
print(f"\n14 January 2015, long EUR/CHF, 1,000,000: normal VaR {z99 * past.std() * 1e6:,.0f}, "
      f"historical VaR {-np.quantile(past, 0.01) * 1e6:,.0f}, next day {(np.exp(chf.loc['2015-01-15']) - 1) * 1e6:,.0f}")

ewma, v, hits, days = [], None, 0, []
u = -np.log(f.USD).diff().dropna()
v = u.iloc[:250].var()
for d, x in u.iloc[250:].items():
    if x < -z99 * v ** 0.5:
        days.append(d)
    v = 0.94 * v + 0.06 * x * x
gaps = np.diff([u.index.get_loc(d) for d in days])
plain = [u.index[t] for t in range(window, len(u)) if u.iloc[t] < -z99 * u.iloc[t - window:t].std()]
g2 = np.diff([u.index.get_loc(d) for d in plain])
print(f"\nUSD: breaches within 10 days of the one before: 500-day window {np.mean(g2 <= 10):.0%} of {len(plain)}, EWMA {np.mean(gaps <= 10):.0%} of {len(days)}")
