# Lab solution

```python
import math, numpy as np

# 1–3. Quadratic vs linear smile fit on x = K/S - 1 (strikes 90/100/110, vols 24/20/18%)
Ks = np.array([90.0, 100.0, 110.0]); vs = np.array([24.0, 20.0, 18.0])
m = Ks / 100.0 - 1.0
p2 = np.polyfit(m, vs, 2)
p1 = np.polyfit(m, vs, 1)
print("quad(70,130):", np.polyval(p2, [-0.3, 0.3]).round(2), "lin(70,130):", np.polyval(p1, [-0.3, 0.3]).round(2))
print("max_lin_err:", round(np.max(np.abs(np.polyval(p1, m) - vs)), 3))

# 4–5. 4-exercise-date Bermudan put: LSMC (2 independent eval sets) vs matched 4-date tree
S0, K, r, s, T, M = 100, 100, 0.05, 0.20, 1.0, 4
dt = T / M

def paths(n, seed):
    z = np.random.default_rng(seed).normal(size=(n, M))
    return S0 * np.exp(np.cumsum((r - 0.5 * s * s) * dt + s * np.sqrt(dt) * z, axis=1))

def fit(P):
    cash = np.maximum(K - P[:, -1], 0); rules = {}
    for t in range(M - 2, -1, -1):
        cash = cash * np.exp(-r * dt); ex = np.maximum(K - P[:, t], 0); itm = ex > 0
        rules[t] = np.polyfit(P[itm, t], cash[itm], 2)
        go = itm & (ex > np.polyval(rules[t], P[:, t])); cash[go] = ex[go]
    return rules

def value(P, rules):
    done = np.zeros(len(P), bool); total = np.zeros(len(P))
    for t in range(M):
        ex = np.maximum(K - P[:, t], 0)
        go = ~done & (ex > 0) & ((t == M - 1) | (ex > np.polyval(rules.get(t, [0, 0, 0]), P[:, t])))
        total[go] = ex[go] * np.exp(-r * dt * (t + 1)); done |= go
    return total.mean(), total.std(ddof=1) / math.sqrt(len(P))

def bermudan_tree(n=400):
    tstep = T / n; u = math.exp(s * math.sqrt(tstep)); d = 1 / u
    q = (math.exp(r * tstep) - d) / (u - d); disc = math.exp(-r * tstep)
    ex_steps = {round(n * k / M) for k in range(1, M + 1)}
    V = [max(K - S0 * u ** j * d ** (n - j), 0.0) for j in range(n + 1)]
    for i in range(n - 1, -1, -1):
        V = [disc * (q * V[j + 1] + (1 - q) * V[j]) for j in range(i + 1)]
        if i in ex_steps:
            V = [max(v, K - S0 * u ** j * d ** (i - j)) for j, v in enumerate(V)]
    return V[0]

rules = fit(paths(50000, 1))
v2, se2 = value(paths(50000, 2), rules)
v3, se3 = value(paths(50000, 3), rules)
print(f"tree={bermudan_tree():.4f} | lsmc_seed2={v2:.4f} (SE {se2:.4f}) | lsmc_seed3={v3:.4f} (SE {se3:.4f})")
```

In `x = K/S − 1`, the quadratic fits `90/100/110` exactly and extrapolates to **`38.00%`** at strike 70 and **`20.00%`** at strike 130; the linear fit misses by up to `0.67` vol points (inside half-width `1.2`) and extrapolates to **`29.67%`** and **`11.67%`**. On the 4-exercise-date Bermudan put, the matched 4-date tree gives **`5.9528`**, agreeing within ~1.4 SE with both independent held-out path sets (`seed 2`: **`5.9992 ± 0.0341`**, `seed 3`: **`5.9457 ± 0.0339`**).
