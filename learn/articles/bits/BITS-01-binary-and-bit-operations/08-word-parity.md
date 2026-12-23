---
id: BITS-01.08
title: "Word parity"
level: L2
hard: false
prereqs: [BITS-01.07]
cues: ["word parity", "parity of a number", "parity of the number of set bits", "even or odd number of ones", "xor all the bits", "fold with shifts", "x ^= x >> 1", "__builtin_parity", "parity table", "parity bit", "checksum", "error detection", "single bit flip", "row and column parity", "locate the flipped bit"]
---

### Even or odd number of ones

The **parity** of a word is a single bit: 1 if the word has an **odd** number of one-bits, and 0 if it has an **even** number. The number 43 (`101011`) has four ones, so its parity is 0. The number 7 (`111`) has three, so its parity is 1. The number 0 has none, so its parity is 0.

Parity is the xor of all the bits of the word. This follows from the fact that xor of a row of bits is 1 exactly when the number of ones is odd (the argument from [[BITS-01.05]]). So parity is the "total flip" of the whole word: start with a lamp off, and for every set bit, flip the lamp. The lamp ends up on when you flipped it an odd number of times.

Why would anyone want this single bit? Two uses stand out.

- **Parity as a quick fingerprint.** If you flip exactly one bit in a word, its parity changes. If you flip two, it comes back. That makes parity a one-bit **error detector**: attach a parity bit to a message, and a receiver can tell whether an odd number of bits were damaged on the way.
- **Parity as a state.** Many puzzles ask for the parity of a count of something: the number of lit lamps, the number of swaps, the number of toggled switches. The state of the whole system is then the xor of the individual states, and you never need to count.

This section shows three ways to compute the parity of a 64-bit word (by loop, by folding, and by table lookup), then turns it to its two classic uses: a parity bit on a message, and a grid of row and column parities that can **find** a flipped bit, not only detect it.

> [!picture]
> **Everyday picture: a knockout bracket where a match is lit only if exactly one player is lit.** Eight lamps stand in a row, some on and some off. Pair them up. Each pair plays a match: the winner's lamp is on if exactly one of the two lamps was on, and off otherwise. Then pair up the winners and repeat. After three rounds one lamp is left, and it is on exactly when the number of lit lamps at the start was odd.
>
> | In the bracket | In the program |
> |---|---|
> | a lamp at the start | one bit of the word |
> | a match between two lamps | `^` of two bits |
> | a round | one fold: `x ^= x >> shift` |
> | the champion lamp | the parity bit, bit 0 of the folded word |
> | eight lamps need three rounds | 64 bits need six folds |

![A knockout bracket over the eight bits 1, 0, 1, 1, 0, 1, 0, 0. In round one the neighbouring pairs give 1, 0, 1, 0. In round two they give 1 and 1. In the final they give 0, so the parity is even.](img/bracket.svg)

### The idea in plain words

**The loop.** Run through the 64 positions and xor the bits together: `p ^= (x >> i) & 1`. It is slow only in relative terms: 64 steps. It is easy to get right, and a good reference for testing the faster ways.

**The fold.** Replace the 64 single-bit steps by six word-wide ones. Take the upper half of the word and xor it onto the lower half: `x ^= x >> 32`. Now the low 32 bits hold the xor of each bit with the bit 32 places above, and the parity of the whole word equals the parity of the low half alone. Repeat with 16, 8, 4, 2 and 1. After the last fold, bit 0 holds the parity. This is the knockout bracket of the picture, in three lines for an 8-bit word and six for 64 bits. Each fold halves the number of bits that matter and keeps the parity of the whole.

**The table.** Precompute the parity of every 16-bit number in an array of 65,536 bytes. To find the parity of a 64-bit word, split it into four 16-bit pieces, look up each one, and xor the four answers. Each parity bit is "the xor of the bits of that piece", and the whole word's parity is the xor of the pieces' parities. The table is built in one pass using `t[i] = t[i >> 1] ^ (i & 1)`: the parity of `i` is the parity of `i` without its last bit, xor that last bit.

**The builtin.** g++ provides `__builtin_parity` and `__builtin_parityll`, which use the processor's own instruction when there is one. Use these in real code. The loop, fold and table versions are worth knowing as ideas and as cross-checks.

**Parity is linear.** Parity of an xor is the xor of the parities: `parity(a ^ b) = parity(a) ^ parity(b)`. Because each bit of `a ^ b` is the xor of two bits, and xor is associative, the total number of ones is odd exactly when one of `a` and `b` has an odd number and the other an even number. That is the source of all the tricks that follow.

**A parity bit.** To protect an 8-bit message, append one more bit chosen so that the 9-bit word has an **even** number of ones: the extra bit is the parity of the message. A receiver recomputes parity over all nine bits. If the result is 0, nothing is known to be wrong. If it is 1, an odd number of bits were damaged. The scheme catches every single-bit error, and every error with an odd number of flipped bits. It misses errors that flip two bits (or any even number), because the parity comes back to its old value.

**Locating the error.** A single parity bit says "something is wrong". Two directions of parity say **where**. Arrange 16 data bits in a 4 by 4 grid. Send four row parities and four column parities with the data. If one data bit flips on the way, exactly one row parity and one column parity no longer match, and the flipped bit is at the intersection of that row and that column. Then flip it back. This is the simplest error-correcting code, and the idea behind much more powerful ones.

### The precise version

Parity by looping over the bits, by folding the word in half six times, and by table lookup:

{{code: BITS-01/parity.cpp region=parity-loop}}

{{code: BITS-01/parity.cpp region=parity-fold}}

{{code: BITS-01/parity.cpp region=parity-table}}

A parity bit appended to a byte, and the check at the other end:

{{code: BITS-01/parity.cpp region=parity-check}}

Row and column parities on a 4 by 4 grid, and the search for a single flipped bit:

{{code: BITS-01/parity.cpp region=locate-flip}}

{{trace: BITS-01/parity.trace.md}}

The first table folds the 8-bit value `10110100` in three steps and ends with bit 0 equal to 0 (four ones, even). The second table compares the number of ones with the loop, the fold, the table and the compiler's builtin on eight numbers, and all four agree. The next line sends the byte `01101011` with a parity bit, damages one bit (detected), then two bits (not detected). The last line flips bit 9 of a grid and shows that the receiver finds position 9, row 2, column 1. The program also checked the identities and the error location on 3,000 random cases.

### Example 1 · Folding 10110100

The word is `10110100`. It has four ones, so the parity should be 0. Fold with shifts 4, 2 and 1:

| step | value before | after `x ^= x >> shift` |
|---|---|---|
| shift 4 | `10110100` | `10111111` |
| shift 2 | `10111111` | `10010000` |
| shift 1 | `10010000` | `11011000` |

Bit 0 of the final value is 0, so the parity is 0 ✓. Only bit 0 of the last row is meaningful. The other bits are leftovers that mix various pieces of the original.

Look at what each fold did. After the shift-4 fold, the low four bits are the top half `1011` xored with the bottom half `0100`, which is `1111`. The parity of the original equals the parity of those four bits, which is `1 ^ 1 ^ 1 ^ 1 = 0`. Next the low two bits hold the xor of the pairs, and finally bit 0 holds the xor of all.

For a 64-bit word, start with `x ^= x >> 32`. That is the same first step with a longer reach, and five more folds complete the job.

### Example 2 · A parity bit on a message

The message is the byte `01101011`. It has five ones, so its parity is 1. Append the parity bit, so the 9-bit word has an even number of ones: shift the message left by one and put the parity in bit 0, getting `011010111`. It now has six ones.

- No damage: the receiver xors all nine bits, gets 0, and accepts.
- One bit flipped, say bit 4: `011000111` has five ones. The receiver gets 1 and knows something is wrong. It does not know which bit.
- Two bits flipped, say bits 1 and 5: `011110101` has six ones, so the receiver gets 0 and accepts a wrong message.

So a single parity bit detects any odd number of errors and misses any even number. If errors are rare and independent, two-bit errors are much rarer than one-bit errors, and this cheap check is often enough. When it is not, add structure, as in the next example.

Where do you meet this outside bit tricks? Any process that flips a state many times, such as toggling lights, has a final state determined by the parity of the number of toggles. If the question is "is lamp 7 on at the end?", count the toggles of lamp 7 modulo 2, or keep one xor bit per lamp. No simulation of the order is needed.

### Example 3 · Finding the flipped bit

Sixteen data bits form a 4 by 4 grid: bit `4r + c` is in row `r`, column `c`. The data is `1011010011100101`. Compute four row parities and four column parities, and send them along with the data. In the example they are `1110` for the rows and `0100` for the columns.

During transmission, bit 9 flips. Bit 9 is in row `9 / 4 = 2` and column `9 mod 4 = 1`.

The receiver recomputes the parities of the damaged grid. Compare with what was sent:

- The row parities differ in row 2 only (flipping one bit changes its row's parity and no other row's).
- The column parities differ in column 1 only.

The flipped bit is at row 2, column 1, which is position `4·2 + 1 = 9`. Flip it back and the message is repaired. In the program, `locateFlip` takes the xor of old and new row parities (a mask with one set bit, in position 2) and likewise for columns, and uses `ctz` to get the row and column numbers.

What if the flip is in a parity bit itself? Then only one of the two parity masks differs, and the grid data is fine. The program above assumes the flip is in the data, and a full code handles the other case by checking whether only one of the two masks is non-zero.

What if two data bits flip? The pattern of mismatches can be ambiguous, and the scheme may repair the wrong bit. Single-error correction is what you get for the price of eight extra bits.

> [!why]
> **Why folding keeps the parity.** After `x ^= x >> k`, every bit `j` of the low part holds `x_j ^ x_(j + k)`, so each bit of the upper half appears exactly once, paired with the bit of the lower half that sits `k` places below it. Taking the xor of all low bits then gives the xor of every original bit, once each. Bits outside the low part are no longer used. So the parity of the low `w − k` bits of the new word equals the parity of the old word. Each fold halves the number of bits that matter, so `log₂ 64 = 6` folds leave one bit. The argument depends on nothing but "xor is associative and commutative".

### What it costs

| Method | Time per word | Memory |
|---|---|---|
| loop over 64 bits | 64 steps | none |
| six folds | 6 steps | none |
| four lookups in a 16-bit table | 4 steps | 64 kilobytes |
| `__builtin_parityll` | 1 instruction on most processors | none |
| parity of `n` words | `O(n)` | none |
| one parity bit per message | 1 extra bit | none |

The table costs a one-time build of 65,536 steps. For a few queries, the fold is better. For billions of queries, the builtin is best, and the table is a fallback where the builtin is slow.

### Where the picture breaks

- **A bracket has a fixed number of lamps.** A real bracket may have a number of players that is not a power of two. The fold works on whole words, and the unused high bits must be zero or the fold must start at the right width.
- **The champion does not remember who won.** The final bit says only odd or even. It cannot tell you which lamps were on.
- **Two mistakes hide each other.** In the bracket, two lamps going wrong in the same match leave the result unchanged. Parity bits cannot see an even number of errors.
- **A bracket is read in one direction.** The grid method reads parity along two directions at once. That is why it can point at a single wrong bit, and the one-direction bracket cannot.
- **A bracket is not a count.** To learn *how many* ones there are, not only the parity, use `popcount` ([[BITS-02.02]]).

### Common mistakes

> [!watch]
> **Reading all of the folded word, not bit 0.** Symptom: parity of 5 or 12 instead of 0 or 1. Cause: bits above 0 are leftovers. Fix: take `x & 1` at the end.

> [!watch]
> **Skipping the shift-32 fold for a 64-bit word.** Symptom: parity that is right for small numbers and wrong for large ones. Cause: the top half is ignored. Fix: start with `x ^= x >> 32`, and use an unsigned 64-bit type.

> [!watch]
> **Shifting a signed number.** Symptom: wrong parity for negative numbers. Cause: `>>` on a negative `int` copies the sign bit. Fix: convert to `unsigned` or `unsigned long long` first.

> [!watch]
> **Expecting a parity bit to catch two errors.** Symptom: a corrupted message accepted. Cause: two flips restore the parity. Fix: use a stronger code, or the grid, and know the limits of parity.

> [!watch]
> **Calling the builtin on the wrong type.** Symptom: `__builtin_parity(x)` with a 64-bit `x` ignores the top 32 bits after conversion. Cause: the plain version takes an `unsigned int`. Fix: `__builtin_parityll` for 64-bit values.

> [!watch]
> **Mixing up parity and popcount.** Symptom: a count where a single bit was needed, or the other way round. Cause: `popcount % 2` is the parity, but the converse is not recoverable. Fix: decide first whether you need the number or only its parity.

> [!watch] **Folding without keeping the result.** Symptom: the parity is only that of the lowest bits. Cause: `x ^ (x >> 4);` computes a value and throws it away. Fix: `x ^= x >> 4;` in each step. With warnings turned on, the compiler reports "statement has no effect".


### Check yourself

1. **Q1:** What is the parity of 37 (`100101`)?

<details class="answer">
<summary>Show answer</summary>

The set bits represent 32, 4 and 1. There are three of them, an odd count, so the parity is 1.

</details>

2. **Q2:** Two words have parities 1 and 1. What is the parity of their xor?

<details class="answer">
<summary>Show answer</summary>

`1 ^ 1 = 0`. Parity of an xor is the xor of the parities.

</details>

3. **Q3:** How many folds does a 32-bit word need, and which shifts?

<details class="answer">
<summary>Show answer</summary>

Five folds, with shifts 16, 8, 4, 2 and 1. Then bit 0 holds the parity.

</details>

4. **Q4:** The byte `11000010` is sent with an even-parity bit. What is the 9-bit word?

<details class="answer">
<summary>Show answer</summary>

The byte has three ones, so the parity bit is 1. Appending it gives `110000101`, which has four ones.

</details>

5. **Q5:** In a 4 by 4 grid, the row parities differ in row 3 and the column parities in column 0. Which bit position flipped?

<details class="answer">
<summary>Show answer</summary>

Assuming one flipped bit, it must lie at the intersection of the mismatched row and column. With zero-based rows of width 4, row 3 begins after 12 bits. Column 0 gives position `4 · 3 + 0 = 12`.

</details>

6. **Q6:** One bit of a word is flipped. What happens to its parity? What if two bits are flipped?

<details class="answer">
<summary>Answer</summary>

One flip changes the number of ones by 1, so the parity changes. Two flips change it by −2, 0 or 2, so the parity stays the same. That is why a parity bit finds one error, but not two.

</details>

### Variants and extensions

- **Number of ones.** The count, not only the parity, is `popcount`, with its own tricks ([[BITS-02.02]]).
- **Parity of subsets.** The number of set bits in `mask & other` modulo 2 is the parity of an overlap, used in some counting arguments.
- **Hamming codes.** Several overlapping parity bits correct one error and detect two in a single codeword; the grid is a stepping stone.
- **Checksums.** The xor of all bytes of a message is a cheap check against single-byte damage.
- **Parity arguments.** Reasoning by odd and even, such as swaps changing permutation parity, appears in puzzles ([[NT-01.01]]).
- **Toggling many lamps.** The final state of a lamp is the xor of every operation that touched it, which you can compute with a xor difference array ([[BITS-01.06]]).

### What to practise next

- **Drill 1:** by hand, fold `01101101` and `11100000` and read the parity from bit 0.
- **Drill 2:** write the three methods and test each against `__builtin_parityll` on 10,000 random values ([[CON-03.07]]).
- **Drill 3:** write the 4 by 4 grid code, flip each of the 16 bits in turn, and check that the receiver finds each one.

### Quick recap

- Parity is the xor of all the bits: 1 for an odd number of ones, 0 for an even number.
- Fold the word with `x ^= x >> 32`, then 16, 8, 4, 2, 1, and read bit 0.
- A 16-bit table, or `__builtin_parityll`, gives the same answer faster.
- Parity of an xor is the xor of the parities.
- A parity bit detects any odd number of flipped bits, and misses even numbers.
- Row and column parities on a grid locate a single flipped bit.
- Use unsigned types for the shifts, and take `x & 1` at the end.
