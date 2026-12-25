# Lab solution

```python
import math, random

def middle(v):
    """Solve for x so that the tree gives the two-year zero price 0.92."""
    low, high = 0.0, 0.2
    for _ in range(100):
        x = (low + high) / 2
        price = 0.5 * (1 / (1 + x + v) + 1 / (1 + x - v)) / 1.04
        low, high = (x, high) if price > 0.92 else (low, x)
    return x

def bond(x, v, callable_=False):
    rest = [105 / (1 + x + v), 105 / (1 + x - v)]
    if callable_:
        rest = [min(100, p) for p in rest]
    return (5 + sum(rest) / 2) / 1.04

for v in (0.02, 0.01, 0.0):
    x = middle(v)
    print(f"v = {v:.0%}: x = {x:.3%}   straight {bond(x, v):.2f}   callable {bond(x, v, True):.2f}   call worth {bond(x, v) - bond(x, v, True):.2f}")

a, b, sigma, r0, T, steps = 0.5, 0.05, 0.01, 0.03, 2.0, 100
rng = random.Random(3)
dt = T / steps
end = []
for _ in range(20_000):
    r = r0
    for _ in range(steps):
        r += a * (b - r) * dt + sigma * math.sqrt(dt) * rng.gauss(0, 1)
    end.append(r)
m = sum(end) / len(end)
sd = math.sqrt(sum((x - m) ** 2 for x in end) / len(end))
print(f"Vasicek after 2 years: mean {m:.3%}, spread {sd:.3%}")
print(f"formulas:              mean {b + (r0 - b) * math.exp(-a * T):.3%}, spread {math.sqrt(sigma ** 2 * (1 - math.exp(-2 * a * T)) / (2 * a)):.3%}"
      f"   below zero in {sum(x < 0 for x in end) / len(end):.2%} of the runs")
```

```text
v = 2%: x = 4.553%   straight 101.41   callable 100.26   call worth 1.15
v = 1%: x = 4.525%   straight 101.41   callable 100.72   call worth 0.69
v = 0%: x = 4.515%   straight 101.41   callable 100.96   call worth 0.45
Vasicek after 2 years: mean 4.259%, spread 0.937%
formulas:              mean 4.264%, spread 0.930%   below zero in 0.00% of the runs
```

1. x is 4.525% for v = 1% and 4.553% for v = 2%. Both trees give back 0.9200. The middle has to rise a little when the tree gets wider, because prices bend: a fall in rates adds more than a rise takes away.
2. The straight bond is worth **101.41** in every tree. It knows only today's curve. The callable one is worth 100.72 or 100.26. The wider the tree, the more the issuer's right is worth, and you are the one who sold it.
3. With v = 0 next year's rate is 4.515% for certain. The rest of the bond is then worth 105 ÷ 1.04515 = 100.46, so the issuer surely calls at 100. You receive 105 after one year: 105 ÷ 1.04 = **100.96**. The right has a value of 0.45 even without any uncertainty. Uncertainty adds to that.
4. With a pull of 0.5, a long-run rate of 5%, a volatility of 1% and a start at 3%, the simulation gives 4.26% with a spread of 0.94%. The formulas say 4.264% and 0.930%. Two years are not enough to reach 5%: e^(−0.5 × 2) = 37% of the gap is still open.
5. The curve did not tell you the **volatility**. Both trees fit today's bonds perfectly and disagree about the callable one. You need a price that depends on volatility, such as a cap. With more than one driver, you must also say how short and long rates move together.
