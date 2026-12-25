# Lab solution

One simulated market proves little, so this version averages 100 of them.

```python
import numpy as np

def study(seed):
    rng = np.random.default_rng(seed)
    B = rng.normal(1, 0.5, (30, 2)) * 0.008
    data = lambda n: rng.normal(size=(n, 2)) @ B.T + rng.normal(0, 0.015, (n, 30))
    train, test = data(120), data(500)
    S = np.cov(train, rowvar=False)
    val, vec = np.linalg.eigh(S)
    top = (vec[:, -2:] * val[-2:]) @ vec[:, -2:].T
    matrices = {"sample": S, "shrunk": 0.5 * S + 0.5 * np.diag(np.diag(S)),
                "two components": top + np.diag(np.diag(S - top))}
    out = []
    for C in matrices.values():
        w = np.linalg.solve(C, np.ones(30))
        w /= w.sum()
        out.append((np.sqrt(w @ C @ w), (test @ w).std(ddof=1), np.abs(w).sum()))
    return list(matrices), np.array(out)

names, _ = study(0)
avg = np.mean([study(s)[1] for s in range(100)], axis=0)
for name, (said, got, gross) in zip(names, avg):
    print(f"{name:15s} predicted {100 * said:.2f}%   realised {100 * got:.2f}%   ratio {got / said:.2f}   gross {gross:.2f}")

M = np.array([[1, .9, .9], [.9, 1, 0], [.9, 0, 1]])
v, Q = np.linalg.eigh(M)
R = (Q * np.maximum(v, 1e-6)) @ Q.T
d = np.sqrt(np.diag(R))
R = R / np.outer(d, d)
print("smallest eigenvalue before", v.min().round(3), "  repaired matrix:\n", R.round(3))
```

```text
sample          predicted 0.64%   realised 0.84%   ratio 1.31   gross 2.14
shrunk          predicted 0.65%   realised 0.81%   ratio 1.26   gross 1.30
two components  predicted 0.69%   realised 0.76%   ratio 1.10   gross 1.82
smallest eigenvalue before -0.273   repaired matrix:
 [[1.    0.729 0.729]
 [0.729 1.    0.064]
 [0.729 0.064 1.   ]]
```

2. and 3. Volatility is per day.

| Matrix | Promise | Reality | Reality ÷ promise |
|---|---|---|---|
| sample | 0.64% | 0.84% | 1.31 |
| shrunk | 0.65% | 0.81% | 1.26 |
| two components | 0.69% | 0.76% | **1.10** |

All three promise too little. The weights were chosen to make **this** matrix look calm, so they lean on its lucky mistakes. The sample matrix has 465 different numbers estimated from 120 days, so it offers many such mistakes. The two-component matrix is simpler, promises more risk and delivers **less**. It has an advantage here: the data really were made from two drivers. On real data you would not know the number.

Look at the gross column too. The sample weights add up to 2.14 in size, so you would hold large longs against large shorts, and pay to trade them.

4. The smallest eigenvalue is −0.273, which means that some portfolio would have a negative variance. After the repair it is just above zero. The price: 0.9 became 0.73 and 0 became 0.06. **Every** entry moved. If you know one of the numbers for certain, fix the wrong one at its source instead.
