# Lab solution

1. With `a = 0` and `k = (1, 1, 1, 1)`: schedule **`(25, 25, 25, 25)`**, cost **`2,500.0`**.
2. With `a = 0.5` and `k = (1, 1, 1, 1)`: whole-lot DP returns **`(51, 26, 14, 9)`**, cost **`5,059.5`**.
3. Three distinct schedules for `Q = 100, k = (1, 1, 1, 1), a = 0.5`:
   - Continuous-time Almgren–Chriss: **`51.23, 25.81, 13.85, 9.10`**
   - Discrete real-valued optimal: **`50.59, 25.88, 14.12, 9.41`**
   - Discrete whole-lot optimal: **`51, 26, 14, 9`** (cost **`5,059.5`**)
4. With `k = (1, 1, 3, 1)`:
   - Holding risk **`a = 0.5`** fixed: whole-lot optimum **`(52, 29, 6, 13)`**, cost **`5,239.0`**.
   - Resetting risk **`a = 0`**: whole-lot optimum **`(30, 30, 10, 30)`**, cost **`3,000.0`**.
   Less is sold in period 3 and more elsewhere because of liquidity (impact cost `k = 3`), while `a = 0.5` also front-loads earlier periods.

```python
def plan(X, ks, a):
    V = [(0.0, ()) if x == 0 else (float("inf"), ()) for x in range(X + 1)]
    for k in reversed(ks):
        V = [min((k * q * q + a * (x - q) ** 2 + V[x - q][0], (q,) + V[x - q][1])
                 for q in range(x + 1)) for x in range(X + 1)]
    return V[X]
```
