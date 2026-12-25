# Lab solution

```python
import math

def cov(p, q):
    mp, mq = sum(p) / len(p), sum(q) / len(q)
    return sum((i - mp) * (j - mq) for i, j in zip(p, q)) / len(p)

def mat(u, v):
    return [[cov(u[i], v[j]) for j in range(2)] for i in range(2)]

def inv(m):
    (a, b), (c, d) = m
    det = a * d - b * c
    return [[d / det, -b / det], [-c / det, a / det]]

def mul(p, q):
    return [[sum(p[i][k] * q[k][j] for k in range(2)) for j in range(2)] for i in range(2)]

def trace_stats(rows):
    lev = [[row[i] for row in rows[:-1]] for i in range(2)]
    dif = [[rows[t][i] - rows[t - 1][i] for t in range(1, len(rows))] for i in range(2)]
    s01 = mat(dif, lev)
    s10 = [list(c) for c in zip(*s01)]
    m = mul(mul(inv(mat(lev, lev)), s10), mul(inv(mat(dif, dif)), s01))
    tr = m[0][0] + m[1][1]
    det = m[0][0] * m[1][1] - m[0][1] * m[1][0]
    root = math.sqrt(max(tr * tr - 4 * det, 0))
    l1, l2 = (tr + root) / 2, (tr - root) / 2
    T = len(rows) - 1
    return -T * (math.log(1 - l1) + math.log(1 - l2)), -T * math.log(1 - l2)

def rank(rows, c0=17.8, c1=8.1):     # simulated, no drift
    t0, t1 = trace_stats(rows)
    return 0 if t0 <= c0 else (1 if t1 <= c1 else 2)
```

**1.** About **17.8** and **8.1**. These are higher than 15.4 and 3.8, which belong to data with drift. Using the lower pair here would report too many ties.

**2–3.** Seed 7, training windows:

| Fold | Linked: corr, rank, slope | Unrelated: corr, rank, slope |
|---|---|---|
| 1 | 0.98, 1, 1.55 | 0.00, 0, 0.01 |
| 2 | 0.98, 1, 1.58 | −0.12, 0, −0.11 |
| 3 | 0.99, 1, 1.60 | −0.35, 0, −0.45 |
| 4 | 0.94, 1, 1.43 | 0.66, 0, 1.05 |
| 5 | 0.99, 1, 1.52 | 0.49, 0, 0.27 |
| 6 | 0.99, 1, 1.58 | 0.32, 0, 0.77 |

The linked spread has a root mean square of about 2.1 to 2.5 in training and 1.9 to 2.7 in test. The unrelated one is 7 to 20 in training and 8 to 53 in test. The true slope is 1.6; single windows range from 1.43 to 1.60.

**4.** Correlation 0.95 to 0.995 in every fold, **rank 0** in every fold. The spread is the difference of the two private walks: small day to day, with nothing pulling it back. Its test error is often well above its training error (more than double in the first two folds).

**5.** Over 200 seeds, 1,200 folds each:

| Pair | Rank 0 | Rank 1 | Rank 2 | Correlation above 0.8 |
|---|---|---|---|---|
| linked | 0.3% | 94.2% | 5.5% | 100% |
| unrelated | 94.3% | 5.4% | 0.3% | 3.7% |
| lookalike | 95.8% | 3.6% | 0.6% | 98.8% |

The wrong answers are roughly the 5% the test level allows.

**6.** Correlation measures whether the prices have risen and fallen together. A stable spread needs something that pulls the gap back. The lookalike has the first and none of the second.

**7.** Write each rule as "parent minus its parts = 0" in a matrix C, with rows (1, 0, −1, −1, −1) and (0, 1, 0, −1, −1). With D the diagonal matrix of variances:

reconciled = base − D Cᵀ (C D Cᵀ)⁻¹ (C × base)

Result: total **203.81**, East **124.76**, West **79.05**, East1 **71.38**, East2 **53.38**. Both rules hold: 71.38 + 53.38 = 124.76, and 124.76 + 79.05 = 203.81. Assert with a small tolerance on unrounded values.
