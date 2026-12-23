---
id: REF-08.004
title: "Sequences and recurrences"
level: L5
book: ENG
pages: [219, 234]
---

How olympiad problems deal with sequences: find closed forms, limits, periods and invariants. Methods for calculating: [[REF-04.004]] and [[ALG-01]].

### Telescoping

Write each term as a difference: `Σ (b_{k+1} − b_k) = b_{n+1} − b_1`.

- `1/(k(k+1)) = 1/k − 1/(k+1)`: `Σ_{k=1}^{n} = n/(n+1)`.
- `k·k! = (k+1)! − k!`: `Σ = (n+1)! − 1`.
- `1/(√k + √(k+1)) = √(k+1) − √k`: `Σ_{k=1}^{99} = 9`.
- For products: `Π (1 − 1/k²) = Π ((k−1)/k)·((k+1)/k) = (n+1)/(2n)`.

In programs, this is the difference array the other way round.

### Linear recurrences

`a_{n+1} = 2a_n + 3`, `a_0 = 1`. **Fixed point:** `x = 2x + 3`, `x = −3`. `b_n = a_n + 3` fulfils `b_{n+1} = 2b_n`. So `a_n = 4·2^n − 3`: 1, 5, 13, 29 ✓.

### Fractions

`x_{n+1} = (a·x_n + b)/(c·x_n + d)` is a 2 × 2 matrix. `n` steps are its `n`-th power. *Example:* `x_{n+1} = 1/(1 + x_n)`, `x_0 = 1`: 1, 1/2, 2/3, 3/5, 5/8: quotients of Fibonacci numbers.

### Changing the variable

- `a_{n+1} = a_n²·c`: logarithm, or `b = c·a`: `b_{n+1} = b_n²`, `b_n = b_0^{2^n}`.
- `x_{n+1} = 2x_n² − 1`: `x_n = cos(2^n·t)`.
- `a_{n+1} = a_n + 1/a_n`: square: `a_{n+1}² = a_n² + 2 + 1/a_n²`, so `a_n ≈ √(2n)`. For `a_1 = 1`, `a_100` lies between `√199 ≈ 14.1` and 15 ✓ (14.28).

The last one is typical: **no** formula, but tight limits.

### Convergence

Rising and bounded above: it has a limit. `x_{n+1} = √(2 + x_n)`, `x_0 = 0`: rising, always below 2. The limit fulfils `x = √(2 + x)`: `x = 2`.

**First show that a limit exists.** Otherwise `x_{n+1} = 2x_n + 3` would have the "limit" −3.

### Whole-number sequences

- **Periodic modulo `m`:** if the next term depends only on the last `k`, there are only `m^k` states: a cycle appears at some time. If the recurrence can also be calculated backwards, the sequence is periodic from the beginning.
- **An invariant that involves neighbours:** for `a_{n+1} = 3a_n − a_{n−1}` with 1, 1, 2, 5, 13: `a_{n+1}·a_{n−1} − a_n² = 1` always: `2·1 − 1 = 1`, `5·1 − 4 = 1`, `13·2 − 25 = 1` ✓. From that, one can see that `a_{n+1} = (a_n² + 1)/a_{n−1}` is always whole, which is surprising at first.

### Worked example

"`a_1 = 2`, `a_{n+1} = a_n² − a_n + 1`. Show `Σ 1/a_k < 1`." The values: 2, 3, 7, 43. `a_{n+1} − 1 = a_n(a_n − 1)`, so `1/(a_{n+1} − 1) = 1/(a_n − 1) − 1/a_n`. Telescoping: `Σ_{k=1}^{n} 1/a_k = 1 − 1/(a_{n+1} − 1) < 1`. For `n = 3`: `1/2 + 1/3 + 1/7 = 41/42 = 1 − 1/42` ✓.

> [!watch] The pattern after five terms
> 1, 2, 4, 8, 16 continues with 31 when counting the regions of a circle with `n` points: `C(n,4) + C(n,2) + 1`.
