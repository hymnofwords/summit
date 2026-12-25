# Lab solution

```python
import math, random

rng = random.Random(6)
sig = lambda z: 1 / (1 + math.exp(-z))
data = []
for _ in range(4000):
    x = 2 * rng.random()
    data.append((x, 1 if rng.random() < sig(1 - 2 * x) else 0))
train, test = data[:3000], data[3000:]

a = b = 0.0
for step in range(3000):
    ga = gb = 0.0
    for x, y in train:
        miss = sig(a + b * x) - y
        ga += miss; gb += miss * x
    a -= 1.0 * ga / 3000; b -= 1.0 * gb / 3000
    if max(abs(ga), abs(gb)) / 3000 < 1e-7:
        break
print(f"stopped after {step + 1} steps: a = {a:.2f}, b = {b:.2f}")

def scores(prob):
    brier = sum((prob(x) - y) ** 2 for x, y in test) / len(test)
    log_loss = -sum(math.log(prob(x) if y else 1 - prob(x)) for x, y in test) / len(test)
    return round(brier, 4), round(log_loss, 4)

rate = sum(y for _, y in train) / 3000
model = lambda x: sig(a + b * x)
print(f"baseline (always {rate:.3f}):", scores(lambda x: rate), "  model:", scores(model))

ranked = sorted((model(x), y) for x, y in test)
for k in range(5):
    part = ranked[200 * k: 200 * (k + 1)]
    print(f"bucket {k + 1}: said {sum(p for p, _ in part) / 200:.2f}   happened {sum(y for _, y in part) / 200:.2f}")

chosen = [y for x, y in test if model(x) > 1 / 3]
gain = lambda ys: sum(2 if y else -1 for y in ys)
print("limit on x:", round((math.log(0.5) - a) / b, 2), "  placed", len(chosen), "of 1000   earned", gain(chosen),
      "  placing all:", gain([y for _, y in test]))
```

```text
stopped after 501 steps: a = 0.92, b = -1.94
baseline (always 0.308): (0.2266, 0.6459)   model: (0.1801, 0.5383)
bucket 1: said 0.08   happened 0.09
bucket 2: said 0.16   happened 0.18
bucket 3: said 0.30   happened 0.29
bucket 4: said 0.47   happened 0.47
bucket 5: said 0.64   happened 0.68
limit on x: 0.83   placed 461 of 1000   earned 295   placing all: 29
```

3. The fit gives a = 0.92 and b = −1.94. The orders were made with 1 and −2, so the model found the rule, apart from noise.
4. Both scores are measured on the last 1,000 orders, which the fit never saw. The model beats the baseline on both. The buckets show that its percentages can be taken at their word: where it said 30%, 29% were filled, and where it said 64%, 68% were.
5. An order with chance p earns 2p − (1 − p) = 3p − 1. That is above zero when **p > 1/3**, which here means closer than 0.83 to the mid.

| Rule | Orders placed | Earned |
|---|---|---|
| place all | 1,000 | 29 |
| place when p > 1/3 | 461 | **295** |

The limit is not 50%. A fill is worth twice what a miss costs, so orders that fail more often than not are still worth placing. If the costs change, the limit moves and the model stays the same.
