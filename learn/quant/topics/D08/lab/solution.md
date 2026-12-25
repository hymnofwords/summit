# Lab solution

```python
def feasible(a, b, eps=1e-9):
    return (abs(a) + abs(b) <= 1 + eps
            and abs(a - 0.5) + abs(b - 0.5) <= 0.4 + eps
            and 0.04 * a * a + 0.09 * b * b <= 0.04 + eps)

gain = lambda a, b: 0.02 * a + 0.03 * b
n = 2000
grid = [(i / n, j / n) for i in range(n + 1) for j in range(n + 1)]
a, b = max((p for p in grid if feasible(*p)), key=lambda p: gain(*p))
print(f"best ({a:.4f}, {b:.4f})   return {gain(a, b):.5f}")
print(f"money used {a + b:.3f} of 1   turnover {abs(a - .5) + abs(b - .5):.3f} of 0.4   variance {0.04 * a * a + 0.09 * b * b:.5f} of 0.04")

print("stay put:", gain(0.5, 0.5), "  trade both, after fees:", round(gain(a, b) - 0.002, 5))
one = max((p for p in grid if feasible(*p) and 0.5 in p), key=lambda p: gain(*p))
print("trade one name only:", one, round(gain(*one) - (0.001 if one != (0.5, 0.5) else 0), 5))
```

```text
best (0.3850, 0.6150)   return 0.02615
money used 1.000 of 1   turnover 0.230 of 0.4   variance 0.03997 of 0.04
stay put: 0.025   trade both, after fees: 0.02415
trade one name only: (0.5, 0.5) 0.025
```

1. The three boundaries: a line from (0, 1) to (1, 0) for the money, a diamond around (0.5, 0.5) for the turnover, and an ellipse for the variance.
2. and 3. The second asset earns more, so you push towards it until something stops you. Two limits do: the money and the variance. Solve them together. With w₁ = 1 − w₂ the variance equation 0.04w₁² + 0.09w₂² = 0.04 gives w₂ = 0.08 ÷ 0.13 = **0.615** and w₁ = **0.385**. The turnover is 0.23, well inside 0.4. Raising that limit would change nothing.
4. The better mix earns 0.02615 instead of 0.025, a gain of 0.00115. Two fees cost 0.002. So **stay put**. A solver that knows nothing of the flat fee would trade every time.
5. (0.4, 0) holds one name, and so does (0, 0.4). Their midpoint (0.2, 0.2) holds **two**. Allowed plus allowed, averaged, is not allowed. The set has gaps, and a method that walks downhill can get stuck. You have to compare the cases: only the first, only the second, or nothing.
