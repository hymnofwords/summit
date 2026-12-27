"""A simple rule against a learned model on the same dates: will tomorrow be a big day?"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

r = np.log(fx()["USD"]).diff().dropna()
dates, r = r.index, np.abs(r.to_numpy()) * 100
n = len(r)
back = lambda k: np.array([r[t - k:t].mean() if t >= k else np.nan for t in range(n)])
X = np.c_[np.r_[np.nan, r[:-1]], back(5), back(20), back(60), dates.dayofweek.to_numpy(), dates.month.to_numpy()]
names = ["yesterday", "mean 5", "mean 20", "mean 60", "weekday", "month"]
big = np.array([r[t] > np.quantile(r[t - 250:t], 0.8) if t >= 250 else False for t in range(n)])   # above the 80% point of the last 250 days
MIN = 250


def grow(X, y, depth, leaf):
    """Decision tree on quantile cuts, squared error."""
    if depth == 0 or len(y) < 2 * leaf:
        return y.mean()
    best = (((y - y.mean()) ** 2).sum() - 1e-9, None)
    for j in range(X.shape[1]):
        for c in np.unique(np.quantile(X[:, j], np.linspace(0.1, 0.9, 9))):
            m = X[:, j] <= c
            k = m.sum()
            if leaf <= k <= len(y) - leaf:
                a, b = y[m], y[~m]
                sse = ((a - a.mean()) ** 2).sum() + ((b - b.mean()) ** 2).sum()
                if sse < best[0]:
                    best = (sse, (j, c, m))
    if best[1] is None:
        return y.mean()
    j, c, m = best[1]
    return j, c, grow(X[m], y[m], depth - 1, leaf), grow(X[~m], y[~m], depth - 1, leaf)


def ask(tree, X):
    if not isinstance(tree, tuple):
        return np.full(len(X), tree)
    j, c, a, b = tree
    m = X[:, j] <= c
    out = np.empty(len(X))
    out[m], out[~m] = ask(a, X[m]), ask(b, X[~m])
    return out


def forest(X, y, Z, depth, leaf, trees=60, seed=0):
    g = np.random.default_rng(seed)
    out = np.zeros(len(Z))
    for _ in range(trees):
        start = g.integers(0, len(y) - 20, len(y) // 20)     # blocks of 20 days
        i = (start[:, None] + np.arange(20)).ravel()
        cols = g.choice(X.shape[1], 3, replace=False)
        out += ask(grow(X[i][:, cols], y[i], depth, leaf), Z[:, cols])
    return out / trees


def rule(X, y, Z):
    """Three groups by the ratio of the last week to the last quarter."""
    ratio, rz = X[:, 1] / X[:, 3], Z[:, 1] / Z[:, 3]
    cuts = np.quantile(ratio, [1 / 3, 2 / 3])
    return np.array([y[np.digitize(ratio, cuts) == k].mean() for k in range(3)])[np.digitize(rz, cuts)]


def rule_day(X, y, Z):
    """The same three groups, plus one correction per weekday."""
    fit, new = rule(X, y, X), rule(X, y, Z)
    add = {d: (y - fit)[X[:, 4] == d].mean() for d in range(5)}
    return new + np.array([add[d] for d in Z[:, 4]])


y = big.astype(float)
edges = np.linspace(2500, n, 6).astype(int)
print(f"EUR/USD, big day = above the 80% point of the previous 250 days; {n} days, five test blocks in time order")
print("test block                    share    rule    shallow forest    deep forest    deep, on its own training data")
total = np.zeros(4)
diff = []
more = []
for a, b in zip(edges, edges[1:]):
    tr, te = slice(MIN, a - 1), slice(a, b)
    ref = ((y[te] - y[tr].mean()) ** 2)
    f = {"rule": rule(X[tr], y[tr], X[te]), "shallow": forest(X[tr], y[tr], X[te], 2, 100), "deep": forest(X[tr], y[tr], X[te], 8, 5, 25)}
    no_day = [0, 1, 2, 3, 5]
    extra = [rule_day(X[tr], y[tr], X[te]), forest(X[tr][:, no_day], y[tr], X[te][:, no_day], 2, 100)]
    more.append([1 - ((v - y[te]) ** 2).mean() / ref.mean() for v in extra])
    inside = 1 - ((forest(X[tr], y[tr], X[tr], 8, 5, 25) - y[tr]) ** 2).mean() / y[tr].var()
    s = [1 - ((v - y[te]) ** 2).mean() / ref.mean() for v in f.values()]
    diff.append((f["rule"] - y[te]) ** 2 - (f["shallow"] - y[te]) ** 2)
    total += np.array([*s, inside]) / 5
    print(f"{dates[a].date()} to {dates[b - 1].date()}   {y[te].mean():5.1%}   {s[0]:6.3f}   {s[1]:13.3f}   {s[2]:12.3f}   {inside:18.3f}")
print(f"average                            {total[0]:14.3f}   {total[1]:13.3f}   {total[2]:12.3f}   {total[3]:18.3f}")
d = np.concatenate(diff)
blocks = d[: len(d) // 60 * 60].reshape(-1, 60).mean(1)
print(f"shallow forest better than the rule by {d.mean() / y.var():.4f}, t = {blocks.mean() / blocks.std(ddof=1) * np.sqrt(len(blocks)):.1f} (blocks of 60 days)")
m = np.array(more).mean(0)
print(f"\nwho profits from the weekday? rule + weekday {m[0]:.3f} (rule {total[0]:.3f}), shallow forest without weekday {m[1]:.3f} (with {total[1]:.3f})")
print("share of big days, Monday to Friday:", "  ".join(f"{y[MIN:][X[MIN:, 4] == d].mean():.1%}" for d in range(5)))
