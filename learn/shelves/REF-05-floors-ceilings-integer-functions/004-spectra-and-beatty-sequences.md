---
id: REF-05.004
title: "Spectra and Beatty sequences"
level: L6
book: CM
pages: [89, 94]
---

The **spectrum** of a number `α` is the sequence `⌊α⌋, ⌊2α⌋, ⌊3α⌋, …`. Two such sequences can divide the natural numbers between them without a gap and without overlap.

### Examples

| `α` | `⌊nα⌋` for `n = 1, 2, …` |
|---|---|
| `√2 ≈ 1.414` | 1, 2, 4, 5, 7, 8, 9, 11, 12, 14, … |
| `2 + √2 ≈ 3.414` | 3, 6, 10, 13, 17, 20, … |
| `φ ≈ 1.618` | 1, 3, 4, 6, 8, 9, 11, 12, … |
| `φ² ≈ 2.618` | 2, 5, 7, 10, 13, 15, … |

In the first pair, every number appears exactly once. In the second pair as well.

### Beatty's theorem

If `α` and `β` are positive, irrational, and `1/α + 1/β = 1`, then each positive whole number lies in exactly one of the two spectra.

*Why.* How many elements of the first sequence are at most `N`? Those `n` with `nα < N + 1`: `⌊(N + 1)/α⌋`, since `(N + 1)/α` is not whole. The same for `β`. Together:

`⌊(N + 1)/α⌋ + ⌊(N + 1)/β⌋`.

The two numbers inside add up to `N + 1`, and neither is whole. So their decimal parts add up to 1, and the sum of the floors is `N`. So for each `N`, there are exactly `N` elements at most `N` in both together. From `N − 1` to `N`, exactly one is added: the number `N` itself.

### Worked example

`N = 10`, `α = √2`, `β = 2 + √2`. `11/1.414 = 7.78`: 7 elements (1, 2, 4, 5, 7, 8, 9). `11/3.414 = 3.22`: 3 elements (3, 6, 10). `7 + 3 = 10` ✓.

### Is a number in the spectrum?

`N` lies in the spectrum of `α` exactly if there is a whole `n` with `N ≤ nα < N + 1`. So calculate `n = ⌈N/α⌉` and test `⌊nα⌋ = N`.

### Use: Wythoff's game

Two piles. One takes any number from one pile, or **equally many** from both. Whoever takes the last wins. The losing positions are the pairs (1, 2), (3, 5), (4, 7), (6, 10), (8, 13), …: exactly `(⌊nφ⌋, ⌊nφ²⌋)`, with the difference `n`.

For the piles `a ≤ b`: with `n = b − a`, the position is lost exactly if `a = ⌊nφ⌋`. For large values, `φ` as a `double` is not exact enough. In whole numbers: `⌊nφ⌋ = ⌊(n + √(5n²))/2⌋`, with a corrected whole root and `__int128`.

**Example.** (8, 13): `n = 5`, `5·1.618 = 8.09`: 8 ✓: lost. (7, 12): `n = 5`, but `7 ≠ 8`: won.

### Sums

`Σ_{i ≤ n} ⌊iα⌋` for `α = √2` and `n` up to 10^18 uses Beatty's theorem: with `N = ⌊nα⌋`, `Σ ⌊iα⌋ + Σ_{j ≤ ⌊N/β⌋} ⌊jβ⌋ = N(N + 1)/2`. And `⌊jβ⌋ = 2j + ⌊jα⌋` for `β = 2 + √2`. So the sum for `n` is reduced to one for about `0.41·n`: `O(log n)` steps.

> [!watch] Rational numbers
> For `α = 3/2`, `β = 3`: the spectra 1, 3, 4, 6, … and 3, 6, … overlap, and 2 is missing.
