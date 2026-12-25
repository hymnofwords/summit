# Lab · Does "95%" come true?

Run with Python. Each trial makes 50 values, builds mean ± 1.96 × SE, and checks whether it contains the true mean of 0.

```python
import random, math, statistics
def coverage(phi, n=50, trials=20000, seed=1):
    r = random.Random(seed); hit = 0
    for _ in range(trials):
        x = r.gauss(0, 1) / math.sqrt(1 - phi * phi); values = []
        for _ in range(n):
            x = phi * x + r.gauss(0, 1); values.append(x)
        m = statistics.fmean(values); se = statistics.stdev(values) / math.sqrt(n)
        hit += abs(m) <= 1.96 * se
    return hit / trials
```

`phi` is how strongly each value repeats the previous one.

1. Predict, then run phi = 0, 0.5 and 0.8.
2. Explain what "coverage" counts.
3. Why does it fail for phi above 0?
4. State one way paired trade records could also break independence.
