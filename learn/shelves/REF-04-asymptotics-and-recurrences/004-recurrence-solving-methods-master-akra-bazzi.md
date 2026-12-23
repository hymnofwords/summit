---
id: REF-04.004
title: "Solving recurrences: an overview"
level: L4
book: MCS
pages: [1003, 1029]
---

Which method for which form? The lessons with proofs: [[CPX-02.05]] and [[CPX-02.06]]; fast calculation: [[ALG-01.02]] and [[ALG-05]].

### Choosing

| Form | Method |
|---|---|
| `T(n) = a·T(n/b) + f(n)` | master theorem |
| `T(n) = Σ a_i·T(n/b_i) + f(n)` | Akra–Bazzi |
| `T(n) = T(n − 1) + f(n)` | sum: `T(0) + Σ f(k)` |
| `T(n) = c_n·T(n − 1) + f(n)` | divide by `c_1·…·c_n`, then a sum |
| `t(n) = c_1·t(n−1) + … + c_k·t(n−k)` | characteristic equation |
| `T(n) = T(√n) + …` | substitute `n = 2^k` |
| `T(n) = n + (2/n)·Σ T(k)` | write it for `n` and `n − 1`, subtract |
| `T(n) = min(…)` | guess and prove by induction |

### Master theorem

Let `p = log_b a`. Compare `f(n)` with `n^p`, the work at the leaves.

| `f(n)` | `T(n)` | Example |
|---|---|---|
| smaller: `O(n^{p−ε})` | `Θ(n^p)` | `8T(n/2) + n²`: `n³` |
| equal: `Θ(n^p·log^k n)` | `Θ(n^p·log^{k+1} n)` | `2T(n/2) + n`: `n log n` |
| larger: `Ω(n^{p+ε})`, and regular | `Θ(f(n))` | `2T(n/2) + n²`: `n²` |

### Akra–Bazzi

Find `p` with `Σ a_i·b_i^{−p} = 1`. Then `T(n) = Θ(n^p·(1 + ∫_1^n f(u)/u^{p+1} du))`.

**Example.** `T(n) = T(n/2) + T(n/4) + n`. `2^{−p} + 4^{−p} = 1`. With `x = 2^{−p}`: `x + x² = 1`, `x ≈ 0.618`, `p ≈ 0.694`. The integral over `u/u^{1.694}` is `Θ(n^{0.306})`. Together `Θ(n)`.

Quick test for linear work: if the parts together are smaller than `n` (here `3/4`), the result is `Θ(n)`. If they are exactly `n`, it is `Θ(n log n)`.

### Characteristic equation

`t(n) = 5t(n − 1) − 6t(n − 2)`, `t(0) = 0`, `t(1) = 1`.

1. Try `r^n`: `r² − 5r + 6 = 0`, so `r = 2` or `3`.
2. General form: `A·2^n + B·3^n`.
3. Initial values: `A + B = 0`, `2A + 3B = 1`: `B = 1`, `A = −1`.
4. `t(n) = 3^n − 2^n`. Test: `t(2) = 5`; from the recurrence `5·1 − 6·0 = 5` ✓.

A double root `r` gives `(A + B·n)·r^n`. With an addition `+ c`: look for a constant solution, or, if 1 is a root, for `c'·n`.

### The factor method

`T(n) = 2T(n − 1) + 1`, `T(0) = 0`. Divide by `2^n`: `T(n)/2^n = T(n − 1)/2^{n−1} + 1/2^n`. So `T(n)/2^n = Σ 2^{−k} = 1 − 2^{−n}`, and `T(n) = 2^n − 1` (the towers of Hanoi).

### Subtracting, for quicksort

`n·T(n) = n² + 2·Σ_{k<n} T(k)`. Minus the same line for `n − 1`: `n·T(n) = (n + 1)·T(n − 1) + 2n − 1`. Divide by `n(n + 1)`: a sum of about `2/(n + 1)`. So `T(n) ≈ 2n·ln n`.

> [!watch] `T(n) = 2T(n/2) + n/log n`
> Falls between the cases of the master theorem. The levels give `n·Σ 1/k = Θ(n·log log n)`.
