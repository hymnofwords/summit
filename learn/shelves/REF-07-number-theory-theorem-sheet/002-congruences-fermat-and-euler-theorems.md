---
id: REF-07.002
title: "Congruences, Fermat and Euler"
level: L3
book: SHP
pages: [33, 55]
---

`a ≡ b (mod m)` means `m | a − b`. Lessons: [[NT-03]] and [[NT-04]].

### Calculating

Adding, subtracting and multiplying are allowed on both sides. **Cancelling** only with care:

`c·a ≡ c·b (mod m)` gives `a ≡ b (mod m/gcd(c, m))`.

*Example.* `6·x ≡ 6·3 (mod 9)` gives only `x ≡ 3 (mod 3)`: 0 also fits, `0 ≡ 18 (mod 9)` ✓.

### Inverse

`a` has an inverse modulo `m` exactly if `gcd(a, m) = 1`. *Core:* Bézout: `x·a + y·m = 1`.

### Fermat's little theorem

For a prime `p` that does not divide `a`: `a^{p−1} ≡ 1 (mod p)`. For all `a`: `a^p ≡ a`.

*Core.* Multiplying by `a` only rearranges the remainders 1, …, p − 1. So their product is the same: `a^{p−1}·(p−1)! ≡ (p−1)!`. Cancel `(p−1)!`.

*Second proof by counting.* Necklaces with `p` beads in `a` colours: `a^p` rows. The `a` rows of one colour stay fixed, all others form groups of `p` by turning. So `p | a^p − a`.

### Euler's theorem

For `gcd(a, m) = 1`: `a^{φ(m)} ≡ 1 (mod m)`. The same proof, with the `φ(m)` remainders coprime to `m`.

`φ(m) = m·Π(1 − 1/p)`; `φ(12) = 12·(1/2)·(2/3) = 4`: 1, 5, 7, 11 ✓.

**Reducing exponents.** `a^e ≡ a^{e mod φ(m)}` for coprime `a`. In general, for `e ≥ log₂ m`: `a^e ≡ a^{(e mod φ(m)) + φ(m)}` ([[NT-04.08]]).

### Worked example

Last two digits of `7^{222}`. `φ(100) = 40`, `222 mod 40 = 22`. In fact, `7^4 = 2401 ≡ 1`, so the order is 4, and `22 mod 4 = 2`: `7² = 49`.

### Order of an element

The smallest `d > 0` with `a^d ≡ 1` divides every exponent with this property, in particular `φ(m)`. Finding it: begin with `d = φ(m)`, and divide by each prime factor as long as the power stays 1.

### Wilson

`(p − 1)! ≡ −1 (mod p)` exactly for primes. *Core:* each factor cancels with its inverse, except for 1 and `p − 1`. For `p = 7`: `720 = 7·103 − 1` ✓.

### As a test for primes

If `a^{n−1} ≢ 1`, then `n` is certainly composite. The converse is false: 561 = 3·11·17 satisfies Fermat for all coprime `a` (a **Carmichael number**). Miller–Rabin repairs this ([[NT-07]]).

> [!watch] Exponent reduced modulo `m`
> `2^{10} mod 7`: `10 mod 7 = 3` would give 8 ≡ 1. Right is `10 mod 6 = 4`: 16 ≡ 2.
