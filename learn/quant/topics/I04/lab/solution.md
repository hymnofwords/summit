# Lab solution

```python
import random, math
rng = random.Random(4)
y = [0.0]
for _ in range(599):
    y.append(0.6 * y[-1] + rng.gauss(0, 1))

def ar_fit(h):
    a, b = h[:-1], h[1:]
    ma, mb = sum(a)/len(a), sum(b)/len(b)
    phi = sum((u-ma)*(v-mb) for u, v in zip(a, b)) / sum((u-ma)**2 for u in a)
    return mb + phi*(h[-1] - ma)

def smooth(h, a=0.3):
    level = h[0]
    for v in h[1:]:
        level = a*v + (1-a)*level
    return level

rules = {"naive": lambda h: h[-1], "mean": lambda h: sum(h)/len(h),
         "ar1": ar_fit, "smooth": smooth}
err = {k: math.sqrt(sum((y[t] - f(y[:t]))**2 for t in range(300, 600)) / 300)
       for k, f in rules.items()}

def tstat(seed, n=200):
    r = random.Random(seed); x = z = 0; X = []; Z = []
    for _ in range(n):
        x += r.gauss(0, 1); z += r.gauss(0, 1); X.append(x); Z.append(z)
    mx, mz = sum(X)/n, sum(Z)/n
    sxx = sum((v-mx)**2 for v in X)
    b = sum((u-mx)*(v-mz) for u, v in zip(X, Z)) / sxx
    sse = sum((v - mz - b*(u-mx))**2 for u, v in zip(X, Z))
    return b / math.sqrt(sse/(n-2)/sxx)

share = sum(abs(tstat(s)) > 2 for s in range(500)) / 500

# Step 3: Level vs first-difference variance and lag-1 autocorrelation (same sample convention)
def var_and_ac1(arr):
    m = sum(arr) / len(arr)
    v = sum((x - m) ** 2 for x in arr) / (len(arr) - 1)
    c1 = sum((arr[i] - m) * (arr[i - 1] - m) for i in range(1, len(arr))) / (len(arr) - 1)
    return v, c1 / v

dy = [y[i] - y[i - 1] for i in range(1, len(y))]
print("level (var, ac1):", var_and_ac1(y), "diff (var, ac1):", var_and_ac1(dy))
print(err, share)
```

AR(1) wins with out-of-sample RMSE near 1. Most of the unrelated random-walk pairs look "significant".

**Step 3 diagnostics (seed 4):** level variance `1.670`, lag-1 autocorrelation `+0.608`; first-difference variance `1.311`, lag-1 autocorrelation `−0.213`. Differencing a stationary AR(1) with `φ = 0.6` creates **over-differencing**, giving population lag-1 autocorrelation `(φ − 1) ÷ 2 = (0.6 − 1) ÷ 2 = −0.20` (and leaves residual structure the AR(1) model avoids). Check both residual autocorrelation and prediction interval coverage on the test window.
