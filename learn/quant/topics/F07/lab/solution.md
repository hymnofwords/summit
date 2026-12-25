# Lab solution

1. The first moment at which somebody could trade on the news:

| News | First tradable moment |
|---|---|
| Thursday 16:20 | **Friday 09:30**, the market was already closed |
| Sunday 10:00 | **Monday 09:30** |
| Wednesday 11:00, original filing | **Wednesday 11:00**, during the session |
| its amendment, six weeks later | an event of its own, dated by its own publication |

If the database shows only the amended numbers, do not put them on the original date.

```python
import math
import numpy as np

share, market = np.array([0.2, 5.1, 1.3]), np.array([-0.5, 1.5, 1.0])
abnormal = share - 1.2 * market
print("abnormal", abnormal.round(2), "  total", abnormal.sum().round(2))

rng = np.random.default_rng(7)
m = rng.normal(0, 1, 500)
s = 1.2 * m + rng.normal(0, 2, 500)
ar = s - 1.2 * m
car = ar[:-2] + ar[1:-1] + ar[2:]
means = np.array([rng.choice(car, 30, replace=False).mean() for _ in range(1000)])
print(f"one share, random dates: centre {means.mean():.2f}, spread {means.std():.2f}, share beyond 1% in size {np.mean(abs(means) > 1):.1%}")

# 30 different shares, all with the event on the same date; part of each day's noise is common to them
common = math.sqrt(0.3)
own = math.sqrt(0.7)
same = []
for _ in range(1000):
    noise = 2 * (common * rng.standard_normal((1, 3)) + own * rng.standard_normal((30, 3)))
    same.append(noise.sum(1).mean())
same = np.array(same)
print(f"30 shares, one date:     centre {same.mean():.2f}, spread {same.std():.2f}, share beyond 1% in size {np.mean(abs(same) > 1):.1%}")
```

```text
abnormal [0.8 3.3 0.1]   total 4.2
one share, random dates: centre -0.08, spread 0.60, share beyond 1% in size 9.1%
30 shares, one date:     centre 0.00, spread 2.00, share beyond 1% in size 62.3%
```

2. Day −1: 0.2 − 1.2 × (−0.5) = 0.8. Day 0: 5.1 − 1.8 = 3.3. Day +1: 1.3 − 1.2 = 0.1. Together **4.2%**. The 0.8 on the day before may be a leak, or noise.
3. The made-up events centre on zero with a spread of 0.60. Theory gives 2 × √3 ÷ √30 = 0.63. The spread is what "nothing happened" looks like.
4. An average of 1% would be about 1.6 spreads from zero. Around **9%** of the studies without any event reach that size. Interesting, but no proof.

   With all 30 events on one date the picture changes. In the second run 30% of the daily noise is common to all shares, for example because they belong to one industry. The spread grows to **2.00**, and 62% of the empty studies show more than 1%. You have 30 rows but not much more than **three** independent observations. Averaging removes only what is not shared.
