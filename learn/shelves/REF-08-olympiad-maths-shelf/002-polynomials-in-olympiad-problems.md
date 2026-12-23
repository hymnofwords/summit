---
id: REF-08.002
title: "Polynomials"
level: L6
book: ENG
pages: [235, 265]
---

What a polynomial reveals about its roots, and what whole coefficients force. Calculating with polynomials in programs: [[ALG-04]], [[ALG-05]] and [[RARE-07]].

### Tools

| Tool | Statement |
|---|---|
| division | `f = q·g + r` with `deg r < deg g` |
| factor | `f(a) = 0` ⇔ `(x − a)` divides `f` |
| number of roots | a polynomial of degree `n ≥ 0`, not zero, has at most `n` |
| identity | equal at `n + 1` places and degree at most `n`: the same polynomial |
| Vieta | for `x² + p·x + q`: sum of the roots `−p`, product `q` |
| rational roots | `u/v` reduced: `u` divides the last, `v` the first coefficient |
| whole coefficients | `a − b` divides `f(a) − f(b)` |
| Gauss's lemma | if it splits over the fractions, it also splits over the whole numbers |
| Eisenstein | a prime `p` divides all but the first, `p²` not the last: cannot be split |

**Vieta in general.** For `x^n + c_{n−1}x^{n−1} + … + c_0`: `c_{n−k} = (−1)^k·e_k`, with `e_k` the sum of all products of `k` roots.

### Worked example 1: symmetric sums

`x_1, x_2` are the roots of `x² − 5x + 3`. What is `x_1³ + x_2³`? Sum `s = 5`, product `p = 3`. `s³ − 3ps = 125 − 45 = 80`. No root was calculated.

**Newton's formulas** in general: with `p_k = Σ x_i^k`: `p_1 = e_1`, `p_2 = e_1p_1 − 2e_2`, `p_3 = e_1p_2 − e_2p_1 + 3e_3`. Here `p_2 = 25 − 6 = 19`, `p_3 = 5·19 − 3·5 = 80` ✓.

### Worked example 2: whole coefficients

Is there an `f` with whole coefficients, `f(1) = 2` and `f(4) = 6`? `4 − 1 = 3` would have to divide `6 − 2 = 4`: no.

In contests: "guess the polynomial with non-negative coefficients by two questions": first `f(1)` gives an upper limit for all coefficients. Then ask for `f(B)` with `B > f(1)`: the digits in base `B` are the coefficients.

### Worked example 3: jumping between roots

"Vieta jumping": find all whole `a, b > 0` with `ab + 1 | a² + b²`; show that the quotient `k` is a square. Take the smallest solution with `a ≥ b`. Regard `x² − k·b·x + b² − k = 0`: `a` is one root, the other is `k·b − a = (b² − k)/a`. It is whole and smaller than `a`. For it to give no smaller positive solution, it must be 0: `k = b²` ✓.

### Building polynomials

- **Lagrange:** through `n + 1` points exactly one of degree at most `n`.
- **Differences:** if the `d`-th differences are constant, the degree is `d`. 1, 4, 9, 16: differences 3, 5, 7, then 2, 2.
- **Roots of unity:** `Σ_{j=0}^{n−1} ω^{jk} = 0`, except when `n | k`. This picks out every `n`-th coefficient: `Σ_k C(m, 3k) = (2^m + 2·cos(mπ/3))/3`. For `m = 6`: `(64 + 2)/3 = 22 = 1 + 20 + 1` ✓.

### Modulo `p`

Here too: at most `n` roots. But `x^p − x` is 0 everywhere without being the zero polynomial. So "equal everywhere" means "the same" only if the degree is smaller than `p`. This is the basis for testing polynomials with random values (**Schwartz–Zippel**: the error is at most `degree/p`).

> [!watch] At most `n` roots only modulo primes
> Modulo 8, `x² − 1` has the four roots 1, 3, 5, 7.
