---
id: REF-06.006
title: "Fibonacci numbers and Cassini's identity"
level: L4
book: CM
pages: [303, 314]
---

`F_0 = 0`, `F_1 = 1`, `F_n = F_{n−1} + F_{n−2}`. Calculating fast: [[ALG-01.02]].

### Values

| `n` | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 20 | 50 | 90 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `F_n` | 0 | 1 | 1 | 2 | 3 | 5 | 8 | 13 | 21 | 34 | 55 | 6765 | 1.26·10^10 | 2.88·10^18 |

`F_92` is the last one that fits into `long long`.

### Identities

| Identity | Test with small numbers |
|---|---|
| `Σ_{i=1}^{n} F_i = F_{n+2} − 1` | `1+1+2+3 = 7 = 8 − 1` |
| `Σ F_i² = F_n·F_{n+1}` | `1+1+4+9 = 15 = 3·5` |
| `F_1 + F_3 + … + F_{2n−1} = F_{2n}` | `1+2+5 = 8` |
| **Cassini:** `F_{n+1}·F_{n−1} − F_n² = (−1)^n` | `8·3 − 5² = −1` (`n = 5`) |
| `F_{m+n} = F_m·F_{n+1} + F_{m−1}·F_n` | `F_7 = F_3·F_5 + F_2·F_4 = 10 + 3` |
| doubling: `F_{2n} = F_n·(2F_{n+1} − F_n)`, `F_{2n+1} = F_n² + F_{n+1}²` | `F_6 = 2·(6 − 2) = 8` |
| `gcd(F_m, F_n) = F_{gcd(m, n)}` | `gcd(8, 34) = 2 = F_3` (`m = 6, n = 9`) |
| Binet: `F_n = (φ^n − ψ^n)/√5` | nearest whole number to `φ^n/√5` |

`φ = 1.618…`, `ψ = −0.618…`.

*Cassini by a determinant.* `[[1, 1], [1, 0]]^n = [[F_{n+1}, F_n], [F_n, F_{n−1}]]`. The determinant of a power is the power of the determinant: `(−1)^n`.

**The vanishing square.** A square of side 8 is cut up and put together as a rectangle of 5 × 13: 64 becomes 65. The missing unit is Cassini's `±1`: along the diagonal, there is a very thin gap.

### Zeckendorf's theorem

Every positive whole number is, in exactly one way, a sum of Fibonacci numbers (from `F_2` on) of which **no two are neighbours**. It is found greedily: always take the largest that fits.

**Worked example.** 100: `89 + 8 + 3`. Rest 11 after 89, then 8, then 3 ✓. In "Fibonacci digits" (89, 55, 34, 21, 13, 8, 5, 3, 2, 1): `1000010100`.

*Why never neighbours.* If `F_k` was the largest that fitted, the rest is smaller than `F_{k+1} − F_k = F_{k−1}`.

Uses: the game "Fibonacci Nim" (take at most twice what the other took: lost exactly if the number is a Fibonacci number); digit DP for counting representations; codes without the pattern "11" before the end.

### Counting with Fibonacci numbers

- Words of 0 and 1 of length `n` without two neighbouring ones: `F_{n+2}`. For `n = 3`: 5 ✓ (000, 001, 010, 100, 101).
- Coverings of a strip `2 × n` with dominoes: `F_{n+1}`.
- Steps of 1 and 2 up to height `n`: `F_{n+1}`.

### Modulo `m`

The sequence repeats (**Pisano period** `π(m) ≤ 6m`): `π(10) = 60`, `π(2) = 3`, `π(5) = 20`. So `F_n mod m = F_{n mod π(m)} mod m`.

> [!watch] Index shifted
> Some statements begin with `F_1 = 1, F_2 = 2`. Write down the first four values and compare.
