---
id: ALG-02.04
title: "Why FFT multiplication exists (preview of L7)"
level: L5
hard: false
prereqs: [ALG-02.03]
cues: ["why FFT multiplication exists (preview of L7)"]
---

> [!story]
> Two arbitrary decimal numbers have so many digits that even Karatsuba's improved exponent is costly. Their raw product coefficients are a convolution: every pair of input digits contributes to the coefficient whose index equals the sum of the two digit indices. Fast Fourier Transform methods make that convolution cheaper by changing how we represent the polynomials.

### The picture

> [!picture] Testing a machine at chosen settings
> A polynomial can be described by its coefficient list, or by its values at enough distinct input settings. Multiplying two polynomials in coefficient form involves mixing shifted pairs of coefficients. At one particular setting, their product is merely the product of their two values. Evaluate at a carefully selected set of settings, multiply the matching values, then reconstruct the coefficient list.
>
> | In the situation | In the method |
> |---|---|
> | machine description | polynomial coefficients |
> | chosen setting | evaluation point |
> | matching measured values | pointwise products |
> | reconstruct machine description | interpolation |

![Coefficient lists are transformed to values at selected points, multiplied pointwise, and transformed back into convolution coefficients.](img/04.svg)

### The idea in plain words

Multiplying polynomials in coefficient representation requires convolution. In value representation, multiplication is pointwise: at every input x, evaluate A(x), evaluate B(x), multiply their values, and obtain the value of C(x)=A(x)B(x). If we have enough distinct evaluation points, we can recover C's coefficients.

An ordinary evaluation at all points still costs quadratic time. The fast Fourier transform chooses points with a special recursive structure so that evaluation and reconstruction can be done in O(n log n) arithmetic operations. The method in this lesson is a small direct transform demonstration, a bridge to the deeper FFT and NTT topic [[ALG-04]] (L7 idea). It does not claim quadratic direct evaluation is a fast algorithm.

### A tiny example by hand

Multiply polynomials A(x)=1+2x and B(x)=3+4x. Direct coefficient multiplication gives C(x)=3+10x+8x^2. Evaluate at four complex fourth roots of unity: 1, -i, -1, i. Here i is the imaginary unit satisfying i^2=-1.

| x | A(x) | B(x) | Product C(x) |
|---|---|---|---|
| 1 | 3 | 7 | 21 |
| -i | 1-2i | 3-4i | -5-10i |
| -1 | -1 | -1 | 1 |
| i | 1+2i | 3+4i | -5+10i |

> [!pause] Why is the value at x=1 equal to the sum of the product coefficients?
> Every power of one equals one.

It gives 3+10+8=21. At x=-1, it gives 3-10+8=1. These two values together determine the sum of the even coefficients and the odd coefficient. The other two points provide the remaining information to distinguish the two even positions.

The original decimal numbers represented by coefficient vectors [1,2] and [3,4] are 21 and 43. After recovering coefficients [3,10,8], a decimal carry pass yields [3,0,9], printed as 903.

### The precise version

For a sequence of N coefficients a[j], define a discrete Fourier transform using the complex root of unity with angle -2*pi/N. Its k-th transformed value is the sum of a[j] times that root raised to k*j, for all j from zero to N-1. The inverse uses the positive angle and divides every resulting coefficient by N.

The direct implementation below computes these sums with nested loops. It uses long double complex arithmetic, so results are approximate. For the tiny decimal inputs used in this demonstration, rounding to the nearest integer recovered the tested exact coefficients. Stability and precision for very large products require a more careful implementation and analysis.

{{code: ALG-02/big.hpp region=dft}}

Pad the two input coefficient sequences with zeros to a length N at least n+m-1, where n and m are their original lengths. The code uses n+m rather than n+m-1, which is also sufficient. Transform both padded sequences. Multiply the corresponding transformed values. Apply the inverse transform and round the real parts to integers. Finally use decimal normalisation.

{{code: ALG-02/big.hpp region=school}}

The direct coefficient implementation provides an independent baseline. In the project stress driver, the direct transform is only tested on small combined digit lengths; the full Karatsuba method is tested on larger generated lengths. This distinguishes the demonstration's verified numeric scope from a production FFT multiplier.

### Why it works

First, polynomials of degree less than N are uniquely determined by their values at N distinct points over the complex numbers. If two such polynomials agreed at those N points, their difference would have N distinct roots. A nonzero polynomial of degree at most N-1 cannot have N roots. Hence the difference must be the zero polynomial. This establishes uniqueness of interpolation.

The N-th roots of unity are special distinct points. Each has the form omega^k with omega raised to N equal to one. A sum of powers has a useful cancellation property. For an integer t, the sum over k of omega^(kt) equals N if t is a multiple of N, and zero otherwise. When t is a multiple of N, each term equals one. Otherwise the sum is a geometric series with ratio not equal to one but whose N-th power is one; the numerator 1-ratio^N vanishes.

Substitute the forward transform into the inverse formula. The coefficient at index j becomes a sum over original coefficient indices. Each original coefficient at index l is multiplied by the average of omega^(k(l-j)) over k. This average is one when l=j within the index range zero through N-1, and zero for all other pairs. All coefficients except a[j] cancel, so the inverse recovers the original sequence in exact arithmetic.

For multiplication, the transformed A and B values are evaluations at the same roots of unity. Multiplying corresponding evaluations gives C(omega^k) because polynomial multiplication evaluated at any point equals multiplication of the separate evaluations. The product polynomial's degree is at most (n-1)+(m-1)=n+m-2, so padding to N>=n+m-1 ensures its degree is less than N. The inverse representation therefore recovers its true coefficients in exact arithmetic.

If N is too small, powers differing by N have the same values at every N-th root because omega^N=1. Their contributions wrap around modulo N. The transformation then recovers cyclic convolution instead of the full coefficient product. Zero padding prevents that wraparound by ensuring no true product degree reaches N.

### Where the fast improvement comes from

Assume N is a power of two. Split a polynomial A(x) into its even-index and odd-index coefficients: A(x)=E(x^2)+x O(x^2). Evaluating at a root of unity omega^k uses E and O evaluated at omega^(2k). These squared roots form a set of N/2 roots. Moreover the points omega^k and omega^(k+N/2) are negatives of one another, and their squares agree.

So two recursive transforms of length N/2 provide all values of the even and odd coefficient polynomials that are needed. Combine each paired result using one multiplication by the appropriate root and two additions or subtractions. This costs O(N) operations at that level.

The recurrence is T(N)=2T(N/2)+O(N), giving O(N log N) arithmetic work. That is the fast Fourier transform. The direct transform in the code still uses O(N^2) work, but it implements the same mathematical transformation without the recursive improvement. It serves as a way to see and test the representation change before studying butterfly operations and efficient implementation.

A complete FFT multiplication usually chooses a supported transform length at least n+m-1, often the next power of two. It transforms both inputs, multiplies values pointwise, applies an inverse fast transform, rounds coefficients if using floating arithmetic, and normalises decimal carries. Alternative number-theoretic transforms use suitable modular roots of unity to avoid floating-point error, with bounds ensuring exact coefficient reconstruction.

### What it costs

Schoolbook multiplication for equal-length n-digit numbers takes O(n^2) digit products. Karatsuba takes O(n^log2(3)) coefficient work. A fast-transform approach can reach O(N log N) arithmetic operations for a padded length N=O(n) when its transform implementation and arithmetic model support that bound.

The direct demonstration takes O(N^2) complex operations for each transform. It is not a speed improvement over schoolbook convolution, and complex operations have substantial constants. Its value is instructional: it verifies the mathematical value-representation identity on small inputs.

A fast transform needs storage for transformed arrays and their result. Typical in-place transform implementations use O(N) storage beyond a small amount of working state, although implementation choices vary. Floating-point error depends on the coefficient magnitudes, transform length, operation sequence and precision type. Correct rounding is not guaranteed merely by using a fast algorithm or long double. For exact large integer multiplication, establish an error bound or use an exact modular strategy with enough moduli.

### Example problem E1: Why padding matters

Consider A(x)=1+x and B(x)=1+x. Their product is 1+2x+x^2. If we evaluate at only the two square roots of unity, x=1 and x=-1, then x^2 equals one at both points. The two evaluations are four and zero.

Trying to reconstruct a length-two coefficient vector yields cyclic convolution [2,2]. The coefficient of x^2 has wrapped into the constant coefficient because the two points cannot distinguish x^2 from one. That is not the true polynomial [1,2,1]. Pad to a length at least three, or to four for a power-of-two FFT implementation. The distinct evaluation points then provide enough information to distinguish all coefficients.

For decimal multiplication, A and B represent the number eleven. The correct product is 121, whose reversed digits are [1,2,1]. The insufficient transform length would give the wrong integer. This tiny example is an effective padding regression test.

### Example problem E2: From convolution to decimal output

Multiply decimal numbers 99 and 99. Their coefficient vectors are [9,9] each. The exact raw convolution is [81,162,81]. An exact evaluation-and-interpolation method recovers these raw coefficients. A floating transform might return values extremely close to these integers. If rounding is justified for the chosen numeric range, round each coefficient.

Then carry from the low end. Position zero stores one, carry eight. Position one has 162+8=170, stores zero, carry seventeen. Position two has 81+17=98, stores eight, carry nine. Append nine. The final digits print as 9801.

This carry stage is essential. Polynomial convolution coefficients are not yet ordinary decimal digits. If the recovered coefficients cannot be trusted as exact integers, the carry may propagate even a one-unit error to another position. Verify the transform method against exact coefficient multiplication before relying on it for big integer output.

### Example problem E3: Selecting a multiplication method

Suppose a contest problem asks for the product of a few numbers with at most a hundred digits each. Schoolbook multiplication is straightforward and its operation count is manageable. Another task asks for two 20,000-digit products repeatedly, where quadratic work may be too expensive. Karatsuba is a useful intermediate choice, and a fast transform may fit even larger sizes with a correct implementation.

If only the result modulo a small prime is required, it may be much cheaper to parse each number modulo that prime and multiply the residues. That is not big-integer convolution. Decide what output is required before implementing a powerful multiplication method. Also check whether the contest toolchain provides a reliable arbitrary-precision type or library and whether using it is permitted by the problem.

### Where the picture breaks

The machine settings are complex roots of unity, not arbitrary sample temperatures. The fast algorithm needs their special recursive structure. Evaluating at arbitrary distinct points can still allow interpolation but lacks this particular fast transform. Real floating-point calculations also introduce error that the exact polynomial identity does not account for.

### Mistakes and misconceptions

> [!watch] A transform that is too short
> Two numbers with 2 digits have a product with 3 coefficients. With the length 2 the last one falls onto the first: `3 + 8` instead of 3 and 8. The length must be at least `n + m − 1`, rounded up to a power of two.

> [!watch] Multiplying the coefficient lists place by place
> `(1 + 2x)(3 + 4x)` is not `3 + 8x`. The true product is `3 + 10x + 8x²`, and the 10 comes from the two cross products. Place by place works only with **values** at the same point, that is, after the transform.

> [!watch] Forgetting to divide after the way back
> With `N = 4` the inverse transform gives 12, 40, 32, 0. Each entry is four times too large. Divide all entries by `N`. A test with small numbers shows it at once.

> [!watch] Taking the simple transform for the fast one
> Two nested loops over `N` compute the right values, but for `N = 2^20` they need 10^12 steps. That is slower than the school method. Only splitting into even and odd places brings it down to `N log N`.

> [!watch] Printing the coefficients as digits
> `21 · 43` gives the coefficients 3, 10, 8. Written from the highest place, that reads `8103`. After carrying it is `903`. The transform multiplies polynomials; turning them into a number is your job.

> [!watch] Relying on the rounding
> With a million digits in base 10^5 a coefficient reaches 10^16, more than a `double` holds exactly. The rounded value is then off by one or more. Use a smaller base, split the numbers, or use a number-theoretic transform.

> [!watch] Not asking what is really needed
> "The product modulo 10^9 + 7" needs no big numbers at all: reduce both factors while reading. And a long number times a small one is a single loop. Look at the wanted result before you write a transform.

### Check yourself

Why evaluate polynomials before multiplying?

<details class="answer">
<summary>Pointwise product</summary>

At each chosen point, C(x)=A(x)B(x).

</details>

How many points are sufficient for a polynomial of degree at most d?

<details class="answer">
<summary>Uniqueness</summary>

`d + 1` different points. Two polynomials of degree at most `d` that agree there are equal.

</details>

What padding length is required for inputs of sizes n,m?

<details class="answer">
<summary>Product degree</summary>

At least `n + m − 1`, the number of coefficients of the product. For 2 and 2 digits that is 3; for the FFT take the next power of two, 4.

</details>

What happens if the transform length is too short?

<details class="answer">
<summary>Power wraparound</summary>

Coefficients at the places `k` and `k + N` fall together. The high end of the product is added to the beginning, and the result is wrong without any message.

</details>

What recurrence gives the fast transform?

<details class="answer">
<summary>Split by even and odd indices</summary>

`T(N) = 2 T(N/2) + O(N)`, the same as in merge sort, so `N log N`.

</details>

Why still carry after inverse transform?

<details class="answer">
<summary>Raw coefficients</summary>

The transform multiplies polynomials, not numbers. A coefficient may be 81 or more, but a digit is at most 9. Only the carries turn the list into a number.

</details>

### Change one thing

For polynomials [1,1] and [1,1], compare a length-two transform to a length-four transform. The first folds the degree-two coefficient into degree zero, while the padded transform distinguishes all three true coefficients [1,2,1].

### Variants and extensions

The advanced transform lesson develops FFT butterflies and modular NTT roots. Karatsuba and direct coefficient multiplication remain valuable baselines for testing those algorithms, especially around padding lengths and carry-heavy inputs.

### Verified program outputs

The finished program printed these values. The inputs are small, so you can check a row on paper.

{{trace: ALG-02/04.trace.md}}

### Quick recap

Fast multiplication can change from polynomial coefficients to evaluations at roots of unity, multiply corresponding values, and transform back. Correct padding prevents wraparound, and safe coefficient recovery must precede decimal carrying.
