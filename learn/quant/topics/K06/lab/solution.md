# Lab solution

```python
import random
rng = random.Random(9)
rows = []
for m in range(120):
    truth = rng.gauss(2, 0.5)
    forecast = truth + rng.gauss(0, 0.2)
    first = truth + rng.gauss(0, 0.3)
    revised = truth + rng.gauss(0, 0.05)
    ret = 2.0 * (first - forecast) + rng.gauss(0, 0.5)
    rows.append((ret, first - forecast, revised - forecast))

def corr(i):
    x = [r[i] for r in rows]; y = [r[0] for r in rows]
    mx, my = sum(x)/len(x), sum(y)/len(y)
    top = sum((a-mx)*(c-my) for a, c in zip(x, y))
    return top / (sum((a-mx)**2 for a in x) * sum((c-my)**2 for c in y)) ** 0.5

def portfolio(every, seed=1, cost=0.001):
    r = random.Random(seed); s, b = 60.0, 40.0
    for m in range(1, 241):
        s *= 1 + r.gauss(0.006, 0.045)
        b *= 1 + r.gauss(0.002, 0.015)
        if m % every == 0:
            target = 0.6 * (s + b)
            fee = cost * abs(target - s)
            s, b = target, s + b - target - fee
    return s + b

print(corr(1), corr(2), portfolio(1), portfolio(12))
```

Returns are far more closely linked to the first-release surprise than to the revised one, because the market reacted to the first figure. The rebalancing comparison depends on the path, so run many seeds before preferring one.
