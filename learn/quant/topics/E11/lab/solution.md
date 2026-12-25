# Lab solution

```python
import math
import numpy as np
from scipy.stats import rankdata, norm, t as student

rho = 0.5

def pairs(n, nu, rng):
    a = rng.standard_normal(n)
    b = rho * a + math.sqrt(1 - rho ** 2) * rng.standard_normal(n)
    if nu:
        scale = np.sqrt(nu / rng.chisquare(nu, n))     # one storm factor for both
        a, b = a * scale, b * scale
    return a, b

def joint(n, nu, rng):
    a, b = pairs(n, nu, rng)
    u, v = rankdata(a) / (n + 1), rankdata(b) / (n + 1)
    cut = student.ppf(0.01, nu) if nu else norm.ppf(0.01)
    return np.corrcoef(u, v)[0, 1], np.mean((u < 0.01) & (v < 0.01)), np.mean((a < cut) & (b < cut))

rng = np.random.default_rng(11)
for n, repeats in ((200_000, 100), (2_500, 2_000)):
    for nu in (0, 4):
        r = np.array([joint(n, nu, rng) for _ in range(repeats)])
        s, by_rank, by_cut = r[:, 0].mean(), r[:, 1], r[:, 2]
        print(f"n={n:6d} {'t(4)' if nu else 'normal':6s} Spearman {s:.3f}  joint worst 1%: {100 * by_rank.mean():.3f}%"
              f"  spread by ranks {100 * by_rank.std():.4f}%  by fixed cutoff {100 * by_cut.std():.4f}%"
              f"  events: 5th to 95th percentile {np.percentile(by_rank * n, [5, 95])}")
```

```text
n=200000 normal Spearman 0.482  joint worst 1%: 0.129%  spread by ranks 0.0081%  by fixed cutoff 0.0087%  events: 5th to 95th percentile [228.9 283. ]
n=200000 t(4)   Spearman 0.469  joint worst 1%: 0.287%  spread by ranks 0.0098%  by fixed cutoff 0.0124%  events: 5th to 95th percentile [540.95 603.2 ]
n=  2500 normal Spearman 0.483  joint worst 1%: 0.130%  spread by ranks 0.0642%  by fixed cutoff 0.0725%  events: 5th to 95th percentile [1. 6.]
n=  2500 t(4)   Spearman 0.468  joint worst 1%: 0.284%  spread by ranks 0.0826%  by fixed cutoff 0.1050%  events: 5th to 95th percentile [ 4. 11.]
```

1. to 3. The Spearman correlations are nearly the same, 0.48 and 0.47. The share of pairs with **both** in their worst 1% is 0.13% against 0.29%, more than double. A single number for the link hides that.
4. For a fixed cutoff the standard error is √(p(1 − p) ÷ N), about 0.008% and 0.012% with 200,000 pairs. The simulation agrees. The gap between the models is 0.16%, more than ten times larger, so it is no accident.

   With thresholds taken from the **ranks** the spread is a little **smaller**, 0.0081% and 0.0098%. By construction exactly 1% of each column lies below its threshold, so one source of luck is gone. The binomial formula does not know that. This is why you repeat the simulation instead of trusting a formula made for another situation.
5. With 2,500 pairs you expect 3 joint events from the normal model and 7 from the other. The simulated ranges are 1 to 6 and 4 to 11. They **overlap**. If you count 5, both models are still possible. Ten years of data cannot settle which one is right, so test your portfolio against both.
