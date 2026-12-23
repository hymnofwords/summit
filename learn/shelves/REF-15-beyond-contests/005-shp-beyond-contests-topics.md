---
id: REF-15.005
title: "Shoup beyond contests: finite fields, factoring, and what \"nearly random\" means"
level: L8
book: SHP
pages: [1, 1]
---

> [!pause] Not needed for contests
> This is the mathematics under modern cryptography. If you know [[NT-07]] and [[ALG-06]], you have all the tools to follow it.

*A Computational Introduction to Number Theory and Algebra* builds everything from the ground up. The theme of the later chapters: calculate with **classes** instead of numbers, and ask how long an attacker would need.

> [!picture] Clocks on clocks
> A clock shows remainders. One can build clocks whose hours are themselves small expressions.
>
> | Clock | Ring or field |
> |---|---|
> | 12 hours, 14 o'clock is 2 | Numbers modulo `n` |
> | A clock on which `x³` counts as `x + 1` | Polynomials modulo `x³ + x + 1` |
> | A clock on which every hour except 0 has an undo | A field |
> | A clock where some hours have none | Modulo a composite number |

### New rings from old ones

**Quotients.** You take a ring and declare some elements to be 0. Whole numbers with "12 = 0" give the clock. Polynomials with "`x² + 1 = 0`" give the complex numbers. The set declared 0 must be an **ideal**: closed under addition, and closed under multiplication with anything. The same works for vectors: in the plane, declare all multiples of (1, 1) to be 0, and only the difference `x − y` remains. This is a **quotient module**.

**Fractions.** From whole numbers one makes fractions, pairs `(a, b)` with `(a, b) = (c, d)` if `ad = bc`. The same with polynomials gives rational functions. It works in any ring in which a product is 0 only if one factor is.

**An algebra** is a ring that is also a vector space, for example all `2 × 2` matrices, or all polynomials. So both linear algebra and multiplication are available.

### Finite fields

For each prime `p` and each `k ≥ 1` there is exactly one field with `pᵏ` elements, up to names. Take polynomials modulo `p` and calculate modulo an irreducible polynomial of degree `k`.

**Worked example: 8 elements.** Modulo 2 with `x³ = x + 1`. The powers of `x`: 1, `x`, `x²`, `x + 1`, `x² + x`, `x² + x + 1`, `x² + 1`, and then 1 again. So `x` is a generator. Multiplying becomes adding exponents: `(x + 1)(x² + 1) = x³ · x⁶ = x⁹ = x² `. By hand: `x³ + x² + x + 1 = (x + 1) + x² + x + 1 = x²` ✓.

In such a field `(a + b)ᵖ = aᵖ + bᵖ`, because the binomials in between are multiples of `p`. The map `a → aᵖ` is called Frobenius. An **extension field** such as this one contains the small field: exactly the elements with `aᵖ = a`.

### Splitting polynomials

Over a prime field one can factor polynomials quickly, quite unlike whole numbers. Three steps:

1. **Repeated factors:** gcd of `f` and its derivative.
2. **By degree:** `x^(pᵈ) − x` is the product of all irreducible polynomials whose degree divides `d`. So a gcd with `f` collects them.
3. **Equal degrees (Cantor–Zassenhaus):** take a random polynomial `r` and compute `g = r^((pᵈ − 1)/2) mod f`. For each factor, `g` is 1 or −1, each with about half the chance. So `gcd(g − 1, f)` splits `f` about every second time.

**Worked example.** `f = x² − 2` modulo 7. Take `r = x + 1`, exponent `(7 − 1)/2 = 3`. Modulo `f`: `(x + 1)² = x² + 2x + 1 = 2x + 3`, times `(x + 1)`: `2x² + 5x + 3 = 5x + 7 = 5x`. So `g − 1 = 5x − 1`. Its zero is `x = 3`, since `5 · 3 = 15 = 1`. And `3² = 9 = 2` ✓. So `f = (x − 3)(x + 3)`. With `r = x` you would get `2x`, also with a zero at `2x = 1`, `x = 4`.

This also gives square roots modulo `p`, another way than [[NT-07.04]].

### Finding a fraction from its remainder

Someone computed `7/5 mod 101` and tells you 62. Can you get the fraction back? Run Euclid on 101 and 62 and note for each remainder its factor of 62:

| Remainder | Factor |
| --- | --- |
| 39 | −1 |
| 23 | 2 |
| 16 | −3 |
| 7 | 5 |

Stop when the remainder is small: `7 = 5 · 62 mod 101`, so 62 stands for `7/5`. It is unique if numerator and denominator are at most `N` and `D` with `2ND < m`; here `2 · 7 · 5 = 70 < 101`. This is **rational reconstruction**. It lets you solve equations with fractions modulo a large prime and read off the exact answer at the end. If you see 332748120 in a contest, it tells you that this is `7/3` modulo 998244353 (try it!).

### Factoring large numbers faster

Pollard's rho needs about `n^(1/4)` steps. For 100 digits that is hopeless. Better: find `x² ≡ y² (mod n)` with `x ≢ ±y`. Then `gcd(x − y, n)` is a real factor.

**Worked example.** `n = 1649`. `41² = 1681 ≡ 32 = 2⁵`. `43² = 1849 ≡ 200 = 2³ · 5²`. Neither is a square, but the product is: `32 · 200 = 6400 = 80²`. So `(41 · 43)² ≡ 80²`, with `41 · 43 = 1763 ≡ 114`. `gcd(114 − 80, 1649) = 17`, and `1649 = 17 · 97` ✓.

In general: collect many squares whose remainders have only small prime factors. Write the exponents modulo 2 as rows and find a sum of rows that is 0, by elimination over bits ([[ALG-06.02]]). Few small primes: such remainders are rare. Many: you need many rows. The best balance gives a time like `e^(c·√(ln n · ln ln n))`. That is less than any fixed power of `n`, but more than any power of the number of digits: **subexponential**.

### Primes without chance

Miller–Rabin may err for unlucky bases. In 2002 Agrawal, Kayal and Saxena found a test without chance whose time is bounded by a power of the number of digits. The idea: `n > 1` is prime exactly when `(x + 1)ⁿ = xⁿ + 1` modulo `n`. For `n = 6` the middle coefficients modulo 6 are 0, 3, 2, 3, 0: not all 0, so 6 is not prime. Multiplying this out would take too long. So one calculates also modulo `xʳ − 1` for a small `r` and tries several `x + a` instead of only `x + 1`. A long proof shows that this is enough. In practice Miller–Rabin stays much faster.

### Nearly random

How far is a source from fair? The **statistical distance** is half the sum of all differences in probability. A coin with 60 percent heads: `½(0.1 + 0.1) = 0.1`. The meaning: no test whatever can tell the two sources apart with an advantage of more than 0.1.

**Leftover hash lemma.** You have a long secret, but an attacker knows some of it. How do you get a short key that is nearly perfect? Choose a random function from a universal family ([[PRB-03.07]]) and hash the secret. If no value of the secret has a probability above `2⁻ᵏ`, then `k − 2·log₂(1/ε)` output bits are only about `ε` away from random. Example: 128 bits of uncertainty and `ε = 2⁻³²` leave 64 good bits. The function itself may be public.

### A riddle that only the owner can solve

Modulo `n = p·q`, half of the numbers without a common factor have the Jacobi symbol +1. Half of **these** are squares. For `n = 21`: symbol +1 have 1, 4, 5, 16, 17, 20; squares are only 1, 4, 16. Whoever knows `p` and `q` can tell them apart: test modulo 3 and modulo 7. Without the factors, nobody knows a method better than guessing. That is the **quadratic residuosity assumption**.

From it one builds encryption for a single bit: send a random square for 0, and a random non-square with symbol +1 for 1. Both look alike to everyone else. Multiplying two messages gives the XOR of the bits, without anyone opening them.

**1. Understanding.** Why does Cantor–Zassenhaus need chance?

<details class="answer">
<summary>Answer</summary>

It has to separate two factors of the same degree. All fixed formulas treat them alike. A random `r` lands on "1" for one of them and on "−1" for the other about half of the time.

</details>

**2. Check.** Which fraction with small parts is 34 modulo 101?

<details class="answer">
<summary>Answer</summary>

Euclid: `101 − 2·34 = 33`, factor −2; `34 − 33 = 1`, factor 3. So `3 · 34 = 102 ≡ 1`: the fraction is `1/3`.

</details>

> [!watch] Thinking that modulo 8 is the field with 8 elements
> Modulo 8, `2 · 4 = 0`, so 2 has no inverse. The field with 8 elements calculates with polynomials.
