---
id: REF-06.003
title: "Eulerian numbers"
level: L7
book: CM
pages: [280, 290]
---

`E(n, k)` counts the permutations of 1 … n with exactly `k` **ascents**: places where the next number is larger. The lesson: [[CMB-07.07]].

### Table

`E(n, k) = (k + 1)·E(n−1, k) + (n − k)·E(n−1, k−1)`

| `n` | k=0 | 1 | 2 | 3 | 4 | sum |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 1 | | | | | 1 |
| 2 | 1 | 1 | | | | 2 |
| 3 | 1 | 4 | 1 | | | 6 |
| 4 | 1 | 11 | 11 | 1 | | 24 |
| 5 | 1 | 26 | 66 | 26 | 1 | 120 |

*Why.* Insert `n` into a permutation of `n − 1` elements. In front, or into an ascent: the number of ascents stays (that makes `k + 1` places). Into a descent or at the end: one more ascent (`n − k` places, if there were `k − 1` before).

### Properties

- Symmetric: `E(n, k) = E(n, n − 1 − k)` (read the permutation backwards).
- Row sum `n!`.
- `E(n, 1) = 2^n − n − 1`.
- `E(n, k) = Σ_{j=0}^{k} (−1)^j·C(n + 1, j)·(k + 1 − j)^n`.

### Worked example

`E(3, 1) = 4`: the permutations 132, 213, 231, 312. By the recurrence: `2·E(2, 1) + 2·E(2, 0) = 2 + 2 = 4` ✓. By the sum: `2^3 − 4·1^3 = 4` ✓.

### Worpitzky's identity

`x^n = Σ_k E(n, k)·C(x + k, n)`.

Test for `n = 2`, `x = 3`: `C(3, 2) + C(4, 2) = 3 + 6 = 9` ✓.

So `Σ_{i=1}^{m} i^n = Σ_k E(n, k)·C(m + 1 + k, n + 1)`: another way to sums of powers.

### Where they appear

- **Descents, runs:** the number of rising runs is descents plus 1.
- **Excedances:** places with `p_i > i` have the same distribution as ascents.
- **Sum of `n` random numbers from [0, 1):** the probability that the whole part is `k` is `E(n, k)/n!`. For `n = 2`: 1/2 each. For `n = 3`: 1/6, 4/6, 1/6.
- `Σ_{i ≥ 0} i^n·x^i = x·(Σ_k E(n, k)·x^k)/(1 − x)^{n+1}`. For `n = 1`: `x/(1 − x)²`.

### Second order

`⟨⟨n, k⟩⟩` counts arrangements of 1, 1, 2, 2, …, n, n, in which between two equal numbers only larger ones stand. Rows: 1; 1, 2; 1, 8, 6. The row sums are `1·3·5·…`. They appear in formulas for `S(n + k, n)` as a polynomial in `n`.

> [!watch] Two ways of counting
> Some books number by the **runs** (`k` from 1 to `n`). Then `E(4, 2) = 11` means one ascent. Check with the first row in which the values differ.
