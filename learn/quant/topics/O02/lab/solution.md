# Lab solution

```python
from math import exp, log, sqrt
from statistics import NormalDist

N = NormalDist()

def black(F, K, sigma, T, call=True):
    if F <= 0 or K <= 0:
        raise ValueError("Black needs a positive forward and strike")
    d1 = (log(F / K) + sigma ** 2 * T / 2) / (sigma * sqrt(T))
    c = F * N.cdf(d1) - K * N.cdf(d1 - sigma * sqrt(T))
    return c if call else c - (F - K)

def bachelier(F, K, sigma_n, T, call=True):
    sd = sigma_n * sqrt(T)
    d = (F - K) / sd
    c = (F - K) * N.cdf(d) + sd * N.pdf(d)
    return c if call else c - (F - K)

def invert(price, target, low, high):
    for _ in range(100):
        mid = (low + high) / 2
        low, high = (mid, high) if price(mid) < target else (low, mid)
    return mid

scale = 0.95 * 1_000_000 * 0.25                       # bond price x notional x quarter
unit = black(0.04, 0.04, 0.20, 1)
print("caplet", round(scale * unit, 1), "  floorlet", round(scale * black(0.04, 0.04, 0.20, 1, False), 1))
print("F = 5%: caplet - floorlet", round(scale * (black(0.05, 0.04, 0.2, 1) - black(0.05, 0.04, 0.2, 1, False)), 1), "  scale x (F - K)", round(scale * 0.01, 1))

print("Black volatility ", round(invert(lambda v: black(0.04, 0.04, v, 1), unit, 1e-6, 2), 4))
print("normal volatility", round(1e4 * invert(lambda v: bachelier(0.04, 0.04, v, 1), unit, 1e-6, 0.1), 1), "bp")

F, K = -0.002, 0.0
try:
    black(F, K, 0.2, 1)
except ValueError as e:
    print("refused:", e)
print(f"normal model at -0.2%: {scale * bachelier(F, K, 0.008, 1):.1f}   Black shifted by 2%: {scale * black(F + 0.02, K + 0.02, 0.4, 1):.1f}")

for rho in (-0.5, 0, 0.5):
    print(f"quanto forward, correlation {rho:+}: {100 * exp(-rho * 0.20 * 0.10 * 2):.2f}")
```

```text
caplet 756.7   floorlet 756.7
F = 5%: caplet - floorlet 2375.0   scale x (F - K) 2375.0
Black volatility  0.2
normal volatility 79.9 bp
refused: Black needs a positive forward and strike
normal model at -0.2%: 544.1   Black shifted by 2%: 502.1
quanto forward, correlation -0.5: 102.02
quanto forward, correlation +0: 100.00
quanto forward, correlation +0.5: 98.02
```

1. and 2. The caplet of lesson 2 comes out at **756.7**. At the money the floorlet has the same value. At a forward of 5% the difference is 2,375, exactly the scale times 1%. That check needs no volatility at all, so it finds mistakes that a comparison with another model would miss.
3. The same price is 20% in Black's language and about **80 basis points** in the normal one. As a rough guide: 20% × 4% = 0.8%. "Volatility 20" without the name of the model means nothing.
4. Black refuses at −0.2%, because it takes a logarithm of the rate. The normal model gives a price without trouble, here with 80 basis points. A shift of 2% moves both the forward and the strike up, to 1.8% and 2.0%, and Black works again. The two prices differ, because 40% on a shifted rate of 1.8% is about 72 basis points and not 80. The shift is **part of the quote**. Without it nobody can rebuild the price.
5. The adjustment is e^(−ρ × 0.20 × 0.10 × 2):

| Correlation | Quanto forward |
|---|---|
| −0.5 | 102.02 |
| 0 | 100.00 |
| +0.5 | 98.02 |

With the exchange rate quoted the other way round, the sign of the correlation flips. Get that wrong and you are 4 points off.
