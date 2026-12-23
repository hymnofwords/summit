---
id: ALG-02.03
title: "Karatsuba"
level: L5
hard: false
prereqs: [ALG-02.02]
cues: ["Karatsuba"]
---

> [!story]
> Two huge decimal numbers have tens of thousands of digits each. Schoolbook multiplication performs a product for every pair of digits. Splitting each number into two halves may feel promising: multiply four smaller pairs and combine them. But four half-size multiplications give the same quadratic growth. Karatsuba discovered an algebraic identity that needs only three half-size multiplications, changing the exponent of the running time.

### The picture

> [!picture] Two boxes split into upper and lower bundles
> Each large number is divided into a high bundle and a low bundle. Their product has low-low, high-high and two mixed terms. Instead of calculating the two mixed products separately, multiply the sum of the bundles from each box, then subtract the low-low and high-high products already known.
>
> | In the situation | In the method |
> |---|---|
> | low bundle | a0 or b0 |
> | high bundle | a1 or b1 |
> | product of bundle sums | middle helper product |
> | subtract already known products | recover cross terms |

![The product splits into low, middle and high coefficient blocks; three recursive products recover all four pair terms.](img/03.svg)

### The idea in plain words

Split each digit vector near its midpoint. Multiplying the low halves gives the low part of the product. Multiplying the high halves gives the high part. The middle part is the sum of the two cross products. Compute that sum indirectly by multiplying the sums of the low and high parts and subtracting the two known products.

Repeat recursively. Stop when the vectors are small and use schoolbook multiplication. The savings come from changing four recursive calls into three while paying only linear work to combine their results.

### A tiny example by hand

Multiply 1234 by 5678. Split at two decimal digits, so B=100. Write A=12B+34 and C=56B+78.

| Product | Calculation | Value |
|---|---|---:|
| low z0 | 34*78 | 2652 |
| high z2 | 12*56 | 672 |
| combined z1 | (34+12)*(78+56)=46*134 | 6164 |
| cross | z1-z0-z2 | 2840 |

> [!pause] Can you verify the mixed term independently?
> Compute 34*56 + 12*78.

The two products are 1904 and 936, summing to 2840. The Karatsuba identity recovered the same value from only one new multiplication after obtaining z0 and z2.

The full result is z2*B^2 + cross*B + z0, giving 6720000+284000+2652=7006652. Carrying is implicit in this ordinary arithmetic. In a many-digit implementation we accumulate raw coefficients at the correct offsets before normalising.

### The precise version

Think of the input digit vectors as polynomial coefficients from low degree to high degree. If the length is n, pad both vectors with high zeros to the same power-of-two length. Split into halves of size m=n/2: a contains low half al and high half ah, and b contains bl and bh. A shift by m places corresponds to multiplication by x^m in polynomial notation.

Recursively compute low=al*bl and high=ah*bh. Compute the coefficient-wise sums al+ah and bl+bh, then recursively multiply them to obtain middle. Recover cross coefficients by subtracting low and high from middle. Construct the result vector with low at offset zero, cross at offset m and high at offset 2m. Add into overlapping positions because the polynomial terms may occupy the same coefficient.

{{code: ALG-02/big.hpp region=karatsuba}}

The internal equal-length function operates on unnormalised coefficient vectors, which can have entries greater than nine after adding low and high halves. They are polynomial coefficients, not canonical decimal digit vectors. For n<=32 it uses the direct coefficient multiplier. Do not call normalise inside the recursive steps; carrying changes the coefficient representation and would interfere with direct offset composition if mixed with raw-polynomial arithmetic. Normalise the nonnegative final product once.

{{code: ALG-02/big.hpp region=school}}

The public multiply_fast routine accepts canonical nonnegative decimal digit vectors, pads to an equal power-of-two length, invokes the recursive routine, then normalises and trims. Check the digit-count bound before choosing this implementation. Our exercise uses lengths at most 20,000. The coefficient type is signed 64-bit to allow subtraction of low and high helper coefficients safely.

### Why it works

The algebraic identity is distributivity. Write the input polynomials as A=A0+x^m A1 and B=B0+x^m B1. Their product is

A0B0 + x^m(A0B1+A1B0) + x^(2m) A1B1.

Call the first product Z0 and the last product Z2. The product of the coefficient-wise sums is

(A0+A1)(B0+B1)=A0B0+A0B1+A1B0+A1B1.

Subtract Z0 and Z2 from this expression. The remaining polynomial is exactly the middle cross term A0B1+A1B0. Therefore the three computed products determine the full product. This argument is valid over integer coefficients because addition and subtraction distribute with multiplication.

Prove the recursive implementation by induction on the padded length. At the base case, the schoolbook coefficient algorithm computes every pair contribution exactly once, so it returns the correct polynomial product. For a larger power-of-two length, both halves have length n/2. The three recursive products therefore return their correct coefficients by the induction hypothesis. The code adds low at offset zero, cross at offset m and high at offset 2m, exactly matching the algebraic expansion. Thus the full coefficient vector is correct.

Any trailing zero coefficients in a product do not affect the represented polynomial or decimal integer. Padding the original inputs with high-order zero coefficients also does not change their values. Consequently, after evaluating the product polynomial at ten and normalising its coefficients, the returned decimal digit vector represents the original pair's exact integer product.

The subtraction middle-low-high may look dangerous if a coefficient becomes negative. For this algorithm with nonnegative original digits and coefficient-wise additions, the full cross term is a sum of products of nonnegative coefficients. It is therefore nonnegative mathematically. Intermediate subtractions are performed in a signed type, and the final raw product coefficients are nonnegative. If you later adapt the code to truly signed polynomial coefficients, the decimal normalisation function's nonnegative assumption no longer automatically holds. Establish a separate carry and sign treatment.

### What it costs

For equal padded length n, the recurrence is T(n)=3T(n/2)+O(n). The O(n) work includes splitting vectors, adding corresponding halves, subtracting cross coefficients, and combining results. In the code there are several allocated vectors, so the constant factor includes allocations and copying.

At recursive depth d, there are 3^d calls of length n/2^d. Their total linear combination work is proportional to 3^d*n/2^d = n*(3/2)^d. The sum grows geometrically and is dominated by the deepest levels. With depth about log2 n, the deepest contribution scales as n^(log2 3), approximately n^1.585. Thus the running time is O(n^1.585), an asymptotic improvement over n^2.

This does not mean Karatsuba is faster for every input length. For small vectors, recursive calls, allocations and coefficient additions may cost more than direct multiplication. The base threshold of 32 in the code is a reasonable teaching choice, not a universally optimal benchmark. Measure representative input lengths if performance matters.

Peak temporary storage of this straightforward recursive implementation is O(n) at once along a recursive call path because the problem sizes form a geometric series and completed sibling products are retained only at their current levels. The total allocated work over the full execution is larger. Reusing buffers can improve constants at the cost of more complex code.

To bound coefficients, note that coefficient-wise sums at recursion depth d can combine at most 2^d original decimal digits, so their magnitude is at most 9*2^d. With padded n<=32768 for original lengths up to 20,000, even a conservative upper bound for a raw product of two such coefficient sequences is 81*n*n, around 8.7*10^10. Signed 64-bit arithmetic comfortably accommodates that bound and the handful of additions and subtractions used to combine products. This bound is deliberately generous for decimal teaching digits. A base of 10^9 would require a new calculation and may exceed 64 bits.

### Example problem E1: Unequal input lengths

Multiply a 37-digit number by a 5-digit number. The equal-length implementation pads both to length 64, including leading zero limbs in the shorter magnitude. The recursion still produces the exact product, because the added coefficients are zero. After normalising and trimming, the output length is at most 42 decimal digits.

However, padding can create wasted work for highly unequal lengths. Schoolbook multiplication of one huge operand by a single digit is linear in the larger length. Padding both to an enormous equal length and using Karatsuba would be slower. For an efficient hybrid implementation, check whether one operand is very short and use schoolbook multiplication in that case. Our teaching routine uses an equal padded length to make the recurrence and combination easy to inspect.

### Example problem E2: Cancellation in a polynomial product

Take coefficient vectors [1,2] and [3,4], representing polynomials 1+2x and 3+4x. The direct product is 3+10x+8x^2.

Split each into single coefficients. Z0=1*3=3, Z2=2*4=8 and Z1=(1+2)*(3+4)=21. The cross term is 21-3-8=10, matching the x coefficient. No decimal carries are applied at this polynomial stage. If evaluating at x=10 to multiply decimal values 21 and 43, the result is 3+100+800=903. A carry pass converts [3,10,8] to [3,0,9].

This tiny case exercises the same algebra as the recursive code without hiding it behind a large product. Test helper functions on such examples, then compare the entire multiplier against an independent decimal implementation and a trusted arbitrary-precision test oracle.

### Example problem E3: Why four calls do not help

A naive divide-and-conquer multiplier also splits each vector in half. It recursively obtains low-low, high-high, low-high and high-low, then shifts and adds. Its recurrence T(n)=4T(n/2)+O(n) still produces n^2 growth: at depth log2 n there are 4^log2 n=n^2 leaf calls.

Karatsuba's improvement is not the split by itself. It removes one of the four calls using the identity. The linear combination work is worthwhile because the recursive branching factor shrinks. This observation is a useful pattern in divide-and-conquer algorithms: when subproblems overlap algebraically, seek a way to derive a missing result from already computed results.

### Where the picture breaks

The two boxes suggest that each half remains a normal decimal number. The internal routine works on raw coefficients, and adding halves can produce entries greater than nine. The composition uses polynomial offsets. Carry only after the final coefficient vector is recovered under this implementation.

### Mistakes and misconceptions

> [!watch] Computing all four products
> Four products of half the length give `T(n) = 4 T(n/2) + O(n)`, which is `n²` again, with more overhead than the school method. The gain comes only from replacing the two cross products by **one** product of sums.

> [!watch] Forgetting to subtract the two known products
> `46 · 134 = 6164` contains the low and the high product as well. If you use it as the middle, `1234 · 5678` becomes 7,339,052 instead of 7,006,652. The middle is `6164 - 2652 - 672 = 2840`.

> [!watch] Shifting the middle too far
> Low times high carries the factor `B` once, high times high twice. So the middle belongs at place `m`, the high part at `2m`. With the middle at `2m`, 2840 is added to the ten-thousands, and the product is far too large.

> [!watch] Assigning instead of adding
> The low part occupies the places 0 to `2m - 2`, and the middle begins at `m`. They overlap. With `=` the middle deletes half of the low part. Every part must be **added** with `+=`.

> [!watch] Carrying in the middle of the recursion
> A carry can make a part one place longer, and its values no longer fit the planned shifts. The subtraction of the known parts also relies on raw sums. Let the recursion work with plain coefficients, and carry once at the very end.

> [!watch] Choosing a base without checking the bound
> In the sums of low and high parts the digits double at each level. A place of the product can collect `n` products of such digits. With a base of 10^9 that overflows at once. Compute the bound: number of digits times the square of the largest digit.

> [!watch] Padding very different lengths
> 100,000 digits times 5 digits: padded to equal length, Karatsuba needs millions of steps. The school method needs 500,000. Use Karatsuba only when both numbers are long, and switch to the simple loop below about 32 digits.

### Check yourself

Which three products are needed?

<details class="answer">
<summary>Use the identity</summary>

Low times low, high times high, and (low + high) times (low + high). From the third you subtract the first two, and the middle part is left.

</details>

What offset is used for cross coefficients?

<details class="answer">
<summary>One half length</summary>

`m`: exactly one of the two factors carries the shift.

</details>

What is the recurrence?

<details class="answer">
<summary>Three smaller calls</summary>

`T(n) = 3 T(n/2) + O(n)`: three half-size products and some additions.

</details>

What exponent does that imply?

<details class="answer">
<summary>Count leaves</summary>

`log2 3 ≈ 1.585`. Three problems of half the size: doubling the length makes the work three times as large, not four times.

</details>

Why pad with high zero coefficients?

<details class="answer">
<summary>Equal balanced halves</summary>

Zeros at the top do not change the number. But they make both lengths equal, so that both are split at the same place.

</details>

Why carry only at the end?

<details class="answer">
<summary>Preserve raw composition</summary>

The formula combines coefficients at fixed places. If carries were done before, the places would no longer fit and values could become negative. One pass at the end is enough.

</details>

### Change one thing

For input halves A0=5,A1=1 and B0=7,B1=2, low is 35, high is 2, and combined is (5+1)*(7+2)=54. Cross is 54-35-2=17. The unnormalised coefficient vector [35,17,2] at base ten represents 15*27=405; carrying gives [5,0,4].

### Variants and extensions

Toom-Cook approaches generalise the idea by splitting numbers into more blocks and using several evaluations to recover coefficients. FFT-based multiplication uses a faster evaluation and interpolation structure for even larger instances. Both still require careful arithmetic bounds and normalisation.

### Verified program outputs

The finished program printed these values. The inputs are small, so you can check a row on paper.

{{trace: ALG-02/03.trace.md}}

### Quick recap

Karatsuba uses three half-sized polynomial products. Recover the cross term from the product of half-sums minus low and high, compose shifted coefficients, then normalise the decimal result.
