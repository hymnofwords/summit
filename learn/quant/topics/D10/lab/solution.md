# Lab solution

```python
import numpy as np
from scipy.optimize import lsq_linear

x, y = np.array([1.0, 2, 3]), np.array([2.0, 3, 5])
loss = lambda b: 0.5 * ((y - b * x) ** 2).sum()
slope = lambda b: -(x * (y - b * x)).sum()

print("no limit: b =", round((x @ y) / (x @ x), 4))
print("grid:     b =", min(np.arange(0, 1001) / 1000, key=loss))

b, status = 0.0, "iteration limit"
for step in range(1, 1001):
    new = min(max(b - 0.05 * slope(b), 0.0), 1.0)
    moved, b = abs(new - b), new
    if moved < 1e-10:
        status = "converged"
        break
print(f"descent:  b = {b}   {status} after {step} steps")
print("library:  b =", lsq_linear(x[:, None], y, bounds=(0, 1)).x.round(6))
print("loss at the bound", loss(1.0), "  multiplier", -slope(1.0))

b, path = 0.0, []
for _ in range(6):
    b -= 0.2 * slope(b)
    path.append(round(float(b), 1))
print("step 0.2, no clipping:", path)
```

```text
no limit: b = 1.6429
grid:     b = 1.0
descent:  b = 1.0   converged after 2 steps
library:  b = [1.]
loss at the bound 3.0   multiplier 9.0
step 0.2, no clipping: [4.6, -3.7, 11.2, -15.6, 32.7, -54.2]
```

Without the limit the best value is (2 + 6 + 15) ÷ 14 = 23 ÷ 14 = 1.64. That is outside [0, 1], so expect the answer at the edge, **b = 1**.

1. to 3. Three different methods agree on 1. The descent needed one step to get there and one more to see that it had stopped moving. It reports **how** it ended. "Iteration limit" would have meant: do not trust this yet.
4. At b = 1 the slope of the loss is 14 − 23 = −9. The loss would still like to fall by 9 for each unit of b, and only the limit stops it. That **9** is the multiplier. A multiplier of 0 would mean that the limit does not matter.
5. Each step multiplies the distance to the optimum by 1 − 0.2 × 14 = **−1.8**. So the path jumps from side to side and grows: 4.6, −3.7, 11.2. With clipping you would see only 1, 0, 1, 0, which looks almost calm. Clipping can hide a step size that is too large.
