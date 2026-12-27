# Real data · The day the Swiss franc was set free

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

From September 2011 the Swiss National Bank promised: a euro will not cost less than 1.20 francs. For three years nothing happened, and volatility was tiny. Many small customers were long euros against francs with a deposit of 4% or less, "because the central bank stands behind it". On 15 January 2015 the bank withdrew the promise.

![EUR/CHF lies on the floor of 1.20 and falls by 14 percent in one day.](figures/real-franc.svg)

### Your task

1. Calculate USD/JPY, USD/CHF and CHF/JPY of 31 December 2014 from the euro rates.
2. How large was the move of 15 January, measured by the volatility of the time before?
3. A customer had 5,000 euros and a position of 125,000 euros. What remains?
4. Which currencies move together against the euro?

### The result

```output
2014-12-31: EUR/USD 1.2141, EUR/JPY 145.23, EUR/CHF 1.2024
USD/JPY = 119.62, USD/CHF = 0.9904, CHF/JPY = 120.78

EUR/CHF around 15 January 2015
2015-01-12 1.201
2015-01-13 1.201
2015-01-14 1.201
2015-01-15 1.028
2015-01-16 1.0128
2015-01-19 1.012
2015-01-20 1.0087

from 2011-09-07 to 2015-01-14: lowest 1.2008, daily volatility 0.21%
move on 15 January -15.6% = 74 daily standard deviations
long EUR 125,000 against francs with EUR 5,000: loss about 18,006 at the old rate

correlation of daily changes against the euro:
      USD   JPY   GBP   AUD   NOK
USD  1.00  0.55  0.42  0.25  0.03
JPY  0.55  1.00  0.22  0.07 -0.04
GBP  0.42  0.22  1.00  0.36  0.24
AUD  0.25  0.07  0.36  1.00  0.37
NOK  0.03 -0.04  0.24  0.37  1.00
```

### What it says

**Cross rates.** Both rates are "per euro", so the euro cancels out: USD/JPY = 145.23 ÷ 1.2141 = 119.62. In real trading you would pay two spreads for it.

**74 standard deviations.** With a normal distribution this would not happen once in the lifetime of the universe. The correct conclusion is not "bad luck" but: the volatility was that of a *promise*, not that of the franc. The price could move freely upwards, and it was held from below. Such a series shows calm until the holder lets go.

**A loss greater than the deposit.** 18,006 against 5,000 of capital: the customer *owes* 13,000. Stop orders at 1.19 did not help, because there was no trade at 1.19. Several brokers went bankrupt since their customers could not pay.

**Everything is measured in euros.** Dollar and yen correlate at 0.55 against the euro, partly because when the *euro* moves, all rates move. If you change the base currency, you change every correlation.

### Questions

**1.** Convert the loss: it was 21,625 francs. Why does the program say 18,006 euros, and how much is it at the new rate?

<details class="answer">
<summary>Solution</summary>

125,000 × (1.201 − 1.028) = 21,625 francs. Divided by 1.201 (old) = 18,006; at the new rate of 1.028 = **21,036** euros. The debt is in francs, and francs have become dearer.

</details>

**2.** What leverage could someone have had so that 5,000 euros would just have survived?

<details class="answer">
<summary>Solution</summary>

Loss of 21,036/125,000 = 16.8% of the position: at most **about 6 times**, not 25.

</details>

**3.** The daily volatility was 0.21%. What was the 99% value at risk for 125,000 euros, and what was it worth?

<details class="answer">
<summary>Solution</summary>

2.33 × 0.21% × 125,000 = **612**. The loss was 34 times as large. A risk figure from calm data cannot see the end of the calm.

</details>

**4.** Which other prices are held in a similar manner? Name two and the question you ask of each.

<details class="answer">
<summary>Solution</summary>

For example a currency peg (Hong Kong dollar, Danish krone), a money market fund at exactly 1.00, a stablecoin. The question: *who holds the price, with what means, and what happens if they stop?*

</details>

**5.** Which instrument would have shown the danger better than the volatility?

<details class="answer">
<summary>Solution</summary>

**Options** on EUR/CHF: puts far below 1.20 cost something, although the past showed no movement there. Their price contains the chance that the floor breaks (O04).

</details>

### The whole program

Run it with `python learn/quant/topics/C09/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Real cross rates and the day the Swiss franc was set free."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

f = fx()
day = f.loc["2014-12-31"]
print(f"2014-12-31: EUR/USD {day.USD}, EUR/JPY {day.JPY}, EUR/CHF {day.CHF}")
print(f"USD/JPY = {day.JPY / day.USD:.2f}, USD/CHF = {day.CHF / day.USD:.4f}, CHF/JPY = {day.JPY / day.CHF:.2f}")

print("\nEUR/CHF around 15 January 2015")
for d, v in f.CHF.loc["2015-01-12":"2015-01-20"].items():
    print(d.date(), v)
floor = f.CHF.loc["2011-09-07":"2015-01-14"]
r = np.log(floor).diff().dropna()
print(f"\nfrom 2011-09-07 to 2015-01-14: lowest {floor.min()}, daily volatility {r.std() * 100:.2f}%")
move = np.log(f.CHF.loc["2015-01-15"] / f.CHF.loc["2015-01-14"])
print(f"move on 15 January {move * 100:.1f}% = {abs(move) / r.std():.0f} daily standard deviations")
capital, position = 5_000, 125_000
loss = position * (1 - f.CHF.loc["2015-01-15"] / f.CHF.loc["2015-01-14"])
print(f"long EUR {position:,} against francs with EUR {capital:,}: loss about {loss:,.0f} at the old rate")
usd = np.log(f.USD).diff()
print("\ncorrelation of daily changes against the euro:")
print(np.log(f[["USD", "JPY", "GBP", "AUD", "NOK"]]).diff().corr().round(2).to_string())
```

</details>
