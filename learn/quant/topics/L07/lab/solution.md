# Lab solution

```python
import random, itertools

def error(h, ideal, C):
    d = [a - b for a, b in zip(h, ideal)]
    return 1000 * sum(d[i] * d[j] * C[i][j] for i in range(len(d)) for j in range(len(d))) ** 0.5

C2 = [[1, .9], [.9, 1]]
best = min(itertools.product(range(-2, 3), repeat=2), key=lambda h: error(h, (.4, .4), C2))
print(best, error(best, (.4, .4), C2))

# Step 2: three markets, greedy against every combination
C3 = [[1, .9, .5], [.9, 1, .5], [.5, .5, 1]]
ideal = (.4, .4, .3)

def greedy(ideal, C):
    h = [0] * len(ideal)
    while True:
        moves = [h[:i] + [h[i] + s] + h[i+1:] for i in range(len(h)) for s in (-1, 1)]
        nxt = min(moves, key=lambda m: error(m, ideal, C))
        if error(nxt, ideal, C) >= error(h, ideal, C):
            return h
        h = nxt

full = min(itertools.product(range(-2, 3), repeat=3), key=lambda h: error(h, ideal, C3))
g = greedy(ideal, C3)
print(g, error(g, ideal, C3), full, error(full, ideal, C3))

def ladder(phi, guard, seed=5, n=3000, cost=0.05, slope=0.0):
    rng = random.Random(seed)
    dev = drift = price = 0.0
    hist, pos, pnl = [0.0], 0, 0.0
    for t in range(n):
        old = price
        drift += slope + rng.gauss(0, 1) * (1 if phi >= 1 else 0)
        dev = min(phi, 0.99) * dev + rng.gauss(0, 1)
        price = drift + dev
        pnl += pos * (price - old)
        hist.append(price)
        centre = sum(hist[-5:]) / len(hist[-5:])
        target = max(-3, min(3, int(centre - price)))
        if guard and len(hist) > 100:
            up = price > hist[-100]
            if (target > 0 and not up) or (target < 0 and up):
                target = 0
        pnl -= cost * abs(target - pos)
        pos = target
    return pnl

for phi in (0.5, 1.0):
    print(phi, ladder(phi, False), ladder(phi, True))
print("trend", ladder(1.0, False, slope=0.3), ladder(1.0, True, slope=0.3))
```

This simulation fills every target at the close, which flatters the rule; use finer data for real conclusions. The first path reverts; the second also wanders, and the last trends.
