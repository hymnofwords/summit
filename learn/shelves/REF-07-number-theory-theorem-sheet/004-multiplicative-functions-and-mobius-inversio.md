---
id: REF-07.004
title: "Multiplicative functions and Möbius inversion"
level: L6
book: CM
pages: [146, 165]
---

Lessons: [[NT-04.06]], [[NT-05.04]] and [[NT-06]].

### Multiplicative

`f(1) = 1` and `f(m·n) = f(m)·f(n)` for **coprime** `m, n`. Then `f` is fixed by its values at prime powers.

| Function | Meaning | `f(p^e)` | `f(12)` |
|---|---|---|---:|
| `d(n)` | number of divisors | `e + 1` | 6 |
| `σ(n)` | sum of divisors | `(p^{e+1} − 1)/(p − 1)` | 28 |
| `φ(n)` | coprime numbers up to `n` | `p^e − p^{e−1}` | 4 |
| `μ(n)` | Möbius | `−1` for `e = 1`, 0 for `e ≥ 2` | 0 |
| `id(n) = n`, `1(n) = 1` | | `p^e`, 1 | 12, 1 |
| `ε(n)` | 1 only for `n = 1` | 0 | 0 |

### Dirichlet product

`(f * g)(n) = Σ_{d | n} f(d)·g(n/d)`. Commutative, associative, with `ε` as "one". The product of two multiplicative functions is multiplicative.

| Equation | In words |
|---|---|
| `μ * 1 = ε` | `Σ_{d\|n} μ(d) = 0` for `n > 1` |
| `φ * 1 = id` | `Σ_{d\|n} φ(d) = n` |
| `μ * id = φ` | `φ(n) = Σ μ(d)·n/d` |
| `1 * 1 = d`, `id * 1 = σ` | |

*`φ * 1 = id`:* sort the fractions `1/n, …, n/n` by their reduced denominator: exactly `φ(d)` have the denominator `d`.

### Möbius inversion

`g(n) = Σ_{d | n} f(d)` ⇔ `f(n) = Σ_{d | n} μ(d)·g(n/d)`.

*Core.* `g = f * 1`, so `g * μ = f * (1 * μ) = f * ε = f`.

Over multiples: `G(d) = Σ_{d | m} F(m)` ⇔ `F(d) = Σ_{d | m} μ(m/d)·G(m)`.

### Worked example: words without a period

How many words of length 6 over {a, b} are no repetition of a shorter word? Every word is a power of exactly one such primitive word of a length `d | 6`: `2^n = Σ_{d | n} P(d)`. So

`P(6) = μ(1)·2^6 + μ(2)·2^3 + μ(3)·2^2 + μ(6)·2^1 = 64 − 8 − 4 + 2 = 54`.

And `54/6 = 9` necklaces without a period of length 6.

### The most frequent use

`[gcd(a, b) = 1] = Σ_{d | a, d | b} μ(d)`. So the number of coprime pairs in `1 … n` × `1 … m` is `Σ_d μ(d)·⌊n/d⌋·⌊m/d⌋`. For `n = m = 4`: `16 − 4 − 1 = 11` ✓ (of 16 pairs, (2,2), (2,4), (4,2), (3,3), (4,4) are not coprime).

### Large prefix sums

For `F(n) = Σ_{i ≤ n} f(i)` and a suitable `g`: `g(1)·F(n) = Σ (f*g)(i) − Σ_{d ≥ 2} g(d)·F(⌊n/d⌋)`. With `f = μ`, `g = 1`: `M(n) = 1 − Σ_{d=2}^{n} M(⌊n/d⌋)`. Together with a sieve up to `n^{2/3}`: `O(n^{2/3})` ([[NT-07]]).

*Example.* `M(4) = 1 − M(2) − M(1) − M(1) = 1 − 0 − 1 − 1 = −1` ✓ (`1 − 1 − 1 + 0`).

> [!watch] Multiplicative only for coprime numbers
> `φ(4) = 2`, but `φ(2)·φ(2) = 1`.
