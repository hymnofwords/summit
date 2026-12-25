# Lab solution

1. In the pricing world the price is 10 × e^((r − σ²/2) + σZ). Its cube has the average 1,000 × e^(3r − 1.5σ² + 4.5σ²) = 1,000 × e^(3r + 3σ²). Discount once with e^(−r):

   value = 1,000 × e^(2r + 3σ²) = 1,000 × e^0.22 = **1,246.08**

2. In your head: 2 × 5% + 3 × 4% = 22%, so about **1,220**. It must be a little too low, since e^x is larger than 1 + x. Adding half of 0.22² gives 1,244.

```python
import math, random

S, r, T = 10.0, 0.05, 1.0
formula = lambda s, n=3: S ** n * math.exp(((n - 1) * r + n * (n - 1) / 2 * s * s) * T)

def tree(s, steps, n=3):
    dt = T / steps
    u = math.exp(s * math.sqrt(dt))
    q = (math.exp(r * dt) - 1 / u) / (u - 1 / u)
    v = [(S * u ** (2 * k - steps)) ** n for k in range(steps + 1)]
    for _ in range(steps):
        v = [math.exp(-r * dt) * (q * b + (1 - q) * a) for a, b in zip(v, v[1:])]
    return v[0]

def simulate(s, paths=200_000, seed=2):
    rng = random.Random(seed)
    x = [math.exp(-r * T) * (S * math.exp((r - s * s / 2) * T + s * math.sqrt(T) * rng.gauss(0, 1))) ** 3 for _ in range(paths)]
    m = sum(x) / paths
    return m, math.sqrt(sum((v - m) ** 2 for v in x) / (paths - 1) / paths)

print("formula", round(formula(0.2), 2), "  tree", [round(tree(0.2, k), 2) for k in (10, 100, 500)])
print("simulation %.1f, one standard error %.1f" % simulate(0.2))
print("volatility 0:", round(formula(0), 2), "  certain price cubed, discounted:", round(math.exp(-0.05) * (10 * math.exp(0.05)) ** 3, 2))
for n in (2, 3):
    print(f"power {n}: {formula(0.2, n):.2f} at 20%, {formula(0.25, n):.2f} at 25%, change {formula(0.25, n) / formula(0.2, n) - 1:+.1%}")
```

```text
formula 1246.08   tree [1243.29, 1245.79, 1246.02]
simulation 1244.6, one standard error 1.8
volatility 0: 1105.17   certain price cubed, discounted: 1105.17
power 2: 109.42 at 20%, 111.91 at 25%, change +2.3%
power 3: 1246.08 at 20%, 1333.09 at 25%, change +7.0%
```

3. The tree comes closer with every step: 1,243, 1,245.8, 1,246.0. The simulation gives 1,244.6 with a standard error of 1.8. The truth is 0.8 errors away, so nothing is wrong. Say the error bar out loud. "1,244.6" alone sounds like a disagreement.
4. Without volatility the price in one year is certain: 10 × e^0.05. Its cube, discounted once, is **1,105.17**, and the formula gives the same.
5. The cube reacts more. Its exponent has 3σ² where the square has 1σ². From 20% to 25% the cube gains **7.0%** and the square 2.3%, three times as much.
6. For example **jumps**. The cube lives on rare large moves up, and the model allows few of them. How you would see it: past returns contain moves of five or more daily standard deviations, or options far above today's price cost more than the model says. Then the true value lies above 1,246.

   In an interview, name one assumption, say which way the answer moves, and say how you would check. A list of ten assumptions is worth less.
