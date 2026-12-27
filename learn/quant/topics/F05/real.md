# Real data · Does the slope of the yield curve forecast bond returns?

*Real market data: US Treasury par yields, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

An old idea: when long rates are far above short ones, long bonds do well over the next year. We have 239 months. But the yearly returns of neighbouring months share eleven of twelve months. How much evidence is there really?

![Slope of the curve and excess return of the next year: overlapping points form snakes.](figures/real-slope.svg)

### Your task

1. For each end of month: slope (10y − 1y) and return of a 10-year bond over the *following* year, less the 1-year yield.
2. Regression with the naive t-value and with Newey–West.
3. Take only one starting month per year. All twelve choices.
4. Invent a worthless predictor with the same persistence. How often does each test find it "significant"?

### The result

```output
239 overlapping months: slope coefficient 1.71, R2 9%
naive t 4.7   Newey-West t (18 lags) 2.1

only one start month per year (no overlap):
t values of the 12 choices: 1.5 1.2 1.3 1.3 1.6 1.6 1.7 1.5 0.9 1.1 0.9 0.9 | years in each 20

worthless predictor, same overlap: 'significant' at 5% in 56% (naive), 18% (Newey-West)
average excess return after a steep curve +2.1%, after a flat one +0.5%
```

### What it says

**t = 4.7 becomes 2.1 becomes about 1.3.** The naive test believes in 239 observations. In truth there are 20 years. The twelve tests without overlap give t from 0.9 to 1.7: no single one is significant.

**The simulation decides.** With a predictor that is *worthless*, the naive test reports "significant" in **56%** of cases instead of 5%. Newey–West is better, but still at 18%: with such strong dependence and so few independent years it too is too optimistic. A t of 2.1 from this procedure is therefore not evidence at the 5% level.

**The points form snakes.** Neighbouring points in the diagram are almost the same year seen again. Anyone who sees a cloud of 239 points sees too much.

**What may one say?** After a steep curve +2.1% a year, after a flat one +0.5%. The sign fits the idea (you are paid for bearing long-term risk), and it has been found in longer data by others. From *these* 20 years alone it does not follow.

### Questions

**1.** How many independent observations correspond to 239 months of overlapping yearly returns?

<details class="answer">
<summary>Solution</summary>

About **20** (239/12).

</details>

**2.** By what factor does the naive t-value roughly exceed the honest one?

<details class="answer">
<summary>Solution</summary>

With full overlap and a persistent predictor by up to √12 = **3.5**: 4.7/3.5 = 1.36, which fits the 0.9 to 1.7 of the separate tests.

</details>

**3.** A colleague picks the starting month July and reports t = 1.7 "without overlap". Objection?

<details class="answer">
<summary>Solution</summary>

They have chosen the best of **twelve** results. Show all twelve, or fix the month beforehand.

</details>

**4.** The slope coefficient is 1.71. What does it say, for a slope of 1 point more?

<details class="answer">
<summary>Solution</summary>

An excess return expected to be 1.71 points higher over the year, with an honest standard error of about 1.71/1.36 = **1.3**: the 95% range is roughly −0.8 to +4.2.

</details>

**5.** Would daily data instead of monthly help?

<details class="answer">
<summary>Solution</summary>

**No.** They would give 5,000 points and an even higher naive t, but the same 20 years. Only a longer time or other countries bring new information (and these are correlated).

</details>

### The whole program

Run it with `python learn/quant/topics/F05/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Does the slope of the yield curve forecast bond returns? Overlap, honestly treated."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

y = yields()[["1y", "2y", "10y"]].dropna().resample("ME").last()
h = 12
slope = (y["10y"] - y["1y"]).values


def price(c, r, years):
    n = np.arange(1, int(years * 2) + 1)
    d = (1 + r / 200) ** -n
    return c / 2 * d.sum() + 100 * d[-1]


ten, one = y["10y"].values, y["1y"].values
# Return of a 10-year par bond over a year (9 years left, read at the 10-year yield), above the 1-year yield
excess = np.array([price(ten[t], ten[t + h], 9) + ten[t] - 100 - one[t] for t in range(len(ten) - h)])
x = slope[: len(excess)]


def regression(x, e, lag):
    X = np.column_stack([np.ones(len(x)), x])
    A = np.linalg.inv(X.T @ X)
    b = A @ X.T @ e
    u = e - X @ b
    s = X * u[:, None]
    S = s.T @ s
    for k in range(1, lag + 1):
        g = s[k:].T @ s[:-k]
        S = S + (1 - k / (lag + 1)) * (g + g.T)
    r2 = 1 - u.var() / e.var()
    naive = np.sqrt(u @ u / (len(x) - 2) * A[1, 1])
    return b[1], b[1] / naive, b[1] / np.sqrt((A @ S @ A)[1, 1]), r2


b, t0, t1, r2 = regression(x, excess, 18)
print(f"{len(x)} overlapping months: slope coefficient {b:.2f}, R2 {r2:.0%}")
print(f"naive t {t0:.1f}   Newey-West t (18 lags) {t1:.1f}")
print("\nonly one start month per year (no overlap):")
ts = []
for m in range(12):
    b1, t, _, _ = regression(x[m::12], excess[m::12], 0)
    ts.append(t)
print("t values of the 12 choices:", " ".join(f"{t:.1f}" for t in ts), f"| years in each {len(x[0::12])}")

rng = np.random.default_rng(1)
rho = np.corrcoef(slope[1:], slope[:-1])[0, 1]
false = [0, 0]
trials = 1000
for _ in range(trials):
    s = np.zeros(len(slope))
    for t in range(1, len(s)):
        s[t] = rho * s[t - 1] + rng.standard_normal()
    monthly = rng.standard_normal(len(slope))
    e = np.array([monthly[t + 1:t + 1 + h].sum() for t in range(len(slope) - h)])
    _, a0, a1, _ = regression(s[: len(e)], e, 18)
    false[0] += abs(a0) > 1.96
    false[1] += abs(a1) > 1.96
print(f"\nworthless predictor, same overlap: 'significant' at 5% in {false[0] / trials:.0%} (naive), {false[1] / trials:.0%} (Newey-West)")
up = excess[x > np.median(x)].mean(), excess[x <= np.median(x)].mean()
print(f"average excess return after a steep curve {up[0]:+.1f}%, after a flat one {up[1]:+.1f}%")
```

</details>
