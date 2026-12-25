# Lab solution

```python
import numpy as np

mu, S, k = np.array([0.02, 0.04]), np.diag([0.04, 0.16]), 2.0
f = lambda w: mu @ w - 0.5 * k * w @ S @ w
gradient = lambda w: mu - k * S @ w
hessian = -k * S

rng = np.random.default_rng(0)
h = 1e-5
for w in (np.array([0.3, 0.1]), np.array([0.25, 0.4])):       # second point: first component is zero
    worst = 0
    for _ in range(20):
        u = rng.normal(size=2)
        u /= np.linalg.norm(u)
        slope = (f(w + h * u) - f(w - h * u)) / (2 * h)
        worst = max(worst, abs(slope - gradient(w) @ u))
    print("at", w, " gradient", gradient(w).round(4), f"  largest error {worst:.0e}")

best = np.linalg.solve(k * S, mu)
print("best w", best, "  value", round(f(best), 5), "  Hessian eigenvalues", np.linalg.eigvalsh(hessian))

g = lambda x, y: x * y
for name, (a, b) in {"along x": (1, 0), "along y": (0, 1), "diagonal": (1, 1), "other diagonal": (1, -1)}.items():
    print(f"xy {name}: {g(0.1 * a, 0.1 * b):+.3f} and {g(-0.1 * a, -0.1 * b):+.3f}")
```

```text
at [0.3 0.1]  gradient [-0.004  0.008]   largest error 1e-13
at [0.25 0.4 ]  gradient [ 0.    -0.088]   largest error 3e-13
best w [0.25  0.125]   value 0.005   Hessian eigenvalues [-0.32 -0.08]
xy along x: +0.000 and +0.000
xy along y: +0.000 and +0.000
xy diagonal: +0.010 and +0.010
xy other diagonal: -0.010 and -0.010
```

1. The gradient is μ − kΣw, and the Hessian is −kΣ, the same everywhere.
2. In 20 random directions the gradient and the measured slope agree to about 13 decimals.
3. At (0.25, 0.4) the first component of the gradient is **exactly 0**. A relative error would divide by zero, or by something close to it, and report a huge failure where nothing is wrong. Use the absolute error there.
4. Setting the gradient to zero gives w = (0.02 ÷ 0.08, 0.04 ÷ 0.32) = **(0.25, 0.125)**. Both eigenvalues of the Hessian are negative, −0.08 and −0.32, so the function falls in every direction and this is the maximum.
5. For xy at (0, 0), walking along x or along y changes nothing. Along one diagonal the function goes up, along the other it goes down. That is a **saddle**. A test on the axes alone would call the point flat, or even a maximum. The eigenvalues, +1 and −1, show it at once.
