"""One factor test from data to costs: 12-month currency momentum, ECB reference rates against the euro."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

COLS = ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]
p = fx()[COLS].dropna()
month = p.groupby([p.index.year, p.index.month]).tail(1)     # last rate of each month
month = month.iloc[:-1] if month.index[-1].day < 25 else month
value = -np.log(month.to_numpy())                            # value of one unit of the currency in euro
r = np.diff(value, axis=0)                                   # spot return only; interest is not in the data
COST = 0.0005                                                # 0.05% per unit traded, an assumption


def weights(signal):
    """Long the best three, short the worst three, each side adds up to 1/2."""
    rank = signal.argsort(1).argsort(1)
    return np.where(rank >= 6, 1 / 6, np.where(rank <= 2, -1 / 6, 0.0))


def report(name, w, ret):
    gross = (w * ret).sum(1)
    turn = np.abs(np.diff(w, axis=0, prepend=np.zeros((1, 9)))).sum(1)
    net = gross - COST * turn
    f = lambda x: (x.mean() * 1200, x.mean() / x.std(ddof=1) * np.sqrt(len(x)))
    (a, ta), (b, tb) = f(gross), f(net)
    print(f"  {name:44} {a:6.2f}  {ta:5.1f}   {turn.mean():8.2f}   {b:6.2f}  {tb:5.1f}")
    return net


T = len(r)
cum = np.vstack([np.zeros((1, 9)), np.cumsum(r, 0)])
sig = {t: cum[t] - cum[t - 12] for t in range(12, T)}        # known at the end of month t - 1, 12 months of returns
S = np.array([sig[t] for t in range(12, T)])
print(f"{T} months, {month.index[1].date()} to {month.index[-1].date()}; first position after 12 months")
print("version                                       % a year   t   turnover    after costs  t")
fair = report("signal at month end, traded at that rate", weights(S), r[12:])
last = np.array([p.index.get_loc(d) for d in month.index])      # row of each month end
late = np.minimum(last + 1, len(p) - 1)                      # one ECB day later
r_late = np.diff(-np.log(p.to_numpy()[late]), axis=0)
report("same signal, traded one day later", weights(S), r_late[12:])
report("signal one month old", weights(S[:-1]), r[13:])
report("WRONG: signal contains the month earned", weights(S[1:]), r[12:-1])
half = len(fair) // 2
for name, x in (("first half", fair[:half]), ("second half", fair[half:])):
    print(f"  {name}, after costs: {x.mean() * 1200:.2f}% a year, t = {x.mean() / x.std(ddof=1) * np.sqrt(len(x)):.1f}")
one = 1.96 * fair.std(ddof=1) / np.sqrt(len(fair)) * 1200
print(f"  95% interval of the fair version after costs: {fair.mean() * 1200 - one:.1f}% to {fair.mean() * 1200 + one:.1f}% a year")

rng = np.random.default_rng(1)
sim = []
for _ in range(5000):                                        # the names are drawn anew each time, months stay together
    q = rng.permutation(9)
    k = rng.integers(0, len(r) - 12)
    w = np.roll(weights(S)[:, q], k, axis=0)
    sim.append((w * r[12:]).sum(1).mean())
print(f"  share of 5,000 shuffled signals with at least this gross return: {np.mean(np.array(sim) >= (weights(S) * r[12:]).sum(1).mean()):.2f}")
