# Lab solution

```python
import random, math, statistics

def coverage(phi, n=50, trials=20000, seed=1):
    r = random.Random(seed); hit = 0
    for _ in range(trials):
        x = r.gauss(0, 1) / math.sqrt(1 - phi * phi); values = []
        for _ in range(n):
            x = phi * x + r.gauss(0, 1); values.append(x)
        m = statistics.fmean(values); se = statistics.stdev(values) / math.sqrt(n)
        hit += abs(m) <= 1.96 * se
    return hit / trials

for phi in (0, 0.5, 0.8):
    print(f"phi {phi}: covered {coverage(phi):.1%}   50 values are worth about {50 * (1 - phi) / (1 + phi):.0f}")
```

```text
phi 0: covered 94.2%   50 values are worth about 50
phi 0.5: covered 72.2%   50 values are worth about 17
phi 0.8: covered 45.8%   50 values are worth about 6
```

1. With independent values the interval holds what it promises, nearly: 94.2%. (With 50 values, 1.96 is a little too small. The t-value 2.01 would give 95%.) With φ = 0.5 it covers the truth in only **72%** of the studies, and with φ = 0.8 in **46%**. That is worse than tossing a coin, under a label that says 95%.
2. Each trial is one complete study with its own interval. Coverage is the share of studies whose interval contains the true mean. A single interval either contains it or does not.
3. If each value repeats part of the last one, 50 values carry less news than 50 separate ones. The last column shows what they are worth: about 17, or about 6. The formula s ÷ √n still divides by √50, so the interval is too narrow.
4. Pairs of trades that are open at the same time share the same market days. Two trades on the same share a day apart, or a buy and its partial fills, do the same. Count independent decisions, not rows.
