# Lab solution

```python
from math import log, sqrt, exp
from statistics import NormalDist
import random
N = NormalDist()
K, R, IV = 100, 0.03, 0.20

def value(S, T):
    if T <= 1e-9:
        return max(S - K, 0), 1.0 if S > K else 0.0
    d1 = (log(S / K) + (R + IV * IV / 2) * T) / (IV * sqrt(T))
    return S * N.cdf(d1) - K * exp(-R * T) * N.cdf(d1 - IV * sqrt(T)), N.cdf(d1)

def replay(seed, every=1, cost=0.0005, rv=0.25, n=252):
    rng = random.Random(seed)
    dt, S = 1 / n, 100.0
    V, D = value(S, 1)
    cash = -V + D * S - cost * D * S
    marked = -cost * D * S
    for t in range(1, n + 1):
        S1 = S * exp((R - rv * rv / 2) * dt + rv * sqrt(dt) * rng.gauss(0, 1))
        V1, D1 = value(S1, 1 - t * dt)
        grow = exp(R * dt)
        marked = marked * grow + (V1 - V * grow) - D * (S1 - S * grow)
        cash *= grow
        S, V = S1, V1
        if t % every == 0 and t < n:
            fee = cost * abs(D1 - D) * S
            cash += (D1 - D) * S - fee
            marked -= fee
            D = D1
    fee = cost * D * S
    cash += V - D * S - fee
    marked -= fee
    assert abs(cash - marked) < 1e-8
    return cash

for every in (1, 5):
    res = sorted(replay(s, every) for s in range(500))
    mean = sum(res) / len(res)
    sd = sqrt(sum((x - mean) ** 2 for x in res) / len(res))
    print(every, round(mean, 2), round(sd, 2), sum(x < 0 for x in res) / 500)
```

The average is positive, near vega times the 5 point difference, yet some paths lose although realised volatility was above implied. Weekly hedging spreads the results more widely.
