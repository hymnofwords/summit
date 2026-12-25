# Lab solution

```python
import math, random

def tree(S, K, r, s, T, n, put=False, american=False):
    dt = T / n; u = math.exp(s * math.sqrt(dt)); d = 1 / u
    q = (math.exp(r * dt) - d) / (u - d); disc = math.exp(-r * dt)
    pay = lambda x: max(K - x, 0) if put else max(x - K, 0)
    V = [pay(S * u ** j * d ** (n - j)) for j in range(n + 1)]
    for i in range(n - 1, -1, -1):
        V = [disc * (q * V[j + 1] + (1 - q) * V[j]) for j in range(i + 1)]
        if american:
            V = [max(v, pay(S * u ** j * d ** (i - j))) for j, v in enumerate(V)]
    return V[0]

def heat_pde_max(n_nodes, lam, steps=50):
    u = [0.0] * n_nodes
    u[n_nodes // 2] = 1.0
    for _ in range(steps):
        nxt = [0.0] * n_nodes
        for i in range(1, n_nodes - 1):
            nxt[i] = u[i] + lam * (u[i + 1] - 2 * u[i] + u[i - 1])
        u = nxt
    return max(abs(x) for x in u)

# Monte Carlo with antithetic variates (European call: S=100, K=100, r=0.05, s=0.20, T=1)
def mc_call(n_pairs=25000, seed=4):
    rng = random.Random(seed)
    disc = math.exp(-0.05)
    plain, anti = [], []
    for _ in range(n_pairs):
        z = rng.gauss(0, 1)
        p1 = disc * max(100 * math.exp((0.05 - 0.02) + 0.2 * z) - 100, 0)
        p2 = disc * max(100 * math.exp((0.05 - 0.02) - 0.2 * z) - 100, 0)
        plain.append(p1); anti.append(0.5 * (p1 + p2))
    se = lambda xs: math.sqrt(sum((x - sum(xs)/len(xs))**2 for x in xs) / (len(xs) - 1) / len(xs))
    return sum(plain)/len(plain), se(plain), sum(anti)/len(anti), se(anti)

print("11 nodes:", round(heat_pde_max(11, 0.4), 6), round(heat_pde_max(11, 0.6), 2))
print("101 nodes:", round(heat_pde_max(101, 0.4), 6), round(heat_pde_max(101, 0.6), 2))
print("eu_call:", round(tree(100, 100, 0.05, 0.2, 1.0, 400), 4))
print("eu_put vs am_put:", round(tree(100, 100, 0.05, 0.2, 1.0, 200, True, False), 4),
      round(tree(100, 100, 0.05, 0.2, 1.0, 200, True, True), 4))
print("mc plain vs anti:", [round(x, 4) for x in mc_call()])
```

- **Failure trace (`λ = 0.6`):** On `11` nodes with fixed zero endpoints and unit centre spike, `max |u|` drops smoothly to **`0.027146`** at `λ = 0.4`, yet explodes with alternating signs to **`475,122.12`** at `λ = 0.6`. On `101` nodes: **`0.062803`** (`λ = 0.4`) vs **`1,228,311.04`** (`λ = 0.6`).
- **Exercise comparison:** The European call tree approaches `10.4506`. An American put is always worth at least the European put (and strictly more when early exercise has positive value).
- **Variance reduction:** Antithetic variates cut the Monte Carlo standard error roughly in half on the same number of random draws.
