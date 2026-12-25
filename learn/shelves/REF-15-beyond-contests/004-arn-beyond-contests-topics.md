---
id: REF-15.004
title: "Arndt beyond contests: transforms, series, bit tricks and shift registers"
level: L8
book: ARN
pages: [1, 1]
---

> [!pause] Not needed for contests
> *Matters Computational* is a treasure chest for people who love calculating. Some lids: transforms that relate to the Fourier transform, fast formulas for π and roots, polynomials whose coefficients are bits.

> [!picture] A box of lenses
> Each lens shows the same object, but another feature stands out.
>
> | Lens | Transform |
> |---|---|
> | Magnifying glass | Haar: where does something change? |
> | Prism | Fourier and Hartley: which vibrations are inside? |
> | Chequered glass | Walsh: which bits play a part? |
> | No lens adds anything | Each transform can be undone |

### Relatives of the Fourier transform

**Hartley.** Uses `cos + sin` instead of complex numbers. Real numbers go in and real numbers come out. It is its own inverse, apart from the factor `n`. For 1, 2, 3, 4 you get 10, −4, −2, 0. The same again, divided by 4, gives 1, 2, 3, 4.

**Haar wavelets.** Take averages and half differences of neighbours, and go on with the averages. For 9, 7, 3, 5: averages 8, 4 and differences 1, −1. Then average 6, difference 2. Result: `6 | 2 | 1, −1`. Back: `6 + 2 = 8`, `6 − 2 = 4`, then `8 ± 1` and `4 ∓ 1` give 9, 7, 3, 5 ✓. It costs only `O(n)`. If data is mostly smooth, most differences are nearly 0. Drop them and you have compressed a picture.

**Walsh in three orders.** The Walsh transform uses rows of +1 and −1 ([[ALG-03.07]]). In the usual order the rows of size 8 change sign 0, 7, 3, 4, 1, 6, 2, 5 times. If you sort them by the number of changes (**sequency** order), they look like slow to fast waves. The row number for `k` changes: take the Gray code of `k`, `k ⊕ (k >> 1)`, and reverse its bits. For 0 … 7: rows 0, 4, 6, 2, 3, 7, 5, 1. The Paley order lies in between: only the bits are reversed.

**Reed–Muller.** Instead of plus and minus, use XOR: each function on bits becomes a sum of products modulo 2. "Or" has the values 0, 1, 1, 1 and becomes `x ⊕ y ⊕ x·y`. The code is the subset sum from [[ALG-03.05]] with XOR.

**z-transform.** Take a sequence as a polynomial and put in a number `z`. For powers of a root of unity you get Fourier. For powers of **any** number `w` you use `ij = C(i + j, 2) − C(i, 2) − C(j, 2)`: the double product becomes a convolution. So a transform of any length runs through a normal FFT.

**Faster butterflies.** Radix 4 joins four values at once, because multiplying by `i` costs nothing. Split radix mixes 2 and 4. For `n = 1024` the count of real operations drops from about 51,200 (`5n log n`) to 34,824.

**Tables, large lists and odd lengths.** For a grid, transform all rows and then all columns. The same idea helps with one very long list: write it as a table, transform the columns, multiply the entry in row `r` and column `c` by `w^(r·c)`, and transform the rows. Each small transform then fits into the fast memory. For a prime length `p`, sort the places as powers of a primitive root. The transform becomes a cyclic convolution of length `p − 1`.

### Iterations that double the digits

**Division without dividing.** For `1/7`: `x ← x(2 − 7x)`. From 0.1: 0.13, 0.1417, 0.142848, 0.14285714. The number of right digits doubles each time.

**Inverse root.** `y ← y(3 − 2y²)/2` runs to `1/√2`. From 0.7: 0.707, 0.707106757, 0.70710678118655. No division by `y` occurs, so it suits big numbers.

**AGM and π.** The arithmetic-geometric mean takes two numbers and replaces them by `(a + b)/2` and `√(ab)`, again and again. Gauss and Legendre found a formula for π from it. Rounds 1 to 3 give 3.1405…, 3.14159264…, and then 18 correct digits after the point; round 4 has 40. The same mean gives elliptic integrals. A pendulum swung out by 60° needs `1/AGM(1, cos 30°) ≈ 1.073` times as long as for tiny swings, at 90° 1.180 times.

**exp, log, sin.** Halve first, then use a short series. For `e¹`: take `x = 1/1024`, four terms, and square ten times: 2.71828182835 instead of 2.71828182846. **CORDIC** turns a vector by fixed angles `arctan 2⁻ⁱ`, to the left or right. It needs only shifts and additions. For 30°: +45, −26.565, +14.036, −7.125 … After 16 steps you have 0.86602 and 0.50001. Small calculators work like this.

### Series and special polynomials

A **hypergeometric series** is one in which the quotient of neighbouring terms is a fraction of polynomials in `n`. Nearly all well-known series belong here. `ln(1 + x) = x · F(1, 1; 2; −x)`. For `x = 0.5` both sides give 0.405465. The advantage: one set of rules for all, and long sums can be computed by halving with whole numbers.

**Chebyshev polynomials** are defined by `T_n(cos t) = cos(n·t)`: 1, `x`, `2x² − 1`, `4x³ − 3x`, and in general `T_(n+1) = 2x·T_n − T_(n−1)`. Among all polynomials with the same leading coefficient they stay smallest on [−1, 1]. So they are the best way to shorten a series: `x³ = (3T₁ + T₃)/4`. If you drop `T₃/4`, the error is at most ¼ everywhere, and not large at one end.

**Cyclotomic polynomials** split `xⁿ − 1`: `x⁶ − 1 = (x − 1)(x + 1)(x² + x + 1)(x² − x + 1)`. For `x = 5`: `4 · 6 · 31 · 21 = 15,624 = 5⁶ − 1` ✓. Numbers of this shape come with factors for free.

**Products with bits in them.** `(1 − x)(1 − x²)(1 − x⁴)(1 − x⁸)…` multiplied out has the coefficients +1, −1, −1, +1, −1, +1, +1, −1: the sign says whether `n` has an even number of 1-bits. Arndt calls such constructions synthetic iterations: each factor doubles the length of the pattern.

**Long multiplication** with fewer products: Karatsuba 3 instead of 4 halves, Toom–3 5 instead of 9 thirds. That is `O(n^1.585)` and `O(n^1.465)`.

### Polynomials made of bits

Write `x³ + x + 1` as `1011`. Adding is XOR. Multiplying is shifting and XOR: `111 · 11 = 111 ⊕ 1110 = 1001`, so `(x² + x + 1)(x + 1) = x³ + 1`.

**Shift register (LFSR).** Shift left; if a bit falls out at the top, XOR with the polynomial. For `x⁴ + x + 1` and start 1: 1, 2, 4, 8, 3, 6, 12, 11, 5, 10, 7, 14, 15, 13, 9 and back to 1. All 15 non-zero values occur. Such a polynomial is called **primitive**.

**Checksum (CRC).** Append zeros and take the remainder on division by the polynomial. Message `1101`, polynomial `1011`: remainder `001`. Send `1101001`. The receiver divides again and must get 0. Every single flipped bit is noticed.

**Finite fields.** Calculating modulo an irreducible bit polynomial gives a field with `2ᵏ` elements. Modulo `x³ + x + 1` the powers of `x` are 1, 2, 4, 3, 6, 7, 5: all seven non-zero elements. More in [[REF-15.005]].

**Signed digits.** Write numbers with 1, 0 and −1 so that no two non-zero digits are neighbours. `7 = 8 − 1` needs two instead of three. A power `a⁷` becomes `a⁸ / a`. This helps where dividing is cheap, as on elliptic curves.

### Moving bits and data

**Reversing 8 bits in three steps:** swap neighbours, then pairs, then halves. `11010010` becomes `11100001`, `10110100`, `01001011`. For 64 bits six steps are enough.

**Turning a table in place.** A `2 × 4` table lies in memory as 0 … 7. Turned, the element at place `k` moves to `2k mod 7`; the first and last stay. The cycles are `(1 2 4)` and `(3 6 5)`. Move along each cycle with one spare place. The hard part is to know which cycles have been done, without marking them.

**Combinations in a special order.** The **cool-lex** order goes from one choice to the next by moving one letter to the front: `1100, 0110, 1010, 0101, 0011, 1001`. The rule: find the first `010` or `011` and rotate everything up to its end by one place. If there is none, rotate the whole word. **Eades–McKay** order moves one element per step and never jumps over another chosen one. More on such orders in [[CMB-06.01]].

**Words with a rule.** The book lists many kinds in small steps: Fibonacci words (no `11`), words with at most two equal signs in a row, numbers in a mixed base. The count comes from a short recurrence. With at most two equal signs in a row there are 2, 4, 6, 10, 16 words of length 1 to 5: each number is the sum of the two before it. In a **single-track** order every column of the list is the same pattern, only shifted. So one ring with several sensors can read the position of a wheel.

**Hadamard matrices** consist of ±1 with rows at right angles. Doubling `H` to `[H H; H −H]` gives sizes 2, 4, 8. **Conference matrices** have 0 on the diagonal. For 6 build one from the squares modulo 5 (1 and 4): +1 where the difference is a square, −1 otherwise, plus a border of ones. Each two rows have product 0.

### A tool worth knowing

**GP** (the language of PARI) calculates with whole numbers, fractions, polynomials and remainders of any size. `factor(2^67-1)` gives 193707721 · 761838257287. `Mod(3,7)^-1` gives `Mod(5,7)`. For checking a conjecture it is often faster than your own program.

**1. Prediction.** What does the Haar transform give for 5, 5, 5, 5?

<details class="answer">
<summary>Answer</summary>

`5 | 0 | 0, 0`. The average is 5, and there are no differences. Constant parts cost nothing.

</details>

> [!watch] Using these transforms because they are beautiful
> In contests NTT and Walsh are enough. The rest pays off when you work with signals, pictures or thousands of digits.
