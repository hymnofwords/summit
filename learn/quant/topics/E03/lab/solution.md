# Lab solution

```python
import math, random
from fractions import Fraction

counts = {k: 0 for k in range(1, 7)}
for a in range(1, 7):
    for b in range(1, 7):
        counts[max(a, b)] += 1
print("larger die:", {k: f"{v}/36" for k, v in counts.items()}, "  mean", sum(Fraction(k * v, 36) for k, v in counts.items()))

without = [math.comb(5, k) * math.comb(15, 4 - k) / math.comb(20, 4) for k in range(5)]
with_ = [math.comb(4, k) * 0.25 ** k * 0.75 ** (4 - k) for k in range(5)]
print("aggressive orders 0 to 4, without replacement:", [round(p, 4) for p in without])
print("                          with replacement:   ", [round(p, 4) for p in with_])

rng = random.Random(3)

def poisson(rate):
    n, t = 0, rng.expovariate(rate)
    while t < 1:
        n += 1
        t += rng.expovariate(rate)
    return n

def show(name, x):
    m = sum(x) / len(x)
    print(f"{name}: mean {m:.2f}   variance {sum((v - m) ** 2 for v in x) / len(x):.1f}   empty minutes {x.count(0) / len(x):.0%}")

show("steady", [poisson(3) for _ in range(100_000)])
show("bursty", [poisson(12) if rng.random() < 0.25 else 0 for _ in range(100_000)])
```

```text
larger die: {1: '1/36', 2: '3/36', 3: '5/36', 4: '7/36', 5: '9/36', 6: '11/36'}   mean 161/36
aggressive orders 0 to 4, without replacement: [0.2817, 0.4696, 0.2167, 0.031, 0.001]
                          with replacement:    [0.3164, 0.4219, 0.2109, 0.0469, 0.0039]
steady: mean 3.00   variance 3.0   empty minutes 5%
bursty: mean 2.98   variance 29.8   empty minutes 75%
```

1. The larger die is k when both dice are at most k but not both at most k − 1: k² − (k − 1)² = 2k − 1 of the 36 results. The mean is 161 ÷ 36 = **4.47**.
2. Drawing **with** replacement gives more weight to 0, and also to 3 and 4. When you put the order back, you can meet the same one again, so extreme samples are easier. Without replacement each passive order you take leaves a larger share of aggressive ones. That pulls the count towards the middle.
3. For a steady stream the mean and the variance are the same, both 3.
4. The bursty stream has the same mean, 3, and a variance of **30**. Two parts add up: the average of the rate (3) plus the variance of the rate itself (0.25 × 0.75 × 12² = 27).

And look at the empty minutes: 5% against **75%**. If you plan staff or limits from the mean alone, you are wrong nearly every minute: idle most of the time and overrun in the rest.
