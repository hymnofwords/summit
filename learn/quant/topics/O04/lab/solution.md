# Lab solution

Losses given default are 24, 21 and 15.

| Defaults | Pool loss | Equity | Mezzanine | Senior |
|---|---|---|---|---|
| none | 0 | 0 | 0 | 0 |
| C | 15 | 15 | 0 | 0 |
| B | 21 | 15 | 6 | 0 |
| A | 24 | 15 | 9 | 0 |
| B, C | 36 | 15 | 20 | 1 |
| A, C | 39 | 15 | 20 | 4 |
| A, B | 45 | 15 | 20 | 10 |
| A, B, C | 60 | 15 | 20 | 25 |

```python
from itertools import product
names = [(24, .05), (21, .08), (15, .12)]     # loss if default, chance
tranches = [(0, 15), (15, 35), (35, 100)]

def prob(outcome, rho):
    if rho == 1:                              # one uniform number U: default if U < p
        cuts = [0, .05, .08, .12, 1]
        return sum(b - a for a, b in zip(cuts, cuts[1:])
                   if all(((a + b) / 2 < p) == bool(d) for (_, p), d in zip(names, outcome)))
    def f(m):
        v = 1.0
        for (_, p), d in zip(names, outcome):
            c = cond(p, rho, m)
            v *= c if d else 1 - c
        return v
    return average_over_m(f)

for rho in (0, .3, .7, 1):
    el, senior, marg = [0, 0, 0], 0, [0, 0, 0]
    for o in product((0, 1), repeat=3):
        pr = prob(o, rho)
        L = sum(l for (l, _), d in zip(names, o) if d)
        parts = [min(max(L - a, 0), b - a) for a, b in tranches]
        assert sum(parts) == L
        el = [e + pr * x for e, x in zip(el, parts)]
        marg = [m + pr * d for m, d in zip(marg, o)]
        senior += pr * (L > 35)
    print(rho, marg, el, sum(el), senior)
```

| ρ | Equity | Mezzanine | Senior | Pool | Senior loses anything |
|---|---|---|---|---|---|
| 0 | 3.46 | 1.14 | 0.08 | 4.68 | 1.9% |
| 0.3 | 3.13 | 1.32 | 0.22 | 4.68 | 3.7% |
| 0.7 | 2.51 | 1.54 | 0.63 | 4.68 | 6.2% |
| 1 | 1.80 | 1.60 | 1.28 | 4.68 | 8.0% |

The default chances stay 5%, 8% and 12% in every row. Expected pool loss is 0.05 × 24 + 0.08 × 21 + 0.12 × 15 = 4.68: an average of a sum is the sum of the averages, whether or not the parts are linked. Equity falls and senior rises as ρ rises. Mezzanine rises here, but that depends on where its limits sit.

The chances from records are physical: they forecast losses. A price needs risk-neutral chances and a link taken from market quotes, plus discounting, timing and a recovery assumption. Those chances are often higher, so the same code would give different tranche values.
