# Lab solution

```python
import numpy as np

rng = np.random.default_rng(2)
n = 60
F = rng.normal([0.005, 0.0033, 0.0042], [0.045, 0.03, 0.04], (n, 3))     # market, value, momentum
basket = F @ [0.5, 0.4, 0.5] + rng.normal(0.001, 0.029, n)

def fit(cols):
    X = np.column_stack([np.ones(n), F[:, cols]])
    b = np.linalg.lstsq(X, basket, rcond=None)[0]
    e = basket - X @ b
    cov = e @ e / (n - X.shape[1]) * np.linalg.inv(X.T @ X)
    return b, np.sqrt(np.diag(cov))

for name, cols in (("market only", [0]), ("all three", [0, 1, 2])):
    b, se = fit(cols)
    print(f"{name:12s} monthly alpha {100 * b[0]:.2f}% (SE {100 * se[0]:.2f}%)   yearly {1200 * b[0]:.1f}%"
          f"   95% range {1200 * (b[0] - 2 * se[0]):.1f}% to {1200 * (b[0] + 2 * se[0]):.1f}%   betas {b[1:].round(2)}")
print("average factor return per year in these 60 months:", (1200 * F.mean(0)).round(1))
```

```text
market only  monthly alpha 0.66% (SE 0.54%)   yearly 8.0%   95% range -5.0% to 21.0%   betas [0.47]
all three    monthly alpha 0.18% (SE 0.45%)   yearly 2.1%   95% range -8.8% to 13.0%   betas [0.5  0.45 0.56]
average factor return per year in these 60 months: [1.3 4.3 7. ]
```

2. and 3. Against the market alone the basket seems to earn 8.0% a year extra. After value and momentum are added, 2.1% is left. Six of the eight points were paid for exposures that anybody can buy.

Neither number is certain. The first range runs from −5% to +21%, the second from −9% to +13%, and both contain zero. The simulation has a true alpha of 1.2% a year. Sixty months are far too few to see it, with noise of 2.9% a month. To pin down 1.2% with this noise you would need about **190 years** of data.

4. The momentum beta is 0.56. There are two ways to read the return that comes with it.
   - **Behaviour:** investors react slowly to news, so winners keep rising for a while. The return should then fade when more people trade on it.
   - **Risk:** momentum loses heavily when a fallen market turns up sharply, and the return pays for that.

The regression cannot choose between them. It only says how much of the basket is momentum.
