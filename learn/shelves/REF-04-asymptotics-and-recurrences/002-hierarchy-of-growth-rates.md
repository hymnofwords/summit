---
id: REF-04.002
title: "Which function grows faster?"
level: L2
book: CLRS
pages: [85, 118]
---

A ladder of growth and quick ways to compare. For the use with limits: [[CPX-01]] and the table [[IDX-constraints]].

### The ladder

`1 ≺ log log n ≺ log n ≺ (log n)² ≺ √n ≺ n ≺ n log n ≺ n^1.5 ≺ n² ≺ n³ ≺ 2^n ≺ 3^n ≺ n! ≺ n^n ≺ 2^{2^n}`

`f ≺ g` means that `f/g` goes to 0. The three main rules:

- Every power of `log n` loses against every power of `n`, however small.
- Every power of `n` loses against every `c^n` with `c > 1`.
- `c^n` loses against `n!`, and `n!` against `n^n`.

### Numbers

| `n` | `log₂ n` | `√n` | `n log₂ n` | `n²` | `2^n` |
|---:|---:|---:|---:|---:|---:|
| 10 | 3.3 | 3.2 | 33 | 100 | 1024 |
| 100 | 6.6 | 10 | 664 | 10^4 | 1.3·10^30 |
| 10^4 | 13.3 | 100 | 1.3·10^5 | 10^8 | |
| 10^6 | 19.9 | 1000 | 2·10^7 | 10^12 | |

### Ways to compare

1. **Divide.** `n^{1.5}/(n log n) = √n/log n → ∞`.
2. **Take logarithms.** If `ln f − ln g → ∞`, then `f` is larger. A mere quotient of the logarithms going to 1 says **nothing**: `ln(n²)` and `ln(n³)` differ only by a factor.
3. **Substitute** `n = 2^k`: `log n` becomes `k`, `√n` becomes `2^{k/2}`.

### Worked example

Order these: `n^{log log n}`, `(log n)^{log n}`, `2^{√n}`, `n^{10}`.

The logarithms, with `L = log n`: `L·log L`; `L·log L`; `√n`; `10·L`. The first two are **equal**: `(log n)^{log n} = n^{log log n}`. Compared with `10·L`, `L·log L` is larger. And `√n` is larger than every power of `L`. So: `n^{10} ≺ n^{log log n} = (log n)^{log n} ≺ 2^{√n}`.

### Useful sizes

- `n! ≈ √(2πn)·(n/e)^n` (Stirling). `10! = 3,628,800`, the formula gives 3,598,696.
- `log₂(n!) ≈ n·log₂ n − 1.44n`: the lower limit for sorting by comparisons.
- `C(2n, n) ≈ 4^n/√(πn)`. For `n = 10`: 184,756, the formula gives 187,079.
- `H_n ≈ ln n + 0.577`: for `n = 10^6`, 14.39.
- `log*  n`, the number of logarithms needed to reach 1, is at most 5 for everything that fits into a computer. The inverse Ackermann function of the DSU is at most 4.

### Where theory and practice part

For `n ≤ 10^6`, `log₂ n` is at most 20. A factor of 20 in the constant cancels it out. `√n` for `n = 10^5` is 316, and `log² n` is 276: practically equal. So for close neighbours on the ladder, the constant decides ([[LNG-20]]).

> [!watch] `log(n!)` is not much smaller than `n log n`
> It is `Θ(n log n)`: half of the factors are at least `n/2`, so `n! ≥ (n/2)^{n/2}`.
