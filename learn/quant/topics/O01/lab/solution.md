# Lab solution

1. d₁ = 1 ÷ 1.02 = **0.980392** and d₂ = 1 ÷ 1.025² = **0.951814**.

   A swap at the market rate of 2.80% is worth zero, so both legs are equal:

   0.028 × (d₁ + d₂) = 0.023 × d₁ + f₂ × d₂, which gives f₂ = **3.3150%**

2. You receive 3.20% and pay the floating rate.

| Year | Received − paid | Cash | Value today |
|---|---|---|---|
| 1 | 3.20% − 2.30% | +45,000 | +44,118 |
| 2 | 3.20% − 3.3150% | −5,751 | −5,474 |
| **Total** | | | **+38,644** |

3. Fixed leg: 5,000,000 × 0.032 × 1.932206 = 309,153. Floating leg: 270,509. The difference is **38,644** again.

   A short cut: you receive 0.40% more than the market pays, for two years: 5,000,000 × 0.004 × 1.932206 = 38,644.

```python
def value(fixed, d, fwd, notional=5_000_000):
    legs = [notional * (fixed - f) * x for f, x in zip(fwd, d)]
    return sum(legs), legs

curve = lambda up=0.0: (1 / (1.02 + up), 1 / (1.025 + up) ** 2)
d = curve()
par, first = 0.028, 0.023
f2 = (par * sum(d) - first * d[0]) / d[1]
print(f"d1 {d[0]:.6f}   d2 {d[1]:.6f}   second forward {f2:.4%}")
base, legs = value(0.032, d, (first, f2))
print("value today of each year:", [round(v) for v in legs], "  total", round(base))
print("fixed leg", round(5_000_000 * 0.032 * sum(d)), "  floating leg", round(5_000_000 * (first * d[0] + f2 * d[1])))
print("forward up 1 bp:", round(value(0.032, d, (first, f2 + 0.0001))[0] - base, 1))
print("discount rates up 1 bp:", round(value(0.032, curve(0.0001), (first, f2))[0] - base, 1))
print("swap struck at par:", round(value(par, d, (first, f2))[0], 6))
```

```text
d1 0.980392   d2 0.951814   second forward 3.3150%
value today of each year: [44118, -5474]   total 38644
fixed leg 309153   floating leg 270509
forward up 1 bp: -475.9
discount rates up 1 bp: -3.3
swap struck at par: 0.0
```

4. One basis point on the second **forward** costs 476. One basis point on both **discount** rates costs about 3. The forward decides what you pay on 5,000,000. The discount rate only decides how to value a small net amount. Old systems used one curve for both jobs, and could not show this.
5. **Zero**, because that is how the forward was found. If it is not zero, the curve and the swap price do not belong together.
