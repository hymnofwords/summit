# Lab solution

The guess for step 2: with φ = 0.5 the ratio should be √((1 + 0.5) ÷ (1 − 0.5)) = √3 = **1.73**.

```python
import numpy as np
from scipy.signal import lfilter

def ar1(n, rng, phi=0.5):
    start = rng.standard_normal() / np.sqrt(1 - phi ** 2)      # already settled
    return lfilter([1], [1, -phi], rng.standard_normal(n), zi=[phi * start])[0]

n = 1000
r = ar1(n, np.random.default_rng(5))
naive = r.std(ddof=1) / np.sqrt(n)

many = np.random.default_rng(6)
true = np.std([ar1(n, many).mean() for _ in range(2000)])
print(f"naive {naive:.4f}   true spread {true:.4f}   ratio {true / naive:.2f}")

boot = np.random.default_rng(11)
for length in (1, 5, 20, 50):
    blocks = np.lib.stride_tricks.sliding_window_view(r, length)
    k = -(-n // length)
    means = [blocks[boot.integers(0, len(blocks), k)].ravel()[:n].mean() for _ in range(2000)]
    print(f"blocks of {length:2d}: {np.std(means):.4f}")

d = r - r.mean()
gamma = [d[k:] @ d[:n - k] / n for k in range(11)]
lrv = gamma[0] + 2 * sum((1 - k / 11) * gamma[k] for k in range(1, 11))
print(f"Newey-West, lag 10: {np.sqrt(lrv / n):.4f}")

e = np.random.default_rng(7).standard_normal(100_000)
s = np.convolve(e, np.ones(5), "valid")
print("overlapping sums:", [round(float(np.corrcoef(s[k:], s[:-k])[0, 1]), 2) for k in range(1, 6)])
```

```text
naive 0.0372   true spread 0.0625   ratio 1.68
blocks of  1: 0.0381
blocks of  5: 0.0573
blocks of 20: 0.0668
blocks of 50: 0.0716
Newey-West, lag 10: 0.0618
overlapping sums: [0.8, 0.6, 0.41, 0.21, 0.01]
```

1. and 2. The naive formula says 0.037. The true spread, measured over 2,000 histories, is 0.063. The ratio is 1.68 and not exactly 1.73, because the naive figure comes from one series and has its own error. The formula describes very long series.
3. Read the block lengths from top to bottom.
   - **Length 1** ignores the order of the days and repeats the naive mistake.
   - **Length 5** cuts most links but misses some.
   - **Length 20** is close to the truth.
   - **Length 50** is no better here. Only 20 blocks fit into the series, so this figure depends strongly on which blocks were drawn.
4. Newey–West gives 0.062, from a single series. On another history it can miss by 10% or more, and on average it comes out a little low. A t-value that only just passes with it has not really passed.
5. Neighbouring five-day sums share four of their five days: 4 ÷ 5 = 0.8. Then 0.6, 0.4 and 0.2, and nothing from lag 5 on. The noise itself has no links at all. The overlap creates them.
