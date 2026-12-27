# Real data · A steepener on the real yield curve

*Real market data: US Treasury par yields, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

July 2022: for the first time in years a 10-year US bond yields less than a 2-year one. "It cannot invert much further, and it always comes back." You buy 2-year and sell 10-year bonds, 10,000 dollars per basis point on each side.

![US 10-year minus 2-year yield: deep inversion from 2022 to 2024.](figures/real-slope.svg)

### Your task

1. Calculate the face amounts for equal sensitivity.
2. Split the result into the change of the curve and the carry (yield minus 3-month financing), day by day.
3. Compare four periods.

### The result

```output
10y minus 2y, basis points, end of year:
2006:-11 2007:99 2008:149 2009:271 2010:269 2011:164 2012:153 2013:266 2014:150 2015:121 2016:125 2017:51 2018:21 2019:34 2020:80 2021:79 2022:-53 2023:-35 2024:33 2025:71 2026:19
lowest -108 on 2023-07-03, highest 291 on 2011-02-04, daily sd 4.0 bp

steepener with 10,000 a basis point        curve       carry       total   millions 2y / 10y
2007 to 2008                          1,510,000        7,157    1,517,157   53 / 13
2022: 'it cannot invert further'       -880,000      -10,330     -890,330   52 / 12
from the lowest point                 1,410,000     -403,708    1,006,292   53 / 12
held through                            530,000     -414,037      115,963   52 / 12

inverted from July 2022 until 2024-08-27 = 538 trading days
```

### What it says

**The forecast was right, the trade nearly worthless.** From July 2022 to the end of 2024 the curve steepened by 53 basis points, as expected: +530,000. The carry cost 414,000. There remained 116,000 for two and a half years.

**And on the way −890,000.** "It cannot go further" went on for another 88 basis points, to −108 on 3 July 2023. With a loss limit of 500,000 you would have been out before you were right. The inversion lasted 538 trading days.

**Why the carry is so negative.** 52 million of 2-year bonds must be financed at the short rate, against only 12 million of tens. When the 3-month rate stands above the 2-year yield, each day costs money on the *large* side. In 2007/08 the same position had no carry cost, and brought 1.5 million.

**Whoever bought at the lowest point** still lost 40% of the gain in the curve to the carry.

> [!hard] What the program simplifies
> It uses par yields instead of traded bonds, leaves out the "roll" down the curve and convexity, and finances at the bill rate instead of the repo rate. The roll in particular matters: with an inverted curve a 2-year bond ages into *higher* yields. Direction and order of magnitude are right, the last digit is not.

### Questions

**1.** 10y−2y was −20 bp on 15 July 2022. Which value in the program confirms this?

<details class="answer">
<summary>Solution</summary>

Curve −880,000 ÷ 10,000 = −88 bp down to −108: start at **−20**.

</details>

**2.** The daily standard deviation of the slope is 4.0 bp. Daily risk of the position? Over a year?

<details class="answer">
<summary>Solution</summary>

**40,000**; × √252 = 635,000. A loss of 890,000 is thus 1.4 standard deviations of a year: unpleasant, not unusual.

</details>

**3.** Estimate the yearly carry for: 52 million at 4.7% minus 5.3%, less 12 million at 4.2% minus 5.3%.

<details class="answer">
<summary>Solution</summary>

−312,000 + 132,000 = **−180,000** a year.

</details>

**4.** By how many basis points a year must the curve steepen for this carry to be earned?

<details class="answer">
<summary>Solution</summary>

**18 bp**. This is the true forecast that the trade contains: not "steeper" but "steeper by more than 18 a year".

</details>

**5.** With which instrument would you limit the loss on the way?

<details class="answer">
<summary>Solution</summary>

For example an option on the slope (or a payer swaption against a receiver), or half the size with a plan for adding. A tight stop would have triggered, as shown. Size decides: at 3,000 per basis point the −88 would have been 267,000.

</details>

### The whole program

Run it with `python learn/quant/topics/O05/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""A steepener on real yields: result, carry, and the trap of waiting."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import yields

y = yields()[["3m", "2y", "10y"]].dropna()


def dv01(rate, years):
    """Per 1,000,000 face of a par bond, for one basis point."""
    n = np.arange(1, 2 * years + 1)
    p = lambda r: rate / 2 * ((1 + r / 200) ** -n).sum() + 100 * (1 + r / 200) ** (-2.0 * years)
    return (p(rate - 0.005) - p(rate + 0.005)) * 1e4


def steepener(start, end):
    """Long 2-year, short 10-year, 10,000 per basis point each side, rebalanced every day."""
    d = y.loc[start:end]
    curve = 1e4 * ((d["10y"] - d["2y"]).iloc[-1] - (d["10y"] - d["2y"]).iloc[0]) * 100
    carry = 0.0
    for t in range(len(d) - 1):
        a, b, f = d["2y"].iloc[t], d["10y"].iloc[t], d["3m"].iloc[t]
        n2, n10 = 1e4 / dv01(a, 2) * 1e6, 1e4 / dv01(b, 10) * 1e6
        carry += (n2 * (a - f) - n10 * (b - f)) / 100 / 252
    return curve, carry, 1e4 / dv01(d["2y"].iloc[0], 2), 1e4 / dv01(d["10y"].iloc[0], 10)


s = (y["10y"] - y["2y"]) * 100
print("10y minus 2y, basis points, end of year:")
print(" ".join(f"{k}:{v:.0f}" for k, v in s.groupby(s.index.year).last().items()))
print(f"lowest {s.min():.0f} on {s.idxmin().date()}, highest {s.max():.0f} on {s.idxmax().date()}, daily sd {s.diff().std():.1f} bp")
print("\nsteepener with 10,000 a basis point        curve       carry       total   millions 2y / 10y")
for a, b, label in (("2007-06-01", "2008-12-31", "2007 to 2008"), ("2022-07-15", "2023-07-03", "2022: 'it cannot invert further'"),
                    ("2023-07-03", "2024-12-31", "from the lowest point"), ("2022-07-15", "2024-12-31", "held through")):
    c, k, n2, n10 = steepener(a, b)
    print(f"{label:34} {c:12,.0f} {k:12,.0f} {c + k:12,.0f}   {n2:.0f} / {n10:.0f}")
first = s.loc["2022-07-01":].index[0]
under = s.loc["2022-07-06":]
back = under[under >= 0].index
print("\ninverted from July 2022 until", back[0].date(), f"= {len(under.loc[:back[0]])} trading days")
```

</details>
