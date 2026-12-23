---
id: REF-04.003
title: "Sums and integrals: Euler's summation"
level: L5
book: CM
pages: [452, 501]
---

How to estimate a sum without a closed formula. First by comparing with an integral, then exactly, with correction terms.

### The simple estimate

For a **falling** function `f ≥ 0`:

`∫_a^{b+1} f(x) dx ≤ Σ_{k=a}^{b} f(k) ≤ f(a) + ∫_a^b f(x) dx`.

*Why.* Each term is a bar of width 1. Drawn to the right of `k`, the bars lie above the curve, drawn to the left of `k`, below it.

For a **rising** function, the other way round: `f(a) + ∫_a^b f ≤ Σ ≤ ∫_a^b f + f(b)`.

### Worked example 1: harmonic numbers

`f(x) = 1/x`: `ln(n + 1) ≤ H_n ≤ 1 + ln n`. For `n = 1000`: between 6.91 and 7.91. True: 7.485.

### Euler's formula

`Σ_{k=a}^{b} f(k) = ∫_a^b f(x) dx + (f(a) + f(b))/2 + (f'(b) − f'(a))/12 − (f'''(b) − f'''(a))/720 + …`

The first correction makes the bars into trapezoids. The next ones repair the curvature. The numbers `1/12, −1/720, 1/30240` come from the Bernoulli numbers ([[REF-06.005]]).

### Worked example 2: a sum of squares

`f(x) = x²`, from 0 to `n`: the integral is `n³/3`, the trapezoid term is `n²/2`, `f' = 2x` gives `2n/12 = n/6`, and `f''' = 0`: everything after that disappears. So exactly `n³/3 + n²/2 + n/6 = n(n + 1)(2n + 1)/6` ✓.

For polynomials, the formula ends and is **exact**.

### Worked example 3: harmonic numbers, exactly

`H_n = ln n + γ + 1/(2n) − 1/(12n²) + …` with `γ = 0.5772156649…`. For `n = 10`: `2.302585 + 0.577216 + 0.05 − 0.000833 = 2.928968`. True: 2.928968 ✓.

The constant `γ` does not come from the formula. One calculates it once, from an exact `H_n`.

### Example 4: Stirling

`ln n! = Σ ln k = n·ln n − n + (ln n)/2 + ln √(2π) + 1/(12n) − …`

### Use in contests

- `Σ_{k ≤ n} n/k ≈ n·ln n`: sieves over multiples.
- `Σ_{p ≤ n} 1/p ≈ ln ln n + 0.2615`: the sieve of Eratosthenes, `O(n log log n)`.
- `Σ_{k ≤ n} √k ≈ (2/3)·n^{1.5}`.
- Large `n` up to 10^18 for `H_n` or `ln n!`: with the formula in constant time, and with a small table for `n < 100`.

> [!watch] Infinitely many terms are not better
> The correction series usually does **not** converge. At first the terms become smaller, later they grow. Stop at the smallest one. For `n ≥ 10`, two or three terms are enough for 10 digits.
