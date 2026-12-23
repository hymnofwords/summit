## The 60-second version

**Store large integers as digit vectors because their full values may exceed the machine's integer types.** Read decimal text directly and preserve place values. Reversed digit order makes units line up at index zero, and a carry moves naturally towards higher indices.

Addition processes columns with a carry. Subtraction compares magnitudes and processes columns with a borrow. Schoolbook multiplication sums pair products into raw coefficient positions i+j, then carries. Karatsuba splits each polynomial representation into halves and recovers the cross term using a third recursive product. A transform-based multiplier changes from coefficients to polynomial values and multiplies those values pointwise before reconstructing the coefficients.

The advanced FFT and NTT techniques are developed in a later topic. Here the direct discrete transform is a small mathematical demonstration and independent coefficient check.

## Use this when

A problem requires exact integers larger than fixed-width types can represent. Read them as strings before doing any arithmetic. A representation that already lost digits cannot recover them later.

The problem only needs large integer addition, subtraction or moderate multiplication. Base-ten digit vectors are straightforward to justify and test. For efficiency, larger radix limbs can reduce the number of entries, provided you check carry and product bounds and format internal limbs correctly.

The input operands are long enough that schoolbook multiplication's quadratic work exceeds the allowed resources. Karatsuba's three recursive half-products improve the exponent, although recursive overhead and memory allocation matter in practice. A hybrid can use schoolbook at small sizes or for extremely uneven lengths.

The task involves polynomial convolution or very large multiplication. Evaluation at roots of unity provides a route to fast coefficient convolution. The direct transform is not a speed improvement; the fast transform's divide-and-conquer evaluation is what changes the complexity.

## When you're stuck on a problem like this

1. Check the output precisely. If it only asks for a modular remainder, you may be able to stream the decimal input into that modulus without exact arbitrary-precision multiplication.
2. Define the representation. Use a canonical vector where index zero holds the least significant digit. Retain one zero for magnitude zero and trim only high-order zeros.
3. Establish the base. For decimal base ten, every normalised digit lies in 0 through 9. For a larger base, choose a type that can handle intermediate sums and products, and plan how to print lower limbs with padding.
4. Separate sign from magnitude. Nonnegative operations are easier to prove. For a signed difference, compare magnitudes before subtracting and attach the correct sign afterwards.
5. Write the carry or borrow identity. A carry at position i moves whole groups of the base into position i+1. A borrow compensates a negative digit by reducing the next place. Verify the final carry or borrow.
6. For multiplication, derive the coefficient formula. Every pair of input positions i,j contributes at i+j. Normalize only when the coefficient representation is ready to be printed as ordinary digits.
7. If using Karatsuba, identify low, high and cross coefficients. The cross term equals the product of the half-sums minus low-low and high-high. Shift by the correct half length and add overlapping coefficient blocks.
8. In a transform-based approach, choose enough padded positions, verify inverse scaling and establish numeric accuracy before rounding. Even a one-unit coefficient error can change later carried digits.

Reconstruct each method with very small numbers first. Add 99 and 1 to exercise a carry beyond the original length. Subtract 1000-1 to exercise borrowing through several zeros. Multiply 23 by 45 and write the raw coefficient vector [15,22,8,0]. Normalizing it gives 1035. For Karatsuba, split a two-digit number into one-digit halves and compare the cross identity with direct products. For a transform, multiply [1,1] by [1,1] and check that the required coefficient at degree two does not wrap to degree zero.

Large integers have two separate kinds of bounds. The number of digits determines the eventual memory and time cost. The magnitude of each temporary machine word determines whether arithmetic is defined. A digit of base ten is small, but a raw multiplication coefficient may include thousands of contributions. A larger base has fewer limbs but each contribution can be much bigger. Estimate both before choosing the representation.

## Cheat card

| Operation | Main rule | Work |
|---|---|---|
| canonical magnitude | low digits first, trim only high zeros | O(n) |
| addition | t=a+b+carry; digit=t%B; carry=t/B | O(max(n,m)) |
| subtraction | subtract borrow; if negative add B and borrow one | O(max(n,m)) |
| schoolbook multiply | c[i+j]+=a[i]*b[j]; carry at end | O(nm) |
| Karatsuba | 3 recursive products; cross=middle-low-high | O(n^log2(3)) for equal padded length |
| direct DFT demonstration | evaluate, multiply values, invert | O(N^2) |
| fast transform preview | even/odd decomposition at roots of unity | O(N log N) |

For signed differences, compare canonical magnitudes and print a minus sign only for a nonzero negative result. For coefficient multiplication, the array before carrying is generally not a legal decimal digit vector. For transform multiplication, pad to at least n+m-1 coefficient positions before transforming.

### Book shelf

[[book:CP4-1:96|Competitive Programming 4 Book 1, PDF pages 96-98]] describes large-integer arithmetic. [[book:SHP:73|Shoup, PDF pages 73-89]] develops integer representation and arithmetic bounds. [[book:ERK:58|Erickson, PDF pages 58-59]] explains the three-product multiplication identity. [[book:PAPS:200|Principles of Algorithmic Problem Solving, PDF pages 200-202]] formulates Karatsuba as polynomial multiplication. [[book:KT:257|Kleinberg and Tardos, PDF pages 257-259]] analyses its divide-and-conquer recurrence. [[book:ARN:562|Matters Computational, PDF pages 562-575]] covers splitting methods and transform multiplication. [[book:ADM:504|Skiena, PDF page 504]] discusses arithmetic on very large integers.

### Before practice

The exercises test exact addition, signed difference, long multiplication and raw polynomial convolution before decimal carrying. Include zero, leading zeros, all-nine inputs, very different lengths, negative differences, and coefficient vectors with zero entries at the high end. Compare the outputs against an independent trusted arithmetic implementation for the small tests and selected large tests. For the transform demonstration, compare rounded coefficients against exact pair products and restrict its use to the stated small coefficient domain. The final FFT lesson will need its own accuracy and complexity proof for larger inputs.


### Practice assignment

#### Task 01: Add large amounts

Read two nonnegative decimal integer strings, possibly with leading zeros. Print their exact sum in canonical decimal form.

**Constraints.** Each string contains 1 to 100000 digits.

**Output.** Print the integer, with no unnecessary leading zeros.

**Sample input**

```input
987
65

```

**Sample output**

```output
1052
```

987+65=1052.

<details class="spoiler">
<summary>A hint for task 01</summary>

Align reversed decimal digits and propagate the carry.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0
0

```

```output
0
```

```input
00012
0003

```

```output
15
```

```input
999
1

```

```output
1000
```

```input
1
99999999999999999999

```

```output
100000000000000000000
```

</details>

<details class="spoiler">
<summary>Task 02: Exact balance</summary>

Read two nonnegative decimal integers as strings. Print the exact signed difference first minus second. Leading zeros may appear in the input.

**Constraints.** Each string contains 1 to 20000 digits.

**Output.** Print a canonical signed decimal integer. Print zero without a sign.

**Sample input**

```input
87
1002

```

**Sample output**

```output
-915
```

87-1002=-915.

<details class="spoiler">
<summary>A hint for task 02</summary>

Compare normalized magnitudes before subtracting.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0
0

```

```output
0
```

```input
0002
2

```

```output
0
```

```input
1000
1

```

```output
999
```

```input
900
99

```

```output
801
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Long product</summary>

Read two nonnegative decimal integer strings. Print their exact product. Implement the Karatsuba method or an equally efficient exact multiplication method.

**Constraints.** Each string contains 1 to 20000 digits; leading zeros allowed.

**Output.** Print the canonical product.

**Sample input**

```input
1234
5678

```

**Sample output**

```output
7006652
```

1234*5678=7006652.

<details class="spoiler">
<summary>A hint for task 03</summary>

Use the cross-term identity and normalise only after recovering coefficients.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0
0

```

```output
0
```

```input
00012
00099

```

```output
1188
```

```input
999
999

```

```output
998001
```

```input
1000000000
1

```

```output
1000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Convolution demonstration</summary>

Read n,m followed by n decimal coefficients of A then m coefficients of B, from low degree to high degree. Print the n+m-1 raw convolution coefficients, before decimal carries. Use the direct transform demonstration and verify the rounded result against exact coefficients.

**Constraints.** 1 <= n,m <= 14; each coefficient is an integer from 0 to 9.

**Output.** Print n+m-1 integer coefficients separated by spaces.

**Sample input**

```input
2 2
1 2
3 4

```

**Sample output**

```output
3 10 8
```

For A=[1,2], B=[3,4], the raw product is [3,10,8].

<details class="spoiler">
<summary>A hint for task 04</summary>

Pad sufficiently and round the inverse evaluation results; do not apply decimal carries.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
0
0

```

```output
0
```

```input
1 1
9
9

```

```output
81
```

```input
2 2
1 1
1 1

```

```output
1 2 1
```

```input
3 2
0 0 1
2 0

```

```output
0 0 2 0
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[ALG-02.01]].

Task 02: see [[ALG-02.02]].

Task 03: see [[ALG-02.03]].

Task 04: see [[ALG-02.04]].
