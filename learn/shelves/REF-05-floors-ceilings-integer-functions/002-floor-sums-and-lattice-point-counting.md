---
id: REF-05.002
title: "Sums of floors and lattice points"
level: L6
book: CM
pages: [99, 114]
---

`Σ ⌊(a·i + b)/m⌋` counts whole points below a line. With a trick that resembles Euclid's algorithm, it takes `O(log)` steps, even for `n = 10^9`. The lesson with code: [[NT-06.06]].

### The picture

For each `i` from 0 to `n − 1`, `⌊(a·i + b)/m⌋` is the number of whole `y` with `1 ≤ y ≤ (a·i + b)/m`. So the sum `F(n, m, a, b)` counts the lattice points between the x-axis and the line, without the axis.

### The rules

1. **Remove whole parts.** If `a ≥ m`: `F(n, m, a, b) = ⌊a/m⌋·n(n − 1)/2 + F(n, m, a mod m, b)`. If `b ≥ m`: `⌊b/m⌋·n` in addition.
2. **Change the axes.** For `a, b < m`, let `t = a·n + b`. If `t < m`, the sum is 0. Otherwise count by rows in place of columns: `F(n, m, a, b) = F(⌊t/m⌋, a, m, t mod m)`.

Slope `a/m` becomes `m/a`: as in Euclid's algorithm. That is why there are only `O(log m)` rounds.

### Worked example

`F(5, 7, 3, 2) = Σ_{i=0}^{4} ⌊(3i + 2)/7⌋`. Directly: 2/7, 5/7, 8/7, 11/7, 14/7 give 0 + 0 + 1 + 1 + 2 = 4.

By the rules: `t = 3·5 + 2 = 17`, `⌊17/7⌋ = 2`, `17 mod 7 = 3`. So `F(2, 3, 7, 3)`.

- `7 ≥ 3`: `⌊7/3⌋·2·1/2 = 2`. Left: `a = 1`.
- `3 ≥ 3`: `⌊3/3⌋·2 = 2`. Left: `b = 0`.
- `F(2, 3, 1, 0)`: `t = 2 < 3`: 0.

Together 4 ✓.

### Special cases that are worth knowing

- `gcd(m, n) = 1`: `Σ_{k=1}^{m−1} ⌊k·n/m⌋ = (m − 1)(n − 1)/2`. The points below the diagonal of a rectangle, half of all inner ones. For `m = 5, n = 7`: `1 + 2 + 4 + 5 = 12 = 4·6/2` ✓.
- In general: `(m − 1)(n − 1)/2 + (gcd(m, n) − 1)/2`.
- So the sum is symmetric in `m` and `n`: **reciprocity**.
- `Σ_{k=1}^{n} ⌊n/k⌋` is something different: points below a hyperbola, `O(√n)` by blocks ([[NT-04.07]]).

### What can be reduced to it

- How many `i < n` have `(a·i + b) mod m ≤ r`? `Σ (⌊(a·i + b + m)/m⌋ − ⌊(a·i + b + m − r − 1)/m⌋)`.
- `Σ (a·i + b) mod m = Σ (a·i + b) − m·F`.
- Whole points in a triangle or below a line `a·x + b·y ≤ c`.
- The first `i` with `(a·i) mod m` in `[l, r]`: a related method with the same exchange of axes.

> [!watch] Negative values
> For negative `a` or `b`, first make them non-negative: replace `a` by `a mod m` and correct by the whole parts, rounded down. `atcoder::floor_sum` does this by itself in newer versions.

> [!watch] Overflow
> `n(n − 1)/2·⌊a/m⌋` can exceed 64 bits for `n, a = 10^9`. Read the limits.
