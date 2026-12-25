# Lab solution

```python
from math import log, sqrt, exp
from statistics import NormalDist
N = NormalDist()

def call(S, K, r, s, T):
    d1 = (log(S / K) + (r + s * s / 2) * T) / (s * sqrt(T))
    return S * N.cdf(d1) - K * exp(-r * T) * N.cdf(d1 - s * sqrt(T))

def integral(S, K, r, s, T, n=4000):
    dz = 16 / n
    zs = (-8 + (i + 0.5) * dz for i in range(n))
    return exp(-r * T) * sum(max(S * exp((r - s*s/2)*T + s*sqrt(T)*z) - K, 0) * N.pdf(z) * dz for z in zs)

def implied(price, S, K, r, T, lo=1e-4, hi=5.0):
    if not max(S - K * exp(-r * T), 0) < price < S:
        return None, "outside no-arbitrage bounds"
    if not call(S, K, r, lo, T) <= price <= call(S, K, r, hi, T):
        return None, "outside search range"
    for _ in range(100):
        mid = (lo + hi) / 2
        lo, hi = (mid, hi) if call(S, K, r, mid, T) < price else (lo, mid)
    d1 = (log(S / K) + (r + mid * mid / 2) * T) / (mid * sqrt(T))
    if S * N.pdf(d1) * sqrt(T) < 1e-3:
        return None, "vega too small"
    return mid, "ok"

assert abs(call(100, 100, .05, .2, 1) - integral(100, 100, .05, .2, 1)) < 1e-4
```

4.50 and 101 are impossible. 5.00 gives a low volatility (about 3.5%). 99 is inside the bounds but needs a volatility above the search limit of 500%, so the status is "outside search range".
