# Lab solution

```python
import random
rng = random.Random(4)
r = [rng.gauss(0, 0.01) * (4 if rng.random() < 0.02 else 1) for _ in range(2000)]
p = [100.0]
for x in r:
    p.append(p[-1] * (1 + x))

def breakout(t, n=80):
    w = p[t - n:t]
    hi, lo = max(w), min(w)
    return 0.0 if hi == lo else 40 * (p[t] - (hi + lo) / 2) / (hi - lo)

def skew(x):
    m = sum(x) / len(x)
    s2 = sum((v - m) ** 2 for v in x) / len(x)
    return sum((v - m) ** 3 for v in x) / len(x) / s2 ** 1.5

trend = lambda t: (p[t] / p[t - 80] - 1) * 100
accel = lambda t: breakout(t) - breakout(t - 20)
value = lambda t: -(p[t] / p[t - 1250] - 1)

a = [breakout(t) for t in range(1300, 2000)]
b = [trend(t) for t in range(1300, 2000)]
ma, mb = sum(a)/len(a), sum(b)/len(b)
corr = sum((u-ma)*(v-mb) for u, v in zip(a, b)) / (sum((u-ma)**2 for u in a) * sum((v-mb)**2 for v in b)) ** 0.5

flips = total = 0
for t in range(250, 2000, 20):
    w = r[t - 250:t]
    trimmed = sorted(w, key=abs)[:-1]
    flips += skew(w) * skew(trimmed) < 0
    total += 1
print(round(corr, 2), flips / total, accel(1999), value(1999))
```

Breakout and trend are strongly correlated. Skew changes sign in a noticeable share of windows after removing a single day, although this series has no real skew at all. Value here is applied to one asset only, without the class average.
