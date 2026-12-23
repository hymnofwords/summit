---
id: ALG-02.02
title: "Subtracting and multiplying big numbers in C++"
level: L5
hard: false
prereqs: [ALG-02.01]
cues: ["subtract and multiply in C++"]
---

> [!story]
> A billing system stores huge decimal amounts. Sometimes it must calculate the difference between two amounts, and sometimes multiply two unit counts. The addition routine from the previous lesson already knows how to carry into higher positions. Subtraction introduces the opposite movement, borrowing from higher denominations. Multiplication begins with many products contributing to the same decimal position before a carry pass produces normal digits.

### The picture

> [!picture] Long arithmetic on the classroom board
> Align the columns by their units digits. For subtraction, borrow one ten when the current digit is too small. For multiplication, every pair of input digits contributes to a particular output column. Add all contributions that land in that column, then exchange groups of ten for higher places.
>
> | In the situation | In the method |
> |---|---|
> | borrowing a ten | subtract one from the next input column through a borrow flag |
> | digit pair at positions i,j | contribution to position i+j |
> | uncarried column total | polynomial coefficient |
> | carrying along columns | normalisation |

![Digit products for 23 times 45 accumulate at positions zero through two before normalising the carries.](img/02.svg)

### The idea in plain words

Compare magnitudes before subtracting. Subtract the smaller nonnegative magnitude from the larger, carrying a borrow flag from low digits to high digits. If the original first number was smaller, attach a minus sign to the magnitude afterward.

For multiplication, create a vector of unnormalised totals. Each digit a[i] multiplied by digit b[j] contributes to position i+j, because the product of their place values is 10^(i+j). After accumulating all digit-pair products, propagate carries from low positions to high positions.

### A tiny example by hand

Subtract 1002-87. Store vectors a=[2,0,0,1] and b=[7,8].

| Position | a digit | b digit | Borrow in | Raw subtraction | Output | Borrow out |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 2 | 7 | 0 | -5 | 5 | 1 |
| 1 | 0 | 8 | 1 | -9 | 1 | 1 |
| 2 | 0 | 0 | 1 | -1 | 9 | 1 |
| 3 | 1 | 0 | 1 | 0 | 0 | 0 |

The result vector before trimming is [5,1,9,0]. Its canonical form [5,1,9] prints as 915.

> [!pause] What would happen if the final borrow remained one?
> It means the first magnitude was smaller than the second, contrary to the subtraction routine's precondition.

Now multiply 23*45. The reversed vectors are [3,2] and [5,4].

| Pair | Product | Position |
|---|---:|---:|
| 3*5 | 15 | 0 |
| 3*4 | 12 | 1 |
| 2*5 | 10 | 1 |
| 2*4 | 8 | 2 |

The raw coefficient vector begins [15,22,8,0]. Normalize from low to high. Position zero stores five and carries one. Position one receives 23, stores three and carries two. Position two receives ten, stores zero and carries one. Position three stores one. The result is 1035.

### The precise version

Canonical magnitudes compare first by number of digits, then by inspecting equal-length vectors from the most significant end. The first differing digit determines the larger magnitude. If every digit agrees, the numbers are equal.

For nonnegative magnitude a>=b, process every position of a. Compute raw=a[i] minus the corresponding b digit (or zero) minus the incoming borrow. If raw<0, add ten and set outgoing borrow to one. Otherwise set borrow to zero. Append the normalized digit. At the end, a remaining borrow signals an invalid magnitude ordering. Trim high zeros.

{{code: ALG-02/big.hpp region=subtract}}

The difference wrapper compares the canonical magnitudes. If a<b it computes subtract(b,a), prints that magnitude and prefixes a minus sign. Otherwise it prints subtract(a,b). This ensures zero is printed without a negative sign.

For multiplication, allocate a zero-filled vector of length a.size()+b.size(). Accumulate a[i]*b[j] at index i+j. This covers every digit pair exactly once. The largest index reached by a raw product is n+m-2. One extra slot allows carrying. Normalize the coefficient vector after all products have been accumulated.

{{code: ALG-02/big.hpp region=school}}

The normalise function assumes the input coefficients are nonnegative integers representing a nonnegative integer and that additions with carry fit I64. It handles any remaining carry by appending base-ten digits. It trims high zeros before returning. The code's schoolbook multiplication is intended for moderate digit counts.

### Why subtraction works

At position i we need to subtract the b digit and any borrow inherited from the preceding position. If the raw difference is negative, add ten to make it a valid output digit and borrow one unit from the next position. This operation preserves the represented arithmetic difference because adding 10*10^i to the current column is compensated by subtracting 10^(i+1) from the next column.

For a precise invariant, after processing positions zero through i-1, let A_i and B_i be the low-i-digit values of the operands, C_i the produced low output digits, and borrow the flag entering position i. Then A_i-B_i=C_i-borrow*10^i. Initially i=0 and all quantities are zero. Adding the i-th column and normalising the raw value establishes the same equation at i+1. At the end all input digits are included. If a>=b, their full difference cannot be negative, so final borrow is zero. Therefore the output represents the exact difference.

Magnitude comparison is also justified by place values. A canonical longer positive decimal vector has a nonzero higher place and is larger than any number with fewer digits. For equal lengths, the first differing digit from the high end outweighs every possible difference of lower digits. Thus comparing length then high-to-low digits gives the exact order.

### Why multiplication works

Write A=sum a[i]10^i and B=sum b[j]10^j. Distributivity gives

A*B = sum over all i,j of a[i]b[j]10^(i+j).

Group the terms with the same exponent t=i+j. The coefficient c[t] is the sum of the digit products with that exponent. Our nested loop computes exactly this coefficient vector. Although an entry can exceed nine, the place-value expression still represents the exact integer product.

Carrying does not change that integer. At each column, take the coefficient plus incoming carry and write it as ten times quotient plus remainder. Keep the remainder and carry the quotient to the next place. The same invariant from addition establishes that every normalised digit is correct. Since all raw coefficients are nonnegative and their represented number is finite, carrying eventually terminates.

The coefficient vector is closely related to polynomial multiplication. If a and b are viewed as polynomial coefficients, c is their convolution. Evaluating those polynomials at ten gives the integer product. Carrying converts the raw polynomial coefficients back into decimal digits. This connection is the basis of faster multiplication methods in the next lesson.

### What it costs

Magnitude comparison and subtraction each take O(max(n,m)) time. Both use O(max(n,m)) result storage. Schoolbook coefficient accumulation examines n*m digit pairs, so takes O(nm) time. Normalising and printing visit O(n+m) positions. The total space for the result and operands is O(n+m).

For decimal digits, each pair product is at most 81. A raw coefficient sums at most min(n,m) products, so it is at most 81*min(n,m). With n and m at most 20,000, that is 1,620,000, easily fitting signed 64-bit even when adding carry. In a larger base such as 10^9, each pair product can approach 10^18. Summing many such products before normalisation can overflow 64 bits. Use wider arithmetic or normalise appropriately during accumulation. A large base reduces digit count but changes arithmetic bounds.

Two 10,000-digit numbers produce a hundred million digit products by the schoolbook method. Whether that is acceptable depends on the time limit, language and implementation. For very long operands, divide-and-conquer multiplication or transform methods can be substantially better. Learn the basic representation first, because every later method still needs correct sign, length and carry handling.

### Example problem E1: Comparing balances with leading zeros

Subtract input string 00087 from 1002. Canonical normalisation converts the first to magnitude 87 and the second to 1002. The length comparison shows 1002 is larger. The subtraction trace gives 915.

Now reverse the input order. Compare identifies that 87<1002. Rather than attempting magnitude subtraction with a negative result, calculate 1002-87=915 and prefix a minus sign. The result is -915. If both magnitudes are equal, subtract returns a zero vector. Compare is zero, so no negative sign is attached.

This separation of sign and magnitude is valuable when generalising arithmetic. Multiplication of signed integers can multiply the magnitudes and set a negative sign precisely when the signs differ, provided the product is nonzero. Signed addition with differing signs becomes a magnitude subtraction across the larger and smaller magnitudes.

### Example problem E2: Product by a one-digit factor

Multiply 999 by seven. The raw contributions are [63,63,63,0]. Normalize:
- Position zero, store three, carry six.
- Position one, 69, store nine, carry six.
- Position two, 69, store nine, carry six.
- Position three, store six.

Printed result is 6993, which agrees with 1000*7-7. A one-digit multiplier needs O(n) pair products. A similar bounded-integer multiplication can use a single loop with carry, provided the temporary digit times multiplier plus carry fits. This is useful for computing exact factorials by repeatedly multiplying a growing digit vector by a relatively small integer.

For example, to compute 50!, multiplying the current magnitude by each integer from one through fifty avoids converting those products to fixed-width decimal values. The magnitude grows gradually, and the small-multiplier routine processes the existing digits. Bound the intermediate word product using the chosen base and maximum multiplier.

### Example problem E3: First detect whether a simpler representation works

A problem asks for the product of two long decimal strings modulo 1,000,000,007. Even though the exact product may be huge, the output does not require its digits. Parse each string into its remainder using streamed modular reduction, then multiply the two residues modulo the prime with a safe wide intermediate. For this modulus, the product of two reduced residues fits signed 64-bit.

If the problem instead asks for the most significant hundred digits of the exact product, modular reduction loses that information. A logarithmic approximation might provide a candidate leading part but may fail near rounding boundaries. Understand exactly which digits or comparisons the problem expects before choosing an approximation or truncated calculation.

For exact schoolbook products, compare against an independent native integer oracle when the inputs are small enough. For huge values, use a trusted arbitrary-precision implementation in test tooling. Include multiplication by zero, one, powers of ten, all-nine strings and alternating digits. These cases exercise carry propagation, leading-zero trimming and different lengths.

### Where the picture breaks

Written arithmetic often interleaves carry with each row of products. Our code accumulates raw coefficients first and then carries across them. The mathematical value is the same, but an intermediate coefficient vector is not a canonical digit vector. Its entries can exceed nine and must not be printed directly.

### Mistakes and misconceptions

> [!watch] Subtracting the larger number from the smaller
> For `5 - 8` the digit rule borrows and writes 7, and a borrow is left that nobody pays. Compare first. Then compute `8 - 5 = 3`, and put the minus sign in front.

> [!watch] Losing the borrow at a zero
> `1000 - 1`: the units borrow from the tens, but there is a 0, and it must borrow as well. If you lower only the next digit, it becomes -1, or stays 0. Carry a borrow flag through all places: 0 with a borrow becomes 9, and the flag stays set.

> [!watch] Comparing from the units digit
> For 19 and 21, 9 is larger than 1, and you conclude that 19 is larger. The **highest** place that differs decides. With equal lengths go from the back of the reversed vector to the front.

> [!watch] Putting a digit product in the wrong place
> Tens times hundreds gives thousands: `1 + 2 = 3`. The product of the digits `i` and `j` belongs to the place `i + j`. At place `i` or `j` the products of different sizes would be mixed.

> [!watch] Printing the sums without carrying
> For 23 · 45 the sums by place are 15, 22 and 8. Printed as they are, they read `82215`. Carry first: 5, then `22 + 1 = 23`, so 3, then `8 + 2 = 10`. The product is 1035.

> [!watch] Sums that overflow in a large base
> In base 10^9 a single product is almost 10^18. Ten of them in one place no longer fit into 64 bits. Carry after each addition, or choose a smaller base such as 10^4 for long numbers.

> [!watch] Printing -0
> `5 - 5`, or `-3 · 0`, has the digits `[0]`. If the sign is computed separately, the output reads `-0`. After every operation: if the number is `[0]`, delete the sign.

### Check yourself

What is 1000-1?

<details class="answer">
<summary>Borrow through zeros</summary>

999. The borrow runs through all three zeros and takes the 1 away.

</details>

What is the raw coefficient at position one for [3,2]*[5,4]?

<details class="answer">
<summary>Cross terms</summary>

3*4+2*5=22.

</details>

Why compare lengths first for canonical magnitudes?

<details class="answer">
<summary>Highest place</summary>

Without leading zeros, one more digit means at least ten times the place value. So the longer number is larger, whatever the digits are. Only for equal lengths compare from the top.

</details>

What is the schoolbook multiplication time for n and m digits?

<details class="answer">
<summary>One product per pair</summary>

`O(nm)`, since every digit of one number meets every digit of the other.

</details>

What does normalise do?

<details class="answer">
<summary>Convert coefficients to digits</summary>

It brings the number into its normal form: values of 10 and more are carried to the next place, and zeros at the top are removed. One 0 stays for the number 0.

</details>

Why may a larger base need a wider type?

<details class="answer">
<summary>Coefficient bounds</summary>

Each product can be much larger, and a coefficient accumulates several products.

</details>

### Change one thing

Change 23*45 to 23*40. The low digit of forty is zero, so the only nonzero products contribute to positions one and two. The raw coefficients are [0,12,8,0], carrying gives [0,2,9], and the result is 920.

### Variants and extensions

Subtraction and schoolbook multiplication generalise to arbitrary positive radix with adjusted digit bounds. Signed integers can layer sign rules on top of canonical magnitudes. Division requires a different quotient/remainder algorithm and is outside this lesson's implementation.

### Verified program outputs

The finished program printed these values. The inputs are small, so you can check a row on paper.

{{trace: ALG-02/02.trace.md}}

### Quick recap

Compare canonical magnitudes, subtract with a borrow, and attach a sign when required. Multiplication accumulates pair products at i+j, then normalises every decimal column with a carry.
