# Lab solution

```python
import math

def discount(t, quotes, extrapolate=False):
    for (a, da), (b, db) in zip(quotes, quotes[1:]):
        if a <= t <= b:
            w = (t - a) / (b - a)
            return math.exp((1 - w) * math.log(da) + w * math.log(db))
    if not extrapolate:
        raise ValueError("outside the quoted range")
    (a, da), (b, db) = quotes[-2:]
    return db * (db / da) ** ((t - b) / (b - a))

def first_problem(quotes):
    d = [discount(1 + i / 100, quotes) for i in range(101)]
    return next((f"rises at t = {1 + i / 100}" for i in range(100) if d[i + 1] > d[i]), "clean")

good = [(1, 0.95), (2, 0.89)]
print("D(1.5) =", round(discount(1.5, good), 4), "  check:", first_problem(good), "  broken quote:", first_problem([(1, 0.95), (2, 0.96)]))
try:
    discount(3, good)
except ValueError as e:
    print("refused:", e, "  if allowed, D(3) =", round(discount(3, good, True), 4))

price = lambda y: 5 * math.exp(-y) + 105 * math.exp(-2 * y)

def solve_yield(p, tol=1e-12):
    lo, hi = -0.5, 1.0
    while hi - lo > tol:
        mid = (lo + hi) / 2
        lo, hi = (mid, hi) if price(mid) > p else (lo, mid)
    return (lo + hi) / 2

P = 5 * 0.95 + 105 * 0.89
y = solve_yield(P)
exact = -1 / (5 * math.exp(-y) + 210 * math.exp(-2 * y))
print(f"price {P:.2f}   yield {100 * y:.4f}%   dy/dP exact {exact:.6f}")
for tol in (1e-12, 1e-3):
    print(f"  bumped by 0.01, tolerance {tol:g}: {(solve_yield(P + 0.01, tol) - solve_yield(P - 0.01, tol)) / 0.02:.6f}")

new = solve_yield(P + 105 * 0.0001)
print(f"D(2) + 0.0001: dy/dP moves by {-1 / (5 * math.exp(-new) + 210 * math.exp(-2 * new)) - exact:.1e}")
day = lambda q: math.log(discount(1.5, q)) - math.log(discount(1.5 + 1 / 365, q))
before = 365 * day(good)
after = 365 * (math.log(discount(1.5, good)) - math.log(discount(1.5 + 1 / 365, good) - 0.0001))
print(f"one-day forward: {100 * before:.2f}% becomes {100 * after:.2f}%")
```

```text
D(1.5) = 0.9195   check: clean   broken quote: rises at t = 1.0
refused: outside the quoted range   if allowed, D(3) = 0.8338
price 98.20   yield 5.8095%   dy/dP exact -0.005217
  bumped by 0.01, tolerance 1e-12: -0.005217
  bumped by 0.01, tolerance 0.001: -0.036621
D(2) + 0.0001: dy/dP moves by 5.6e-07
one-day forward: 6.52% becomes 10.49%
```

1. D(1.5) is √(0.95 × 0.89) = **0.9195**, the middle in ln D. At 3 years the function refuses, and gives a number only if you ask for it. That number, 0.834, is an assumption and should carry a label.
2. The good curve falls all the way. With 0.96 at two years it rises: money in two years would cost more than money in one. That is a bad quote, or a negative rate.
3. The curve gives a price of 98.20 and a yield of 5.81%. The formula and the careful bump agree on **−0.005217**. (Lesson 5 has −0.00513, because it uses a yield of 5%.)
4. With a tolerance of 0.001 the bumped answer is −0.037, seven times too large. The true change in the yield is about 0.0001, so it is smaller than the error of the solver.
5. The same nudge of 0.0001 gives two very different reactions.

| Number | Before | After |
|---|---|---|
| dy/dP | −0.005217 | −0.005216 |
| one-day forward rate | 6.52% | **10.49%** |

The hedge ratio does not care. The one-day forward divides a tiny difference by one day, so it turns a rounding error into four percentage points. Do not build anything on it without a longer interval.
