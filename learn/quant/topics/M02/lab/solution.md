# Lab solution

```python
import random, math
from statistics import NormalDist

N_CDF = NormalDist().cdf

def step_exact(S, z, mu, s, dt): return S * math.exp((mu - 0.5 * s * s) * dt + s * math.sqrt(dt) * z)
def step_euler(S, z, mu, s, dt): return S * (1 + mu * dt + s * math.sqrt(dt) * z)
def ou(x, z, k, th, s, dt):
    a = math.exp(-k * dt)
    return th + (x - th) * a + s * math.sqrt((1 - a * a) / (2 * k)) * z

# Single-step negative-price probability for Euler: 1 + mu + sigma*Z < 0 => Z < -(1 + mu)/sigma
print("mu=0.08:", round(-(1 + 0.08) / 0.80, 2), round(N_CDF(-(1 + 0.08) / 0.80) * 100, 2), "%")
print("mu=0.00:", round(-(1 + 0.00) / 0.80, 2), round(N_CDF(-(1 + 0.00) / 0.80) * 100, 2), "%")

# Common-shock simulation (seed 3, 50,000 paths, S0=100, T=1, mu=0.08, sigma=0.80)
rng = random.Random(3)
zs = [rng.gauss(0, 1) for _ in range(50000)]
ex = [step_exact(100, z, 0.08, 0.80, 1.0) for z in zs]
eu = [step_euler(100, z, 0.08, 0.80, 1.0) for z in zs]
print("neg_share_euler_1step:", sum(x < 0 for x in eu) / len(eu))
```

With `dt = 1`, `σ = 0.80`, and **`μ = 0.08`**, the negative-price cutoff is `Z < −1.35`, giving exact probability **`8.85%`** (about 9%). With **`μ = 0.00`**, the cutoff is `−1.25`, giving **`10.56%`**. At `dt = 1/252` a single negative step is virtually impossible; on a multi-step path, hitting a negative price at *any* step is slightly higher than at a single fixed step. With `κ = 5` and `dt = 0.5`, the OU Euler factor is `1 − 5 × 0.5 = −1.5`, so paths oscillate and explode.
