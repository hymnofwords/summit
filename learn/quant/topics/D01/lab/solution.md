# Lab solution

1. V falls: a higher rate means the future payment is discounted more.
2. u = 1 + r, V = 10,000 u^-7. dV/dr = -70,000 (1 + r)^-8. At 0.05: V = 7,106.81 and dV/dr = -47,378.75 cash per 1.00 of rate.
3. Multiply by 0.0001: about -4.74 cash per basis point.
4. and 5.

```python
def V(r): return 10000 / (1 + r) ** 7
exact = -70000 / 1.05 ** 8
for k in range(1, 17):
    h = 10.0 ** -k
    fwd = (V(0.05 + h) - V(0.05)) / h
    cen = (V(0.05 + h) - V(0.05 - h)) / (2 * h)
    print(h, abs(fwd - exact), abs(cen - exact))
```

The central error falls quickly as h shrinks, is smallest somewhere around 10^-5 to 10^-6, then grows again. The forward error is smallest around 10^-8 to 10^-10. Exact figures depend on rounding. Beyond the best step, the two values of V share almost all their digits, subtraction leaves mostly noise, and dividing by a tiny h magnifies it. When r + h is stored as r itself the estimate is 0.

6. Any corner or jump works, for example a fee of max(2, 0.001 x value): at value 2,000 the left slope is 0 and the right slope is 0.001.
7. For large rate moves (the curve bends), at corners or jumps in the rule, and after the starting point has moved.
