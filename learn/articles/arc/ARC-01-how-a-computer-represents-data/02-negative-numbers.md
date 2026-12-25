---
id: ARC-01.02
title: "Negative numbers and two's complement"
level: L0
hard: false
prereqs: [ARC-01.01]
cues: ["two's complement", "negative numbers in binary", "signed integer", "sign bit", "integer overflow", "why int goes negative", "INT_MIN", "INT_MAX", "range of a signed integer", "sign extension", "invert and add one", "signed and unsigned", "wrap around", "absolute value of the smallest integer"]
---

> [!story] The car that went backwards past zero
> An old car has a mileage counter with four wheels. It reads `0000` on the day it leaves the factory. A mechanic turns the wheels back by one click and the counter shows `9999`. He shrugs: on this counter, one before zero is `9999`, two before zero is `9998`. If he agrees to read the high numbers as distances *behind* zero, the same four wheels can now show both directions. Nothing about the wheels changed. Only the agreement changed.

The last lesson stored whole numbers from zero upwards. Real programs need debts, temperatures below freezing and steps to the left. A switch cannot show a minus sign, so a negative number must be some ordinary pattern of bits that everyone agrees to read as negative.

The agreement that nearly every computer uses is called **two's complement**. It looks strange for about five minutes and then turns out to be the neatest possible choice.

### The picture: numbers on a wheel

> [!picture] A counter that wraps round
> Put all the patterns of a fixed width on a wheel. Adding one is a step clockwise.
>
> | On the wheel | In the computer |
> |---|---|
> | one position on the wheel | one bit pattern |
> | a step clockwise | adding 1 |
> | a step anticlockwise | subtracting 1 |
> | going past the top | overflow: the carry is thrown away |
> | the half that starts with a 1 | the patterns read as negative |
> | the seam between 7 and -8 | where signed overflow jumps sign |
>
> **Where the picture breaks.** The wheel suggests that wrapping round is always fine. The hardware does wrap, but in C++ overflowing a signed integer is **undefined behaviour**: the compiler may assume it never happens and remove your check.

![Sixteen four-bit patterns arranged in a circle. Zero is at the top; going clockwise the values rise to 7, then jump to minus 8 and rise to minus 1.](img/wheel.svg)

With four bits there are sixteen patterns. Those that start with 0 read as 0 to 7. Those that start with 1 read as -8 to -1. Walk clockwise from -1 and the next position is 0, which is exactly what -1 + 1 should be.

### The rule in one line

In two's complement, the top bit is worth a **negative** amount. Every other bit is worth what it was before.

For 8 bits the places are:

| place | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|:--|--:|--:|--:|--:|--:|--:|--:|--:|
| unsigned | 128 | 64 | 32 | 16 | 8 | 4 | 2 | 1 |
| signed | **-128** | 64 | 32 | 16 | 8 | 4 | 2 | 1 |

So the pattern `1111 1011` reads as 251 if it is unsigned. Read as signed it is -128 + 64 + 32 + 16 + 8 + 2 + 1 = -5. Same bits, two agreements.

A number is negative exactly when its top bit is 1. That bit is called the **sign bit**.

#### Worked example: reading a signed byte

What is `1001 0110` as a signed byte?

1. The top bit is on, so start at -128.
2. Add the other places that are on: 16, 4 and 2.
3. -128 + 22 = -106.

As an unsigned byte the same pattern would be 150. Notice that 150 - 256 = -106. That is a general shortcut: if the top bit of an `n`-bit pattern is set, subtract $2^n$ from the unsigned value.

### How to negate a number

There is a two-step recipe: **flip every bit, then add one**.

![Five, written 0000 0101, has all its bits flipped to 1111 1010 and then one added, giving 1111 1011, which is minus five.](img/negate.svg)

#### Worked example: making -40

1. 40 is `0010 1000`.
2. Flip every bit: `1101 0111`.
3. Add one: `1101 1000`.

Check with place values: -128 + 64 + 16 + 8 = -40. Correct.

Apply the recipe to `1101 1000` and you get `0010 1000` again. Negating twice returns the original, as it should.

> [!why] Why flip and add one works
> Add a number to its flipped copy. In every column one of them has a 1 and the other a 0, so the result is all ones: `1111 1111`. Adding one more gives `1 0000 0000`, and in 8 bits the leading 1 falls off, leaving zero. So `x + (flipped x + 1) = 0`, which means `flipped x + 1` behaves exactly like `-x`.

### Why this agreement wins

There are simpler ideas. One is to use the top bit as a sign and the rest as the size, so `1000 0101` would mean -5. That is called sign and magnitude. It has two problems. There are two zeros, `+0` and `-0`, and the adding circuit has to inspect signs and decide whether to add or subtract.

Two's complement has one zero, and **addition does not care about signs at all**. The circuit that adds unsigned numbers also adds signed ones. Subtraction is addition of the negated number. One piece of hardware does everything.

Add -5 and 3 as bytes:

```text
    1111 1011     -5
  + 0000 0011      3
  -----------
    1111 1110     -2
```

No special case, no comparison of signs, and the answer is right.

### The range is lopsided

With `n` bits, a signed integer runs from $-2^{n-1}$ to $2^{n-1} - 1$.

| type in C++ | bits | smallest | largest |
|:--|--:|--:|--:|
| `int8_t` | 8 | -128 | 127 |
| `int16_t` | 16 | -32 768 | 32 767 |
| `int` (usual) | 32 | -2 147 483 648 | 2 147 483 647 |
| `long long` | 64 | about -9.2 × 10^18 | about 9.2 × 10^18 |

There is one more negative number than positive. The reason is that zero takes one of the patterns whose top bit is 0. So -128 exists in a signed byte but +128 does not.

This has a sharp edge. Negating the smallest value gives itself: flip `1000 0000` to `0111 1111`, add one, and you are back at `1000 0000`. In code, `abs` of the smallest `int` cannot give a correct answer.

### Overflow

Overflow happens when the true answer does not fit in the width.

In unsigned arithmetic C++ promises wrap-around: the result is the true answer modulo $2^n$. In signed arithmetic the hardware also wraps, but the language makes no promise. A compiler is allowed to reason that `x + 1 > x` is always true for signed `x`, and may delete a test you wrote to catch overflow.

You can detect signed overflow before it happens. To add `a` and `b` safely, check the room that is left:

```text
if b > 0 and a > largest - b   then the sum is too big
if b < 0 and a < smallest - b  then the sum is too small
```

A famous example of the damage overflow can do: the first Ariane 5 rocket was lost in 1996 after a 64-bit floating-point value was converted to a 16-bit signed integer that could not hold it. The code had worked for the older, slower rocket, where the value never grew that large.

#### Example: the midpoint that broke binary search

Many programs found the middle of a range with `(low + high) / 2`. When both are near two billion, `low + high` overflows and the middle becomes negative. The fix is to compute `low + (high - low) / 2`, which never leaves the range.

### Widening a number: sign extension

Sometimes a small signed number has to be copied into a wider one. Copying the bits and filling the new places with zeros would change -5 (`1111 1011`) into 251.

The correct method is **sign extension**: fill the new places with copies of the sign bit.

| value | 8 bits | 16 bits |
|--:|:--|:--|
| 5 | 0000 0101 | 0000 0000 0000 0101 |
| -5 | 1111 1011 | 1111 1111 1111 1011 |

Unsigned numbers are widened with zeros instead, called zero extension. The compiler picks the right one from the type, which is why the type of a variable matters even when the bits are identical.

### Mixing signed and unsigned

This is where many real bugs live. When C++ compares a signed `int` with an `unsigned int`, it converts the signed one to unsigned first. So `-1 < 1u` is **false**, because -1 becomes 4 294 967 295.

The classic form is a loop over the size of a container:

```text
for i from 0 while i <= size - 1
```

`size()` returns an unsigned type. If the container is empty, `size - 1` is not -1 but an enormous number, and the loop reads far outside the data. Compare `i < size` instead, or convert the size to a signed type first.

### Choosing a type

Most overflow bugs are decided before any code runs, when a type is picked. Ask what the largest value can be, then leave room.

#### Example: adding up exam marks

A school has 50 000 students and each mark is at most 100. The total is at most 5 000 000, which fits comfortably in a 32-bit `int`.

Now multiply instead of add. A grid of 100 000 by 100 000 squares has 10 000 000 000 squares. That is about five times more than an `int` can hold, so the product must be computed in 64 bits. Writing the result into a `long long` is not enough on its own:

```text
long long cells = width * height;                  wrong: the product is done in int first
long long cells = (long long)width * height;       right: one side is widened before multiplying
```

The type of an arithmetic result depends on the types of its two sides, not on where the answer is going. This single rule explains a large share of wrong answers in programs that look correct.

Three habits prevent most trouble:

1. Write down the largest input next to each variable while planning.
2. Check products and running totals, not only the final answer. An intermediate value can overflow even when the final one is small.
3. Use unsigned types for bit patterns and for values that are meant to wrap, such as hash values. Use signed types for quantities that you subtract or compare.

Some languages avoid the problem differently. Python integers grow as large as memory allows, so they never wrap, at the cost of speed. Java integers wrap and the language promises it. Rust stops the program on overflow in a debug build. Knowing which behaviour your language has is part of knowing the language.

### Common mistakes

> [!watch] Thinking the sign bit means "put a minus in front"
> `1000 0101` is not -5. In two's complement it is -128 + 5 = -123. The top bit has a negative **value**; it is not a sign that applies to the rest.

> [!watch] Forgetting the add-one step
> Flipping the bits of 5 gives -6, not -5. The flipped pattern is always one short.

> [!watch] Assuming signed overflow wraps
> It does in the hardware, but the compiler may optimise on the assumption that it never happens. Check before the operation, or use a wider type.

> [!watch] Calling abs on the smallest value
> The positive version does not exist in the same type. Convert to a wider type first.

> [!watch] Comparing a signed index with an unsigned size
> The signed value is converted to unsigned and a negative index looks enormous. Turn on compiler warnings; they catch this.

### Check yourself

<details class="answer">
<summary>Read 1111 1111 as a signed byte.</summary>

-1. It is -128 + 127. In every width, all ones means -1.
</details>

<details class="answer">
<summary>Write -1 and -128 as signed bytes.</summary>

-1 is `1111 1111`. -128 is `1000 0000`: only the negative place is on.
</details>

<details class="answer">
<summary>A signed byte holds 127 and you add 1. What pattern results, and what does it read as?</summary>

`0111 1111 + 1 = 1000 0000`, which reads as -128. This is the seam on the wheel.
</details>

<details class="answer">
<summary>Why does the range of a signed 16-bit number stop at 32 767 and not 32 768?</summary>

There are 32 768 patterns with the top bit off, and zero uses one of them. That leaves 1 to 32 767 for the positive values.
</details>

<details class="answer">
<summary>Extend the 4-bit signed value 1010 to 8 bits.</summary>

`1111 1010`. The sign bit is 1, so the new places are filled with ones. Both read as -6.
</details>

<details class="answer">
<summary>What does -7 shifted right by one give on most machines, and why is it not the same as -7 / 2 in C++?</summary>

An arithmetic shift copies the sign bit, giving -4, which rounds down. C++ division rounds towards zero, giving -3.
</details>

### Change one thing

Suppose you shrink the width from 8 bits to 4 and add 6 + 5. Predict the answer before reading on. `0110 + 0101 = 1011`, which in 4-bit two's complement reads as -5. Two positive numbers gave a negative one.

That is the signature of signed overflow, and it is how you recognise it in a debugger: a total that should only grow suddenly appears as a large negative number. When you see that, widen the type.
