# Lab solution

```python
import random, math
rng = random.Random(5)
p = [100.0]
for _ in range(1000):
    p.append(p[-1] * (1 + rng.gauss(0, 0.01)))

def score(rule, start=100):
    errs = [abs(p[t + 1] - rule(p[:t + 1])) / p[t + 1] for t in range(start, len(p) - 1)]
    return sum(errs) / len(errs)

naive = lambda h: h[-1]
drift = lambda h: h[-1] + (h[-1] - h[0]) / (len(h) - 1)
mean  = lambda h: sum(h) / len(h)
results = {n: score(f) for n, f in [("naive", naive), ("drift", drift), ("mean", mean)]}

coverage = sum(abs(p[t+1]/p[t] - 1) <= 1.2816 * 0.01 for t in range(len(p)-1)) / (len(p)-1)

# Step 3: clustered volatility, two variance forecasts
r, v = [], 0.0001
for _ in range(3000):
    r.append(rng.gauss(0, math.sqrt(v)))
    v = 0.000002 + 0.1 * r[-1]**2 + 0.88 * v

def mse(window):
    errs = []
    for t in range(100, len(r)):
        past = r[:t] if window is None else r[t - window:t]
        errs.append((r[t]**2 - sum(x * x for x in past) / len(past))**2)
    return sum(errs) / len(errs)

print(mse(20), mse(None))

# Step 5: does naive-plus-drift call the direction?
hits = sum((drift(p[:t+1]) > p[t]) == (p[t+1] > p[t]) for t in range(100, len(p)-1))
print(results, coverage, hits / (len(p) - 101))
```

Naive and drift are near 0.8%; the mean is far worse. Coverage is near 0.8 because the true volatility is used. Guessing direction on these data is right about half the time. On the clustered series the 20-day window usually has the lower squared error, because it follows the current level.
