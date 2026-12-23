---
id: REF-05.001
title: "Floors and ceilings: the identities"
level: L2
book: CM
pages: [80, 98]
---

`⌊x⌋` is the largest whole number that is at most `x`, and `⌈x⌉` the smallest that is at least `x`. All formulas here are for real `x` and whole `n`, `m > 0`.

### The key sentence

`⌊x⌋ = n` exactly if `n ≤ x < n + 1`. Nearly every proof only uses this.

Four translations, worth learning:

| Statement | Same as |
|---|---|
| `n ≤ ⌊x⌋` | `n ≤ x` |
| `⌊x⌋ < n` | `x < n` |
| `⌈x⌉ ≤ n` | `x ≤ n` |
| `n < ⌈x⌉` | `n < x` |

### Identities

- `⌊x + n⌋ = ⌊x⌋ + n`; `⌊−x⌋ = −⌈x⌉`.
- `⌈n/m⌉ = ⌊(n + m − 1)/m⌋`: rounding up in code: `(n + m − 1) / m` for `n ≥ 0`.
- `⌊⌊x⌋/m⌋ = ⌊x/m⌋`: dividing twice is dividing once: `n/a/b = n/(a·b)`.
- `n = Σ_{k=0}^{m−1} ⌊(n + k)/m⌋`: dividing `n` things among `m` people as evenly as possible.
- `⌊2x⌋ = ⌊x⌋ + ⌊x + 1/2⌋`.
- Rounding to the nearest: `⌊x + 1/2⌋`.
- `⌊x⌋ + ⌊y⌋ ≤ ⌊x + y⌋ ≤ ⌊x⌋ + ⌊y⌋ + 1`.
- `⌊√⌊x⌋⌋ = ⌊√x⌋`.

### How many whole numbers lie in an interval?

| Interval | Number |
|---|---|
| `[a, b]` | `⌊b⌋ − ⌈a⌉ + 1` |
| `[a, b)` | `⌈b⌉ − ⌈a⌉` |
| `(a, b]` | `⌊b⌋ − ⌊a⌋` |
| `(a, b)` | `⌈b⌉ − ⌊a⌋ − 1` (for `a < b`) |

**Example.** Multiples of 7 in [20, 100]: `k` with `20/7 ≤ k ≤ 100/7`: `14 − 3 + 1 = 12`. As in code: `100/7 − 19/7 = 14 − 2 = 12` ✓.

### Worked example: dividing twice

`⌊⌊100/7⌋/3⌋ = ⌊14/3⌋ = 4`, and `⌊100/21⌋ = 4` ✓.

Proof with the translations: `k ≤ ⌊⌊x⌋/m⌋` ⇔ `k ≤ ⌊x⌋/m` ⇔ `k·m ≤ ⌊x⌋` ⇔ `k·m ≤ x` ⇔ `k ≤ x/m` ⇔ `k ≤ ⌊x/m⌋`. Since both sides are at least as large as exactly the same `k`, they are equal.

### Equal quotients

For `n = 20`, `⌊20/i⌋` takes the values 20, 10, 6, 5, 4, 3, 2, 1: only 8 different ones, and at most `2√n` in general. The last `i` with the same value: `⌊n/⌊n/i⌋⌋`. This is the basis of block sums ([[NT-04.07]]).

### Negative numbers in C++

`−7 / 2` is `−3` (towards 0), but `⌊−7/2⌋ = −4`. In code: `q = a / b; if (a % b != 0 && (a < 0) != (b < 0)) --q;`.

> [!watch] `⌊x⌋ + ⌊y⌋` taken for `⌊x + y⌋`
> `⌊0.5⌋ + ⌊0.5⌋ = 0`, but `⌊1⌋ = 1`.

> [!watch] `ceil` with decimals
> `ceil(n / (double)m)` can be wrong for large `n`. Calculate in whole numbers.
