---
id: REF-06.005
title: "Bernoulli numbers and sums of powers"
level: L7
book: CM
pages: [296, 305]
---

`1^k + 2^k + … + n^k` is always a polynomial in `n` of degree `k + 1`. The Bernoulli numbers are its hidden coefficients. The lessons: [[CMB-07.07]] and [[RARE-07]].

### The numbers

`Σ_{j=0}^{m} C(m + 1, j)·B_j = 0` for `m ≥ 1`, `B_0 = 1`.

| `B_0` | `B_1` | `B_2` | `B_4` | `B_6` | `B_8` | `B_10` | `B_12` |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | −1/2 | 1/6 | −1/30 | 1/42 | −1/30 | 5/66 | −691/2730 |

All with an odd index from 3 on are 0. Generating function: `x/(e^x − 1) = Σ B_j·x^j/j!`.

*Calculating `B_2`:* `C(3,0)·1 + C(3,1)·(−1/2) + C(3,2)·B_2 = 0`: `1 − 3/2 + 3B_2 = 0`, so `B_2 = 1/6` ✓.

### The formula

`Σ_{i=0}^{n−1} i^k = (1/(k + 1))·Σ_{j=0}^{k} C(k + 1, j)·B_j·n^{k+1−j}`.

Watch the upper end: `n − 1`. For the sum up to `n`, add `n^k` (or use `B_1 = +1/2`).

### Worked example: `k = 2`

`(1/3)·(n³ + 3·(−1/2)·n² + 3·(1/6)·n) = n³/3 − n²/2 + n/6`.

For `n = 4`: `64/3 − 8 + 2/3 = 14`. Directly: `0 + 1 + 4 + 9 = 14` ✓.

### Known formulas (up to `n` inclusive)

| `k` | `Σ_{i=1}^{n} i^k` |
|---:|---|
| 1 | `n(n + 1)/2` |
| 2 | `n(n + 1)(2n + 1)/6` |
| 3 | `(n(n + 1)/2)²` |
| 4 | `n(n + 1)(2n + 1)(3n² + 3n − 1)/30` |
| 5 | `n²(n + 1)²(2n² + 2n − 1)/12` |

### Which way in a contest?

| Situation | Method | Cost |
|---|---|---|
| one `k` up to 10^6, `n` up to 10^18 | Lagrange interpolation at `0 … k + 1` | `O(k)` with a linear sieve |
| all `k` up to `K` for one `n` | generating function: `(e^{nx} − 1)/(e^x − 1)` | `O(K log K)` |
| small `K` | Bernoulli numbers by the recurrence | `O(K²)` |
| no division possible (any modulus) | Stirling numbers | `O(k²)` |

### Connections

- Euler's summation: the correction terms are `B_{2j}/(2j)!` ([[REF-04.003]]).
- `1 + 1/2^{2m} + 1/3^{2m} + … = |B_{2m}|·(2π)^{2m}/(2·(2m)!)`. For `m = 1`: `(1/6)·4π²/4 = π²/6` ✓.
- Denominators (von Staudt–Clausen): the product of all primes `p` with `p − 1` dividing `2m`. For `B_12`: `2·3·5·7·13 = 2730` ✓.

> [!watch] The sign of `B_1`
> Two conventions: −1/2 or +1/2. All others are the same. Test the formula with `n = 2`.
