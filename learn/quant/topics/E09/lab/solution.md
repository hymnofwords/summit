# Lab solution

1. Add the counts: Beta(2 + 7, 2 + 3) = **Beta(9, 5)**, mean 9 ÷ 14 = **0.643**.

```python
import math, random, statistics as st

def log_post(p):
    return -math.inf if not 0 < p < 1 else 8 * math.log(p) + 4 * math.log(1 - p)

def chain(start, steps, width, seed):
    rng, x, out = random.Random(seed), start, []
    for _ in range(steps):
        y = x + rng.uniform(-width, width)
        if math.log(1 - rng.random()) < log_post(y) - log_post(x):
            x = y
        out.append(x)
    return out

def lag1(x):
    m = st.fmean(x)
    return sum((a - m) * (b - m) for a, b in zip(x, x[1:])) / sum((a - m) ** 2 for a in x)

print("exact mean", round(9 / 14, 3))
for width, steps, drop in ((0.2, 20_000, 1_000), (0.001, 2_000, 0)):
    for s, start in enumerate((0.05, 0.5, 0.95)):
        x = chain(start, steps, width, s)[drop:]
        phi = lag1(x)
        print(f"width {width}: start {start:.2f}  mean {st.fmean(x):.3f}  range {min(x):.3f} to {max(x):.3f}"
              f"  phi {phi:.4f}  effective {len(x) * (1 - phi) / (1 + phi):.0f} of {len(x)}")

rng = random.Random(99)
draws = chain(0.5, 40_000, 0.2, 7)[1_000:]
fills = lambda p: sum(rng.random() < p for _ in range(10))
pred, fixed = [fills(p) for p in draws], [fills(9 / 14) for _ in draws]
print("next ten orders: predictive variance", round(st.pvariance(pred), 2),
      "  fixed p", round(st.pvariance(fixed), 2))
```

```text
exact mean 0.643
width 0.2: start 0.05  mean 0.645  range 0.201 to 0.970  phi 0.7621  effective 2565 of 19000
width 0.2: start 0.50  mean 0.643  range 0.201 to 0.965  phi 0.7590  effective 2604 of 19000
width 0.2: start 0.95  mean 0.643  range 0.154 to 0.970  phi 0.7589  effective 2605 of 19000
width 0.001: start 0.05  mean 0.084  range 0.051 to 0.118  phi 0.9982  effective 2 of 2000
width 0.001: start 0.50  mean 0.507  range 0.491 to 0.523  phi 0.9959  effective 4 of 2000
width 0.001: start 0.95  mean 0.950  range 0.930 to 0.967  phi 0.9967  effective 3 of 2000
next ten orders: predictive variance 3.66   fixed p 2.29
```

2. With width 0.2 all three chains find 0.643, wherever they start.
3. With width 0.001 each chain stays next to its own start. Nearly every step is accepted, and a single trace looks calm and healthy. Only the comparison gives it away: three chains, three answers.
4. The link between neighbours is about 0.76 for the good chains, so 19,000 draws are worth about 2,600. For the stuck chains the formula gives 2 to 4. That number is only a rough guide, since a chain that has not travelled cannot know how far it still has to go.
5. The predictive variance is 3.66 and the variance with a fixed p is 2.29. The extra 1.4 comes from not knowing p. A forecast of ten orders that uses only p = 0.643 is too sure of itself.
