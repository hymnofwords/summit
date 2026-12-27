"""A real pair: Norwegian against Swedish krona."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

f = fx()
x, y = np.log(f.SEK), np.log(f.NOK)
s = (y - x).dropna()  # log of NOK per SEK
print("NOK for one SEK, yearly average:")
print(" ".join(f"{k}:{v:.3f}" for k, v in np.exp(s).groupby(s.index.year).mean().items()))


def dickey_fuller(v):
    d = np.diff(v)
    X = np.column_stack([np.ones(len(d) - 1), v[1:-1], d[:-1]])
    b, *_ = np.linalg.lstsq(X, d[1:], rcond=None)
    e = d[1:] - X @ b
    return b[1], b[1] / np.sqrt(e @ e / (len(e) - 3) * np.linalg.inv(X.T @ X)[1, 1])


for a, b in (("1999", "2012"), ("2013", "2026"), ("1999", "2026")):
    k, t = dickey_fuller(s.loc[a:b].values)
    print(f"{a}-{b}: Dickey-Fuller t {t:.2f} (limit -2.86), half-life {np.log(0.5) / np.log(1 + k):.0f} days")

window, entry = 250, 2.0
z = (s - s.rolling(window).mean()) / s.rolling(window).std()
pos, p = [], 0
for v in z.values:
    if np.isnan(v):
        p = 0
    elif p == 0 and abs(v) > entry:
        p = -np.sign(v)
    elif p != 0 and p * v >= 0:
        p = 0
    pos.append(p)
pos = np.array(pos)
move = np.diff(s.values, append=np.nan)
pnl = np.nan_to_num(np.roll(pos, 1) * move)[window + 1:]
trades = int(np.sum((np.diff(pos) != 0) & (pos[1:] != 0)))
cost = np.abs(np.diff(pos))[window:] * 2 * 3e-4  # two legs, 3 bp each
year = s.index.year[window + 1:]
print(f"\nrule: enter at 2 sd, leave at the average. {trades} trades, gross {pnl.sum() * 100:.1f}%, net {(pnl.sum() - cost.sum()) * 100:.1f}%")
half = year <= 2012
for name, m in (("to 2012", half), ("from 2013", ~half)):
    print(f"{name:10} {pnl[m].sum() * 100:+.1f}%  Sharpe {pnl[m].mean() / pnl[m].std() * 252 ** 0.5:+.2f}")
curve = np.cumsum(pnl)
fall = np.maximum.accumulate(curve) - curve
print(f"largest fall {fall.max() * 100:.1f}% ending {s.index[window + 1:][fall.argmax()].date()}; highest |z| reached {np.nanmax(np.abs(z)):.1f} on {z.abs().idxmax().date()}")
