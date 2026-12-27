# Going further · Does the learned part earn its place?

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

This sheet continues R07. A new model uses *learned representations*. Is it better than an old, simple one? Here is the entire comparison, small enough to run in seconds, and honest enough to disappoint.

### T07.03.b · Conditions of a fair contest

- **Data:** nine ECB exchange rates against the euro. The same 64 past days for every model.
- **Task:** the volatility of the next five days. For volatility we know that something is predictable (I05).
- **Dates:** training to October 2015, choice of the penalty to May 2021, test afterwards. The test dates do not overlap.
- **Tuning budget:** every model may try the same four penalties, and nothing else.
- **The learned part:** 64 days in 8 patches, of which 3 are hidden. A small network guesses the hidden ones from the others, *without* seeing the target. All currencies pass through the same weights. It is trained on the training years only.
- **Not a sealed test:** these test years also appear in other sheets (K03). We report the comparison, and do not choose a strategy from it (T03).
- **Five starting values**, because a network turns out differently each time.

This imitates the *idea* of PatchTST in miniature. It is not a reproduction of the paper: no attention, 16 hidden units, other data. We say so, so that nobody quotes our result as evidence against theirs.

### The result

```output
log volatility of the next five days, share of variance explained in the test years
  average of the training years     0.000
  4 averages of the past            0.365
  all 64 days                       0.360
  learned representation alone      0.357   (5 starts: 0.355 to 0.359)
  random representation alone       0.290   (5 starts: 0.273 to 0.305)
  all 64 days + learned             0.359   (5 starts: 0.355 to 0.360)
adding the learned part to the 64 days: mean gain -0.0012, t = -3.5 on 284 dates
```

![Share of variance explained by five models.](figures/ablation.svg)

Read it line by line.

**Did the network learn anything?** Yes. With the learned representation 36% of the variance is explained, with a *random* one of the same size only 29%. The pre-training has found something real, without ever seeing the target.

**Is it something new?** No. Four averages, over 1, 5, 22 and 64 days, do just as well: 0.365. Added to the 64 days, the learned part does not improve the forecast. It makes it worse by 0.0012, and because the comparison is made on identical dates, even this tiny amount is visible (t = −3.5).

The network has rediscovered, with much effort, that volatility fades slowly.

> [!why] Why the random representation is indispensable
> Without it one would write: "Our representation explains 36%!" Only the comparison shows how much of that comes from *learning* (7 points) and how much from any 16 mixtures of the past (29 points). And only the four averages show that the 7 points were to be had for free.

### After costs

A better forecast is not yet a profit. The same models now predict the *direction* of the next five days, and are traded:

```output
direction of the next five days, traded: yearly Sharpe ratio of the test years, cost 0.01% per unit traded
  4 averages of the past           before costs -0.29   after -0.44
  all 64 days                      before costs -0.01   after -0.23
  learned representation alone     before costs -0.38   after -0.57
  all 64 days + learned            before costs -0.19   after -0.40
  one standard error of such a ratio: 0.42
```

One standard error is 0.42. All the numbers lie within about one and a half standard errors of zero. So there is **no evidence** of a tradeable direction, neither for the learned model nor for the simple one. The costs of 0.01% take another 0.15 to 0.22.

### The report in five sentences

1. Claim: a learned representation improves forecasts from daily exchange rates.
2. Test: volatility of the next five days, nine currencies, May 2021 to November 2026, 284 dates.
3. Result: no improvement over four averages (0.359 against 0.365).
4. Ablation: learned beats random by 7 points, so the pre-training works, but finds nothing new.
5. Limits: a small network, daily data, no attention. With intraday data or thousands of series the answer may be different.

### Exercises

**1.** The learned representation alone explains 0.357 and four averages 0.365. A colleague says "practically the same, so let us use the network, it is more modern." Three counter-arguments?

<details class="answer">
<summary>Solution</summary>

(1) At equal quality the **simpler** one wins: four numbers can be checked by hand. (2) The network has more ways to break: starting values, training steps, drift. (3) It must be retrained and monitored (S06), and that costs money every month.

</details>

**2.** How would the result be falsified if the network were pre-trained on *all* years?

<details class="answer">
<summary>Solution</summary>

It would know the calm and wild periods of the test years. It has not seen the target, but it has seen its *input patterns* and the overall level of volatility. That is contamination (R07.04). Pre-training must end where the training period ends.

</details>

**3.** Mean gain −0.0012 with t = −3.5. Is this economically important?

<details class="answer">
<summary>Solution</summary>

No. It is *statistically* clear, because the same dates are compared, but it amounts to 0.12% of the variance. Statistical clarity and importance are two different things (F03).

</details>

**4.** What single change would you make next, and what would you predict beforehand?

<details class="answer">
<summary>Solution</summary>

For example: more series (all 20+ currencies) for the pre-training only. Prediction: the learned part alone improves slightly, but still not beyond the averages, since the same slow fading dominates everywhere. Write it down *before* running it. Only one change at a time, otherwise you do not know which one did it.

</details>

**5.** The Sharpe ratios after costs run from −0.57 to −0.23. May you conclude that betting *against* the model earns money?

<details class="answer">
<summary>Solution</summary>

No. Before costs they are −0.38 to −0.01, within one standard error of 0. The opposite would also pay the costs: at best +0.38 before and about +0.2 after, still within half a standard error of 0. In addition you would have chosen the sign *after* looking.

</details>

### The whole program

Run it with `python learn/quant/topics/T07/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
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
```

</details>
