# Real data · Do real rates wander like random walks?

*Real market data: ECB reference rates and US Treasury par yields, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

One of the lines is EUR/USD, the other was drawn with random numbers of the same volatility. Without a key it is hard to say which is which.

![EUR/USD and a random walk of the same volatility.](figures/real-walk.svg)

### Your task

1. Variance ratios over 5 and 21 days, with a test that tolerates changing volatility.
2. Dickey–Fuller tests for the levels. The limit at 5% is −2.86.
3. The same for the 10-year yield, the slope (10y − 2y) and the butterfly 2 × 5y − 2y − 10y.

### The result

```output
variance ratio (robust z)     5 days        21 days       Dickey-Fuller t (5% limit -2.86)
EUR/USD                     0.97 (-0.7)     0.99 (-0.2)       -1.85
EUR/JPY                     0.97 (-0.8)     0.93 (-0.8)       -1.51
EUR/GBP                     0.98 (-0.5)     0.87 (-1.5)       -1.63
EUR/AUD                     0.97 (-0.6)     0.88 (-1.2)       -3.18
EUR/NOK                     0.98 (-0.5)     0.92 (-0.8)       -1.18
EUR/SEK                     0.95 (-1.3)     0.83 (-2.0)       -1.57
EUR/PLN                     0.97 (-0.7)     0.88 (-1.1)       -3.12
10-year yield             0.92 (-1.9)     0.94 (-0.6)       -1.56   half-life 651 days
10y minus 2y              0.96 (-1.0)     0.90 (-1.0)       -1.53   half-life 780 days
butterfly 2-5-10          0.79 (-5.4)     0.67 (-3.7)       -3.90   half-life 108 days
EUR/USD 1999-01-04 to 2008-05-19: ratio over 5 days 0.95 (-1.0)
EUR/USD 2008-05-20 to 2017-09-27: ratio over 5 days 1.00 (+0.0)
EUR/USD 2017-09-28 to 2026-11-30: ratio over 5 days 0.96 (-0.9)
```

### What it says

**The rates are hardly distinguishable from a random walk.** All ratios over five days lie between 0.95 and 0.98 and none is significant. Over 21 days one of seven (Swedish krona, −2.0) is just beyond the limit. With seven tests one expects such a thing now and then.

**Two levels "reject" the random walk.** AUD (−3.18) and PLN (−3.12). Before you build a strategy on them: of seven tests at 5%, 0.35 rejections are expected by chance. And the pull is weak; a half-life of many months is of little use against daily noise.

**The butterfly is different.** Ratio 0.79 with z = −5.4, and Dickey–Fuller −3.90. Two causes, which must be separated. One is economic: the belly of the curve is pulled back by its neighbours. The other is **measurement noise**: the par yields are *fitted* values. If the 5-year point is 1 bp too high today and correct tomorrow, that produces a reversal which nobody can trade.

> [!watch] Overlap and independence
> The 21-day sums overlap. The naive error would be far too small; that is why the program uses the robust z-value of Lo and MacKinlay. On data with calm and turbulent years this makes the difference between "significant" and "nothing".

### Questions

**1.** The ratio of the butterfly over 5 days is 0.79. What is the average autocorrelation, roughly, if only lag 1 counts?

<details class="answer">
<summary>Solution</summary>

VR(5) = 1 + 2 × (4/5)ρ → ρ = −0.21/1.6 = **−0.13**.

</details>

**2.** True changes have a standard deviation of 2 bp a day; the measurement error per day is 0.6 bp. Which lag-1 autocorrelation results from the error alone?

<details class="answer">
<summary>Solution</summary>

−0.36/(4 + 0.72) = **−0.076**. More than half of the −0.13 could thus come from errors of only 0.6 bp.

</details>

**3.** The half-life of the slope is estimated at 780 days, the sample has 5,200. How many independent "returns to the mean" have you seen?

<details class="answer">
<summary>Solution</summary>

About 5,200/780 = 7 half-lives: **a handful**. No conclusion about the level to which it returns can be secure.

</details>

**4.** Not rejecting a random walk: does that prove that EUR/USD cannot be forecast?

<details class="answer">
<summary>Solution</summary>

**No.** The test looks for one simple form of dependence, and its power is small. A forecast with a correlation of 0.02 would be invisible here and, over many currencies, still worth money.

</details>

**5.** Why do you use the *log* of exchange rates?

<details class="answer">
<summary>Solution</summary>

Then it does not matter whether you look at EUR/USD or USD/EUR: the series only changes its sign, and variance ratios and tests are the same.

</details>

### The whole program

Run it with `python learn/quant/topics/I03/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Do real exchange rates and yields wander like random walks?"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx, yields

def variance_ratio(r, q):
    """Overlapping q-day variance against q one-day variances, with the robust z of Lo and MacKinlay."""
    r = r - r.mean()
    n = len(r)
    s = np.convolve(r, np.ones(q), "valid")
    ratio = (s @ s) / (q * (n - q + 1) * (1 - q / n)) / (r @ r / (n - 1))
    delta = [(r[k:] ** 2 @ r[:-k] ** 2) / (r @ r) ** 2 for k in range(1, q)]
    se = np.sqrt(sum((2 * (q - k) / q) ** 2 * d for k, d in enumerate(delta, 1)))
    return ratio, (ratio - 1) / se


def dickey_fuller(x):
    """t value of b in dx = a + b x(-1) + c dx(-1) + noise."""
    dx = np.diff(x)
    X = np.column_stack([np.ones(len(dx) - 1), x[1:-1], dx[:-1]])
    y = dx[1:]
    b, *_ = np.linalg.lstsq(X, y, rcond=None)
    e = y - X @ b
    se = np.sqrt(e @ e / (len(y) - 3) * np.linalg.inv(X.T @ X)[1, 1])
    return b[1], b[1] / se


f, y = fx(), yields()
print("variance ratio (robust z)     5 days        21 days       Dickey-Fuller t (5% limit -2.86)")
for code in ("USD", "JPY", "GBP", "AUD", "NOK", "SEK", "PLN"):
    x = np.log(f[code].dropna().values)
    a, b = variance_ratio(np.diff(x), 5), variance_ratio(np.diff(x), 21)
    print(f"EUR/{code}                  {a[0]:7.2f} ({a[1]:+.1f})  {b[0]:7.2f} ({b[1]:+.1f})  {dickey_fuller(x)[1]:10.2f}")
for name, s in (("10-year yield", y["10y"]), ("10y minus 2y", y["10y"] - y["2y"]), ("butterfly 2-5-10", 2 * y["5y"] - y["2y"] - y["10y"])):
    x = s.dropna().values
    a, b = variance_ratio(np.diff(x), 5), variance_ratio(np.diff(x), 21)
    slope, t = dickey_fuller(x)
    half = np.log(0.5) / np.log(1 + slope)
    print(f"{name:22} {a[0]:7.2f} ({a[1]:+.1f})  {b[0]:7.2f} ({b[1]:+.1f})  {t:10.2f}   half-life {half:.0f} days")
x = np.log(f["USD"].values)
for start, end in ((0, 2400), (2400, 4800), (4800, len(x))):
    a = variance_ratio(np.diff(x[start:end]), 5)
    print(f"EUR/USD {f.index[start].date()} to {f.index[end - 1].date()}: ratio over 5 days {a[0]:.2f} ({a[1]:+.1f})")
```

</details>
