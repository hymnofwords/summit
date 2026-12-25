# Lab solution

```python
from math import exp, log, sqrt
from statistics import NormalDist
import random

N = NormalDist()
F, s, T = 100, 0.2, 0.25

def call(K):
    d1 = (log(F / K) + s * s * T / 2) / (s * sqrt(T))
    return F * N.cdf(d1) - K * N.cdf(d1 - s * sqrt(T))

def strip(step, low, high):
    total = 0.0
    for K in range(low, high + 1, step):
        c = call(K)
        p = c - F + K
        q = p if K < F else c if K > F else (p + c) / 2
        total += step * q / K ** 2
    return sqrt(2 / T * total)

for step, low, high in ((10, 70, 130), (5, 70, 130), (1, 50, 170), (1, 90, 110)):
    print(f"strikes {low} to {high} by {step:2d}: {strip(step, low, high):.2%}")

print("round trip +10%, then -9.09%: index", round(1.1 * (1 - 1 / 11), 4), "  2x fund", round(1.2 * (1 - 2 / 11), 4))

def year(seed):
    rng = random.Random(seed)
    index = fund = 1.0
    var = 0.0
    for _ in range(250):
        r = rng.gauss(0, 0.3 / sqrt(250))
        index *= 1 + r
        fund *= 1 + 2 * r
        var += r * r
    return index, fund, index ** 2 * exp(-var)

for seed in (1, 2, 3):
    index, fund, guess = year(seed)
    print(f"year {seed}: index {index - 1:+.1%}   2x fund {fund - 1:+.1%}   approximation {guess - 1:+.1%}")

curve = {0: 15.0, 1: 16.5, 2: 17.4, 3: 18.0}
for m in (1, 2, 3):
    print(f"future with {m} month(s) left at {curve[m]}: one month later {curve[m - 1]}, result {curve[m - 1] - curve[m]:+.1f}")
```

```text
strikes 70 to 130 by 10: 21.60%
strikes 70 to 130 by  5: 20.41%
strikes 50 to 170 by  1: 20.02%
strikes 90 to 110 by  1: 18.63%
round trip +10%, then -9.09%: index 1.0   2x fund 0.9818
year 1: index +31.0%   2x fund +57.6%   approximation +57.6%
year 2: index -21.3%   2x fund -43.7%   approximation -43.6%
year 3: index -41.7%   2x fund -69.0%   approximation -69.0%
future with 1 month(s) left at 16.5: one month later 15.0, result -1.5
future with 2 month(s) left at 17.4: one month later 16.5, result -0.9
future with 3 month(s) left at 18.0: one month later 17.4, result -0.6
```

1. The true volatility is 20%. A coarse grid gives 21.6%, a fine and wide one 20.0%. The last row is fine but **narrow**, from 90 to 110, and gives 18.6%: the cheap options far away are missing, and together they matter. A step that is too wide makes the sum too high, cut-off ends make it too low.
2. After +10% and −9.09% the index is back at 1. The fund is at **0.982**. It bought more after the rise and sold after the fall.

   The year is not always a loss. In year 1 the index gained 31.0% and the fund 57.6%, less than the 62% that "twice" suggests. In year 2 the index lost 21.3% and the fund 43.7%.

3. The approximation (index factor)² × e^(−variance) fits to about 0.1 points. With 30% volatility the drag is 0.09, so about 9% a year. It depends on how much the index **moves**, not on where it ends.
4. With this curve, and if nothing changes, one month costs **1.5** for the first future, 0.9 for the second and 0.6 for the third. The near end is steepest and most expensive to hold. If the index rises, the future may still earn, so this is what you pay for waiting and not a forecast.
