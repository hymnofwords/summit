# Lab solution

By hand: both averages are 0. The sum of market × share is 8 + 0.5 + 0 + 0 + 8 = 16.5, and the sum of market² is 10. So beta = 16.5 ÷ 10 = **1.65** and alpha = 0.

```python
import random

market = [-2, -1, 0, 1, 2]
share = [-4, -0.5, 0.5, 0, 4]

def fit(x, y):
    mx, my = sum(x) / len(x), sum(y) / len(y)
    beta = sum((a - mx) * (b - my) for a, b in zip(x, y)) / sum((a - mx) ** 2 for a in x)
    return my - beta * mx, beta

alpha, beta = fit(market, share)
res = [y - alpha - beta * x for x, y in zip(market, share)]
my = sum(share) / 5
r2 = 1 - sum(e * e for e in res) / sum((y - my) ** 2 for y in share)
print("alpha", alpha, " beta", beta, " R2", round(r2, 3))
print("residuals", [round(e, 2) for e in res])

for k in range(5):
    x, y = market[:k] + market[k + 1:], share[:k] + share[k + 1:]
    print("without market day", market[k], " beta", round(fit(x, y)[1], 3))

x, y = market + [10], share + [2]
mx = sum(x) / 6
print("with (10, 2): beta", round(fit(x, y)[1], 3),
      " leverage", round(1 / 6 + (10 - mx) ** 2 / sum((v - mx) ** 2 for v in x), 3))

rng = random.Random(4)
x1 = [rng.gauss(0, 1) for _ in range(5000)]
x2 = [0.5 * a + rng.gauss(0, 1) for a in x1]
y = [a + 2 * b for a, b in zip(x1, x2)]
s = lambda a, b: sum(i * j for i, j in zip(a, b))
det = s(x1, x1) * s(x2, x2) - s(x1, x2) ** 2
b1 = (s(x1, y) * s(x2, x2) - s(x2, y) * s(x1, x2)) / det
b2 = (s(x2, y) * s(x1, x1) - s(x1, y) * s(x1, x2)) / det
print("both:", round(b1, 3), round(b2, 3), "  x1 alone:", round(s(x1, y) / s(x1, x1), 3))
```

```text
alpha 0.0  beta 1.65  R2 0.838
residuals [-0.7, 1.15, 0.5, -1.65, 0.7]
without market day -2  beta 1.3
without market day -1  beta 1.814
without market day 0  beta 1.65
without market day 1  beta 1.886
without market day 2  beta 1.3
with (10, 2): beta 0.355  leverage 0.911
both: 1.0 2.0   x1 alone: 1.968
```

1. The residuals add up to 0, as they must with an intercept. R² is 0.838: the line explains about 84% of the variation in these five days.
2. Beta runs from **1.30** to **1.89**, depending on which day you leave out. Nothing about the company changed. Dropping the middle day changes nothing, because at market 0 it has no say in the slope.
3. One new day pulls beta from 1.65 down to **0.36**. Its leverage is 0.91, where 1 would mean that the line is forced through the point. Look at such a day before you use the result: is it a typing error, a real crash, or a day on which the share was suspended?
4. With both drivers the fit finds 1 and 2. Without x₂ the slope on x₁ becomes about **2**, because x₁ now also gets the credit for its companion: 1 + 2 × 0.5 = 2. The fit does not look broken. It answers another question.
