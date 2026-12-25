# Lab solution

```python
import math

def solve(Q, T, eta=1.0, phi=0.0, alpha=100.0, cap=None):
    V = [alpha * q * q for q in range(Q + 1)]
    policy = []
    for t in reversed(range(T)):
        new, best = [], []
        for q in range(Q + 1):
            top = q if cap is None else min(q, cap)
            value, v = min((eta * v * v + phi * (q - v) ** 2 + V[q - v], v) for v in range(top + 1))
            new.append(value); best.append(v)
        V = new
        policy.insert(0, best)
    q, path = Q, []
    for t in range(T):
        path.append(policy[t][q])
        q -= policy[t][q]
    return path, q, V[Q]

print("one period, 400 units:", solve(400, 1), "  forced to finish:", 400 ** 2)
print("4 units, no risk:", solve(4, 2)[0], "  with risk:", solve(4, 2, phi=1)[0])

# 400 units, total time 2, kappa 1: more periods, same clock
print("periods   whole units against exact steps   exact steps against formula")
for T in (4, 10, 20, 40):
    dt = 2 / T
    path, left, _ = solve(400, T, eta=1 / dt, phi=dt, alpha=1e6)
    k = math.acosh(1 + dt * dt / 2)                       # exact answer for this step size, any fraction allowed
    held, rounding, stepping = 400, 0.0, 0.0
    for j, v in enumerate(path, 1):
        held -= v
        exact = 400 * math.sinh(k * (T - j)) / math.sinh(k * T)
        formula = 400 * math.sinh(2 - j * dt) / math.sinh(2)
        rounding = max(rounding, abs(held - exact))
        stepping = max(stepping, abs(exact - formula))
    print(f"{T:7d}   {rounding:31.2f}   {stepping:27.2f}")

path, left, _ = solve(400, 10, eta=5, phi=0.2, alpha=1e6)
print("no cap: ", path, "left", left)
path, left, _ = solve(400, 10, eta=5, phi=0.2, alpha=1e6, cap=50)
print("cap 50: ", path, "left", left)
```

```text
one period, 400 units: ([396], 4, 158416.0)   forced to finish: 160000
4 units, no risk: [2, 2]   with risk: [3, 1]
periods   whole units against exact steps   exact steps against formula
      4                              0.39                          1.00
     10                              0.86                          0.18
     20                              1.65                          0.04
     40                              1.05                          0.01
no cap:  [75, 62, 52, 44, 37, 32, 28, 25, 23, 22] left 0
cap 50:  [50, 50, 50, 50, 44, 38, 33, 30, 28, 27] left 0
```

1. With a finite penalty of 100 per unit² the best plan keeps **4 units** and sells 396. Selling the last unit costs about 2 × 396, keeping one costs about 2 × 100 × 4, so the two balance. The total is 158,416, against 160,000 if you must finish. A penalty is a price, not a ban. Raise α if "must finish" is what you mean.
2. The two small cases come out as 2, 2 and 3, 1. Holding costs something, so you sell more early.
3. Two different things separate the program from the formula, and the table keeps them apart.
   - **Time steps:** the formula allows trading at every moment. With 4 periods it is off by 1.00 units, with 40 periods by 0.01. Finer steps cure this.
   - **Whole units:** the program cannot sell 7.3 units. This leaves a gap of about 0.4 to 1.7 units that does **not** shrink with finer steps.

   For the comparison to be fair the cost per period must be η ÷ Δt and the risk charge φ × Δt. Without that, 40 periods and 4 periods describe two different problems.

4. With a cap of 50 the plan sells 50 four times and then **more** than before: 44 against 37, and so on. The formula fails from the very first period, where it wanted to sell 75. You also cannot just cut its numbers at 50, because the units you did not sell must go somewhere later.
