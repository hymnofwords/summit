# Real data · Are exchange rates normally distributed?

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

The normal distribution promises: moves beyond three standard deviations occur on 0.27% of days. We count 7,146 days of six currencies.

![Number of days beyond a given size: real EUR/USD against the normal distribution.](figures/real-tails.svg)

### Your task

1. Divide the daily log returns by their standard deviation. Count the days beyond 3 and 5.
2. Calculate the kurtosis (normal: 3) and estimate the tail exponent from the largest 100 values.
3. Add up returns over 5, 21 and 63 days. Does the distribution become more normal?
4. Divide each return by the volatility of the 60 days *before*. What remains?

### The result

```output
code   sd %   kurtosis  days beyond 3 sd (expected)  beyond 5 sd  largest in sd  tail exponent
USD   0.58       6.3        82 (19)                 6           8.2           4.7
JPY   0.70       8.0        96 (19)                13           8.7           3.9
GBP   0.48       8.8        85 (19)                12          11.1           3.6
AUD   0.63      10.0        89 (19)                12          10.1           3.9
SEK   0.40       6.0        96 (19)                 7           6.9           4.1
CHF   0.40     361.5        87 (19)                14          39.2           2.7

EUR/USD summed over k days: kurtosis
  1 days: 6.3  (7146 blocks)
  5 days: 4.4  (1429 blocks)
 21 days: 3.5  (340 blocks)
 63 days: 4.4  (113 blocks)

EUR/USD divided by its volatility of the 60 days before: kurtosis 5.0
```

### What it says

**Four to five times as many large days.** 82 to 96 instead of 19. Beyond five standard deviations the normal distribution expects 0.004 days in 28 years; there were 6 to 14.

**The tail exponent is about 4.** That means: twice as large, 2⁴ = 16 times rarer. In a normal distribution it would become rarer faster and faster. With exponent 4 the variance exists, but the kurtosis barely does: the measured value depends on the few largest days. In the franc *one* day drives it to 361.

**Sums become more normal, slowly.** From 6.3 to 3.5 over a month. The 4.4 for a quarter rests on only 113 blocks, and one of them, the late summer and autumn of 2008, has −18.8%. It is noise in the estimate of the kurtosis, not a contradiction.

**Part of the fat tail is changing volatility.** After dividing by the recent volatility the kurtosis falls from 6.3 to 5.0. Days are partly large because the *time* was turbulent. The rest comes from surprises that no volatility model sees in advance.

### Questions

**1.** How many days beyond 4 standard deviations does the normal distribution give for 7,146 days?

<details class="answer">
<summary>Solution</summary>

2 × 0.0000317 × 7,146 = **0.45**.

</details>

**2.** With tail exponent 4 and 82 days beyond 3 sd: how many beyond 6 would you expect?

<details class="answer">
<summary>Solution</summary>

82/2⁴ = **about 5**. (Beyond 5 there were 6: the order of magnitude fits.)

</details>

**3.** The franc: remove 15 January 2015 and the kurtosis falls sharply. May one report the figure without this day?

<details class="answer">
<summary>Solution</summary>

One may show **both**, never only the one without. For the question "how does it behave on ordinary days" the second is useful; for "what can happen to me" only the first counts.

</details>

**4.** The estimator uses the 100 largest values. What happens with 1,000 or with 10?

<details class="answer">
<summary>Solution</summary>

With 1,000 you no longer measure the tail but the middle (bias, exponent too small). With 10 the error is about α/√10 = 30% (noise). Plot the estimate against the number and look for a flat stretch.

</details>

**5.** Why is it wrong to set the 3-sd limit so that "0.27% of days" trigger an alarm?

<details class="answer">
<summary>Solution</summary>

It triggers on 82/7,146 = **1.1%** of days. Use the measured quantile or a Student distribution with 4 to 5 degrees of freedom.

</details>

### The whole program

Run it with `python learn/quant/topics/E04/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Are exchange rates normally distributed? Real tails."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

from statistics import NormalDist

f = fx()
print("code   sd %   kurtosis  days beyond 3 sd (expected)  beyond 5 sd  largest in sd  tail exponent")
for code in ("USD", "JPY", "GBP", "AUD", "SEK", "CHF"):
    r = np.log(f[code]).diff().dropna().values
    z = (r - r.mean()) / r.std()
    n = len(z)
    expected = 2 * NormalDist().cdf(-3) * n
    top = np.sort(np.abs(z))[::-1][:101]
    alpha = 1 / np.mean(np.log(top[:100] / top[100]))
    print(f"{code}  {r.std() * 100:5.2f}  {np.mean(z ** 4):8.1f}  {np.sum(np.abs(z) > 3):8} ({expected:.0f})  "
          f"{np.sum(np.abs(z) > 5):16}  {np.abs(z).max():12.1f}  {alpha:12.1f}")
r = np.log(f.USD).diff().dropna().values
print("\nEUR/USD summed over k days: kurtosis")
for k in (1, 5, 21, 63):
    s = r[: len(r) // k * k].reshape(-1, k).sum(1)
    print(f"{k:3} days: {np.mean((s - s.mean()) ** 4) / s.var() ** 2:.1f}  ({len(s)} blocks)")
s = np.array([r[i - 60:i].std() for i in range(60, len(r))])
z = r[60:] / s
print(f"\nEUR/USD divided by its volatility of the 60 days before: kurtosis {np.mean((z - z.mean()) ** 4) / z.var() ** 2:.1f}")
```

</details>
