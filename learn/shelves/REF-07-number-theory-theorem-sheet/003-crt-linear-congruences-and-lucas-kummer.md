---
id: REF-07.003
title: "Systems of congruences, Lucas and Kummer"
level: L5
book: SHP
pages: [40, 48]
---

Lessons: [[NT-05.01]], [[NT-05.02]] and [[NT-08]].

### One linear congruence

`a·x ≡ b (mod m)`, with `g = gcd(a, m)`:

- `g ∤ b`: no solution.
- Otherwise: divide everything by `g`. `x_0 = (b/g)·(a/g)^{−1} mod (m/g)`. Modulo `m`, there are exactly `g` solutions: `x_0 + k·m/g`.

*Example.* `6x ≡ 4 (mod 10)`: `g = 2`, `3x ≡ 2 (mod 5)`, `3^{−1} = 2`, `x ≡ 4 (mod 5)`: 4 and 9 ✓ (`24`, `54`).

### Chinese remainder theorem

For pairwise coprime `m_1, …, m_k`, the system `x ≡ r_i (mod m_i)` has exactly one solution modulo `M = Π m_i`.

*Core.* `x = Σ r_i·M_i·(M_i^{−1} mod m_i)` with `M_i = M/m_i`. Modulo `m_i`, all terms except the `i`-th disappear. Unique: two solutions differ by a multiple of every `m_i`, so of `M`.

**Not coprime:** two congruences fit together exactly if `r_1 ≡ r_2 (mod gcd(m_1, m_2))`. Then there is one solution modulo `lcm`.

### Worked example

`x ≡ 2 (mod 3)`, `x ≡ 3 (mod 5)`, `x ≡ 2 (mod 7)`.

Step by step: `x = 2 + 3a`, `2 + 3a ≡ 3 (mod 5)`: `3a ≡ 1`, `a ≡ 2`: `x = 8 + 15b`. `8 + 15b ≡ 2 (mod 7)`: `1 + b ≡ 2`, `b ≡ 1`: `x = 23`. Modulo 105 ✓.

### What it is used for

- Calculating modulo several small primes and joining them at the end ([[ALG-04]]).
- Splitting a modulus: `x mod 10^9` from `x mod 2^9` and `x mod 5^9`.
- Counting: the number of solutions modulo `m_1·m_2` is the product of the numbers.
- `φ(m·n) = φ(m)·φ(n)` for coprime `m, n`.

### Lucas

For a prime `p` and the digits `n_i, k_i` in base `p`: `C(n, k) ≡ Π C(n_i, k_i) (mod p)`.

*Core.* `(1 + x)^p ≡ 1 + x^p (mod p)`. So `(1 + x)^n ≡ Π (1 + x^{p^i})^{n_i}`. Compare the coefficient of `x^k`.

*Example.* `C(10, 4) mod 3`: `10 = 101₃`, `4 = 011₃`. The digits: `C(1,0)·C(0,1)·C(1,1) = 1·0·1 = 0`. `C(10, 4) = 210 = 3·70` ✓.

### Kummer

The exponent of `p` in `C(n, k)` is the number of **carries** when adding `k` and `n − k` in base `p`.

*Example.* `C(10, 4)`, `p = 2`: `4 + 6 = 0100₂ + 0110₂ = 1010₂`: one carry. `210 = 2·105` ✓. For `p = 3`: `011₃ + 020₃ = 101₃`: one carry: `3 | 210`, but not 9 ✓.

### Legendre

The exponent of `p` in `n!` is `Σ ⌊n/p^i⌋ = (n − s_p(n))/(p − 1)`, with the digit sum `s_p`. For `10!` and `p = 2`: `5 + 2 + 1 = 8 = 10 − 2` ✓. The zeros at the end of `100!`: `20 + 4 = 24`.

> [!watch] Lucas for moduli that are no primes
> For prime powers one needs a generalisation, for other moduli the Chinese remainder theorem in addition ([[NT-08.04]]).
