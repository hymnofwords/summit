# Going further · One paper a month

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

Reading papers makes you well-read. *Recalculating* them makes you a researcher. This sheet turns that into a habit: one paper each month, one table or figure, recalculated independently.

### H01.05.b · The routine

1. **Choose** a paper with a claim that you can test with data you may use.
2. **One sentence for the claim**, with sample, period, measure and size. Where it is not stated: "not stated" (T07.01).
3. **Write down the assumptions**, and what you will do differently, *before* the first calculation.
4. **Recalculate one figure.** Not everything. From the description, not from the authors' code.
5. **Log the deviations**, including those that you can explain.
6. **Have it rerun.** Give your instructions to someone else and say nothing. Wherever they ask, your instructions are incomplete.

### An example, from beginning to end

**Paper.** John Cotter, "Uncovering Long Memory in High Frequency UK Futures", freely available on arXiv.

**Claim.** Returns themselves are hardly correlated with their past, but the *size* of a return is, over many days. If you raise the size to a power d, for which d is this memory strongest? Cotter finds a value *below 1*: 0.5 for the share index and the long bond, 0.75 for the interest rate contract. He also reports that Ding, Granger and Engle found **d = 1** in 1993, for *daily* share indices.

Two papers, two answers. This is the best kind of claim to check: whatever you find, it is worth something.

**What we do differently.** Cotter uses 5-minute returns of three London futures from 1998 and 1999. We have *daily* ECB exchange rates since 1999. So this is not a reproduction of his table. It is a test of whether one of the two answers *carries over*. We define "memory" as the average autocorrelation over lags of 1, 5, 10, 50 and 100 days, fixed before looking.

**Result.**

```output
average autocorrelation of |r|^p over lags 1, 5, 10, 50, 100; euro against ...
power        0.25    0.5   0.75    1.0   1.25    1.5    2.0    3.0   largest at
USD         0.076  0.093  0.102  0.107  0.107  0.104  0.092  0.066   1.25
JPY         0.108  0.136  0.150  0.155  0.153  0.144  0.114  0.052   1.0
GBP         0.108  0.129  0.143  0.152  0.156  0.155  0.138  0.080   1.25
CHF         0.177  0.191  0.178  0.132  0.071  0.030  0.005  0.000   0.5
SEK         0.094  0.113  0.125  0.133  0.137  0.137  0.130  0.099   1.5
NOK         0.071  0.096  0.112  0.122  0.127  0.126  0.115  0.095   1.25
CAD         0.104  0.121  0.130  0.133  0.133  0.129  0.112  0.067   1.0
AUD         0.088  0.107  0.119  0.126  0.127  0.124  0.106  0.063   1.25
NZD         0.075  0.088  0.094  0.095  0.092  0.087  0.070  0.035   1.0
returns themselves, lag 1, USD: -0.007
CHF without 15 January 2015:   0.178  0.196  0.197  0.180  0.145  0.100  0.034  0.004   0.75
```

![Memory against the power, for dollar, pound and franc.](figures/powers.svg)

**Judgement.** In eight of nine currencies the maximum lies between d = 1 and d = 1.5, and in each of these the memory at d = 1 is stronger than at d = 2. So for daily exchange rates we are close to the 1993 answer, slightly above it. "Below 1" does not carry over. Whether that is due to the 5-minute interval, the period or the market, our test *cannot* say: we changed all three at once.

**The deviation.** The Swiss franc: maximum at 0.5, and at d = 2 practically no memory at all (0.005). Look for the reason first. *One day*: on 15 January 2015 the franc jumped by about 15%. Squared, this one day dominates the entire sum. Without it the memory at d = 1 rises from 0.132 to 0.180, and the maximum moves to 0.75. That is still below 1. So the franc remains the one currency that agrees with Cotter's finding, though far less strongly than the first row suggests.

This was worth the evening. The square is not just "somewhat worse". It hangs on single days. This applies to every model that feeds on squared returns (I05), and you have now seen it with your own numbers.

### The sheet that remains

| Field | In the example |
|---|---|
| Paper, version, pages read | Cotter, arXiv 1103.5651, version 1, pages 2 to 4, 9 and 13 |
| Claim in one sentence | memory of \|r\|^d strongest for d below 1 (5-minute futures, 1998 to 1999) |
| Data, first and last day, licence | ECB reference rates, 1999 to 30 November 2026 |
| Decided beforehand | nine currencies, five lags, eight powers |
| Result | 8 of 9 between 1 and 1.5: not carried over |
| Deviation and cause | franc: largely one day in January 2015; still 0.75 without it |
| Changes to the method after looking | franc also calculated without that day; both reported |
| Run by | `python learn/quant/topics/H01/lab/further.py`, about one second |
| Rerun by, on, questions | to be filled in |

The template of the social science data editors asks for the same in its README: where the data comes from and who may use it, which software in which version, how long it takes, and in what order the programs run.

> [!watch] Agreement can be wrong too
> If your number agrees with the paper at the first attempt, check especially carefully whether you have adopted its mistake, for example the same look-ahead. Even the large collection of Open Source Asset Pricing, which recalculates published share signals, records corrections in its news: in October 2024 a look-ahead error in one signal.

### Where to find your next paper

Chen and Zimmermann publish recalculated versions of the signals from the literature, together with a comparison of the t-values. Choose one signal, find the *original* paper, calculate it from your own data or on a small sample, and compare *three* numbers: original, their version, yours. If you have no access to share data, use the ECB and Treasury files here and choose claims that can be tested with them: carry, trend, yield curve, volatility.

### Exercises

**1.** Formulate the claim "momentum works" as a sentence that can be tested.

<details class="answer">
<summary>Solution</summary>

For example: "Among the nine most traded currencies against the euro, those with the highest 12-month return earned more in the following month than those with the lowest, 1999 to 2026, before costs, average difference above 0 with t above 2." Assets, signal, period, measure and threshold are fixed.

</details>

**2.** In the franc example a value was removed. When is that permitted?

<details class="answer">
<summary>Solution</summary>

If the reason lies *outside* the result (a unique event, explained and dated), and if **both** results are shown. It is not permitted to delete days until the maximum is at 1.

</details>

**3.** The original reports 0.6% a month (standard error 0.2%). Yours: 0.3% (standard error 0.25%). Is it refuted?

<details class="answer">
<summary>Solution</summary>

Difference 0.3, standard error √(0.2² + 0.25²) = 0.32 (if the samples are independent). Less than one standard error: **neither refuted nor confirmed**. Your sample is too short to tell 0.6 and 0 apart.

</details>

**4.** Someone runs your program and obtains 0.106 instead of 0.107 for the dollar. What do you look at first?

<details class="answer">
<summary>Solution</summary>

The data version (the ECB file grows daily: a later last day), then the version of the libraries, then the order of the steps. This is precisely why the last day and the versions belong on the sheet.

</details>

### The whole program

Run it with `python learn/quant/topics/H01/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Reproducing one figure of a paper: for which power of |return| is the memory strongest?"""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

POWERS = [0.25, 0.5, 0.75, 1.0, 1.25, 1.5, 2.0, 3.0]


def acf(x, k):
    d = x - x.mean()
    return (d[k:] * d[:-k]).sum() / (d * d).sum()


print("average autocorrelation of |r|^p over lags 1, 5, 10, 50, 100; euro against ...")
print("power     " + "".join(f"{p:7}" for p in POWERS) + "   largest at")
wins = []
for name in ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]:
    r = np.log(fx()[name]).diff().dropna().to_numpy()
    m = [np.mean([acf(np.abs(r) ** p, k) for k in (1, 5, 10, 50, 100)]) for p in POWERS]
    wins.append(POWERS[int(np.argmax(m))])
    print(f"{name:10}" + "".join(f"{v:7.3f}" for v in m) + f"   {wins[-1]}")
print("returns themselves, lag 1, USD:", round(acf(np.log(fx()["USD"]).diff().dropna().to_numpy(), 1), 3))

r = np.log(fx()["CHF"]).diff().dropna()
calm = r[r.index != "2015-01-15"].to_numpy()
m = [np.mean([acf(np.abs(calm) ** p, k) for k in (1, 5, 10, 50, 100)]) for p in POWERS]
print("CHF without 15 January 2015: " + "".join(f"{v:7.3f}" for v in m) + f"   {POWERS[int(np.argmax(m))]}")
```

</details>
