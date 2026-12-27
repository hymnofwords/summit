# Real data · A real pair: Norwegian against Swedish krona

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

Two neighbours, similar economies, currencies that long cost almost the same. The textbook example of a pair. The rule: enter at two standard deviations from the 250-day average, leave at the average.

![Price of a Swedish krona in Norwegian kroner with its 250-day average.](figures/real-pair.svg)

### Your task

1. Test whether the ratio returns (Dickey–Fuller), separately for two halves and in total.
2. Calculate the rule with one day of delay and 3 bp per leg.
3. Look for the largest fall and the largest deviation.

### The result

```output
NOK for one SEK, yearly average:
1999:0.944 2000:0.961 2001:0.870 2002:0.820 2003:0.877 2004:0.917 2005:0.863 2006:0.870 2007:0.867 2008:0.855 2009:0.822 2010:0.840 2011:0.863 2012:0.859 2013:0.902 2014:0.918 2015:0.957 2016:0.982 2017:0.968 2018:0.936 2019:0.930 2020:1.023 2021:1.002 2022:0.950 2023:0.995 2024:1.017 2025:1.059 2026:1.006
1999-2012: Dickey-Fuller t -2.71 (limit -2.86), half-life 186 days
2013-2026: Dickey-Fuller t -3.22 (limit -2.86), half-life 136 days
1999-2026: Dickey-Fuller t -2.50 (limit -2.86), half-life 384 days

rule: enter at 2 sd, leave at the average. 31 trades, gross 12.1%, net 8.5%
to 2012    +5.2%  Sharpe +0.07
from 2013  +6.9%  Sharpe +0.08
largest fall 20.0% ending 2005-11-09; highest |z| reached 5.8 on 2020-03-19
```

### What it says

**In halves "stationary", in total not.** From 1999 to 2012: −2.71 (just not). From 2013: −3.22 (yes). Together: −2.50 (no). The explanation is visible in the picture: around 0.87 in the first half, around 0.98 in the second. The ratio returns, but to a mean that *itself* wanders. Norway lives from oil, Sweden does not.

**28 years, 31 trades, 8.5% net in total.** 0.3% a year with a fall of up to 20%. Sharpe about 0.07: indistinguishable from nothing.

**A deviation of 5.8 standard deviations.** On 19 March 2020, with oil collapsing, the Norwegian krone fell as never before. The rule had been in the position since the end of November 2019, because it entered at 2. At the worst point it was down 14%. It left in January 2021 with a loss of **6%**, and by its own logic correctly: "back at the average". But the average had come to the price, not the price to the average.

**The half-life is half a year.** With it you get only about one or two independent opportunities a year. Even if the effect is real, 28 years are little evidence.

### Questions

**1.** A half-life of 136 days: which coefficient k in Δs = −k·s does it correspond to?

<details class="answer">
<summary>Solution</summary>

k = 1 − 0.5^{1/136} = **0.0051** a day.

</details>

**2.** 31 trades, net 8.5%, gross 12.1%. Costs per trade?

<details class="answer">
<summary>Solution</summary>

3.6%/31 = **0.12%**: 2 legs × 3 bp × 2 (in and out) = 12 bp. Correct.

</details>

**3.** You had tried 200 pairs, of which this one gives −3.22. How many pairs of pure random walks exceed −2.86?

<details class="answer">
<summary>Solution</summary>

5% × 200 = **10**. Without an economic reason stated beforehand, the test proves nothing.

</details>

**4.** Which cost is missing from the calculation?

<details class="answer">
<summary>Solution</summary>

The **interest difference** between the two currencies over months of holding (financing). At 1% a year it is larger than the whole net profit.

</details>

**5.** State a stopping rule that does not depend on the loss, but on the reason for the trade.

<details class="answer">
<summary>Solution</summary>

For example: end if the relation of the *causes* breaks (oil price moves by more than 30% since entry), if the position is older than three half-lives (about 400 days), or if the 250-day average itself has moved to the price.

</details>

### The whole program

Run it with `python learn/quant/topics/K02/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""A real pair: Norwegian against Swedish krona."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

f = fx()
x, y = np.log(f.SEK), np.log(f.NOK)
s = (y - x).dropna()  # log of NOK per SEK
print("NOK for one SEK, yearly average:")
print(" ".join(f"{k}:{v:.3f}" for k, v in np.exp(s).groupby(s.index.year).mean().items()))


def dickey_fuller(v):
    d = np.diff(v)
    X = np.column_stack([np.ones(len(d) - 1), v[1:-1], d[:-1]])
    b, *_ = np.linalg.lstsq(X, d[1:], rcond=None)
    e = d[1:] - X @ b
    return b[1], b[1] / np.sqrt(e @ e / (len(e) - 3) * np.linalg.inv(X.T @ X)[1, 1])


for a, b in (("1999", "2012"), ("2013", "2026"), ("1999", "2026")):
    k, t = dickey_fuller(s.loc[a:b].values)
    print(f"{a}-{b}: Dickey-Fuller t {t:.2f} (limit -2.86), half-life {np.log(0.5) / np.log(1 + k):.0f} days")

window, entry = 250, 2.0
z = (s - s.rolling(window).mean()) / s.rolling(window).std()
pos, p = [], 0
for v in z.values:
    if np.isnan(v):
        p = 0
    elif p == 0 and abs(v) > entry:
        p = -np.sign(v)
    elif p != 0 and p * v >= 0:
        p = 0
    pos.append(p)
pos = np.array(pos)
move = np.diff(s.values, append=np.nan)
pnl = np.nan_to_num(np.roll(pos, 1) * move)[window + 1:]
trades = int(np.sum((np.diff(pos) != 0) & (pos[1:] != 0)))
cost = np.abs(np.diff(pos))[window:] * 2 * 3e-4  # two legs, 3 bp each
year = s.index.year[window + 1:]
print(f"\nrule: enter at 2 sd, leave at the average. {trades} trades, gross {pnl.sum() * 100:.1f}%, net {(pnl.sum() - cost.sum()) * 100:.1f}%")
half = year <= 2012
for name, m in (("to 2012", half), ("from 2013", ~half)):
    print(f"{name:10} {pnl[m].sum() * 100:+.1f}%  Sharpe {pnl[m].mean() / pnl[m].std() * 252 ** 0.5:+.2f}")
curve = np.cumsum(pnl)
fall = np.maximum.accumulate(curve) - curve
print(f"largest fall {fall.max() * 100:.1f}% ending {s.index[window + 1:][fall.argmax()].date()}; highest |z| reached {np.nanmax(np.abs(z)):.1f} on {z.abs().idxmax().date()}")
```

</details>
