# Lab solution

1. Mean: 0.8 × 2 + 0.2 × (−3) = **1**.

| Part | Working | Value |
|---|---|---|
| within | 0.8 × 25 + 0.2 × 400 | 100 |
| between | 0.8 × (2 − 1)² + 0.2 × (−3 − 1)² | 4 |
| **total variance** | | **104** |

```python
import random

regimes = [(0.8, 2, 5), (0.2, -3, 20)]          # share, mean, sd
mean = sum(p * m for p, m, s in regimes)
within = sum(p * s * s for p, m, s in regimes)
between = sum(p * (m - mean) ** 2 for p, m, s in regimes)
print("by hand: ", mean, within, between, within + between)

rng = random.Random(5)
x = []
for _ in range(200_000):
    p, m, s = regimes[0] if rng.random() < 0.8 else regimes[1]
    x.append(rng.gauss(m, s))
avg = sum(x) / len(x)
print("simulated:", round(avg, 2), round(sum((v - avg) ** 2 for v in x) / len(x), 1))

def valid_corr3(a, b, c, tol=1e-12):
    if any(abs(v) > 1 for v in (a, b, c)):
        return False
    return 1 + 2 * a * b * c - a * a - b * b - c * c >= -tol

for t in [(-0.6, -0.6, -0.6), (-0.5, -0.5, -0.5), (0.9, 0.9, -0.9)]:
    print(t, valid_corr3(*t))
```

```text
by hand:  1.0 100.0 4.0 104.0
simulated: 1.02 104.1
(-0.6, -0.6, -0.6) False
(-0.5, -0.5, -0.5) True
(0.9, 0.9, -0.9) False
```

2. The simulation lands on 1 and 104, apart from sampling noise.
3. and 4. Look at the three cases before you trust the function:
   - **−0.6 three times** is impossible. If A moves against B, and B against C, then A and C are pushed towards the **same** side. They cannot also move strongly against each other.
   - **−0.5 three times** is possible, and only just: 1 − 0.25 − 0.75 = 0. The three assets then add up to a sum that never moves.
   - **0.9, 0.9, −0.9** is impossible. Two shares that both follow a third one closely cannot be opposites.
5. X is −1, 0 or 1 with equal chance, and Y = X².

| X | Y | X × Y |
|---|---|---|
| −1 | 1 | −1 |
| 0 | 0 | 0 |
| 1 | 1 | 1 |

The mean of X is 0 and the mean of X × Y is 0, so the covariance is **0**. Still, X tells you Y completely. Zero covariance only rules out a straight-line link.
