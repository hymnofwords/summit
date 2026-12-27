# Real data · Which volatility forecast wins?

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

You are to forecast tomorrow's variance of EUR/USD. Five candidates: always the same value, the last 21 days, the last 250 days, exponential weighting with 0.94, and GARCH(1,1).

![EUR/USD volatility: peaks in 2008, 2015 and 2020, calm between.](figures/real-vol.svg)

### Your task

1. Show that returns are uncorrelated but their squares are not.
2. Estimate GARCH on the data *up to 2014* and score all candidates on 2015 to 2026 with QLIKE = ln v + r²/v (smaller is better).
3. Is the lead of the winner larger than chance?

### The result

```output
autocorrelation at lag       (1, 5, 10, 21, 63)
returns          -0.007 +0.011 -0.032 -0.008 +0.023
squared returns  +0.172 +0.109 +0.097 +0.068 +0.114 (noise band +-0.023)

GARCH fitted up to 2014: alpha 0.04, beta 0.95, half-life 69 days

from 2015 on, one day ahead       QLIKE    mean forecast vol   real vol
constant (up to 2014)          -0.3103        0.639          0.489
last 21 days                   -0.4462        0.490          0.489
last 250 days                  -0.4471        0.491          0.489
EWMA 0.94                      -0.5027        0.490          0.489
GARCH                          -0.5153        0.523          0.489
GARCH better than 250 days by 0.0682, t from quarterly blocks 2.3

yearly volatility %: 1999:9.2 2000:13.7 2001:11.1 2002:9.6 2003:10.3 2004:9.5 2005:8.6 2006:7.8 2007:6.3 2008:14.2 2009:12.9 2010:11.2 2011:11.2 2012:8.4 2013:7.7 2014:6.0 2015:11.2 2016:9.1 2017:7.3 2018:7.3 2019:5.0 2020:7.7 2021:5.2 2022:10.2 2023:7.7 2024:6.0 2025:7.9 2026:5.6
```

### What it says

**Clustering.** The returns: all autocorrelations close to the noise band of ±0.023. The squares: 0.17 at lag 1 and still 0.11 after 63 days. The *direction* cannot be forecast, the *size* can.

**Slow forgetting.** α + β = 0.99: a shock has halved only after 69 days. And EWMA with 0.94 (half-life 11 days) is nevertheless almost as good, because it follows quickly.

**The order.** GARCH −0.515, EWMA −0.503, 250 days and 21 days −0.447, constant −0.310. The two exponentially weighted methods lead. The constant loses clearly: 1999 to 2014 were more turbulent (10.1% a year) than the time after (7.8%).

**GARCH aims too high.** It forecasts 0.523% on average, 0.489% came. It is pulled towards the long-run mean *of the old data*. It wins although it has a bias; a re-estimate every year would probably help.

> [!watch] A t-value of 2.3 is not a triumph
> The daily differences depend on each other, so the program takes means over quarters. 2.3 says "probably better". And it was compared with five candidates, not with one.

### Questions

**1.** 0.523% against 0.489% a day: how much too small is a position sized by "target risk ÷ forecast"?

<details class="answer">
<summary>Solution</summary>

0.489/0.523 = 0.935: **6.5%** too small.

</details>

**2.** Convert the constant's 0.639% to a year. Compare with 2024 (6.0).

<details class="answer">
<summary>Solution</summary>

0.639 × √252 = **10.1%**, 1.7 times the real value of 2024.

</details>

**3.** Why QLIKE and not the squared error of the variance?

<details class="answer">
<summary>Solution</summary>

r² is an extremely noisy measure of the variance. The squared error is dominated by the few huge days. QLIKE looks at the **ratio** r²/v, so that each day counts about equally, and the ranking remains correct despite the noise in r².

</details>

**4.** Estimate the half-life of α = 0.04, β = 0.95 by hand.

<details class="answer">
<summary>Solution</summary>

ln 0.5/ln 0.99 = **69 days**.

</details>

**5.** You have only one price per day. Which data would improve the forecast more than any model?

<details class="answer">
<summary>Solution</summary>

**Intraday data**: the sum of squared 5-minute returns measures today's variance about ten times more accurately than one squared daily return (I05.01).

</details>

### The whole program

Run it with `python learn/quant/topics/I05/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Volatility of EUR/USD: clustering, GARCH, and which forecast wins."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

r = np.log(fx().USD).diff().dropna() * 100
x = r.values - r.mean()


def acf(v, lags):
    v = v - v.mean()
    return [float(v[k:] @ v[:-k] / (v @ v)) for k in lags]


lags = (1, 5, 10, 21, 63)
print("autocorrelation at lag      ", lags)
print("returns         ", " ".join(f"{a:+.3f}" for a in acf(x, lags)))
print("squared returns ", " ".join(f"{a:+.3f}" for a in acf(x ** 2, lags)), f"(noise band +-{1.96 / len(x) ** 0.5:.3f})")


def garch_path(a, b, v0, long_run, data):
    v = np.empty(len(data))
    v[0] = v0
    w = long_run * (1 - a - b)
    for t in range(1, len(data)):
        v[t] = w + a * data[t - 1] ** 2 + b * v[t - 1]
    return v


split = int((r.index < "2015-01-01").sum())
train = x[:split]
best = min(((np.mean(np.log(v) + train ** 2 / v), a, b)
            for a in np.arange(0.01, 0.10, 0.01) for b in np.arange(0.88, 0.99, 0.01) if a + b < 0.9995
            for v in [garch_path(a, b, train.var(), train.var(), train)]))
_, a, b = best
print(f"\nGARCH fitted up to 2014: alpha {a:.2f}, beta {b:.2f}, half-life {np.log(0.5) / np.log(a + b):.0f} days")

forecasts = {"constant (up to 2014)": np.full(len(x), train.var()),
             "last 21 days": np.array([np.nan] * 21 + [np.mean(x[t - 21:t] ** 2) for t in range(21, len(x))]),
             "last 250 days": np.array([np.nan] * 250 + [np.mean(x[t - 250:t] ** 2) for t in range(250, len(x))]),
             "EWMA 0.94": garch_path(0.06, 0.94, train.var(), 0.0, x),
             "GARCH": garch_path(a, b, train.var(), train.var(), x)}
print("\nfrom 2015 on, one day ahead       QLIKE    mean forecast vol   real vol")
for name, v in forecasts.items():
    v, z = v[split:], x[split:]
    print(f"{name:28} {np.mean(np.log(v) + z ** 2 / v):9.4f} {np.sqrt(v.mean()):12.3f} {z.std():14.3f}")
d = (np.log(forecasts["last 250 days"]) + x ** 2 / forecasts["last 250 days"] - np.log(forecasts["GARCH"]) - x ** 2 / forecasts["GARCH"])[split:]
blocks = d[: len(d) // 63 * 63].reshape(-1, 63).mean(1)
print(f"GARCH better than 250 days by {d.mean():.4f}, t from quarterly blocks {blocks.mean() / (blocks.std(ddof=1) / len(blocks) ** 0.5):.1f}")
year = r.groupby(r.index.year).std() * 252 ** 0.5
print("\nyearly volatility %:", " ".join(f"{k}:{v:.1f}" for k, v in year.items()))
```

</details>
