---
id: REF-06.002
title: "Stirling numbers of both kinds"
level: L6
book: CM
pages: [270, 284]
---

Two triangles of numbers: one counts groupings, the other counts cycles. The lesson: [[CMB-05.06]].

### Second kind: groups

`S(n, k)`: divide `n` different things into `k` non-empty groups without names.

`S(n, k) = S(n−1, k−1) + k·S(n−1, k)`: the last thing alone, or in one of the `k` groups.

| `n` | k=1 | 2 | 3 | 4 | 5 | sum (Bell) |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 1 | | | | | 1 |
| 2 | 1 | 1 | | | | 2 |
| 3 | 1 | 3 | 1 | | | 5 |
| 4 | 1 | 7 | 6 | 1 | | 15 |
| 5 | 1 | 15 | 25 | 10 | 1 | 52 |

### First kind: cycles

`c(n, k)`: permutations of `n` things with `k` cycles.

`c(n, k) = c(n−1, k−1) + (n−1)·c(n−1, k)`: the last one as a cycle of its own, or behind one of the `n − 1` others.

| `n` | k=1 | 2 | 3 | 4 | 5 | sum (`n!`) |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 1 | | | | | 1 |
| 2 | 1 | 1 | | | | 2 |
| 3 | 2 | 3 | 1 | | | 6 |
| 4 | 6 | 11 | 6 | 1 | | 24 |
| 5 | 24 | 50 | 35 | 10 | 1 | 120 |

With signs: `s(n, k) = (−1)^{n−k}·c(n, k)`.

### Formulas

- `S(n, k) = (1/k!)·Σ_j (−1)^{k−j}·C(k, j)·j^n`: one row in `O(k log n)`, all by NTT.
- `S(n, 2) = 2^{n−1} − 1`, `S(n, n−1) = c(n, n−1) = C(n, 2)`.
- `c(n, 1) = (n − 1)!`, `c(n, 2) = (n − 1)!·H_{n−1}`.

### Changing between powers

With `x^{(k)} = x(x − 1)…(x − k + 1)` (falling power):

`x^n = Σ_k S(n, k)·x^{(k)}`, and `x^{(n)} = Σ_k s(n, k)·x^k`.

The first formula, counted: `x^n` maps from `n` things to `x` colours. Choose the groups of equal colour, then different colours for them.

### Worked example: a sum of powers

`Σ_{i=0}^{n} i³`. With `i³ = S(3,1)·i + S(3,2)·i(i−1) + S(3,3)·i(i−1)(i−2) = i + 3·i^{(2)} + i^{(3)}`. Falling powers can be summed at once: `Σ_{i ≤ n} i^{(k)} = (n + 1)^{(k+1)}/(k + 1)`.

For `n = 3`: `4·3/2 + 3·(4·3·2)/3 + (4·3·2·1)/4 = 6 + 24 + 6 = 36`. Directly: `1 + 8 + 27 = 36` ✓.

In general, `Σ i^k` for huge `n` and `k ≤ 5000` costs only `O(k²)` this way, without any division modulo `p` if one divides cleverly.

### In statements

- "Into exactly `k` non-empty, equal boxes": `S(n, k)`. Named boxes: `k!·S(n, k)`.
- "Permutation with `k` cycles", "`k` round tables", "`k` left-to-right maxima": `c(n, k)`.
- `Σ_k C(n, k)·k^m` for large `n`: replace `k^m` by falling powers: `Σ_j S(m, j)·n^{(j)}·2^{n−j}`.

> [!watch] The factor in the recurrence
> Second kind: times `k`. First kind: times `n − 1`. Mixing them up gives plausible, but wrong numbers from `n = 4` on.
