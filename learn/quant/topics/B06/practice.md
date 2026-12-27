# Practice · 8 problems

### Warm-up

**1.** Shape of `np.ones((3, 4)) * np.arange(4)`? And `* np.arange(3)`?

<details class="answer">
<summary>Solution</summary>

**(3, 4)**; error: 4 against 3 does not fit. `np.arange(3)[:, None]` works.

</details>

**2.** `a[1:3]` of an array: view or copy? `a[[1, 2]]`?

<details class="answer">
<summary>Solution</summary>

**View** (changes a); copy.

</details>

### Core

**3.** Simple returns of prices p without a loop? Equity curve?

<details class="answer">
<summary>Solution</summary>

`r = p[1:] / p[:-1] - 1`; `np.cumprod(1 + r)`.

</details>

**4.** Largest fall without a loop?

<details class="answer">
<summary>Solution</summary>

```python
def mdd(w):
    import numpy as np
    return (1 - w / np.maximum.accumulate(w)).max()
```

</details>

**5.** `np.std(x)` and `pandas.Series(x).std()` differ. Why?

<details class="answer">
<summary>Solution</summary>

Division by n against **n − 1** (`ddof`).

</details>

**6.** 500 × 500 covariance matrix from returns R (days × shares)?

<details class="answer">
<summary>Solution</summary>

`np.cov(R, rowvar=False)`.

</details>

**7.** `rng = np.random.default_rng(7)` at the beginning. Why not `np.random.seed`?

<details class="answer">
<summary>Solution</summary>

An own generator per part: other code does not change your numbers.

</details>

### Think further

**8.** 10⁶ days × 10³ paths as float64. Memory?

<details class="answer">
<summary>Solution</summary>

**8 GB**. Simulate in blocks, or keep only the running sums.

</details>
