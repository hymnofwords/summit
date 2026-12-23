---
id: REF-05.003
title: "\"mod\" as an operation"
level: L3
book: CM
pages: [94, 99]
---

In number theory, `a ≡ b (mod m)` is a statement. Here, `x mod m` is an **operation** with a result: what is left after taking away whole multiples.

### Definition

`x mod y = x − y·⌊x/y⌋` for `y ≠ 0`. It works for negative and even for real numbers.

| `x` | `y` | `x mod y` | C++ `x % y` |
|---:|---:|---:|---:|
| 17 | 5 | 2 | 2 |
| −17 | 5 | 3 | −2 |
| 17 | −5 | −3 | 2 |
| −17 | −5 | −2 | −2 |

With `⌊⌋`, the result has the sign of `y`. C++ cuts towards 0, so there it has the sign of `x`. For a positive `m`: `((x % m) + m) % m` ([[LNG-05.02]]).

For real numbers: `7.3 mod 1 = 0.3`, the part after the point. Angles: `370 mod 360 = 10`.

### Rules

- **Distributive:** `c·(x mod y) = (c·x) mod (c·y)`. For example, `3·(17 mod 5) = 6 = 51 mod 15` ✓.
- `(x + y) mod m = ((x mod m) + (y mod m)) mod m`, the same for `−` and `·`.
- `(x mod (a·m)) mod m = x mod m`: a finer remainder contains the coarser one. The other way round is wrong.
- `x mod m < x/2`, if `1 ≤ m ≤ x`: each remainder at least halves the number. That is why Euclid's algorithm takes only `O(log)` steps, and why a number can only be changed `log` times by real reductions in the segment tree with "modulo on a range" ([[DS-09]]).

*Why.* If `m ≤ x/2`, the remainder is `< m ≤ x/2`. If `m > x/2`, `m` fits exactly once, and `x − m < x/2`.

### Worked example: dividing evenly

17 names are to be placed in 5 columns, column by column, as evenly as possible. `17 = 5·3 + 2`: the first `17 mod 5 = 2` columns get 4 names, the others 3. The column `k` (from 0) gets `⌈(17 − k)/5⌉`: 4, 4, 3, 3, 3. Sum 17 ✓.

The start of column `k`: `k·3 + min(k, 2)`: 0, 4, 8, 11, 14.

This formula is used whenever `n` elements are divided into `k` blocks: `l = k·q + min(k, r)`.

### Mixed bases

Digits are remainders: `x mod 10` is the last digit, `⌊x/10⌋` the rest. With changing bases: seconds, minutes, hours: `x mod 60`, `⌊x/60⌋ mod 60`, `⌊x/3600⌋`. Factorial base: divide by 2, 3, 4, …, for numbering permutations ([[CMB-03.01]]).

> [!watch] `x mod 0`
> Knuth defines `x mod 0 = x`, so that the distributive law holds everywhere. In C++, it crashes.

> [!watch] Halves and quotients
> `(a/b) mod m` is not `(a mod m)/(b mod m)`. Dividing needs an inverse ([[NT-03]]).
