# Lab solution

```python
import math, random

def time_features(minute):
    if not 0 <= minute < 1440:
        raise ValueError("minute must be from 0 to 1439")
    a = 2 * math.pi * minute / 1440
    return math.cos(a), math.sin(a)

def minute_of(c, s):
    return round(math.atan2(s, c) % (2 * math.pi) / (2 * math.pi) * 1440) % 1440

late = time_features(23 * 60 + 59)
for name, m in (("00:01", 1), ("23:50", 23 * 60 + 50)):
    print(f"23:59 to {name}: straight distance {math.dist(late, time_features(m)):.4f}, plain minutes {abs(m - 1439)}")
print("every minute survives:", all(minute_of(*time_features(m)) == m for m in range(1440)))

for k in range(5):
    t = k * math.pi / 2
    print(f"t = {k} quarter turns   circle ({math.cos(t):5.2f}, {math.sin(t):5.2f})   ellipse ({20000 * math.cos(t):8.0f}, {math.sin(t):5.2f})")

def wave(n, k, x):
    """Best wave with k full turns over the sample: a cos + b sin."""
    a = 2 / n * sum(v * math.cos(2 * math.pi * k * i / n) for i, v in enumerate(x))
    b = 2 / n * sum(v * math.sin(2 * math.pi * k * i / n) for i, v in enumerate(x))
    return [a * math.cos(2 * math.pi * k * i / n) + b * math.sin(2 * math.pi * k * i / n) for i in range(n)]

rng = random.Random(7)
first, second = ([rng.gauss(0, 1) for _ in range(390)] for _ in range(2))
square = lambda x, w: sum((v - p) ** 2 for v, p in zip(x, w))
best = min((wave(390, k, first) for k in range(1, 100)), key=lambda w: square(first, w))
nothing = [0.0] * 390
print(f"best of 99 waves: explains {1 - square(first, best) / square(first, nothing):.1%} of the first sample,"
      f" {1 - square(second, best) / square(second, nothing):.1%} of a second one")
```

```text
23:59 to 00:01: straight distance 0.0087, plain minutes 1438
23:59 to 23:50: straight distance 0.0393, plain minutes 9
every minute survives: True
t = 0 quarter turns   circle ( 1.00,  0.00)   ellipse (   20000,  0.00)
t = 1 quarter turns   circle ( 0.00,  1.00)   ellipse (       0,  1.00)
t = 2 quarter turns   circle (-1.00,  0.00)   ellipse (  -20000,  0.00)
t = 3 quarter turns   circle (-0.00, -1.00)   ellipse (      -0, -1.00)
t = 4 quarter turns   circle ( 1.00, -0.00)   ellipse (   20000, -0.00)
best of 99 waves: explains 2.5% of the first sample, -2.3% of a second one
```

2. 00:01 is two minutes from 23:59, and 23:50 is nine away. On the circle the distances are 0.009 and 0.039, in the right order. The plain minute numbers say 1,438 and 9, the wrong way round.
3. All 1,440 minutes survive, so the two numbers lose nothing. You need **both**. The cosine alone cannot tell 06:00 from 18:00.
4. Both sets of points go round once. The ellipse is 20,000 times wider than high. If you plot it with one scale for both axes it looks like a flat line. That is a warning for data too: a large unit can hide everything else.
5. The best of 99 waves explains 2.5% of the numbers it was fitted to. On a second set of random numbers the same wave does **worse than no wave at all**. Try enough waves and one will always fit a little, because you kept the luckiest.
