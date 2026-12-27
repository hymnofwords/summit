# Real data · Fifty rules, one winner, and a hundred worlds without patterns

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

You try 50 trend rules on eleven currencies. The best has a Sharpe ratio of 0.53 over 4,000 days. Is it a find, or the winner of a lottery with 50 tickets?

![Best of 50 rules in 100 artificial worlds without patterns; the real best lies inside the heap.](figures/real-null.svg)

### Your task

1. Evaluate all 50 rules (sign of the move between `slow` and `fast` days ago) on the first 4,000 days.
2. Build worlds *without* a pattern: rearrange blocks of 5 days and flip signs by chance. All currencies of a day stay together.
3. In each world run the **whole search** and note the best result.
4. Then look, once, at the later 3,146 days.

### The result

```output
50 rules on the first 4000 days: best (21, 189) with Sharpe 0.53, worst -0.57, average -0.01
best of 50 in 100 worlds without a pattern: average 0.36, 95% below 0.63
p value of the real best: 0.19

the chosen rule afterwards (3146 days): -0.16; average of all rules afterwards -0.35
correlation of the 50 results before and after: -0.06
```

### What it says

**In worlds without any pattern the best rule reaches 0.36 on average, and 0.63 in 5% of cases.** The real best, 0.53, is thus good but not unusual: p = 0.19. Whoever tests *only the winner* (0.53 with an error of 1/√16 = 0.25) obtains t = 2.1 and announces a discovery.

**Afterwards: −0.16.** The chosen rule loses. The correlation between "good before" and "good after" over all 50 rules is −0.06: the ranking of the first half says nothing about the second.

**What must be kept in the null worlds.** The days stay whole, because eleven correlated currencies are not eleven independent ones. Blocks of 5 days stay whole, so that short dependence survives. The random signs destroy every longer trend, and that is precisely what the test is about.

> [!watch] The search has to be the same
> If you try another 50 rules after seeing the result, the null worlds must also search over 100. The most frequent error is not the wrong test but the uncounted attempt.

### Questions

**1.** p = 0.19: from how many of the 100 worlds does this value come?

<details class="answer">
<summary>Solution</summary>

(1 + k)/101 = 0.19 → k = **18** worlds had a better winner.

</details>

**2.** The best of 50 *independent* rules with error 0.25: expected maximum? Why was only 0.36 measured?

<details class="answer">
<summary>Solution</summary>

About 2.25 × 0.25 = **0.56**. The 50 rules resemble each other strongly: 0.36/0.25 = 1.44, the expected maximum of about **8** independent attempts.

</details>

**3.** Why 100 worlds? What is the error of p = 0.19?

<details class="answer">
<summary>Solution</summary>

√(0.19 × 0.81/100) = **0.04**. For the statement "not significant" this is enough; for a limit case (0.05) one would calculate 2,000.

</details>

**4.** The program cuts single moves at 6 standard deviations. Good or bad?

<details class="answer">
<summary>Solution</summary>

For the question "is there a pattern?" good: 15 January 2015 would otherwise decide everything. For the question "what would I have lost?" **forbidden**. State it in the report either way.

</details>

**5.** The later data showed −0.16. May you now choose the second-best rule and look again?

<details class="answer">
<summary>Solution</summary>

**No.** The later data have been used. Every further look makes them part of the search.

</details>

### The whole program

Run it with `python learn/quant/topics/H05/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Search 50 rules on real currencies, then ask how good the best would be in worlds without any pattern."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

codes = ["USD", "JPY", "GBP", "CHF", "AUD", "CAD", "NOK", "SEK", "NZD", "PLN", "ZAR"]
r = -np.log(fx()[codes]).diff().dropna().values
r = r / r.std(0)
np.clip(r, -6, 6, out=r)  # one day of the franc should not decide the test
split = 4000


def search(x):
    """Sharpe ratio of every rule: go with the sign of the move from `slow` to `fast` days ago."""
    level = np.vstack([np.zeros(x.shape[1]), np.cumsum(x, 0)])
    out = {}
    for fast in (0, 1, 5, 10, 21):
        for slow in (2, 5, 10, 15, 21, 30, 42, 63, 90, 126, 189, 252):
            if slow <= fast:
                continue
            t = np.arange(253, len(x) - 1)
            signal = np.sign(level[t - fast] - level[t - slow])
            pnl = (signal * x[t + 1]).mean(1)
            out[fast, slow] = pnl.mean() / pnl.std() * 252 ** 0.5
    return out


real = search(r[:split])
best = max(real, key=real.get)
print(f"{len(real)} rules on the first {split} days: best {best} with Sharpe {real[best]:.2f}, worst {min(real.values()):.2f}, average {np.mean(list(real.values())):.2f}")

rng = np.random.default_rng(11)
null = []
for _ in range(100):
    # Whole days stay together (correlation kept); random signs per 5-day block remove any drift or trend.
    signs = np.repeat(rng.choice([-1, 1], split // 5 + 1), 5)[:split]
    order = np.concatenate([np.arange(5) + 5 * k for k in rng.permutation(split // 5)])
    null.append(max(search((r[:split] * signs[:, None])[order]).values()))
null = np.sort(null)
print(f"best of {len(real)} in 100 worlds without a pattern: average {null.mean():.2f}, 95% below {null[94]:.2f}")
print(f"p value of the real best: {(1 + np.sum(null >= real[best])) / 101:.2f}")
later = search(r[split:])
print(f"\nthe chosen rule afterwards ({len(r) - split} days): {later[best]:+.2f}; average of all rules afterwards {np.mean(list(later.values())):+.2f}")
keys = list(real)
print(f"correlation of the {len(keys)} results before and after: {np.corrcoef([real[k] for k in keys], [later[k] for k in keys])[0, 1]:+.2f}")
```

</details>
