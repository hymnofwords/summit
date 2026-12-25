# Lab solution

The level goes up by 1 after 200 quiet days. The alarm adds up everything above 0.5 and rings when the sum is over h.

```python
import random

def alarm(x, k=0.5, h=4):
    s = 0.0
    for t, v in enumerate(x):
        s = max(0.0, s + v - k)
        if s > h:
            return t
    return None

def study(h, shift=1.0, scale=1.0, paths=1000):
    early, delays = 0, []
    for p in range(paths):
        rng = random.Random(p)
        x = [rng.gauss(0, 1) for _ in range(200)]
        x += [shift + scale * rng.gauss(0, 1) for _ in range(200)]
        t = alarm(x, h=h)
        if t is not None and t < 200:
            early += 1
        elif t is not None:
            delays.append(t - 199)                 # first shifted day counts as 1
    return early / paths, sum(delays) / len(delays), len(delays) / (paths - early)

print("  h   alarm before day 200   delay, level shift   delay, only volatility doubled")
for h in (3, 4, 6):
    a, b = study(h), study(h, shift=0.0, scale=2.0)
    print(f"{h:3d}   {100 * a[0]:18.1f}%   {a[1]:13.1f} days   {b[1]:13.1f} days ({100 * b[2]:.0f}% of the rest)")
```

```text
h   alarm before day 200   delay, level shift   delay, only volatility doubled
  3                 81.6%             5.8 days            11.9 days (100% of the rest)
  4                 43.5%             8.1 days            17.6 days (100% of the rest)
  6                  7.1%            11.7 days            39.5 days (100% of the rest)
```

2. A low bar is quick and jumpy, a high bar is slow and calm. With h = 3 you hear of the change after about 6 days, but in **82%** of the paths the alarm had already rung without any reason. With h = 6 that falls to 7%, and you wait about 12 days. No value of h gives you both.
3. Only the volatility doubled; the level stayed at 0. The alarm for a **level** rings in every path anyway, because larger noise crosses the bar sooner or later. An alarm says "something changed", not what. Look at the volatility before you act on it.
4. Suppose one full switch, out and back in, costs 2 × 0.10% = 0.20% of the position. Resetting after every alarm, h = 3 rings about once in 120 quiet days, or twice a year: 0.4% a year for nothing. With h = 6 it rings about once in ten years. Put that cost next to what the earlier warning saves you.
