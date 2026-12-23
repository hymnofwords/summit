---
id: BITS-01.02
title: "Two's complement"
level: L2
hard: false
prereqs: [BITS-01.01]
cues: ["two's complement", "negative numbers in binary", "signed integer", "sign bit", "negate a number", "invert and add one", "overflow wraps", "unsigned wrap-around", "arithmetic shift", "right shift of negative", "INT_MIN", "-x equals ~x + 1", "signed versus unsigned", "(unsigned)-1", "minus one is all ones"]
---

### How a row of lamps stands for a negative number

The last section showed a row of `w` lamps as a number from `0` to `2^w − 1`. There is no lamp for a minus sign. Yet `int` holds negative numbers, and `-1`, `-43` and `INT_MIN` all live in the same 32 lamps. How?

The trick, used by every modern machine, is called **two's complement**. Keep the same lamps and the same adding hardware, but change what the top lamp means. In an unsigned row the top lamp (bit `w − 1`) is worth `+2^(w−1)`. In a two's complement row it is worth `−2^(w−1)`. All other lamps keep their positive values.

Take four lamps, with values `−8, 4, 2, 1`. The pattern `0101` is `4 + 1 = 5`. The pattern `1101` is `−8 + 4 + 1 = −3`. The pattern `1111` is `−8 + 4 + 2 + 1 = −1`. The pattern `1000` is `−8`, the smallest number. The pattern `0111` is `7`, the largest. So four lamps show every integer from `−8` to `7`: sixteen patterns, as before, but centred on zero.

This looks like an odd convention, but it has a big payoff: **adding works the same way for signed and unsigned numbers**. The same circuit adds `5 + (−3)` and `5 + 13`, and the patterns it produces are identical. Subtraction, comparison and multiplication reuse the same hardware too. That is why the convention won.

This section gives you four tools: negate a number with "invert and add one", read a pattern as a signed value, predict what happens when a result wraps, and know how right shifts treat negative numbers.

> [!picture]
> **Everyday picture: a ring of 16 numbered seats.** Sixteen seats are arranged in a circle, numbered 0 to 15 clockwise. Stepping forward one seat is adding 1, and stepping forward from seat 15 lands on seat 0 again. Going back three seats from seat 0 lands on seat 13. Seat 13 is "minus three", because it is three seats behind zero. The seats from 8 to 15 are given the names −8 to −1.
>
> | At the ring | In the program |
> |---|---|
> | a seat number | the value of the bit pattern read as unsigned |
> | the same seat's second name | its value read as signed (seats 8 to 15 become −8 to −1) |
> | stepping forward one seat | adding 1 |
> | going from seat 15 to seat 0 | the carry out of the top bit is lost: wrap-around |
> | going back `k` seats from 0 | the pattern of `−k`, which is seat `16 − k` |
> | the seat opposite zero (seat 8) | the smallest number, `−8`, which is its own negative |

![A ring of 16 seats numbered 0 to 15, each also labelled with its signed name from 0 to 7 and then minus 8 to minus 1. Seat 13, whose pattern is 1101, is marked as minus 3, three seats behind seat 0.](img/ring.svg)

### The idea in plain words

**The top bit is the sign.** In a `w`-bit signed number, a pattern with top bit 0 is non-negative and is read as usual. A pattern with top bit 1 is negative and stands for `pattern − 2^w`. For `w = 4`, pattern `1101` is 13 as unsigned, so as signed it is `13 − 16 = −3`. A `w`-bit signed type covers `−2^(w−1)` to `2^(w−1) − 1`. The negative side holds one more number than the positive side, because zero lives with the non-negatives.

**Negate by inverting and adding one.** To get the pattern of `−x`, flip every bit and then add 1. In 8 bits, `43 = 00101011`. Flip to get `11010100`, add 1 to get `11010101`. As an unsigned value, `11010101` is 213, which is `256 − 43`. As a signed value, it is `213 − 256 = −43` ✓. Why it works: flipping every bit of `x` gives `(2^w − 1) − x`, since each bit becomes `1 − bit`. Adding 1 gives `2^w − x`, and on the ring `2^w − x` is the same seat as `−x`. This is the rule `-x == ~x + 1`, and its cousin `~x == -x − 1`.

**Minus one is all ones.** Every bit is 1, so `−1` as unsigned is the largest pattern, `2^w − 1`. That is why `(unsigned)-1` is `4294967295` in 32 bits, and `~0` is `−1` for any signed type. Masks made from `−1` set every bit at once.

**Adding on the ring.** In an 8-bit model, advancing one step from pattern `11111111` returns to `00000000`. Advancing from `01111111` gives `10000000`, which represents −128 in two’s complement. In C++, two 8-bit integers usually promote to `int` before addition, so adding 1 to 127 produces 128. Unsigned arithmetic wraps modulo the range size of the arithmetic type. For instance, storing 256 in an unsigned 8-bit object gives 0. Overflow in signed arithmetic, such as `INT_MAX + 1`, has **undefined behaviour**.

**The smallest number is its own negative.** `−2^(w−1)` has the pattern `100…0`. Flipping gives `011…1`, and adding 1 gives `100…0` again. So `−INT_MIN` is not a valid `int`, and `abs(INT_MIN)` is a classic overflow bug.

**Right shifts of negative numbers.** Shifting right by `k` divides by `2^k` and rounds **down** (towards minus infinity) when the top bits are filled with copies of the sign bit. This is an *arithmetic* shift, and g++ uses it for signed types. So `−7 >> 1 = −4`, but `−7 / 2 = −3`, because division in C++ rounds towards zero. For non-negative numbers the two agree. If you want to shift bit patterns, convert to an unsigned type first, so the top bits fill with zeros.

### The precise version

Negating a `w`-bit pattern by hand, in unsigned arithmetic so nothing overflows:

{{code: BITS-01/twos.cpp region=negate-by-hand}}

Reading a `w`-bit pattern as a signed value:

{{code: BITS-01/twos.cpp region=read-signed}}

Adding in a `w`-bit register, with the carry out of the top lost:

{{code: BITS-01/twos.cpp region=wrap-around}}

And the two ways of halving a negative number:

{{code: BITS-01/twos.cpp region=shift-or-divide}}

{{trace: BITS-01/twos.trace.md}}

The first table lists all sixteen 4-bit patterns as unsigned and signed values. The second shows the three steps that turn 43 into the pattern of −43. The third adds in 8 bits: `127 + 1` becomes −128, and `255 + 1` becomes 0. The fourth compares `x >> 1` with `x / 2` for negative `x`. The program checked its routines against `int8_t`, `int16_t` and ordinary arithmetic on 3,000 random cases.

### Example 1 · Negating by hand

Use 8 bits and find the pattern of `−100`.

- `100 = 01100100`.
- Flip every bit: `10011011`.
- Add 1: `10011100`.

So `−100` is `10011100`. Check by reading it: as unsigned it is `128 + 16 + 8 + 4 = 156`. As signed it is `156 − 256 = −100` ✓. Check by adding: `01100100 + 10011100 = 1 00000000`, a 9-bit result whose top bit falls off the end, leaving `00000000`. So `100 + (−100) = 0` in the register, which is exactly what "negative" should mean.

Do the same for `−1`: `1 = 00000001`, flipped is `11111110`, plus one is `11111111`. All ones.

And a trap: negate `−128 = 10000000`. Flipped is `01111111`, plus one is `10000000`, which is `−128` again. There is no `+128` in 8 bits.

### Example 2 · Overflow in a loop

A student computes the sum of 100,000 values, each up to `100,000`, and stores it in an `int`. What goes wrong?

The true sum can reach `10^10`, which needs 34 bits. The `int` holds only 32. Because signed overflow is undefined, nothing is promised about the result. A typical unoptimised build wraps modulo `2^32`: `10^10 mod 2^32 = 1,410,065,408`, which fits and looks perfectly plausible, so the program prints a wrong number without any warning. An optimised build might do something stranger. GCC can report this overflow with `-fsanitize=undefined`. Add `-fno-sanitize-recover=undefined` to stop on the first such report.

Two fixes. Use `long long` for the sum. Or, if the problem wants the answer **modulo** `2^32` (it rarely does), use `unsigned`, whose wrap-around is defined.

The lesson: the wrap you see in the lamp panel is real, but only unsigned types are allowed to use it. If your own logic needs "the machine wraps, and I want that", do the arithmetic in `unsigned` or in `unsigned long long`, and convert at the end.

### Example 3 · Shifting a negative number

What is `−13 >> 2`, and what is `−13 / 4`?

In 8 bits, `−13 = 11110011` (`13 = 00001101`, flipped `11110010`, plus one `11110011`). Shift right by 2, filling the top with copies of the sign bit: `11111100`. That is `−128 + 64 + 32 + 16 + 8 + 4 = −4`. So `−13 >> 2 = −4`.

Division gives `−13 / 4 = −3.25`, which C++ truncates towards zero to `−3`. The shift gives `−4`, the floor of `−3.25`.

So the two operators disagree on negative numbers that are not exact multiples of `2^k`. Which one do you want? For "divide into groups and round down" (a bucket index, for instance), the shift is right, and `x / 4` would put `−1` in the same bucket as `0` and `1`. For "truncate towards zero", use division. In either case, write down which one you need. Leave `x >> k` out of code where `x` might be negative and your answer assumes truncation.

Also remember the remainder: `−13 % 4` is `−1` in C++, not `3`. The mask `x & 3` gives `3`, the true non-negative remainder modulo 4, because the low two bits of `11110011` are `11`.

> [!why]
> **Why invert-and-add-one is correct.** Take a `w`-bit pattern with unsigned value `u`. Reading the same pattern as signed gives `u` when the top bit is 0 and `u − 2^w` when it is 1. In both cases the signed value is `u` modulo `2^w`, so arithmetic on patterns, which is all modulo `2^w`, is correct for both readings at once. To find a pattern `y` with `x + y ≡ 0 (mod 2^w)`, take `y = 2^w − x`. Since `~x = (2^w − 1) − x`, we get `y = ~x + 1`. The proof only used the ring: each seat has exactly one partner that brings the total back to seat 0, and the invert-and-add-one rule finds it. Addition, subtraction and negation need no special cases for signs.

### What it costs

| Task | Time | Notes |
|---|---|---|
| negate with `~x + 1` | `O(1)` | the same circuit as `-x` |
| read a `w`-bit pattern as signed | `O(1)` | subtract `2^w` when the top bit is set |
| wrap-around sum | `O(1)` | free in hardware; only defined for unsigned types |
| `x >> k` | `O(1)` | arithmetic shift for signed types in g++ |
| `abs(INT_MIN)` | undefined behaviour | the one value without a positive partner |

Ranges for the usual types: `int8_t` −128 … 127; `int16_t` −32,768 … 32,767; `int` about ±2.1·10⁹; `long long` about ±9.2·10¹⁸. Unsigned types of the same width reach about twice as high.

### Where the picture breaks

- **A real ring has no edges.** On the ring seat 15 leads to seat 0. A C++ program may only rely on that for unsigned types. For signed types the compiler is allowed to assume you never walk off the end.
- **The ring has one seat too many on the negative side.** Seat 8 is `−8` and has no matching `+8`, so negating it lands on itself.
- **Seats have two names.** The picture shows both the unsigned and the signed name for each seat, but a variable has only one declared type. Comparing a signed and an unsigned number converts the signed one first, so `-1 < 1u` is false.
- **Walking back is not shifting.** Moving back three seats is negation. Shifting right is halving the seat number, which is a different move.
- **The ring is as big as the type.** Different widths have different rings: `(unsigned char)255` becomes `255`, but `(unsigned)(signed char)-1` becomes `4294967295`, because the signed value is widened first and copied into the new, larger ring.

### Common mistakes

> [!watch]
> **Relying on signed overflow to wrap.** Symptom: results that change with the optimisation level, or a trap in a checked build. Cause: signed overflow is undefined behaviour. Fix: compute in `unsigned` or `long long` when the intermediate result can leave the range.

> [!watch]
> **Calling** `abs` **or negating** `INT_MIN`. Symptom: a negative "absolute value". Cause: the smallest value has no positive partner. Fix: widen to `long long` before negating, or special-case it.

> [!watch]
> **Mixing signed and unsigned in a comparison.** Symptom: `-1 < 1u` is false, or a loop over `i < v.size() - 1` runs forever on an empty vector. Cause: the signed value is converted to unsigned and becomes huge. Fix: keep both sides the same type, cast `size()` to `int`.

> [!watch]
> **Using** `>>` **on a negative number and expecting truncation.** Symptom: a bucket index or midpoint is one too low. Cause: the shift rounds towards minus infinity, and `/` rounds towards zero. Fix: decide which you want, and write it explicitly.

> [!watch]
> **The sign bit and the word width are different boundaries.** In C++20 with a 32-bit `int`, `1 << 31` sets the sign bit and gives a negative value. By contrast, `1 << 32` has an invalid shift count and gives undefined behaviour. For a positive mask use `1ULL << k` after checking that k is between 0 and 63 on a 64-bit word.

> [!watch]
> **Treating the width of a pattern as fixed.** Symptom: a mask that works in 32 bits and breaks in 64. Cause: `~0u` is 32 ones, while `~0ULL` is 64 ones, and `~0` is `−1` whatever the width. Fix: spell the type of every mask, such as `~0ULL`.

> [!watch] **Widening an unsigned pattern and expecting a negative number.** Symptom: a value that should be −1 becomes 4,294,967,295. Cause: `long long y = (unsigned)x` fills the new upper bits with zeros, since an unsigned number has no sign. Fix: convert from the signed type: `long long y = x` copies the sign bit and keeps −1.


### Check yourself

1. **Q1:** In 8 bits, what are the unsigned and signed values of `11110000`?

<details class="answer">
<summary>Show answer</summary>

Unsigned: `128 + 64 + 32 + 16 = 240`. Signed: `240 − 256 = −16`.

</details>

2. **Q2:** Write `−5` as an 8-bit pattern.

<details class="answer">
<summary>Show answer</summary>

`5 = 00000101`, flipped `11111010`, plus one `11111011`. Check: unsigned 251, signed `251 − 256 = −5` ✓.

</details>

3. **Q3:** What is `(unsigned)-5` for a 32-bit `unsigned`?

<details class="answer">
<summary>Show answer</summary>

`2^32 − 5 = 4,294,967,291`. The pattern is 27 ones followed by `011`, and reading it as unsigned gives that number.

</details>

4. **Q4:** What are `-9 >> 1` and `-9 / 2`?

<details class="answer">
<summary>Show answer</summary>

`-9 >> 1 = −5` (the floor of −4.5) and `-9 / 2 = −4` (truncated towards zero).

</details>

5. **Q5:** Why does `127 + 1` give `−128` in an 8-bit signed register, and why must a C++ program not rely on it?

<details class="answer">
<summary>Show answer</summary>

The pattern `01111111` plus 1 is `10000000`, which as signed is `−128`. On the ring, seat 128 has the name `−128`. But in C++ signed overflow is undefined behaviour, so the compiler may produce anything. Only unsigned arithmetic is promised to wrap.

</details>

6. **Q6:** How do you see from the bits whether an 8-bit signed number is negative, and what is the smallest value?

<details class="answer">
<summary>Answer</summary>

The top bit is 1. The smallest value is `10000000 = 128 − 256 = −128`. There is no +128 in 8 bits, so this number has no positive partner.

</details>

### Variants and extensions

- **Sign extension.** Widening a negative number copies the sign bit into the new top bits: `−3` as 4 bits `1101` becomes `11111101` in 8. Widening an unsigned number fills with zeros.
- **Other conventions.** "Sign and magnitude" and "ones' complement" also exist, with two zeros, but they are rare today.
- **Checked arithmetic.** `__builtin_add_overflow` and `__builtin_mul_overflow` report whether a result left the range.
- **Hashing with wrap-around.** Hash functions use `unsigned long long` multiplication because the wrap-around is defined.
- **Modular arithmetic.** Wrap-around is arithmetic modulo `2^w`; other moduli follow the same ring picture ([[NT-01.01]], [[MTH-02]]).
- **Masks.** The mask `−1` and the idea of `x & −x` use this representation directly ([[BITS-02]]).

### What to practise next

- **Drill 1:** by hand, write `−1`, `−2`, `−7` and `−128` as 8-bit patterns, then add each to its positive partner.
- **Drill 2:** write `asSigned` for 5-bit patterns, and test it against a plain loop that adds place values with the top lamp negative ([[CON-03.07]]).
- **Drill 3:** write a function that sums an array in `unsigned` and prints both the unsigned and the signed reading of the result. Try it on values near `2^31`.

### Quick recap

- Two's complement keeps the lamps and gives the top lamp the value `−2^(w−1)`. A `w`-bit signed type covers `−2^(w−1) … 2^(w−1) − 1`.
- To negate, flip every bit and add 1: `-x == ~x + 1`. Minus one is all ones.
- Adding wraps modulo `2^w`. This is defined for unsigned types and undefined for signed ones.
- The most negative signed integer has no positive partner in its type. Negating `INT_MIN` as an int or calling `abs(INT_MIN)` is undefined. With 32-bit int, widen first, as in `-static_cast<long long>(INT_MIN)`.
- `x >> k` rounds down for negative `x`; `x / 2^k` rounds towards zero.
- Do bit tricks in unsigned types; use `long long` when you only need big sums.
