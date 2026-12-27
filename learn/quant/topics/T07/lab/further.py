"""Does a learned representation add anything? Masked patches against a plain linear model, on ECB exchange rates."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

COLS = ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]
LOOK, PATCH, AHEAD = 64, 8, 5
PENALTIES = [1.0, 10.0, 100.0, 1000.0]                      # the same tuning budget for every model

r = np.log(fx()[COLS]).diff().dropna()
dates, r = r.index, np.clip(r.to_numpy() * 100, -5, 5)      # percent; the franc day is capped
size = np.log(np.abs(r) + 0.05)
rows = np.arange(LOOK, len(r) - AHEAD, AHEAD)               # every fifth day, so that targets do not overlap
past = np.stack([size[t - LOOK:t] for t in rows])           # rows x days x currencies, today excluded
target = np.stack([np.log(np.sqrt((r[t:t + AHEAD] ** 2).mean(0)) + 0.02) for t in rows])
ret = np.stack([r[t:t + AHEAD].sum(0) for t in rows])
a, b = int(len(rows) * 0.6), int(len(rows) * 0.8)
train, valid, test = slice(0, a - 1), slice(a, b - 1), slice(b, None)
print(f"train to {dates[rows[a - 2]].date()}, choose penalty to {dates[rows[b - 2]].date()}, test from {dates[rows[b]].date()}")


def flat(x):                                                 # every currency is its own example, same weights for all
    return x.transpose(0, 2, 1).reshape(-1, x.shape[1])


centre, spread = past[train].mean(), past[train].std()
X = {k: (flat(past[s]) - centre) / spread for k, s in (("train", train), ("valid", valid), ("test", test))}


def pretrain(x, seed, width=16, steps=1500):
    """Hide 3 of 8 patches, guess them from the others. One hidden layer with tanh, Adam."""
    g = np.random.default_rng(seed)
    w1, w2 = g.normal(0, 0.1, (LOOK, width)), g.normal(0, 0.1, (width, LOOK))
    m = [np.zeros_like(w) for w in (w1, w2)]
    v = [np.zeros_like(w) for w in (w1, w2)]
    for s in range(1, steps + 1):
        z = x[g.integers(0, len(x), 256)]
        hide = np.repeat(g.random((256, LOOK // PATCH)).argsort(1) < 3, PATCH, axis=1)
        h = np.tanh((z * ~hide) @ w1)
        err = (h @ w2 - z) * hide
        g2 = h.T @ err / 256
        g1 = (z * ~hide).T @ (err @ w2.T * (1 - h**2)) / 256
        for i, (w, dw) in enumerate(((w1, g1), (w2, g2))):
            m[i] = 0.9 * m[i] + 0.1 * dw
            v[i] = 0.999 * v[i] + 0.001 * dw**2
            w -= 0.003 * (m[i] / (1 - 0.9**s)) / (np.sqrt(v[i] / (1 - 0.999**s)) + 1e-8)
    return w1


def ridge(features, y):
    """Fit on train, choose the penalty on valid, return the forecast for test."""
    f = {k: features(x) for k, x in X.items()}
    mu, sd = f["train"].mean(0), f["train"].std(0) + 1e-9
    f = {k: np.c_[(q - mu) / sd, np.ones(len(q))] for k, q in f.items()}
    ty = y[train].reshape(-1)
    best = None
    for p in PENALTIES:
        eye = p * np.eye(f["train"].shape[1])
        eye[-1, -1] = 0
        w = np.linalg.solve(f["train"].T @ f["train"] + eye, f["train"].T @ ty)
        loss = ((f["valid"] @ w - y[valid].reshape(-1)) ** 2).mean()
        if best is None or loss < best[0]:
            best = (loss, w)
    return (f["test"] @ best[1]).reshape(-1, len(COLS))


averages = lambda x: np.c_[x[:, -1:], x[:, -5:].mean(1), x[:, -22:].mean(1), x.mean(1)]
learned = [pretrain(X["train"], s) for s in range(5)]
chance = [np.random.default_rng(100 + s).normal(0, 0.1, (LOOK, 16)) for s in range(5)]
models = {
    "average of the training years": [lambda x: np.zeros((len(x), 1))],
    "4 averages of the past": [averages],
    "all 64 days": [lambda x: x],
    "learned representation alone": [lambda x, w=w: np.tanh(x @ w) for w in learned],
    "random representation alone": [lambda x, w=w: np.tanh(x @ w) for w in chance],
    "all 64 days + learned": [lambda x, w=w: np.c_[x, np.tanh(x @ w)] for w in learned],
}
truth = target[test]
base = ((truth - target[train].mean()) ** 2).mean()
print("\nlog volatility of the next five days, share of variance explained in the test years")
errors = {}
for name, versions in models.items():
    e = np.array([((ridge(f, target) - truth) ** 2) for f in versions])
    errors[name] = e.mean(0).mean(1)                         # per date, all currencies together
    score = 1 - e.mean((1, 2)) / base
    print(f"  {name:32} {score.mean():6.3f}" + (f"   (5 starts: {score.min():.3f} to {score.max():.3f})" if len(versions) > 1 else ""))
gain = errors["all 64 days"] - errors["all 64 days + learned"]
print(f"adding the learned part to the 64 days: mean gain {gain.mean() / base:.4f}, t = {gain.mean() / gain.std(ddof=1) * np.sqrt(len(gain)):.1f} on {len(gain)} dates")

print("\ndirection of the next five days, traded: yearly Sharpe ratio of the test years, cost 0.01% per unit traded")
for name in ("4 averages of the past", "all 64 days", "learned representation alone", "all 64 days + learned"):
    out = []
    for f in models[name]:
        pos = np.sign(ridge(f, ret))
        gross = (pos * ret[test]).mean(1)
        cost = 0.01 * np.abs(np.diff(pos, axis=0, prepend=0)).mean(1)
        out.append([gross.mean() / gross.std(), (gross - cost).mean() / (gross - cost).std()])
    g, n = np.mean(out, 0) * np.sqrt(256 / AHEAD)
    print(f"  {name:32} before costs {g:5.2f}   after {n:5.2f}")
print(f"  one standard error of such a ratio: {1 / np.sqrt(len(truth) * AHEAD / 256):.2f}")
