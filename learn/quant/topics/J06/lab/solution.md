# Lab solution

```python
import numpy as np
from statistics import NormalDist

def exact(dist, level):
    """dist: list of (loss, probability). Returns VaR and ES at this level."""
    left, total, seen, var = 1 - level, 0.0, 0.0, None
    for loss, p in sorted(dist, reverse=True):
        seen += p
        if var is None and seen > 1 - level + 1e-12:
            var = loss
        take = min(p, left)
        total += take * loss
        left -= take
    return var, round(total / (1 - level), 2)

print("one book:", exact([(0, .96), (10, .03), (100, .01)], .95), exact([(0, .96), (10, .03), (100, .01)], .99))
print("one loan at 95%:", exact([(0, .96), (100, .04)], .95))
print("two loans at 95%:", exact([(0, .96 ** 2), (100, 2 * .96 * .04), (200, .04 ** 2)], .95))

def from_data(x, level=0.99):
    x = np.sort(x)[::-1]
    k = (1 - level) * len(x)
    whole = int(k + 1e-9)
    return x[whole], (x[:whole].sum() + (k - whole) * x[whole]) / k

rng = np.random.default_rng(6)
draw = lambda n: rng.standard_t(3, n) / np.sqrt(3)          # variance 1
print("t(3), 100,000 draws: VaR %.2f  ES %.2f" % from_data(draw(100_000)))
z = NormalDist().inv_cdf(0.99)
print("normal formula:      VaR %.2f  ES %.2f" % (z, NormalDist().pdf(z) / 0.01))
small = np.array([from_data(draw(250)) for _ in range(20)])
print("20 samples of 250:   VaR %.2f to %.2f   ES %.2f to %.2f" % (*np.percentile(small[:, 0], [0, 100]), *np.percentile(small[:, 1], [0, 100])))
```

```text
one book: (0, 26.0) (10, 100.0)
one loan at 95%: (0, 80.0)
two loans at 95%: (100, 103.2)
t(3), 100,000 draws: VaR 2.65  ES 4.12
normal formula:      VaR 2.33  ES 2.67
20 samples of 250:   VaR 1.70 to 5.27   ES 1.99 to 8.14
```

1. At 95% the VaR is **0**, because 96% of the outcomes lose nothing. ES looks at the worst 5%: all of the 1% at 100 and all of the 3% at 10, plus 1% at 0. That is (1 + 0.3) ÷ 0.05 = **26**. At 99% the VaR is 10 and the ES is 100.
2. One loan defaults with 4%, so its 95% VaR is 0. With two loans, at least one defaults with chance 1 − 0.96² = 7.84%, which is more than 5%. The VaR of the pair is **100**, although 0 + 0 = 0. Spreading the money made VaR look worse. ES does not have this fault: 103.2 for the pair is less than 80 + 80.
3. Both series have variance 1. The fat-tailed one has a 99% VaR of 2.65 instead of 2.33, about 14% more. The ES is 4.1 instead of 2.7, about **55% more**. VaR shows only where the tail begins. The difference is mostly beyond that point.
4. With 250 draws the VaR ran from 1.7 to 5.3 and the ES from 2.0 to 8.1, on the same distribution. Only 2.5 observations lie in the worst 1%. One bad day more or less changes the answer, so always report the range along with an estimate like this.
