# Lab solution

```python
import numpy as np

T, N = 240, 20
true_beta = np.linspace(0.5, 1.5, N)

def one(seed, betas, extra=0.0):
    rng = np.random.default_rng(seed)
    m = rng.normal(0.5, 4, T)
    r = m[:, None] * betas + rng.normal(0, 6, (T, N))
    r[:, 0] += extra                                          # hidden gain in one asset
    X = np.column_stack([np.ones(T), m])
    coef, *_ = np.linalg.lstsq(X, r, rcond=None)
    alpha, beta = coef
    e = r - X @ coef
    se = np.sqrt((e ** 2).sum(0) / (T - 2) * np.linalg.inv(X.T @ X)[0, 0])

    def second_pass(b):
        Z = np.column_stack([np.ones(N), b])
        lam = np.linalg.lstsq(Z, r.T, rcond=None)[0][1]       # one slope a month
        return lam.mean(), lam.std(ddof=1) / np.sqrt(T)

    return m.mean(), second_pass(betas), second_pass(beta), abs(alpha[0] / se[0]) > 1.96

m, exact, est, _ = one(0, true_beta)
print(f"one history: market {m:.3f}   lambda, estimated betas {est[0]:.3f} (SE {est[1]:.3f})")

runs = [one(s, true_beta) for s in range(200)]
print("200 histories: market %.3f   lambda, true betas %.3f   lambda, estimated betas %.3f" % (
    np.mean([r[0] for r in runs]), np.mean([r[1][0] for r in runs]), np.mean([r[2][0] for r in runs])))

print("alpha of 0.3 found in", sum(one(s, true_beta, 0.3)[3] for s in range(200)), "of 200 histories")
print("alpha of 0   'found' in", sum(r[3] for r in runs), "of 200 histories")

same = [one(s, np.full(N, 1.0))[2][0] for s in range(200)]
wide = [r[2][0] for r in runs]
print("spread of lambda: betas 0.5 to 1.5: %.2f   all betas 1: %.2f" % (np.std(wide), np.std(same)))
```

```text
one history: market 0.410   lambda, estimated betas 0.775 (SE 0.356)
200 histories: market 0.511   lambda, true betas 0.519   lambda, estimated betas 0.465
alpha of 0.3 found in 25 of 200 histories
alpha of 0   'found' in 15 of 200 histories
spread of lambda: betas 0.5 to 1.5: 0.40   all betas 1: 1.04
```

2. In this history the market earned 0.41% a month and the estimated price of risk is 0.78%, with a standard error of 0.36%. It is not far from the market average, given that error, and quite far from the 0.5% that was built in. One history of 20 years cannot do better.
3. Over 200 histories the slope with the **true** betas averages 0.52, like the market. With **estimated** betas it is 0.47. Errors in the betas spread them out more than they really are. The same difference in return is then divided by a larger difference in beta, and the slope comes out too flat.
4. The hidden 0.3% a month is found in **25 of 200** histories, about one in eight. The standard error of one alpha is about 6 ÷ √240 = 0.39%, larger than the 0.3% itself. Without any alpha the test still raises the alarm in 15 of 200. So one "significant" alpha says very little.
5. λ is a slope across assets, so the assets must **differ** in beta. With all true betas equal to 1, the spread of the estimates grows from 0.40 to 1.04. The regression still prints a number. It is made from the estimation errors in the betas.
