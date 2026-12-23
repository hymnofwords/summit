---
id: REF-07.001
title: "Divisibility, primes and unique factorisation"
level: L2
book: SHP
pages: [14, 32]
---

Each theorem with its statement, the core of the proof and its use. Lessons: [[NT-01]] and [[NT-02]].

### Division with remainder

For whole `a` and `m > 0`, there are exactly one `q` and one `r` with `a = q·m + r`, `0 ≤ r < m`.

**Rules for `d | n` ("`d` divides `n`"):** from `d | a` and `d | b` follows `d | x·a + y·b` for all whole `x, y`. This one rule proves most statements about divisors.

### Bézout

`gcd(a, b)` is the smallest positive number of the form `x·a + y·b`. All numbers of this form are its multiples.

*Core.* Let `g` be the smallest. If `a` divided by `g` left a remainder, this remainder would again have the same form and be smaller: contradiction. So `g` divides `a` and `b`. And each common divisor divides `x·a + y·b = g`.

*Use.* `a·x + b·y = c` can be solved exactly if `gcd(a, b) | c`. With jugs of 6 and 10 litres, one can measure only even amounts.

### Euclid's lemma

If a prime `p` divides `a·b`, it divides `a` or `b`. More generally: `n | a·b` and `gcd(n, a) = 1` give `n | b`.

*Core.* `x·n + y·a = 1`. Times `b`: `x·n·b + y·a·b = b`. Both terms on the left are divisible by `n`.

### Unique factorisation

Every `n ≥ 2` is a product of primes, in exactly one way apart from the order.

*Core.* Existence: divide as long as possible. Uniqueness: by the lemma, each prime of one product must appear in the other; cancel and repeat.

*Use.* A number becomes a list of exponents. `gcd` = minimum of the exponents, `lcm` = maximum, "divides" = everywhere at most as large, "square" = all even.

### Worked example: 360 and 84

`360 = 2³·3²·5`, `84 = 2²·3·7`.

| | 2 | 3 | 5 | 7 | value |
|---|:---:|:---:|:---:|:---:|---:|
| gcd | 2 | 1 | 0 | 0 | 12 |
| lcm | 3 | 2 | 1 | 1 | 2520 |

`12·2520 = 30,240 = 360·84` ✓. The number of divisors of 360: `(3+1)(2+1)(1+1) = 24`. Their sum: `(1+2+4+8)(1+3+9)(1+5) = 15·13·6 = 1170`.

### Primes

- **Infinitely many:** `p_1·…·p_k + 1` is divisible by none of them.
- **How many?** `π(n) ≈ n/ln n`: 78,498 up to 10^6, and 50,847,534 up to 10^9.
- **Bertrand:** between `n` and `2n`, there is always a prime (`n ≥ 1`, `2n` included).
- **Gaps:** up to 10^9 at most 282, up to 10^18 below 1,500. So searching for the next prime is quick.
- Every composite `n` has a prime factor at most `√n`.
- `n! + 2, …, n! + n` are all composite: gaps can be as large as you like.

### Largest number of divisors

| up to | 10^3 | 10^6 | 10^9 | 10^12 | 10^18 |
|---|---:|---:|---:|---:|---:|
| divisors at most | 32 | 240 | 1344 | 6720 | 103,680 |
| different primes at most | 4 | 7 | 9 | 11 | 15 |

> [!watch] 1 is not a prime
> Otherwise factorisation would not be unique. In sieves, treat 0 and 1 separately.
