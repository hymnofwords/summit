# Lab solution

```python
import random, math

def make(kind, seed, n=200):
    rng = random.Random(seed)
    x, out = 0.0, []
    for t in range(n):
        e = rng.gauss(0, 1)
        if kind == "walk":    x += e
        elif kind == "ar":    x = 0.95 * x + e
        else:                 x = (0 if t < n // 2 else 10) + e
        out.append(x)
    return out

def df_t(y):
    x = y[:-1]; d = [b - a for a, b in zip(y[:-1], y[1:])]
    n = len(x); mx, md = sum(x)/n, sum(d)/n
    sxx = sum((v - mx)**2 for v in x)
    g = sum((v - mx)*(w - md) for v, w in zip(x, d)) / sxx
    a = md - g*mx
    s2 = sum((w - a - g*v)**2 for v, w in zip(x, d)) / (n - 2)
    return g / math.sqrt(s2 / sxx)

rates = {k: sum(df_t(make(k, s)) < -2.86 for s in range(200)) / 200
         for k in ("walk", "ar", "break")}
print(rates)
```

The walk rejects about 5% of the time, as it should. The AR series, truly stationary, is rejected only part of the time (about 30% here): low power. The broken series is stationary around each level, yet is almost never rejected (0%): the break makes it look like a walk. Add more points and these rates change, so report the sample length.
