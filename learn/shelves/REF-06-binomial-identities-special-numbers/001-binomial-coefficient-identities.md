---
id: REF-06.001
title: "Binomial coefficients: the identities"
level: L3
book: CM
pages: [166, 208]
---

`C(n, k)` is the number of ways to choose `k` out of `n` things. The lessons: [[CMB-01.06]] and [[CMB-04.05]]. This is the table to look things up.

### The ten most important

| Name | Identity | Idea |
|---|---|---|
| symmetry | `C(n, k) = C(n, n − k)` | choose those who stay at home |
| addition | `C(n, k) = C(n−1, k) + C(n−1, k−1)` | with or without the last one |
| absorption | `k·C(n, k) = n·C(n−1, k−1)` | a committee with a chair |
| row sum | `Σ_k C(n, k) = 2^n` | all subsets |
| alternating | `Σ_k (−1)^k·C(n, k) = 0` for `n ≥ 1` | as many even as odd ones |
| hockey stick | `Σ_{i=k}^{n} C(i, k) = C(n+1, k+1)` | by the largest element |
| parallel | `Σ_{i=0}^{m} C(n+i, i) = C(n+m+1, m)` | the same, reflected |
| Vandermonde | `Σ_i C(a, i)·C(b, k−i) = C(a+b, k)` | women and men |
| twice chosen | `C(n, m)·C(m, k) = C(n, k)·C(n−k, m−k)` | team and captain team |
| binomial theorem | `(x + y)^n = Σ C(n, k)·x^k·y^{n−k}` | multiply out |

### Consequences

- `Σ_k k·C(n, k) = n·2^{n−1}`, `Σ_k k²·C(n, k) = n(n + 1)·2^{n−2}`.
- `Σ_k C(n, k)² = C(2n, n)`.
- `Σ_{k even} C(n, k) = 2^{n−1}` for `n ≥ 1`.
- `Σ_{j=0}^{k} (−1)^j·C(n, j) = (−1)^k·C(n−1, k)`.
- `Σ_k C(n − k, k) = F_{n+1}`: the diagonals of the triangle give the Fibonacci numbers.

### Negative and general upper number

`C(r, k) = r(r − 1)…(r − k + 1)/k!` for any `r`. Then:

`C(−n, k) = (−1)^k·C(n + k − 1, k)`: "stars and bars" with a sign. And `1/(1 − x)^n = Σ C(n + k − 1, k)·x^k`.

`C(1/2, k)` appears in `√(1 + x)` and leads to the Catalan numbers.

### Worked example: a sum by absorption

`Σ_k k·C(5, k)·2^k`. Absorption: `k·C(5, k) = 5·C(4, k−1)`. So `5·Σ C(4, k−1)·2^k = 5·2·Σ C(4, j)·2^j = 10·3^4 = 810`.

Directly: `1·5·2 + 2·10·4 + 3·10·8 + 4·5·16 + 5·1·32 = 10 + 80 + 240 + 320 + 160 = 810` ✓.

### Inversion

If `g(n) = Σ_k C(n, k)·f(k)`, then `f(n) = Σ_k (−1)^{n−k}·C(n, k)·g(k)`. "At most" becomes "exactly". Example: `g(n) = k^n`-type counts of maps onto a subset give the surjections ([[CMB-02.04]]).

### Divisibility

- `p` divides `C(p, k)` for `0 < k < p`.
- **Lucas:** `C(n, k) mod p` is the product over the digits in base `p` ([[NT-05.02]]).
- `C(n, k)` is odd exactly if `(n & k) == k`.

> [!watch] Values outside
> `C(n, k) = 0` for `k < 0` and for `k > n ≥ 0`. Test this in the code before you use the table of factorials.
