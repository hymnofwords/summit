# Lab · A three-name loss waterfall

A pool of 100 holds three loans. Each has a one year horizon and 40% recovery.

| Name | Exposure | Chance of default |
|---|---|---|
| A | 40 | 5% |
| B | 35 | 8% |
| C | 25 | 12% |

Tranches by pool loss: equity 0 to 15, mezzanine 15 to 35, senior 35 to 100.

1. List the eight default outcomes. For each, give the pool loss and each tranche's loss, and check that they add up.
2. Before computing, predict what happens to each tranche's expected loss as ρ rises. Say why you are less sure about the middle one.
3. Use the one-factor model from O04.05 with ρ = 0, 0.3, 0.7 and 1. Average over M numerically (starter below). For each ρ, report each name's default chance, the expected loss of each tranche and the chance the senior tranche loses anything.
4. Show by hand that the expected pool loss matches your computed totals.
5. The table's chances came from default records. Say what would change if you wanted a market price instead.

```python
from math import sqrt
from statistics import NormalDist
N = NormalDist()

def cond(p, rho, m):          # default chance once the economy M = m is known (rho < 1)
    return N.cdf((N.inv_cdf(p) - sqrt(rho) * m) / sqrt(1 - rho))

def average_over_m(f, steps=4000, lim=8.5):
    h = 2 * lim / steps
    xs = (-lim + (i + 0.5) * h for i in range(steps))
    return sum(f(x) * N.pdf(x) for x in xs) * h
```

Once M is fixed, the three names are independent. For ρ = 1 do not use the formula: one shared uniform number decides all three.
