# Real data · Does diversification hold when it is needed?

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

Eleven currencies, each scaled to the same risk. Eleven independent bets would divide the risk by √11 = 3.32. How much do you really get, and what is left of it in crises?

![Average correlation of eleven currencies over one year.](figures/real-correlation.svg)

### Your task

1. Average correlation and diversification ratio (mean volatility ÷ volatility of the mix) in six periods.
2. The worst days of the mix: how many currencies fall together?
3. Look at the correlations with the Australian dollar in autumn 2008.

### The result

```output
period        average correlation   diversification ratio (perfect: 3.32)
1999    2026            0.22                 1.84
2004    2006            0.12                 2.21
2008-09 2009-03         0.14                 2.13
2012    2014            0.23                 1.82
2020-02 2020-05         0.28                 1.70
2022    2024            0.19                 1.96

worst day of the equal-risk mix: 2000-09-22 -7.0 sd
on the worst 2% of days 9.8 of 11 currencies fall together

autumn 2008, correlation with AUD: {'USD': -0.06, 'JPY': -0.51, 'GBP': 0.29, 'CHF': -0.45, 'CAD': 0.46, 'NOK': 0.28, 'SEK': 0.33, 'NZD': 0.84, 'PLN': 0.38, 'ZAR': 0.41}
```

### What it says

**1.84 instead of 3.32.** An average correlation of 0.22 looks harmless. But with eleven positions it already halves the benefit: the effective number of bets is 1.84² = 3.4.

**The surprise: the average did *not* rise in autumn 2008.** 0.14, less than usual. Two groups had formed. Australian and New Zealand dollar, krona and rand fell; yen (−0.51 with AUD) and franc (−0.45) rose, because they had been the borrowed currencies. An average over both groups hides it. In shares almost everything has the same sign and correlations rise in crises; in currencies the *structure* changes.

**On the worst days nearly all fall together.** 9.8 of 11. That is almost by definition: we have picked the days on which the sum is worst. But it shows the common factor: everything is measured against the **euro**. The worst day, 22 September 2000, was the day on which the central banks bought euros together. The euro rose, and "eleven different positions" were *one* bet against it.

> [!watch] Conditional counts mislead
> "On bad days the correlation is higher" is also found in data with constant correlation, if one picks the days by the result. For a fair test compare with simulated normal data of the same correlation.

### Questions

**1.** Average correlation 0.22, n = 11: calculate the diversification ratio.

<details class="answer">
<summary>Solution</summary>

1/√(1/11 + (10/11) × 0.22) = 1/√0.291 = **1.85**.

</details>

**2.** What would it be with 100 currencies of the same correlation? The limit?

<details class="answer">
<summary>Solution</summary>

1/√(0.01 + 0.99 × 0.22) = **2.10**; limit 1/√0.22 = 2.13. After the first dozen more names help little.

</details>

**3.** You hold AUD long and JPY short, each with 1% daily risk. Risk in autumn 2008 (−0.51) and with a normal value of 0.07?

<details class="answer">
<summary>Solution</summary>

√(2 − 2ρ): **1.74%** and 1.36%. The popular "carry" position had 27% more risk precisely in the crisis.

</details>

**4.** How would you remove the euro from the portfolio?

<details class="answer">
<summary>Solution</summary>

Weights summing to zero (as much long as short, each scaled by risk), or subtract the average move of all currencies. Then only relative bets remain.

</details>

**5.** Which figure would you give to the risk committee in addition to the average correlation?

<details class="answer">
<summary>Solution</summary>

The share of the **first principal component** and the loss in named scenarios (2000, 2008, 2015, 2016): they show the common bet that the average hides.

</details>

### The whole program

Run it with `python learn/quant/topics/J03/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Does diversification hold when it is needed? Twenty-seven years of currencies against the euro."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

codes = ["USD", "JPY", "GBP", "CHF", "AUD", "CAD", "NOK", "SEK", "NZD", "PLN", "ZAR"]
r = -np.log(fx()[codes]).diff().dropna()  # gain of the currency against the euro
n = len(codes)


def average_correlation(x):
    c = np.corrcoef(x.values.T)
    return (c.sum() - n) / (n * (n - 1))


def ratio(x):
    """Average volatility divided by the volatility of the equal-risk mix."""
    z = x / x.std()
    return 1 / z.mean(1).std()


print("period        average correlation   diversification ratio (perfect: 3.32)")
for a, b in (("1999", "2026"), ("2004", "2006"), ("2008-09", "2009-03"), ("2012", "2014"), ("2020-02", "2020-05"), ("2022", "2024")):
    x = r.loc[a:b]
    print(f"{a:7} {b:7} {average_correlation(x):12.2f} {ratio(x):20.2f}")

mix = (r / r.std()).mean(1)
worst = mix.nsmallest(20)
print("\nworst day of the equal-risk mix:", worst.index[0].date(), f"{worst.iloc[0] / mix.std():.1f} sd")
z = r / r.std()
bad = z.loc[mix < mix.quantile(0.02)]
print(f"on the worst 2% of days {(bad < 0).sum(1).mean():.1f} of {n} currencies fall together")
c = r.loc["2008-09":"2009-03"].corr().round(2)
print("\nautumn 2008, correlation with AUD:", c["AUD"].drop("AUD").to_dict())
```

</details>
