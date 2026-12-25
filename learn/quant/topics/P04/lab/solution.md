# Lab solution

```python
import random, math
rng = random.Random(3)
mu, a, b, T = 1.0, 0.8, 1.6, 2000.0

t, excite, events, gaps, acc = 0.0, 0.0, [], [], 0.0
while True:
    bound = mu + excite
    w = rng.expovariate(bound)
    if t + w >= T:
        break
    t += w
    acc += mu * w + excite / b * (1 - math.exp(-b * w))
    excite *= math.exp(-b * w)
    if rng.random() * bound <= mu + excite:
        events.append(t); gaps.append(acc); acc = 0.0
        excite += a

def counts(ev):
    c = [0] * int(T)
    for e in ev:
        c[int(e)] += 1
    return c

def stats(c):
    m = sum(c) / len(c)
    return m, sum((x - m) ** 2 for x in c) / len(c) / m, sorted(c)[int(0.999 * len(c))]

pois, s = [], 0.0
while (s := s + rng.expovariate(mu / (1 - a / b))) < T:
    pois.append(s)

result = (stats(counts(events)), stats(counts(pois)), sum(gaps) / len(gaps))
print(result)
```

Both average about 2 per second. The clustered one has a variance ratio well above 1 and a much higher extreme count. Rescaled gaps average about 1.
