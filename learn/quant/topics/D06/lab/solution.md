# Lab solution

By hand: the averages are 2 and 10/3. The slope is (−1 × −4/3 + 0 + 1 × 5/3) ÷ (1 + 0 + 1) = 3 ÷ 2 = **1.5**, and the intercept is 10/3 − 1.5 × 2 = **1/3**.

```python
import numpy as np

x, y = np.array([1.0, 2, 3]), np.array([2.0, 3, 5])
slope = ((x - x.mean()) * (y - y.mean())).sum() / ((x - x.mean()) ** 2).sum()
start = y.mean() - slope * x.mean()
print("own formulas:", round(start, 4), round(slope, 4))

X = np.column_stack([np.ones(3), x])
beta = np.linalg.lstsq(X, y, rcond=None)[0]
left = y - X @ beta
print("lstsq:       ", beta.round(4), "  residuals", left.round(4), "  dot with both columns", np.abs(X.T @ left).round(12))

D = np.column_stack([np.ones(3), x, x])
print("copied column, lstsq:", np.linalg.lstsq(D, y, rcond=None)[0].round(4), "  pinv:", (np.linalg.pinv(D) @ y).round(4))
print("same fitted values:", np.allclose(D @ np.linalg.pinv(D) @ y, X @ beta))

rng = np.random.default_rng(6)
E1 = np.column_stack([np.ones(3), x, x + 0.001 * rng.standard_normal(3)])
print("noisy copy, all days:", np.linalg.lstsq(E1, y, rcond=None)[0].round(1))
for k in range(3):
    keep = np.arange(3) != k
    print(f"  without day {k + 1}:", np.linalg.lstsq(E1[keep], y[keep], rcond=None)[0].round(2))
```

```text
own formulas: 0.3333 1.5
lstsq:        [0.3333 1.5   ]   residuals [ 0.1667 -0.3333  0.1667]   dot with both columns [0. 0.]
copied column, lstsq: [0.3333 0.75   0.75  ]   pinv: [0.3333 0.75   0.75  ]
same fitted values: True
noisy copy, all days: [   1.1  199.  -197.9]
  without day 1: [-1.01  1.01  0.99]
  without day 2: [0.5  0.75 0.75]
  without day 3: [1.  0.5 0.5]
```

2. The residuals 1/6, −1/3, 1/6 add up to 0, and 1 × 1/6 − 2 × 1/3 + 3 × 1/6 = 0 too. Nothing that a line could still explain is left over.
3. The library agrees with the two formulas.
4. With an exact copy of x, the **fitted values do not change**. Only the sum of the two slopes, 1.5, is fixed. (0.75, 0.75), (1.5, 0) and (100, −98.5) all fit equally well. Both functions return the smallest such pair. That is a tidy choice and not a finding about the two columns.
5. Make the copy slightly noisy and the fit "finds" slopes of about **199 and −198**. Drop any one day and they are back near 0.5 to 1. The fit used a difference of about 0.001 between two nearly equal columns to swallow the last bit of error. If two slopes are huge, opposite and jump around, look for two columns that say the same thing.
