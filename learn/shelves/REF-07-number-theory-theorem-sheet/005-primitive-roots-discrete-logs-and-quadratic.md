---
id: REF-07.005
title: "Primitive roots, discrete logarithms and quadratic residues"
level: L7
book: SHP
pages: [345, 375]
---

Lessons: [[NT-06.05]] and [[NT-07]].

### Primitive root

`g` is a primitive root modulo `m` if its powers give **all** remainders coprime to `m`. Then multiplication becomes addition of exponents.

**When does one exist?** For `m = 1, 2, 4, p^k, 2p^k` with odd primes `p`. There are then `φ(φ(m))` of them.

**Test.** `g` is one exactly if `g^{φ(m)/q} ≢ 1` for every prime factor `q` of `φ(m)`. The smallest is usually tiny, so try 2, 3, 5, ….

*Example.* `p = 7`, `φ = 6 = 2·3`. `2³ = 8 ≡ 1`: no. `3³ = 27 ≡ 6`, `3² = 9 ≡ 2`: 3 is one. Powers: 3, 2, 6, 4, 5, 1 ✓.

### Discrete logarithm

`g^x ≡ a (mod m)`. **Baby steps, giant steps:** write `x = i·s − j` with `s = ⌈√m⌉`. Then `g^{i·s} ≡ a·g^j`. Store all `a·g^j`, and try the `i`. `O(√m)` time and memory.

If `m − 1` has only small prime factors, it is faster: calculate `x` modulo each prime power and join (Pohlig–Hellman).

### Roots

`x^k ≡ a (mod p)`: write `x = g^y`, `a = g^b`. Then `k·y ≡ b (mod p − 1)`: a linear congruence. Solvable exactly if `gcd(k, p − 1) | b`, and then with `gcd(k, p − 1)` solutions.

### Quadratic residues

For an odd prime `p`, exactly half of the remainders 1, …, p − 1 are squares.

**Euler's criterion:** `a^{(p−1)/2} ≡ (a/p)`: 1 for squares, −1 for the others. The symbol `(a/p)` is called the **Legendre symbol**.

**Rules:**
- `(a·b/p) = (a/p)·(b/p)`.
- `(−1/p) = 1` exactly if `p ≡ 1 (mod 4)`.
- `(2/p) = 1` exactly if `p ≡ ±1 (mod 8)`.
- **Reciprocity:** for different odd primes, `(p/q) = (q/p)`, except when both are `≡ 3 (mod 4)`: then the sign changes.

### Worked example

Is 30 a square modulo 53? `(30/53) = (2/53)·(3/53)·(5/53)`.

- `53 ≡ 5 (mod 8)`: `(2/53) = −1`.
- `53 ≡ 1 (mod 4)`: `(3/53) = (53/3) = (2/3) = −1`.
- `(5/53) = (53/5) = (3/5) = −1`.

Product: −1: no. The **Jacobi symbol** extends the rules to odd lower numbers that are not prime, so one need not factorise. But `(a/n) = 1` does not prove a square there.

### Finding a root

- `p ≡ 3 (mod 4)`: `x = a^{(p+1)/4}`. *Example:* `p = 7`, `a = 2`: `2² = 4`, `16 ≡ 2` ✓.
- Otherwise: Tonelli–Shanks or Cipolla ([[NT-07]]).
- Modulo `p^k`: lift step by step (Hensel): `x' = x − (x² − a)/(2x)`.

### Sums of two squares

`n = a² + b²` can be solved exactly if every prime `p ≡ 3 (mod 4)` appears in `n` with an even exponent. 45 = 9·5 = 36 + 9 ✓. 21 = 3·7: no.

**Pythagorean triples:** all without a common divisor are `(m² − n², 2mn, m² + n²)` with coprime `m > n`, one of them even. `m = 2, n = 1`: (3, 4, 5). `m = 3, n = 2`: (5, 12, 13).

> [!watch] Roots modulo composite numbers
> Modulo 15, 1 has **four** roots: 1, 4, 11, 14. Exactly this helps to factorise: `gcd(4 − 1, 15) = 3`.
