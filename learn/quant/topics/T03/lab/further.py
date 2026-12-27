"""How good is the best of many rules when nothing can be predicted? Search on EUR/USD, then the same search on data without a signal."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

LOOKBACKS = [5, 10, 20, 40, 60, 90, 120, 150, 200, 250]
COST = 0.0001          # 0.01% of the amount traded
YEAR = 256             # ECB days a year


def sharpes(r):
    """r: days x series. Returns the yearly Sharpe ratio after costs, rules x series. Each rule trades the day after its signal."""
    price = np.cumsum(r, axis=0)
    total = np.vstack([np.zeros((1, r.shape[1])), np.cumsum(price, axis=0)])
    vol = np.sqrt(np.mean(r[:250] ** 2, axis=0))             # only days before the first trade
    out = []
    for n in LOOKBACKS:
        mean = (total[n:] - total[:-n]) / n                 # mean of the last n closes, today included
        gap = price[n - 1:] - mean
        for band in (0.0, 0.5):                             # act only if the gap is wide enough
            on = np.where(np.abs(gap) > band * vol * np.sqrt(n), np.sign(gap), 0.0)
            on, held = on[250 - n:-1], r[250:]              # signal of day t, return of day t + 1
            traded = np.abs(np.diff(on, axis=0, prepend=0))
            for side in (1, -1):                            # follow the trend, or bet against it
                pnl = side * on * held - COST * traded
                out.append(pnl.mean(0) / pnl.std(0) * np.sqrt(YEAR))
    return np.array(out)


def names():
    return [(n, b, s) for n in LOOKBACKS for b in (0.0, 0.5) for s in ("trend", "reversal")]


rng = np.random.default_rng(7)
table = fx()
cut = int(len(table) * 0.8)
search = table.iloc[:cut]                                   # the last 20% stay closed
print(f"search period {search.index[0].date()} to {search.index[-1].date()}, {len(search)} days; sealed: {len(table) - cut} days")
usd = np.log(search["USD"]).diff().dropna().to_numpy()
real = sharpes(usd[:, None])[:, 0]
best = int(real.argmax())
print(f"{len(real)} variants on EUR/USD. Best: {names()[best]}, Sharpe {real[best]:.2f}; median variant {np.median(real):.2f}")

# No signal: keep the size of every day's move, draw its direction by coin
winners, one = [], []
for _ in range(20):
    fake = np.abs(usd)[:, None] * rng.choice([-1.0, 1.0], size=(len(usd), 100))
    s = sharpes(fake)
    winners.append(s.max(0))
    one.append(s[best])
winners, one = np.concatenate(winners), np.concatenate(one)
p = lambda sims, x: (1 + np.sum(sims >= x)) / (1 + len(sims))
print(f"2,000 searches without a signal: mean winner {winners.mean():.2f}, 95% of winners below {np.quantile(winners, .95):.2f}")
print(f"chance of {real[best]:.2f} or more: this one rule alone {p(one, real[best]):.3f}, best of {len(real)} {p(winners, real[best]):.3f}")

grid = rng.standard_normal((20_000, 60)) * one.std()
mean_best = np.maximum.accumulate(grid, axis=1).mean(0)
print(f"the {len(real)} variants are as good as about {int(np.argmax(mean_best >= winners.mean())) + 1} independent ones")

# The same search on nine currencies at once: one coin a day for all of them, so that they stay related
cols = ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]
nine = np.log(search[cols]).diff().dropna().to_numpy()
all_real = sharpes(nine)
r, c = np.unravel_index(all_real.argmax(), all_real.shape)
wide = []
for _ in range(400):
    wide.append(sharpes(nine * rng.choice([-1.0, 1.0], size=(len(nine), 1))).max())
wide = np.array(wide)
print(f"\n{all_real.size} variants on nine currencies. Best: {cols[c]} {names()[r]}, Sharpe {all_real[r, c]:.2f}")
print(f"400 searches without a signal: mean winner {wide.mean():.2f}, 95% below {np.quantile(wide, .95):.2f}, chance {p(wide, all_real[r, c]):.3f}")
