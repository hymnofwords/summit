# Real data · Value at risk against 28 years of reality

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

"With a probability of 99% we lose no more than X tomorrow." We calculate X each day from the last 500 days and count how often it was exceeded. It should be 66 days.

![Daily changes of EUR/CHF and the 99 percent limit up to January 2015.](figures/real-franc-var.svg)

### Your task

1. Normal and historical 99% VaR with a window of 500 days for six currencies; count the breaches.
2. What did both say about a million euros against francs on 14 January 2015?
3. Do the breaches come in clusters? Does a faster volatility help?

### The result

```output
99% daily VaR, 500 days back, from 2001
code   breaches  expected   worst loss / VaR of that day   historical: breaches
USD        96        66                  3.1                         72
JPY        91        66                  1.9                         83
GBP       127        66                  4.0                         92
AUD       136        66                  4.2                         82
CHF       124        66                 31.7                         93
ZAR       129        66                  3.8                         78

14 January 2015, long EUR/CHF, 1,000,000: normal VaR 4,910, historical VaR 6,511, next day -144,047

USD: breaches within 10 days of the one before: 500-day window 28% of 96, EWMA 19% of 125
```

### What it says

**The normal VaR is broken 1.4 to 2 times as often as promised.** 91 to 136 instead of 66. The standard error of the count is √(6,646 × 0.01 × 0.99) = 8, so even 91 is three errors too many. The historical method is better (72 to 93) but also too optimistic: the window reacts slowly when turbulence begins.

**The franc.** Normal VaR 4,910, historical 6,511. Loss on the next day: **144,047**. No choice of method, window or confidence level would have helped, because the data contained nothing but the floor. This is what stress scenarios are for: "what if the promise falls?" costs one minute of thought.

**Clusters.** 28% of the breaches come within ten days of the previous one; with independence it would be about 13%. EWMA lowers this to 19%, because it raises the limit after a shock. But it has more breaches in total (125): it falls quickly in calm times, and the normal quantile does not fit the tails.

### Questions

**1.** 96 breaches with 66 expected: z-value?

<details class="answer">
<summary>Solution</summary>

30/8.1 = **3.7**: the model is rejected.

</details>

**2.** With independence, what is the chance that the next breach comes within 10 days, if 1.44% of days are breaches?

<details class="answer">
<summary>Solution</summary>

1 − 0.9856¹⁰ = **13.5%**, against a measured 28%.

</details>

**3.** By which factor would you have to raise the normal VaR for USD, if the tail exponent is 4.7 and you want 66 instead of 96 breaches?

<details class="answer">
<summary>Solution</summary>

(96/66)^{1/4.7} = **1.08**. A small change of the limit, a large one of the count.

</details>

**4.** Traffic-light rule: 250 days, 99%. How many breaches does a correct model exceed with 5% probability?

<details class="answer">
<summary>Solution</summary>

Mean 2.5; P(more than 4) = 10.8%, P(more than 5) = 4.1%: from **6** breaches on doubt is justified.

</details>

**5.** How would you limit the franc position, although the VaR shows 5,000?

<details class="answer">
<summary>Solution</summary>

By **size** and by scenario: loss at −20% overnight, 200,000 for a million. If the capital cannot bear it, the position is too large, whatever the VaR says.

</details>

### The whole program

Run it with `python learn/quant/topics/J06/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Value at risk on real currencies, and what it said about the franc on 14 January 2015."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

from statistics import NormalDist

f = fx()
window, level = 500, 0.99
z99 = NormalDist().inv_cdf(level)
print("99% daily VaR, 500 days back, from 2001")
print("code   breaches  expected   worst loss / VaR of that day   historical: breaches")
for code in ("USD", "JPY", "GBP", "AUD", "CHF", "ZAR"):
    r = -np.log(f[code]).diff().dropna()  # long the currency
    r = -r if code == "CHF" else r        # long euro against francs
    x = r.values
    hits = hist = 0
    worst = 0.0
    n = 0
    for t in range(window, len(x)):
        past = x[t - window:t]
        normal = z99 * past.std()
        n += 1
        hits += x[t] < -normal
        hist += x[t] < np.quantile(past, 1 - level)
        worst = max(worst, -x[t] / normal)
    print(f"{code}  {hits:8} {n * (1 - level):9.0f} {worst:20.1f} {hist:26}")

chf = np.log(f.CHF).diff().dropna()
past = chf.loc[:"2015-01-14"].iloc[-window:]
print(f"\n14 January 2015, long EUR/CHF, 1,000,000: normal VaR {z99 * past.std() * 1e6:,.0f}, "
      f"historical VaR {-np.quantile(past, 0.01) * 1e6:,.0f}, next day {(np.exp(chf.loc['2015-01-15']) - 1) * 1e6:,.0f}")

ewma, v, hits, days = [], None, 0, []
u = -np.log(f.USD).diff().dropna()
v = u.iloc[:250].var()
for d, x in u.iloc[250:].items():
    if x < -z99 * v ** 0.5:
        days.append(d)
    v = 0.94 * v + 0.06 * x * x
gaps = np.diff([u.index.get_loc(d) for d in days])
plain = [u.index[t] for t in range(window, len(u)) if u.iloc[t] < -z99 * u.iloc[t - window:t].std()]
g2 = np.diff([u.index.get_loc(d) for d in plain])
print(f"\nUSD: breaches within 10 days of the one before: 500-day window {np.mean(g2 <= 10):.0%} of {len(plain)}, EWMA {np.mean(gaps <= 10):.0%} of {len(days)}")
```

</details>
