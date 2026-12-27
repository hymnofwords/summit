# Real data · Trend and reversal on eleven real currencies

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

Three trend rules and two reversal rules, eleven currencies against the euro, 27 years. Positions are scaled by volatility. The rate of today decides, the *next* fixing fills, and only the move after that is earned.

![One-day reversal: small gross gain, ruin after costs of two basis points.](figures/real-costs.svg)

### Your task

1. Build the five rules without using anything from the future.
2. Compare gross and net with costs of 2 and 5 basis points per unit traded.
3. Look at the 60-day trend by periods.

### The result

```output
rule                     gross Sharpe   net at 2 bp   net at 5 bp   turnover a year
trend 20 days                 -0.16         -0.49         -0.99             376x
trend 60 days                 -0.06         -0.27         -0.58             236x
trend 250 days                 0.09         -0.03         -0.20             128x
reversal 1 day                 0.16         -1.46         -3.86            1738x
reversal 5 days                0.22         -0.41         -1.36             719x

27 years: standard error of a Sharpe ratio about 0.19

trend 60 days, gross Sharpe by period:
2000-2007: +0.08
2008-2014: +0.39
2015-2020: -0.37
2021-2026: -0.51

result on 15 January 2015: +12.7 sd of a usual day
```

### What it says

**No rule earns money after costs.** This is an honest result on public data with simple rules, and the most frequent one that you will see in this profession.

**Turnover decides.** Reversal over one day has a gross Sharpe of 0.16 and trades 1,738 times the capital in a year. At 2 bp this costs 35% of the capital a year. From +0.16 it becomes −1.46. The slow trend loses only 0.12 on the way from gross to net.

**The error is as large as the effects.** 27 years give a standard error of 0.19. The values −0.16, −0.06, 0.09, 0.16 and 0.22 are *all* compatible with zero, and none is distinguishable from the others.

**Periods.** Trend: +0.39 from 2008 to 2014, then −0.37 and −0.51. Whoever had tested in 2014 would have believed in it.

**And one single day.** On 15 January 2015 the trend was *short* of the euro against the franc by chance, and gained 12.7 standard deviations. With the opposite position it would have been the end. A result that rests on one day must be shown with and without it.

> [!why] Why show something that does not work?
> Because you now have a measuring rod. If your own test on similar data shows a Sharpe ratio of 2, the first suspicion should be an error in the time order, not a discovery.

### Questions

**1.** Turnover 1,738, costs 2 bp: yearly costs? And for the trend over 250 days?

<details class="answer">
<summary>Solution</summary>

1,738 × 0.0002 = **34.8%**; 128 × 0.0002 = 2.6%.

</details>

**2.** From these costs and the fall in the Sharpe ratio (0.16 → −1.46): what is the yearly volatility of the strategy?

<details class="answer">
<summary>Solution</summary>

34.8%/1.62 = **21%**.

</details>

**3.** At which costs would the one-day reversal be at zero?

<details class="answer">
<summary>Solution</summary>

0.16 × 21.5% = 3.4% a year ÷ 1,738 = **0.2 bp**. Nobody trades eleven currencies that cheaply.

</details>

**4.** What happens if you delete the waiting day (decide and fill at the same fixing)? Try it: replace the outer `shift(1)` in `run`.

<details class="answer">
<summary>Solution</summary>

The gross Sharpe ratio changes from +0.16 to **−0.35**. So the "reversal" does not even survive a shift of one day: the first day after a move goes slightly *with* it, the second slightly against it. A real effect does not change its sign like that; this looks like noise. (And filling at the same fixing would be forbidden anyway, since you know it only afterwards. In share data this error usually makes reversal look much *better*.)

</details>

**5.** Which fair next experiment would you propose, and what would you fix beforehand?

<details class="answer">
<summary>Solution</summary>

For example: 250-day trend, monthly instead of daily adjustment, 20 instead of 11 currencies (including emerging ones, with *their* costs and interest differences). Fixed beforehand: rule, costs, period, success if the net Sharpe exceeds 0.4. And interest must be included: currency positions earn the interest differential, which is missing here.

</details>

### The whole program

Run it with `python learn/quant/topics/K01/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Trend and reversal on eleven real currencies, before and after costs."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

codes = ["USD", "JPY", "GBP", "CHF", "AUD", "CAD", "NOK", "SEK", "NZD", "PLN", "ZAR"]
r = -np.log(fx()[codes]).diff().dropna()
vol = np.sqrt((r ** 2).ewm(halflife=30).mean()).shift(1)
level = r.cumsum()


def run(position, cost_bp):
    """Yesterday's rates decide, today's fixing fills, tomorrow's move is earned."""
    p = (position / vol).clip(-300, 300).shift(1).fillna(0) * 0.01 / len(codes) ** 0.5
    gross = (p.shift(1) * r).sum(1).iloc[300:]
    turnover = p.diff().abs().sum(1).shift(1).iloc[300:]
    net = gross - turnover * cost_bp / 1e4
    ann = lambda x: x.mean() / x.std() * 252 ** 0.5
    return ann(gross), ann(net), turnover.mean() * 252, gross


print("rule                     gross Sharpe   net at 2 bp   net at 5 bp   turnover a year")
curves = {}
for name, pos in (("trend 20 days", np.sign(level.diff(20))), ("trend 60 days", np.sign(level.diff(60))),
                  ("trend 250 days", np.sign(level.diff(250))), ("reversal 1 day", -np.sign(r)), ("reversal 5 days", -np.sign(level.diff(5)))):
    g, n2, turn, curve = run(pos, 2)
    curves[name] = curve
    print(f"{name:24} {g:10.2f} {n2:13.2f} {run(pos, 5)[1]:13.2f} {turn:15.0f}x")
years = len(curves["trend 60 days"]) / 256
print(f"\n{years:.0f} years: standard error of a Sharpe ratio about {years ** -0.5:.2f}")
c = curves["trend 60 days"]
print("\ntrend 60 days, gross Sharpe by period:")
for a, b in (("2000", "2007"), ("2008", "2014"), ("2015", "2020"), ("2021", "2026")):
    x = c.loc[a:b]
    print(f"{a}-{b}: {x.mean() / x.std() * 252 ** 0.5:+.2f}")
franc = c.copy()
print(f"\nresult on 15 January 2015: {c.loc['2015-01-15'] / c.std():+.1f} sd of a usual day")
```

</details>
