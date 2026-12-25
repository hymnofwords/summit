# Lab solution

Save the generator from the prompt as `gen.py` next to this code.

```python
from gen import *
import math

def solve(A, b):
    n = len(b)
    M = [A[r][:] + [b[r]] for r in range(n)]
    for c in range(n):
        p = max(range(c, n), key=lambda r: abs(M[r][c]))
        M[c], M[p] = M[p], M[c]
        for r in range(n):
            if r != c:
                f = M[r][c] / M[c][c]
                M[r] = [a - f * q for a, q in zip(M[r], M[c])]
    return [M[r][n] / M[r][r] for r in range(n)]

def waves(d):
    row = [1.0]
    for period, K in ((5, 2), (21, 1)):
        for k in range(1, K + 1):
            a = 2 * math.pi * k * d / period
            row += [math.sin(a), math.cos(a)]
    return row

def open_days(t):
    return [d for d in range(t) if d not in HOLIDAYS]

def harmonic(x, t):
    """log fit on open days before t; mean forecast (average of exp residuals)."""
    days = open_days(t)
    X = [waves(d) for d in days]
    z = [math.log(x[d]) for d in days]
    n = len(X[0])
    A = [[sum(r[a] * r[b] for r in X) for b in range(n)] for a in range(n)]
    c = [sum(r[a] * q for r, q in zip(X, z)) for a in range(n)]
    beta = solve(A, c)
    fit = lambda row: sum(a * b for a, b in zip(beta, row))
    smear = sum(math.exp(q - fit(r)) for r, q in zip(X, z)) / len(z)
    return math.exp(fit(waves(t))) * smear

def seasonal_naive(x, t):
    d = t - 5
    while d in HOLIDAYS:
        d -= 5
    return x[d]

def croston(x, t, alpha=0.1):
    size = gap = None
    since = 0
    for d in open_days(t):
        since += 1
        if x[d] > 0:
            size = x[d] if size is None else alpha * x[d] + (1 - alpha) * size
            gap = since if gap is None else alpha * since + (1 - alpha) * gap
            since = 0
    return (1 - alpha / 2) * size / gap          # SBA correction

y = make_data()
BOTTOM = [(v, i) for v in range(3) for i in range(SLOTS)]
NODES = [BOTTOM] + [[k for k in BOTTOM if k[0] == v] for v in range(3)] + [[k] for k in BOTTOM]
LEVEL = [0] + [1] * 3 + [2] * 12
series = [[sum(y[k][d] for k in node) for d in range(DAYS)] for node in NODES]
S = [[1.0 if k in node else 0.0 for k in BOTTOM] for node in NODES]

def base(method, t):
    """one forecast per node, using days before t only"""
    out = []
    for n, x in enumerate(series):
        sparse = all(k[0] == 2 for k in NODES[n])     # venue C and its slots
        if t in HOLIDAYS:
            out.append(0.0)
        elif method == 'naive':
            out.append(seasonal_naive(x, t))
        elif sparse:
            out.append(croston(x, t))
        elif method == 'harmonic':
            out.append(harmonic(x, t))
        else:  # combination
            out.append(0.5 * harmonic(x, t) + 0.5 * seasonal_naive(x, t))
    return out

def add_up(bottom):
    return [sum(s * b for s, b in zip(row, bottom)) for row in S]

def reconcile(f, var):
    n = len(BOTTOM)
    A = [[sum(S[r][a] * S[r][b] / var[r] for r in range(len(S))) for b in range(n)] for a in range(n)]
    c = [sum(S[r][a] * f[r] / var[r] for r in range(len(S))) for a in range(n)]
    b = solve(A, c)
    return add_up([max(0.0, q) for q in b]), sum(q < 0 for q in b)

# error variances from a validation window inside training
valid = [d for d in range(180, TEST) if d not in HOLIDAYS]
test = [d for d in range(TEST, DAYS) if d not in HOLIDAYS]
F = {m: {t: base(m, t) for t in valid + list(range(TEST, DAYS))} for m in ('naive', 'harmonic', 'combo')}
var = {m: [sum((series[n][t] - F[m][t][n]) ** 2 for t in valid) / len(valid) for n in range(16)] for m in F}

R, negatives = {}, 0
R['naive'] = F['naive']
R['harmonic, own'] = F['harmonic']
R['harmonic, bottom-up'] = {t: add_up(F['harmonic'][t][4:]) for t in F['harmonic']}
for name, m in (('harmonic, reconciled', 'harmonic'), ('combination, reconciled', 'combo')):
    R[name] = {}
    for t in F[m]:
        R[name][t], neg = reconcile(F[m][t], var[m])
        negatives += neg if t >= TEST else 0
R['combination, own'] = F['combo']

def level_scores(fc):
    """RMSE divided by the seasonal naive RMSE, averaged over the series of a level"""
    out = []
    for L in range(3):
        ratios = []
        for n in range(16):
            if LEVEL[n] == L:
                e = sum((series[n][t] - fc[t][n]) ** 2 for t in test)
                e0 = sum((series[n][t] - R['naive'][t][n]) ** 2 for t in test)
                ratios.append(math.sqrt(e / e0))
        out.append(sum(ratios) / len(ratios))
    return out

def mape_like(fc):
    out = []
    for L in range(3):
        ns = [n for n in range(16) if LEVEL[n] == L]
        out.append(sum(abs(series[n][t] - fc[t][n]) for n in ns for t in test) / sum(series[n][t] for n in ns for t in test))
    return out

if __name__ == '__main__':
    for name, fc in R.items():
        print(f'{name:26s}', ' '.join(f'{s:.3f}' for s in level_scores(fc)), '| wape', ' '.join(f'{s:.3f}' for s in mape_like(fc)))
    print('negatives', negatives)
    print('gap own harmonic', max(abs(F['harmonic'][t][0] - sum(F['harmonic'][t][4:])) for t in test))
    for n in range(16):
        e = sum((series[n][t] - R['combination, reconciled'][t][n]) ** 2 for t in test)
        e0 = sum((series[n][t] - R['naive'][t][n]) ** 2 for t in test)
        print('series', n, round(math.sqrt(e / e0), 3))
    for i in range(4):
        x = y[2, i]
        for name, f in (('zero', lambda t: 0), ('croston', lambda t: croston(x, t)), ('naive', lambda t: seasonal_naive(x, t))):
            e = [x[t] - f(t) for t in test]
            print('C slot', i, name, 'zeros', sum(x[t] == 0 for t in test), 'MAE', round(sum(map(abs, e)) / len(e), 2),
                  'RMSE', round(math.sqrt(sum(a * a for a in e) / len(e)), 2), 'mean error', round(sum(e) / len(e), 2))
```

### What you should see

RMSE divided by the benchmark's RMSE (below 1 is better than the benchmark):

| Method | Total | Venues | Cells |
|---|---|---|---|
| benchmark | 1.000 | 1.000 | 1.000 |
| harmonic, own | 0.595 | 0.618 | 0.687 |
| harmonic, bottom-up | 0.595 | 0.618 | 0.687 |
| harmonic, reconciled | 0.593 | 0.618 | 0.687 |
| combination, own | 0.730 | 0.704 | 0.760 |
| combination, reconciled | 0.715 | 0.703 | 0.759 |

Total absolute error ÷ total volume for the reconciled harmonic fit is about 17% for the total, 24% for venues and 33% for cells.

- **Forecasts get worse going down.** The cells are the weakest level: less volume to average out the noise, and the sparse venue lives there.
- **Combining hurt here.** The benchmark is much weaker than the wave fit, so averaging with it pulls a good forecast down.
- **Reconciling changed very little**, although the harmonic fit's own total differs from the sum of its cells by up to about 30 on some date. A table that adds up is the gain, not accuracy.
- **One series is worse than the benchmark** even after combining and reconciling: venue 2, slot 0 (ratio about 1.12). Venue 2 has many silent slots (43 to 53 of 58 test dates).
- **The measure matters for venue 2.** Always forecasting 0 has the lowest MAE in every slot, but it forecasts no volume at all. On RMSE, Croston beats 0 in slots 1, 2 and 3 and loses in slot 0.

No cell came out negative in this data, but keep the check: another seed or method can produce one.

These are results for one invented data set, not general rules.

### Part 8 · Single-use lock and separated stress results

Days `240..299` must be treated as a single-use final test: do not retune harmonic frequencies or reconciliation weights after viewing them. Scheduled holidays are known in advance (forecast `0`); an unannounced outage belongs in the incident log.

Running the two stresses separately before combining them shows which effect drives accuracy at each level (reconciled harmonic RMSE ÷ seasonal-naive RMSE):

| Case | Total (L0) | Venues (L1) | Cells (L2) | Max own-vs-cells gap before reconciliation |
|---|---:|---:|---:|---:|
| Baseline (clean, with 21-day wave) | 0.593 | 0.618 | 0.687 | 30.02 |
| Outage only (day 270 × 0.5) | 0.597 | 0.622 | 0.688 | 30.02 |
| Drop 21-day wave only | 0.688 | 0.695 | 0.734 | 21.71 |
| Combined (outage + drop 21-day wave) | 0.698 | 0.701 | 0.738 | 21.71 |

A single unannounced half-day outage barely moves 58-day RMSE (+0.004 at Total), whereas dropping the 21-day seasonal regressor degrades accuracy every day (+0.095 at Total, +0.077 at Venues, +0.047 at Cells). Separating the two stresses prevents attributing a structural model misspecification to a one-day outage.
