# Lab · One hundred signals that are all worthless

Each signal has no effect, so its p-value is equally likely to be anywhere from 0 to 1.

```python
import random
def run(seed, m=100):
    r = random.Random(seed)
    p = sorted(r.random() for _ in range(m))
    plain = sum(x < 0.05 for x in p)
    bonferroni = sum(x < 0.05 / m for x in p)
    bh = max((i + 1 for i, x in enumerate(p) if x <= 0.05 * (i + 1) / m), default=0)
    return plain, bonferroni, bh
```

1. Predict the plain count before running.
2. Run seeds 1 to 1,000. Report the average, smallest and largest plain count.
3. In what share of runs does each corrected method report anything?
4. Explain why "5 expected" does not mean "5 every time".
