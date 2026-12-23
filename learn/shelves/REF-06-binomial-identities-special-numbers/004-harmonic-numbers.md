---
id: REF-06.004
title: "Harmonic numbers"
level: L3
book: CM
pages: [276, 284]
---

`H_n = 1 + 1/2 + 1/3 + … + 1/n`. They appear whenever something is repeated with chances that become smaller and smaller, or when one goes through all multiples.

### Values

| `n` | 1 | 2 | 3 | 4 | 5 | 10 | 100 | 10^6 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `H_n` | 1 | 1.5 | 1.833 | 2.083 | 2.283 | 2.929 | 5.187 | 14.393 |

`H_n ≈ ln n + 0.57722 + 1/(2n) − 1/(12n²)`.

*Why it grows without limit.* `1/3 + 1/4 > 1/2`, `1/5 + … + 1/8 > 1/2`, and so on: each block up to the next power of two adds more than one half. So `H_{2^k} ≥ 1 + k/2`. But for `H_n > 20`, one needs more than 270 million terms.

### Where they appear

| Problem | Answer |
|---|---|
| all multiples of all `i ≤ n` | `n·H_n` steps |
| coupon collector: all `n` kinds | `n·H_n` packets on average |
| records in a random row | `H_n` on average |
| cycles of a random permutation | `H_n` on average |
| comparisons in quicksort | about `2n·H_n` |
| height of a random tree with parents chosen among the earlier ones | average depth `H_{n−1}` for the last vertex |

### Worked example: records

In a random permutation of `n` numbers, the number at place `i` is a **record** (larger than all before it) with the probability `1/i`: each of the first `i` is the largest equally often. By adding: `H_n`. For `n = 3`: `1 + 1/2 + 1/3 = 11/6`. Counting: 123 has 3, 132 has 2, 213 has 2, 231 has 2, 312 has 1, 321 has 1: `11/6` ✓.

### Sums with harmonic numbers

- `Σ_{k=1}^{n} H_k = (n + 1)·H_n − n`. For `n = 3`: `1 + 1.5 + 1.833 = 4.333`; `4·1.8333 − 3 = 4.333` ✓.
- `Σ_{k=1}^{n} k·H_k = n(n + 1)/2·H_n − n(n − 1)/4`.
- `Σ_{k=1}^{n} (−1)^{k+1}·C(n, k)/k = H_n`.

The first formula by exchanging the order: `1/j` appears in `H_j, …, H_n`, so `n + 1 − j` times. `Σ (n + 1 − j)/j = (n + 1)·H_n − n` ✓.

### Relatives

- `H_n^{(2)} = Σ 1/k²` stays below `π²/6 ≈ 1.6449`.
- Only over primes: `Σ_{p ≤ n} 1/p ≈ ln ln n + 0.2615`.
- `H_n` is a whole number only for `n = 1`: for `n ≥ 2`, exactly one term has the highest power of two in its denominator.

### The overhanging books

`n` equal books of length 2 can be stacked at a table's edge so that the uppermost one juts out by `H_n`. With 4 books, that is `2.083 > 2`: the uppermost lies completely beyond the edge.

> [!watch] Modulo `p`
> `H_n mod p` needs inverses, and `n < p`. For `n ≥ p`, there is a term `1/p`: undefined.
