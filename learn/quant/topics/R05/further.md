# Going further · Does the learning pay?

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### R05.03.b · A rule against a forest

The question: will tomorrow be a *big* day for the euro, above the 80% mark of the previous 250 days? By this definition the difference between quiet and wild years has already been taken out. That makes the task honest and hard.

**The rule.** Compare the last week with the last quarter. Three groups: quieter than usual, normal, more lively. For each group take the frequency of big days in the past. Three numbers, done by hand.

**The learned model.** A random forest (R04) with six inputs: yesterday, averages over 5, 20 and 60 days, weekday, month. Once with shallow trees, once with deep ones.

Both see exactly the same days: they learn on everything up to the cut, and are tested on the block after it. Five times, in chronological order.

```output
test blocks in time order
test block                    share    rule    shallow forest    deep forest    deep, on its own training data
2008-10-08 to 2012-05-22   19.9%    0.000           0.003         -0.026                0.249
2012-05-23 to 2016-01-11   19.9%   -0.001           0.002         -0.019                0.210
2016-01-12 to 2019-08-28   16.4%   -0.000           0.010         -0.000                0.189
2019-08-29 to 2023-04-11   23.6%    0.003           0.006          0.001                0.167
2023-04-12 to 2026-11-30   17.0%    0.005           0.014          0.008                0.163
average                                     0.002           0.007         -0.007                0.196
```

The numbers are shares of variance explained: 0 is as good as the bare frequency, 1 would be perfect.

- **Rule:** 0.2%. Practically nothing.
- **Shallow forest:** 0.7%. Little, but positive in all five blocks.
- **Deep forest:** *worse* than the bare frequency, although it explains 20% on its own training data.

![Explained share of rule and forests on later data, and of the deep forest on its own training data.](figures/inside-outside.svg)

The last two columns belong together. The deep forest has learned the most, and most of it was noise.

### Is the shallow forest better than the rule?

```output
shallow forest better than the rule by 0.0054, t = 1.7 (blocks of 60 days)
```

By half a percentage point of variance, t = 1.7. That is a hint, not a proof. In this case the answer depends on what follows from it:

- If a decision costs nothing (order of a watch list): take the forest.
- If the model has to be operated, monitored and explained: 0.5% of variance hardly pays for that.

### Now remove an input

Before you say "the forest has found something the rule cannot see", find out *what*. The rule does not know the weekday, and big days are indeed not evenly spread. That would be a simple explanation. So test it: give the *rule* a correction per weekday, and take the weekday away from the *forest*.

```output
who profits from the weekday? rule + weekday -0.001 (rule 0.002), shallow forest without weekday 0.007 (with 0.007)
share of big days, Monday to Friday: 22.3%  17.9%  16.5%  20.9%  20.6%
```

The explanation was **wrong**. The rule does not get better with the weekday but slightly worse, and the forest is just as good without it. Its small advantage must come from the way in which it combines the averages. A guess that sounds convincing is not a result until you have tried to refute it.

(Monday stands out because an ECB rate exists only on working days: Monday's move contains the weekend.)

> [!watch] Same splits, or no comparison
> If the forest were tested on random days instead of later ones, neighbouring days would lie in both sets. The volatility of Tuesday reveals that of Wednesday, and the deep forest suddenly looks excellent (H03, R02).

### Exercises

**1.** The deep forest explains 19.6% inside and −0.7% outside. Which number would appear in a poor report, and how do you recognise it?

<details class="answer">
<summary>Solution</summary>

The 19.6%. Telltale signs: no dates for the test, no comparison with the bare frequency, no statement about when the model was fitted.

</details>

**2.** Big days make up 20% of the days. How large is the average squared error of the forecast "always 20%", and what does an explained share of 0.7% mean for it?

<details class="answer">
<summary>Solution</summary>

0.2 × 0.8 = 0.16. It falls to 0.16 × 0.993 = **0.1589**. Hardly visible.

</details>

**3.** Why does the program average over blocks of 60 days for the t-value?

<details class="answer">
<summary>Solution</summary>

Neighbouring days are related: if the forest is right in a lively phase, it is right many days in a row. Averages over 60 days are nearly independent of each other.

</details>

**4.** You may make one more attempt. A larger forest, more inputs or a longer past?

<details class="answer">
<summary>Solution</summary>

More *informative* inputs, such as the dates of announcements known in advance (central bank meetings, labour market reports). A larger forest only averages the same thing more smoothly, and in this range there is hardly any noise left to average out. Write down your expectation first.

</details>

### The whole program

Run it with `python learn/quant/topics/R05/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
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
```

</details>
