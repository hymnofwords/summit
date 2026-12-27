# Going further · Can you beat "no change"?

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### I03.02.b · The most annoying rival

The random walk (I03.02) gives the simplest forecast of all: *tomorrow is the same as today*. It is called the **naive forecast**. It needs no model, no parameters and no computer. For a new method the first question is therefore: is it better than *that*?

### A rolling comparison

As in real life: on each date you know only the past. You estimate, forecast one week ahead, move on by one week, and re-estimate. Each forecast is compared with what actually happened.

```output
EUR/USD, 1179 weekly forecasts, 2003-11-20 to 2026-11-30
error of the level                    RMSE in %   against naive     t of the difference
  naive: last value                      1.222        1.000                 nan
  drift: last value + average change     1.223        1.001                 1.6
  average of all values                 13.501       11.047                27.6
  average of the last 20                 1.826        1.494                12.1
  AR(1), refitted every time             1.224        1.001                 1.3
```

The average of all values is eleven times as bad: the exchange rate has no fixed home to which it returns within a week. The AR(1) model, refitted every week, is no better than no model at all. The difference (1.001) is not distinguishable from zero.

That is not a failure of the programmer. If somebody could forecast a major exchange rate noticeably better, they would trade on it, and in doing so remove the advantage.

### The same method, another target

Now the *size* of the daily moves, averaged over a week:

```output
average daily move of the week, 1179 forecasts
  naive: last week                       0.225        1.000                 nan
  average of all weeks                   0.217        0.965                -1.0
  average of the last 12 weeks           0.176        0.783                -6.8
  exponential smoothing 0.15             0.174        0.774                -7.4
  average of 12 weeks AROUND the date    0.155        0.691   (look-ahead)
```

![Error of five volatility forecasts, naive forecast = 1.](figures/errors.svg)

Here the naive forecast is easy to beat. An average over 12 weeks reduces the error by 22%, exponential smoothing by 23%, and the t-values of −7 leave no doubt. The reason: last week is a *noisy* measurement of a slowly changing quantity. Averaging removes noise.

So the naive rival is not always strong. Which of the two worlds you are in, only the test tells you.

> [!watch] The last line
> An average of 12 weeks *around* the date is the best of all: 31% better. It is also impossible, since it contains the week to be forecast and those after it. Centred averages sit in many chart packages as the default setting. If your model beats everything else by far, look for precisely this.

### The protocol

1. Fix the horizon, the first forecast date and the error measure *before* looking.
2. Always include the naive forecast, and in the case of seasons the value from a year ago.
3. Targets must not overlap, or the t-value must allow for it (F05).
4. Compare on the **same dates** and test the *difference* in errors.
5. State what was re-estimated and when.

### Exercises

**1.** Why is the drift forecast hardly different from the naive one, although exchange rates do sometimes rise for years?

<details class="answer">
<summary>Solution</summary>

The average change over five years is tiny compared with a week's move of 1.2%. Even if there were a drift, one could not estimate it accurately enough (F02).

</details>

**2.** In a forecast of volatility, 0.783 of the naive RMSE is achieved. By how much has the average *squared* error fallen?

<details class="answer">
<summary>Solution</summary>

0.783² = 0.613, so by **39%**.

</details>

**3.** Somebody reports: "Our model explains 99.8% of the variation in the euro's level." Why does that say nothing?

<details class="answer">
<summary>Solution</summary>

The naive forecast does that as well: today's level explains tomorrow's nearly perfectly. The question is how much of the *change* is explained.

</details>

**4.** You smooth with 0.15. How heavily does the week count that lies 4 weeks before the last one, compared with the last one?

<details class="answer">
<summary>Solution</summary>

0.85⁴ = **0.52**: about half.

</details>

### The whole program

Run it with `python learn/quant/topics/I03/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Rolling forecasts against the naive one: levels and volatility of exchange rates."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

s = fx()["USD"].dropna()
p = np.log(s.to_numpy())
START, H = 1250, 5                                          # five years to learn, forecast one week ahead


def ar1(x):
    """Fit x[t+1] = a + b x[t]; forecast H steps ahead from the last value."""
    X = np.c_[np.ones(len(x) - 1), x[:-1]]
    a, b = np.linalg.lstsq(X, x[1:], rcond=None)[0]
    f = x[-1]
    for _ in range(H):
        f = a + b * f
    return f


origins = range(START, len(p) - H, H)                       # no overlapping targets
forecast = {
    "naive: last value": lambda h: h[-1],
    "drift: last value + average change": lambda h: h[-1] + H * (h[-1] - h[0]) / (len(h) - 1),
    "average of all values": lambda h: h.mean(),
    "average of the last 20": lambda h: h[-20:].mean(),
    "AR(1), refitted every time": ar1,
}
truth = np.array([p[t + H - 1] for t in origins])           # h = p[:t], last known value is p[t - 1]
err = {k: np.array([f(p[:t]) for t in origins]) - truth for k, f in forecast.items()}
print(f"EUR/USD, {len(truth)} weekly forecasts, {s.index[START].date()} to {s.index[len(p) - 1].date()}")
print("error of the level                    RMSE in %   against naive     t of the difference")
base = err["naive: last value"] ** 2
for k, e in err.items():
    d = e**2 - base
    t = d.mean() / d.std(ddof=1) * np.sqrt(len(d)) if d.any() else float("nan")
    print(f"  {k:36} {100 * np.sqrt((e**2).mean()):7.3f}   {np.sqrt((e**2).mean() / base.mean()):10.3f}   {t:17.1f}")

r = np.abs(np.diff(p)) * 100                                # size of the daily move
weeks = np.array([r[t:t + H].mean() for t in range(0, len(r) - H + 1, H)])
o = range(250, len(weeks))
real = np.array([weeks[i] for i in o])
v = {
    "naive: last week": [weeks[i - 1] for i in o],
    "average of all weeks": [weeks[:i].mean() for i in o],
    "average of the last 12 weeks": [weeks[i - 12:i].mean() for i in o],
}
level, smooth = weeks[:250].mean(), []
for i in range(250, len(weeks)):
    smooth.append(level)
    level = 0.85 * level + 0.15 * weeks[i]
v["exponential smoothing 0.15"] = smooth
print(f"\naverage daily move of the week, {len(real)} forecasts")
base = ((np.array(v["naive: last week"]) - real) ** 2)
for k, f in v.items():
    d = (np.array(f) - real) ** 2 - base
    t = d.mean() / d.std(ddof=1) * np.sqrt(len(d)) if d.any() else float("nan")
    print(f"  {k:36} {np.sqrt(((np.array(f) - real) ** 2).mean()):7.3f}   {np.sqrt(((np.array(f) - real) ** 2).mean() / base.mean()):10.3f}   {t:17.1f}")

cheat = [weeks[max(0, i - 6):i + 6].mean() for i in o]      # centred average: uses the future
print(f"  {'average of 12 weeks AROUND the date':36} {np.sqrt(((np.array(cheat) - real) ** 2).mean()):7.3f}   {np.sqrt(((np.array(cheat) - real) ** 2).mean() / base.mean()):10.3f}   (look-ahead)")
```

</details>
