# Lab solution

```python
import random

rng = random.Random(2)
pattern = [-5, -1, 0, 1, 5]
y = [100 + 0.05 * t + pattern[t % 5] + rng.gauss(0, 2) for t in range(500)]

def weekday_pattern(data):
    parts = [[] for _ in range(5)]
    for t in range(2, len(data) - 2):
        parts[t % 5].append(data[t] - sum(data[t - 2:t + 3]) / 5)
    s = [sum(p) / len(p) for p in parts]
    m = sum(s) / 5
    return [v - m for v in s]

s = weekday_pattern(y)
trend = [sum(y[t - 2:t + 3]) / 5 for t in range(2, 498)]
rest = [y[t] - trend[t - 2] - s[t % 5] for t in range(2, 498)]
gap = max(abs(trend[t - 2] + s[t % 5] + rest[t - 2] - y[t]) for t in range(2, 498))
print("pattern found:", [round(v, 2) for v in s], "  largest rebuilding error:", f"{gap:.0e}")

honest, leaked = [], []
for t in range(200, 497):
    past = y[:t]                                             # nothing from day t or later
    s = weekday_pattern(past)
    level = sum(past[t - i] - s[(t - i) % 5] for i in range(1, 11)) / 10
    honest.append(abs(y[t] - level - s[t % 5]))
    leaked.append(abs(y[t] - sum(y[t - 2:t + 3]) / 5 - s[t % 5]))
print("average error: honest", round(sum(honest) / len(honest), 2), "  with the centred trend", round(sum(leaked) / len(leaked), 2))
```

```text
pattern found: [-4.87, -0.73, -0.52, 1.19, 4.94]   largest rebuilding error: 1e-14
average error: honest 1.74   with the centred trend 1.41
```

1. and 2. The pattern put in was −5, −1, 0, 1, 5. The estimate is close to it. Trend, pattern and rest add up to the data again, so nothing was lost on the way.
3. The honest forecast uses only days before day t. Its average error is **1.74**. The noise alone gives about 1.6, so there is little left to win.
4. The centred version shows **1.41**. That is **below** what the noise allows, which should make you suspicious. The centred average for day t contains day t itself and the two days after it. It has already seen part of the answer.

A forecast that beats the noise you put in yourself is a sign of a leak. With real data you do not know the noise, so check the dates of every input instead.
