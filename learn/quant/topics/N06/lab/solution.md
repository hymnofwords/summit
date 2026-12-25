# Lab solution

```python
from math import log, sqrt, exp
from statistics import NormalDist

N = NormalDist()
K, r = 100, 0.05

def parts(S, s, T):
    d1 = (log(S / K) + (r + s * s / 2) * T) / (s * sqrt(T))
    return d1, d1 - s * sqrt(T)

def call(S, s, T=1.0, rate=r):
    d1 = (log(S / K) + (rate + s * s / 2) * T) / (s * sqrt(T))
    return S * N.cdf(d1) - K * exp(-rate * T) * N.cdf(d1 - s * sqrt(T))

S, s, T = 100, 0.2, 1.0
d1, d2 = parts(S, s, T)
formula = {
    "delta": N.cdf(d1),
    "gamma": N.pdf(d1) / (S * s * sqrt(T)),
    "vega": S * N.pdf(d1) * sqrt(T),
    "theta": -S * N.pdf(d1) * s / (2 * sqrt(T)) - r * K * exp(-r * T) * N.cdf(d2),
    "rho": K * T * exp(-r * T) * N.cdf(d2),
    "vanna": -N.pdf(d1) * d2 / s,
    "volga": S * N.pdf(d1) * sqrt(T) * d1 * d2 / s,
}
bump = lambda f, x, h: (f(x + h) - f(x - h)) / (2 * h)
second = lambda f, x, h: (f(x + h) - 2 * f(x) + f(x - h)) / h ** 2
measured = {
    "delta": bump(lambda x: call(x, s), S, 0.01),
    "gamma": second(lambda x: call(x, s), S, 0.1),
    "vega": bump(lambda x: call(S, x), s, 1e-4),
    "theta": -bump(lambda x: call(S, s, x), T, 1e-4),
    "rho": bump(lambda x: call(S, s, T, x), r, 1e-4),
    "vanna": bump(lambda v: bump(lambda x: call(x, v), S, 0.01), s, 1e-4),
    "volga": second(lambda x: call(S, x), s, 1e-3),
}
for name in formula:
    print(f"{name:6s} formula {formula[name]:9.4f}   measured {measured[name]:9.4f}")

def explain(dS, dvol, days=1):
    actual = call(S + dS, s + dvol, T - days / 365) - call(S, s)
    g = formula
    p = {"delta": g["delta"] * dS, "gamma": g["gamma"] * dS ** 2 / 2, "vega": g["vega"] * dvol, "theta": g["theta"] * days / 365}
    extra = {"vanna": g["vanna"] * dS * dvol, "volga": g["volga"] * dvol ** 2 / 2}
    rest = actual - sum(p.values())
    print(f"to {S + dS}, {s + dvol:.0%}: actual {actual:.3f} =", {k: round(v, 3) for k, v in p.items()},
          f" left {rest:.3f}   after", {k: round(v, 3) for k, v in extra.items()}, f"left {rest - sum(extra.values()):.3f}")

explain(2, 0.01)
explain(15, 0.10)
```

```text
delta  formula    0.6368   measured    0.6368
gamma  formula    0.0188   measured    0.0188
vega   formula   37.5240   measured   37.5240
theta  formula   -6.4140   measured   -6.4140
rho    formula   53.2325   measured   53.2325
vanna  formula   -0.2814   measured   -0.2814
volga  formula    9.8501   measured    9.8503
to 102, 21%: actual 1.661 = {'delta': 1.274, 'gamma': 0.038, 'vega': 0.375, 'theta': -0.018}  left -0.008   after {'vanna': -0.006, 'volga': 0.0} left -0.003
to 115, 30%: actual 14.391 = {'delta': 9.552, 'gamma': 2.111, 'vega': 3.752, 'theta': -0.018}  left -1.007   after {'vanna': -0.422, 'volga': 0.049} left -0.634
```

1. and 2. Each formula agrees with a measurement that only calls the price function twice or three times. If one sign or one factor were wrong, this table would show it. Vega and volga are for a change of 1.00 in volatility, so divide vega by 100 for one point: 0.375.
3. The small move is explained almost completely. Of 1.661, delta gives 1.274 and vega 0.375. What is left is **−0.008**.
4. For the large move the same four terms are **1.007** too high. Vanna and volga cut that to 0.634. That is better and still not good: 4% of the move has no name.

The reason is that all these numbers describe the option **at 100 and 20%**. At 115 and 30% it is another option, with another gamma. More terms help slowly. For large moves price the option again at the new point and use the table only to explain, never to value.
