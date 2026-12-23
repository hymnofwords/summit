---
id: ALG-02.01
title: "Adding big numbers"
level: L5
hard: false
prereqs: [GR-03]
cues: ["big-number add"]
---

> [!story]
> An accounting problem asks you to add two nonnegative integers that each have ten thousand decimal digits. A signed 64-bit integer holds only nineteen decimal digits at most, and even the largest common fixed-width extension is nowhere near the input size. Reading the values with an integer stream extraction loses the number before the algorithm begins. We need a representation that preserves every digit, and an addition routine that works on that representation.

### The picture

> [!picture] A line of labelled coin trays
> Every tray contains zero through nine coins. The rightmost tray has unit coins, the next tray tens, the next hundreds. Whenever a tray contains ten or more, exchange ten coins for one in the next tray. Store the trays from least significant to most significant so that a carry moves forward through the vector.
>
> | In the situation | In the method |
> |---|---|
> | tray contents | one decimal digit |
> | tray denomination | power of ten |
> | ten coins exchanged | carry |
> | most significant empty trays | leading zeros |

![Reversed decimal digit vectors align lower places; a carry moves from a low index to the next higher digit.](img/01.svg)

### The idea in plain words

A large integer in decimal form is a sequence of digits. Store those digits in a vector with the units digit first. To add two numbers, process matching digit positions from low to high, keeping a carry. A missing digit in the shorter number acts as zero. After adding both digits and the incoming carry, store the remainder modulo ten and pass the quotient forward.

The vector can grow by one digit when the last column produces a carry. There is no fixed numeric width limit beyond the memory and time needed to store and process the digits.

### A tiny example by hand

Add 987 and 65. The input strings are aligned at their right ends. Their reversed digit vectors are [7,8,9] and [5,6]. Process the indices in increasing order.

| Index | First digit | Second digit | Carry in | Total | Stored digit | Carry out |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 7 | 5 | 0 | 12 | 2 | 1 |
| 1 | 8 | 6 | 1 | 15 | 5 | 1 |
| 2 | 9 | 0 | 1 | 10 | 0 | 1 |
| after end | - | - | 1 | - | 1 | 0 |

The result vector is [2,5,0,1]. Reading it backwards gives 1052.

> [!pause] Why does the zero at index two need to remain?
> It is the hundreds digit inside the result, not a leading zero. Removing it would change 1052 into 152.

Canonical nonnegative zero is represented by a single digit zero. Leading zeros in the input strings may be discarded, corresponding to zero digits at the back of a reversed vector. Internal zeros must remain.

### The precise version

Read the decimal input as a string. Check that it is nonempty and contains only ASCII digits zero through nine. Reverse the characters into a numeric vector with each digit stored as an integer. Trim zeros from the high-order end while retaining at least one digit.

{{code: ALG-02/big.hpp region=representation}}

This representation is canonical: each positive magnitude has a nonzero final digit, while zero has vector [0]. Print by walking the vector backwards and converting each digit to a character. The function expects normalized digits in the range 0..9. An intermediate coefficient vector from multiplication cannot be printed as if every entry were already one digit.

{{code: ALG-02/big.hpp region=add}}

The addition code assumes canonical nonnegative magnitudes and returns a canonical magnitude. It iterates over the larger length, using zero for missing positions. At each step the maximum temporary total is 9+9+1=19. Therefore the carry is always zero or one, and the arithmetic easily fits a small integer type. The code uses the same wide type throughout its digit representation to support later coefficient operations.

The method treats nonnegative magnitudes. Signed arithmetic can store a separate sign flag. When signs agree, add magnitudes and preserve the sign. When signs differ, subtract the smaller magnitude from the larger, using the sign of the larger magnitude. Normalize zero so it never has a negative sign. The next lesson develops subtraction and signed difference explicitly.

### Why it works

A digit vector a represents the integer sum of a[i] times 10^i over all its indices. Suppose we have processed the first i digit positions of both inputs. The representation invariant is that their contributions at these positions equal the output's already stored low i digits plus carry times 10^i.

Before processing any digit, the sums are zero, no output digits exist and carry is zero. Assume the invariant holds at i. Add the i-th digits of the inputs and the incoming carry. Call this value t. By integer division there are unique integers q and r with t=10q+r and 0<=r<10. Store r at position i and pass q to the next position.

Multiplying the identity by 10^i shows that the contribution t times 10^i equals r times 10^i plus q times 10^(i+1). Therefore the invariant holds at position i+1. The remainder becomes the correct output digit at the current position, and the quotient accounts for every full unit of the next denomination.

After all input positions have been processed, there are no unhandled input digits. The invariant says any remaining carry belongs at the next position. Append it if nonzero. Since both input digits are at most nine and incoming carry at most one, the final carry is at most one. Trimming high-order zero digits preserves the represented number. Thus the printed canonical vector represents the sum exactly.

The same argument works in any integer base B>=2. Replace ten with B, store digits from zero through B-1, and carry quotient and remainder modulo B. Choosing a larger base, such as 10^9, reduces the number of vector entries for large decimal strings. The temporary addition of two limbs and one carry may then require a wider machine type. Printing needs explicit zero padding for every lower limb, because a limb representing a group of nine decimal digits may begin with zeros. Keeping base ten in the teaching version makes every carry and indexing decision visible.

### What it costs

For input lengths n and m, conversion from strings takes O(n+m) time and memory. Addition examines max(n,m) digit positions and possibly appends one carry, so takes O(max(n,m)) time. Printing the result is linear in its number of digits. There is no conversion to a fixed-width integer for the complete number.

A string implementation that repeatedly prepends each new output digit can incur quadratic time because inserting at the beginning may move every existing character. Appending digits in reversed order, then reversing once, avoids that issue. Our vector representation naturally appends low digits and prints backwards.

If a problem asks to add a stream of many huge numbers, repeatedly allocating new vectors may create extra copying overhead, though the asymptotic work remains related to the processed lengths. A mutable accumulator can update its digits in place, resizing only when needed. Always establish whether the task requires preserving both operands. The functional implementation here creates a fresh result and leaves the inputs unchanged, which is easier to reason about.

For n=200,000 decimal digits, a vector of 64-bit entries occupies about 1.6 million bytes of element storage. The original strings and a new output vector require additional memory. A larger base can reduce that overhead, but comes with conversion and carry obligations. Choose a base based on the required operations and numeric bounds.

### Example problem E1: Leading zeros and very uneven lengths

A task receives 000099999 and 1. The first string has leading zeros, but its actual magnitude is 99,999. Conversion removes the high-order zero digits. Add one from the units position. Every existing digit is nine, so each column gives ten, stores zero and carries one. At the end append the remaining carry. The result is [0,0,0,0,0,1], printed as 100000.

Now consider 1 plus a very long number consisting of zeros followed by one at the low end. Its actual magnitude may be one even though its textual length is large. Canonical normalisation makes equality checks and comparisons reliable. Without trimming, two equal numbers with different leading-zero counts could be incorrectly treated as different lengths.

If the output specification wants fixed-width formatting, do not discard that formatting requirement. You can still perform arithmetic on canonical magnitudes, then pad the printed answer according to the stated width. The mathematical number and its presentation are distinct decisions.

### Example problem E2: A larger-base addition

Imagine representing the number 123456789012 with base 1000, making groups of three decimal digits. The low-to-high limbs are [12,789,456,123], because the decimal groups from left are 123|456|789|012. Another number 998 is [998].

At the first limb, 12+998=1010, so store ten and carry one. The next limb becomes 790. Remaining limbs stay 456 and 123. The output groups are 123|456|790|010, giving 123456790010.

Observe why zero padding matters. The low limb is ten but must print as 010, not 10, since its place has base 1000. Higher base reduces repeated digit operations, but the output formatter must preserve every internal group's width.

### Example problem E3: Decimal digit sums versus numeric addition

A problem asks for the sum of all decimal digits across two very long values, not the value of the two numbers added together. For 99 and 1, the sum of input digits is 9+9+1=19. The mathematical sum of the two integers is 100, whose digit sum is one. These are different objectives.

If the statement asks for digit statistics, there may be no need to build a general large-integer structure. Scan the characters and accumulate the digit values or counts. For mathematical addition, carry is necessary because place values matter. The representation should follow the requested output rather than every task involving long decimal text being treated as a bignum arithmetic problem.

Similarly, if a problem only needs the result modulo p, you may stream the decimal characters into a remainder using r=(10r+d) mod p. That avoids storing the entire magnitude as a digit vector, provided the multiplication fits the chosen type. Use exact big-integer arithmetic when the output or later computations require the complete number.

### Where the picture breaks

Physical trays might hold ten or more coins temporarily. A canonical digit vector uses only entries below its base. Intermediate products and coefficient vectors may contain large values, but before printing or comparing them as digits they must be normalised by carrying.

### Mistakes and misconceptions

> [!watch] Reading the number into `long long`
> A number with 30 digits does not fit. `cin >> x` then fails, and `x` holds the largest possible value; your digit loop works perfectly on the wrong number. Read it as a string.

> [!watch] Aligning the numbers at the left
> For 987 + 65 you may add 9 and 6, since both stand first. But 9 is hundreds and 6 is tens. Turn both numbers round: then index 0 is the units digit in each, and missing digits count as 0.

> [!watch] Losing the last carry
> `999 + 1`: after three digits you have `000`, and a carry of 1 is waiting. If the loop ends with the digits, you print 0. Go on while digits **or** a carry remain.

> [!watch] Deleting zeros inside the number
> 1052 has a 0 at the hundreds. If you remove every zero, 152 is left. Only the zeros in front may go, and in the reversed vector they stand at the end: `while (size > 1 && back() == 0) pop_back();`

> [!watch] Zero as an empty vector
> If trimming removes the last zero as well, `0 + 0` prints an empty line, and `back()` on the empty vector crashes later. Keep at least one digit: zero is `[0]`.

> [!watch] Comparing the lengths before trimming
> "0002" has four digits and "10" has two, so the first seems larger. The length tells the size only if there are no zeros in front. Trim both numbers right after reading.

> [!watch] Forgetting the padding in a larger base
> In base 1000 the number 5012 is stored as `[12, 5]`. If you print the parts one after the other, you get `512`. Every part except the first needs three places: `012`.

### Check yourself

What reversed vector represents 1203?

<details class="answer">
<summary>Units first</summary>

`[3, 0, 2, 1]`. The ones digit stands first, so the index is the power of ten, and a carry goes to the next index.

</details>

What is the carry after 9+9+1?

<details class="answer">
<summary>Divide by ten</summary>

1, and the digit 9 is stored: `9 + 9 + 1 = 19`. More than 1 can never be carried when two numbers are added.

</details>

Why do missing positions behave as zero?

<details class="answer">
<summary>Place-value expansion</summary>

The shorter integer has no contribution to those higher powers.

</details>

How is zero canonicalised?

<details class="answer">
<summary>Keep one digit</summary>

As `[0]`, a vector with one digit. An empty vector would need special treatment everywhere.

</details>

What is the addition complexity for n and m digits?

<details class="answer">
<summary>Scan columns</summary>

`O(max(n, m))`: one step for each place of the longer number, and at most one more for the last carry.

</details>

Why append low digits instead of prepending output characters?

<details class="answer">
<summary>Avoid repeated movement</summary>

Adding at the end is cheap. Putting a character in front moves all others, so the cost would be quadratic.

</details>

### Change one thing

Change the hand example from 987+65 to 987+13. The units total is ten, giving zero and carry one. The tens total is ten, giving zero and carry one again. The hundreds total is ten, giving zero and final carry one. The result is 1000.

### Variants and extensions

Store digits in a larger base when many arithmetic operations dominate runtime. Use the corresponding carry rule and a safe machine representation. A trusted arbitrary-precision library may be preferable where the language and contest environment permit it.

### Verified program outputs

The finished program printed these values. The inputs are small, so you can check a row on paper.

{{trace: ALG-02/01.trace.md}}

### Quick recap

Read exact decimal strings, store low digits first and canonicalise leading zeros. Add each aligned position with its incoming carry and append a final carry. The place-value invariant proves the result exactly.
