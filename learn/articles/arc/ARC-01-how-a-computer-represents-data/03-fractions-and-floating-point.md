---
id: ARC-01.03
title: "Fractions and floating point"
level: L1
hard: false
prereqs: [ARC-01.02]
cues: ["floating point", "IEEE 754", "why is 0.1 + 0.2 not 0.3", "float and double", "rounding error", "compare floating point numbers", "epsilon", "mantissa and exponent", "NaN", "infinity", "denormal", "precision of a double", "catastrophic cancellation", "fixed point for money"]
---

> [!story] The astronomer and the grocer
> An astronomer writes the distance to a star as 4.1 × 10^16 metres. A grocer writes a price as 2.45. The astronomer does not care about the last metre, and the grocer does care about the last penny. The astronomer's way keeps a few important digits and slides the decimal point as far as needed. The grocer's way fixes the point in place and keeps every digit after it. A computer offers both, and the mistake that catches nearly everyone is using the astronomer's notebook to do the grocer's sums.

Whole numbers are exact: a pattern of bits names one integer and nothing is lost. Fractions are different. There are infinitely many numbers between 0 and 1, and a fixed number of bits can name only a finite set of them. So a computer keeps a selection, and every other value is rounded to the nearest one it has.

This lesson explains which values are kept, why `0.1 + 0.2` does not equal `0.3`, and how to write code that is not surprised by it.

### The picture: scientific notation in binary

> [!picture] Three fields, like a number in a science book
> Scientific notation splits a number into a sign, some significant digits and a power of ten. Floating point does the same in base 2.
>
> | In a science book | In a float |
> |---|---|
> | the minus sign | the sign bit |
> | the significant digits, such as 4.1 | the **fraction** (also called mantissa or significand) |
> | the power, such as 16 in 10^16 | the **exponent**, which here is a power of 2 |
> | keeping only two significant digits | keeping 24 significant bits |
> | sliding the decimal point | the "floating" in floating point |
>
> **Where the picture breaks.** A science book can write 0.1 exactly. Binary cannot, just as decimal cannot write one third exactly.

![The 32 bits of a float holding minus 6.5: one sign bit, eight exponent bits reading 129, and twenty-three fraction bits beginning 101.](img/float.svg)

### Fractions in base 2

Places to the right of the point are worth halves, quarters, eighths and so on.

| place | . | 1st | 2nd | 3rd | 4th |
|:--|:-:|--:|--:|--:|--:|
| worth | | 1/2 | 1/4 | 1/8 | 1/16 |

So binary `0.101` is 1/2 + 1/8 = 0.625.

#### Worked example: converting 0.625

Multiply by 2 and take the whole part each time.

| value | × 2 | bit | keep |
|--:|--:|:-:|--:|
| 0.625 | 1.25 | 1 | 0.25 |
| 0.25 | 0.5 | 0 | 0.5 |
| 0.5 | 1.0 | 1 | 0 |

Reading the bits downwards gives `0.101`. The process ended, so 0.625 is exact.

#### Worked example: converting 0.1

| value | × 2 | bit | keep |
|--:|--:|:-:|--:|
| 0.1 | 0.2 | 0 | 0.2 |
| 0.2 | 0.4 | 0 | 0.4 |
| 0.4 | 0.8 | 0 | 0.8 |
| 0.8 | 1.6 | 1 | 0.6 |
| 0.6 | 1.2 | 1 | 0.2 |

The value 0.2 has come back, so the bits repeat for ever: `0.000110011001100...`. A tenth has no finite binary form. It must be cut off somewhere, and the stored value is slightly more than a tenth: `0.10000000000000000555...` in a 64-bit `double`.

> [!why] Which fractions are exact
> A fraction ends in binary only when its denominator, in lowest terms, is a power of 2. In decimal it ends when the denominator has no prime factors except 2 and 5. So 1/10 ends in decimal and never in binary, because of the factor 5.

### The IEEE 754 format

Almost every processor follows a standard called IEEE 754. The two common sizes are these.

| type | total bits | sign | exponent | fraction | about this many decimal digits | largest, about |
|:--|--:|--:|--:|--:|--:|--:|
| `float` | 32 | 1 | 8 | 23 | 7 | 3.4 × 10^38 |
| `double` | 64 | 1 | 11 | 52 | 15 to 16 | 1.8 × 10^308 |

A normal number has the value

$$(-1)^{sign} \times 1.fraction \times 2^{exponent - bias}$$

Two ideas need explaining. The **leading 1** is not stored. In binary scientific notation the first digit of any non-zero number is 1, so storing it would waste a bit. The **bias** is 127 for a float and 1023 for a double. The exponent field is read as unsigned and the bias is subtracted, so both small and large powers can be written.

#### Worked example: -6.5

1. 6.5 in binary is `110.1`.
2. Move the point to just after the first 1: `1.101 × 2^2`.
3. Sign is 1 because the number is negative.
4. Exponent field is 2 + 127 = 129, which is `1000 0001`.
5. Fraction is the digits after the point, `101`, followed by zeros.

The stored word is `1 10000001 10100000000000000000000`, exactly the picture above.

### The values are unevenly spaced

A float has 24 significant bits (23 stored plus the hidden one). Those bits are the same whether the number is tiny or huge. The exponent only slides them along. So the **gap** between neighbouring values grows with the number.

![A number line where the marks are close together near zero, with the spacing doubling each time the value doubles.](img/gaps.svg)

For a `float`:

- near 1, the gap is about 0.00000012;
- near 100 000 000, the gap is **8**.

That second line has a startling effect. In single precision, `100000000 + 1` gives `100000000`, because 100 000 001 is not one of the available values. A counter stored in a float stops counting at 16 777 216: adding 1 changes nothing.

The useful way to think about precision is **relative**: a float is right to about 7 significant digits and a double to about 15, wherever the number sits.

### Rounding and what it does to sums

Each arithmetic operation computes the exact result and then rounds it to the nearest available value. A single rounding is tiny. The trouble comes from many of them.

```text
0.1 + 0.2 = 0.30000000000000004
0.3       = 0.29999999999999998889776975...
```

Both sides were rounded, in different directions, so `==` says they differ. They agree to 16 digits.

Because of rounding, addition is not associative. `(a + b) + c` can differ from `a + (b + c)`. Adding a long list from the smallest to the largest usually loses less than the other order, because small values get a chance to accumulate before meeting a big one.

**Catastrophic cancellation** is the sharpest problem. Subtract two nearly equal numbers and the leading digits cancel, leaving only the digits that were already uncertain. If `a = 1.2345678` and `b = 1.2345671`, each known to 8 digits, then `a - b = 0.0000007` is known to about one digit.

### Comparing floating-point numbers

Never test computed values with `==`. Test whether they are close enough:

```text
close(a, b) = |a - b| <= max(abs_tol, rel_tol * max(|a|, |b|))
```

The relative part handles large numbers, where the gap between values is big. The absolute part handles numbers near zero, where a relative tolerance would be impossibly strict.

Choosing the tolerance depends on the problem. For answers computed with a `double` in a few thousand steps, `1e-9` is usually a safe choice.

### The special values

IEEE 754 reserves some exponent patterns.

| value | how it arises | behaviour |
|:--|:--|:--|
| +0 and -0 | the sign bit on a zero | compare equal |
| +∞ and -∞ | overflow, or 1.0 / 0.0 | behaves like a very large number |
| NaN, "not a number" | 0.0 / 0.0, square root of -1 | not equal to anything, **including itself** |
| subnormal | numbers too small for the hidden 1 | lose precision gradually, and are often slow |

The NaN rule is a useful test: `x != x` is true only when `x` is NaN. It is also a trap: a NaN in a list breaks sorting, because every comparison with it is false.

### Printing hides the truth

Many people are puzzled because printing a value seems to show that it is exact. Most languages print only as many digits as they think you want. A `double` holding a tenth is shown as `0.1`, although the stored value has many more digits behind it.

To see what is really there, ask for more digits than the type can guarantee. With twenty places, a tenth appears as `0.10000000000000000555`. Printing is a second rounding, this time from binary back to decimal. Two values can look the same on screen and still differ in their last bits, which is why a failing equality test so often seems impossible.

The rule for reporting is the reverse of the rule for computing. Compute with every digit you have. Round only at the moment you show the result, and only to as many places as the measurements deserve. A length measured with a school ruler does not become accurate to fifteen places because a computer divided it.

### When to use something else

Money should not be stored in binary floating point. Store an integer number of pennies, or use a decimal type that your language provides. A total of prices computed with floats can end up a penny wrong, and accountants notice.

**Fixed point** means storing an integer and agreeing where the point is. With two decimal places, 245 means 2.45. Addition is exact, and multiplication needs one extra division to put the point back.

If you need exact fractions, store a numerator and a denominator as integers. It is exact but the numbers grow quickly.

### A case worked through: the average of temperatures

A program reads temperatures to one decimal place and reports whether the average is exactly 20.0. It adds them in a `double`, divides, and tests with `==`.

For the readings 19.9, 20.0 and 20.1 the true average is 20. The computed sum depends on how each reading was rounded on the way in, so the test may pass for one set of readings and fail for another with the same true average. A program that behaves differently for equal inputs is very hard to debug.

#### Example: two repairs

**Repair with a tolerance.** Test `|average - 20| < 1e-9`. The readings have one decimal place, so two different averages differ by far more than the tolerance.

**Repair with integers.** Store each temperature in tenths of a degree: 199, 200, 201. The sum is exactly 600. To ask whether the average is 20.0 degrees, ask whether the sum equals `200 * count`. No division and no rounding happens anywhere.

The second repair is better whenever the input has a fixed number of decimals. It removes the problem instead of managing it.

### Where the errors come from, in one view

| source | what happens | defence |
|---|---|---|
| typing a decimal | the value is rounded on the way in | use integers when the decimals are fixed |
| each operation | the exact result is rounded once | keep the number of operations small |
| adding big and small | the small one is lost in the gap | add small values first |
| subtracting near-equals | leading digits cancel | rearrange the formula |
| converting to integer | the fraction is cut off, not rounded | round first, then convert |

That last row deserves care. Converting `0.29 * 100` to an integer can give 28, because the product is a hair below 29 and conversion throws the fraction away. Use a rounding function before converting.

### Common mistakes

> [!watch] Testing for equality
> `if (x == 0.3)` fails for a value built from 0.1 + 0.2. Compare with a tolerance.

> [!watch] Using float to count
> A float cannot represent every integer above 16 777 216. Count with integers and convert only at the end.

> [!watch] Storing money in a double
> Each price is slightly off, and the errors add up. Use integer pennies.

> [!watch] Using float by default
> Seven digits disappear quickly in geometry or physics. Use `double` unless memory is tight and you have measured the error.

> [!watch] Forgetting that integer division happens first
> In C++, `double half = 1 / 2;` stores 0.0, because `1 / 2` is done with integers before the result is converted. Write `1.0 / 2`.

### Check yourself

<details class="answer">
<summary>Is 0.75 exact in binary?</summary>

Yes. It is 1/2 + 1/4, binary `0.11`.
</details>

<details class="answer">
<summary>Is 0.3 exact in binary? Use the rule about denominators.</summary>

No. 3/10 has a factor of 5 in the denominator, so the bits repeat for ever.
</details>

<details class="answer">
<summary>Why is the bias needed?</summary>

The exponent must be able to be negative for small numbers. Storing exponent plus bias keeps the field unsigned, and also lets positive floats be compared as if they were integers.
</details>

<details class="answer">
<summary>What is 1e16 + 1.0 in a double?</summary>

Still 1e16. Near 10^16 the gap between doubles is 2, so adding 1 rounds back.
</details>

<details class="answer">
<summary>How can you detect a NaN without any library function?</summary>

Compare it with itself. Only NaN makes `x != x` true.
</details>

<details class="answer">
<summary>You add one million copies of 0.1 in a float. Will the answer be 100 000?</summary>

No. The error grows as the running total becomes large compared with 0.1, and in single precision the result drifts visibly from 100 000.
</details>

### Change one thing

Take the sum `0.1 + 0.2` and change the numbers to `0.5 + 0.25`. Predict whether `== 0.75` is true. It is: all three values are exact sums of powers of 2, so no rounding happens at all.

Try one more change and use `0.1 * 3`. The stored tenth is slightly too large, and tripling it gives a value that differs from the stored `0.3` in the last place. The test fails again, for the same reason as before.

The lesson is not that floating point is unreliable. Every operation follows exact rules. The values you typed in decimal were not the values that were stored.
