# Lab solution

```python
import math, random, statistics as st

rng = random.Random(6)
n, samples = 1000, 2000

def normal():
    return sum(rng.gauss(0, 1) for _ in range(n)) / n

def clustered():
    common = rng.gauss(0, 1)
    own = sum(rng.gauss(0, 1) for _ in range(n)) / n
    return math.sqrt(0.2) * common + math.sqrt(0.8) * own

def cauchy():
    return sum(math.tan(math.pi * (rng.random() - 0.5)) for _ in range(n)) / n

for name, draw in (("normal", normal), ("clustered", clustered), ("cauchy", cauchy)):
    means = sorted(draw() for _ in range(samples))
    q1, q3 = means[samples // 4], means[3 * samples // 4]
    print(f"{name:10s} sd {st.stdev(means):9.3f}   middle half {q1:7.3f} to {q3:6.3f}")
```

```text
normal     sd     0.032   middle half  -0.021 to  0.020
clustered  sd     0.452   middle half  -0.320 to  0.295
cauchy     sd    32.585   middle half  -0.957 to  1.124
```

1. **Independent.** Expected spread 1 ÷ √1,000 = 0.032. It matches.
2. **Clustered.** The shared part never averages out: √(0.2 + 0.8 ÷ 1,000) = 0.448. That is the error you would get from about **five** independent observations. The other 995 rows add almost nothing.
3. **Cauchy.** Half of the averages lie between about −1 and +1. That is the same range as for a **single** draw, so averaging 1,000 of them achieved nothing.

Why quartiles for the third? The standard deviation of 32.6 comes from a few enormous values. Change the seed and you may get 10 or 500. The quartiles hardly move.
