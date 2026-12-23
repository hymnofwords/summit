---
id: BITS-01.03
title: "& | ^ ~ << >>"
level: L2
hard: false
prereqs: [BITS-01.02]
cues: ["& | ^ ~ << >>", "bitwise and", "bitwise or", "bitwise xor", "bitwise not", "shift left", "shift right", "bit operators", "mask", "x & 1", "x mod 2^k", "multiply by two", "pack fields into an integer", "operator precedence", "logical versus bitwise", "truth table", "De Morgan", "1 << k"]
---

### Six operators that work on every bit at once

C++ has six operators that treat a number as a row of bits. Four of them combine or flip bits: `&` (and), `|` (or), `^` (xor) and `~` (not). Two of them slide the row: `<<` (shift left) and `>>` (shift right). For a fixed-width machine word, count each of these operations as constant time.

The first four act **column by column**. Put two numbers one above the other, line up the bits, and in each column apply a tiny rule that looks at the two bits in that column and nothing else. No carries pass between columns. That makes them easy to predict, and easy to combine in your head.

- `a & b`: the result bit is 1 only if **both** bits are 1.
- `a | b`: the result bit is 1 if **at least one** bit is 1.
- `a ^ b`: the result bit is 1 if **exactly one** bit is 1, that is, if the bits differ.
- `~a`: every bit is flipped. It takes one input only.

The two shifts move the entire row. `a << k` slides the bits `k` places to the left and fills the right-hand end with zeros. That multiplies by `2^k`, as long as nothing falls off the left. `a >> k` slides to the right: the lowest `k` bits fall off, and the number is divided by `2^k`, rounding down.

This section teaches the meaning of each operator, the small set of identities that you will use again and again, and the "mask" idea at the heart of every bit trick: a number built so that its ones mark the bits you care about.

> [!picture]
> **Everyday picture: two classes' attendance sheets laid side by side.** Each sheet has one column per pupil, and a 1 means "present". Put the sheets for two classes together, with the same pupils in the same columns. Asking "who is present in both?" gives the `&` row. "Who is present in at least one?" gives the `|` row. "Who is present in exactly one?" gives the `^` row. Flipping every entry on one sheet is `~`.
>
> | In the classroom | In the program |
> |---|---|
> | one pupil's column | one bit position |
> | a sheet | a number |
> | present on both sheets | `a & b` |
> | present on at least one | `a \| b` |
> | present on exactly one | `a ^ b` |
> | everyone who was absent becomes present | `~a` |
> | sliding the whole sheet two columns left | `a << 2` |

![Two attendance rows, x equal to 101101 and y equal to 011011. The and row is 001001, present on both. The or row is 111111, present on at least one. The xor row is 110110, present on exactly one.](img/sheets.svg)

### The idea in plain words

**The truth table.** For one column, there are four possible pairs of bits. The results are:

| `a` | `b` | `a & b` | `a \| b` | `a ^ b` |
|:-:|:-:|:-:|:-:|:-:|
| 0 | 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 | 1 |
| 1 | 0 | 0 | 1 | 1 |
| 1 | 1 | 1 | 1 | 0 |

If you remember one thing, remember the shape of these columns: `&` is "both", `|` is "any", and `^` is "different".

**Identities worth knowing.** Each can be checked column by column on two bits:

- `x & 0 = 0`, `x | 0 = x`, `x ^ 0 = x`. Zero is the neutral element for `|` and `^`, and kills `&`.
- `x & ~0 = x`, `x | ~0 = ~0`. All ones is neutral for `&`.
- `x & x = x`, `x | x = x`, `x ^ x = 0`. Combining a number with itself.
- De Morgan: `~(a & b) = ~a | ~b` and `~(a | b) = ~a & ~b`.
- `a ^ b = (a | b) & ~(a & b)`: "at least one, but not both".
- `a + b = (a ^ b) + 2·(a & b)`: xor is addition without carries, and `a & b` marks where the carries start. The same identity gives `a | b = a + b − (a & b)`.
- All three of `&`, `|` and `^` are commutative and associative, so the order in a long chain does not matter.

**Masks.** A **mask** is a number chosen so that its set bits select the positions you care about. ANDing with a mask **keeps** those positions and clears all the rest. ORing with a mask **forces** those positions to 1. XORing with a mask **flips** those positions. Two masks come up all the time:

- `1 << i` has a single set bit, at position `i`. It selects bit `i`.
- `(1 << k) − 1` has the lowest `k` bits set. It selects the low `k` bits.

**Shifts as multiplication and division.** `x << k` is `x · 2^k` when nothing is shifted out at the top. `x >> k` is `⌊x / 2^k⌋`. Combined with masks, shifts also give modulo: `x & ((1 << k) − 1)` is `x mod 2^k`, because the low `k` bits are exactly the remainder when you divide by `2^k`. In particular `x & 1` is `x mod 2`: it tells you whether `x` is odd.

**Packing fields.** One 32-bit word can hold several small numbers. Reserve a range of bits for each, put a field in place with `<<`, join the fields with `|`, and read a field back with `>>` followed by `&` with a mask of the field's width. A date can use 12 bits for the year, 4 for the month and 5 for the day. A useful bonus: if the most significant field is the year, then comparing two packed dates as plain numbers compares them as dates.

**Precedence traps.** The bitwise operators bind **more loosely** than comparisons. So `x & 1 == 0` means `x & (1 == 0)`, which is `x & 0`, which is always 0. Always write `(x & 1) == 0`. Likewise `1 << k - 1` means `1 << (k − 1)`, because `-` binds tighter than `<<`. Write `(1 << k) - 1`. When in doubt, add parentheses: they cost nothing.

**Do not confuse bitwise with logical.** `&&`, `||` and `!` work on whole truth values: `2 && 1` is true, but `2 & 1` is 0. And `~5` is `−6`, while `!5` is 0.

### The precise version

Building the two standard masks, and the three arithmetic shortcuts they allow:

{{code: BITS-01/ops.cpp region=masks}}

Packing three small numbers into one word, and unpacking them:

{{code: BITS-01/ops.cpp region=pack-fields}}

Swapping the two halves of a 32-bit word with two shifts and an or:

{{code: BITS-01/ops.cpp region=rotate-halves}}

{{trace: BITS-01/ops.trace.md}}

The first table is the truth table above. The second applies all six operators to `x = 45` (`101101`) and `y = 27` (`011011`). The third checks `x & 1`, `x & 7` and `x >> 3` against `x % 2`, `x % 8` and `x / 8`. The next line packs the date 2026-12-20 into one number and unpacks it. The last line swaps the halves of `0x12345678` to get `0x56781234`. The program also checked the identities and the date packing on 3,000 random inputs.

### Example 1 · Reading the table for 45 and 27

Take `x = 45 = 101101` and `y = 27 = 011011`. Go column by column from the right.

| column | 0 | 1 | 2 | 3 | 4 | 5 |
|---|:-:|:-:|:-:|:-:|:-:|:-:|
| `x` | 1 | 0 | 1 | 1 | 0 | 1 |
| `y` | 1 | 1 | 0 | 1 | 1 | 0 |
| `x & y` | 1 | 0 | 0 | 1 | 0 | 0 |
| `x \| y` | 1 | 1 | 1 | 1 | 1 | 1 |
| `x ^ y` | 0 | 1 | 1 | 0 | 1 | 1 |

Reading each row from the left, `x & y = 001001 = 9`, `x | y = 111111 = 63` and `x ^ y = 110110 = 54`. Two checks: `45 + 27 = 72` equals `(x ^ y) + 2·(x & y) = 54 + 18 = 72` ✓, and `x | y = x + y − (x & y) = 72 − 9 = 63` ✓.

Now the shifts: `x << 2` slides `101101` two places to give `10110100 = 180 = 45 · 4` ✓. `x >> 2` drops the last two bits: `1011 = 11 = ⌊45 / 4⌋` ✓. And `~x`, looking only at the low 6 bits, flips to `010010 = 18`. For a 32-bit unsigned operand, `~45u` is `4,294,967,295 − 45 = 4,294,967,250`. The same bit pattern represents `−46` as a signed 32-bit two’s-complement integer.

### Example 2 · Using masks for remainders and parity

A problem asks: for each number, report whether it is odd, and its remainder modulo 8.

- Odd: `x & 1`. The lowest bit is 1 exactly for odd numbers. For `x = 45` that is 1. For `x = 1000` it is 0.
- Modulo 8: `8 = 2^3`, so the remainder is the low 3 bits: `x & 7`. For `x = 45 = 101101`, the low three bits are `101 = 5`, and `45 % 8 = 5` ✓.
- Division by 8, rounded down: `x >> 3`. `45 >> 3 = 101 = 5`, and `45 / 8 = 5` ✓.

All three give the same answers as `%` and `/` for non-negative numbers, and they compile to a single machine instruction. A modern compiler turns `x % 8` into `x & 7` for you when `x` is unsigned, so the manual trick buys speed only in unusual places. Its real value is **clarity of intent** when the code is about bits: "the low three bits" says what you mean.

For negative `x`, the two differ: `−13 % 8` is `−5` in C++, but `−13 & 7` is `3`. If you want the true non-negative remainder (for example, a bucket index with wrap-around), the mask is the correct tool. For a power of two `m`, `((x % m) + m) % m` is the long way round to `x & (m − 1)`.

### Example 3 · Packing a date into one number

Store a date as year (up to 4095), month (1 to 12) and day (1 to 31) in one `unsigned`. Month needs 4 bits (up to 15) and day needs 5 bits (up to 31). Put the day in the lowest 5 bits, the month in the next 4, and the year above them.

`packed = (year << 9) | (month << 5) | day`

For 2026-12-20: `2026 << 9 = 1,037,312`, `12 << 5 = 384`, and `20`. Adding the pieces gives `1,037,716`, the number in the trace. Reading it back:

- `day = packed & 0x1F` (mask of 5 ones) gives 20.
- `month = (packed >> 5) & 0xF` (shift out the day, mask of 4 ones) gives 12.
- `year = packed >> 9` (shift out day and month; nothing above is left to mask) gives 2026.

Because the year occupies the highest bits and the day the lowest, **comparing two packed numbers compares the dates**: `packDate(2026, 3, 31) < packDate(2026, 4, 1)`. That property makes a packed key a good sort key or map key, with no need for a struct and a custom comparator.

The cost of packing is a limit: a field wider than its slot overlaps its neighbour. Check the ranges of each field before packing, or mask the input with the field's width.

> [!why]
> **Why truth tables work.** Each output bit of AND, OR or XOR depends only on the two input bits in the same column. Checking four pairs of bits therefore proves a Boolean identity such as De Morgan’s law for the whole word. For addition, each column contributes one unit of its place value when exactly one bit is set and two units when both are set. Summing those contributions gives `a + b = (a ^ b) + 2·(a & b)` for non-negative integers. Shifts move bits between columns.

### What it costs

| Operation | Time | Notes |
|---|---|---|
| `&`, `\|`, `^`, `~` | `O(1)` | one machine instruction on a whole word |
| `<<`, `>>` | `O(1)` | shift count must be below the width of the type |
| `x & (m − 1)` for `m = 2^k` | `O(1)` | same as `x % m` for non-negative `x` |
| packing or unpacking one field | `O(1)` | a shift and a mask |
| work on `n` words | `O(n)` | each word handles 32 or 64 columns at once |

One AND can test 64 pairs of flags in a packed word. The speed of a complete program also depends on the cost of packing, reading and unpacking those flags. For shifts, check that the count is non-negative and smaller than the width of the promoted left operand.

### Where the picture breaks

- **Attendance sheets do not have carries.** `&`, `|` and `^` never pass anything between columns, but `+` does. That is the whole reason `a + b` and `a ^ b` differ.
- **A sheet has no hidden columns.** `~x` flips every column of the full word, including the ones above the number you were thinking of. Mask the result to your width, as the trace does with `& 63`.
- **Bits shifted out are lost.** In an unsigned word, shifting left by one discards the high bit and fills the low position with zero. Shifting back cannot recover the discarded bit.
- **A real classroom is not 64 wide.** The sheet picture suggests unlimited columns. A shift by 64 or more on a 64-bit value has no defined result.
- **The picture has no precedence.** On paper, "both present" and "same as zero" are separate steps. In C++ the comparison operators bind tighter than `&`, so you must add parentheses.

### Common mistakes

> [!watch]
> **Writing** `x & 1 == 0`. Symptom: the test is always false (or always true). Cause: `==` binds tighter than `&`, so it computes `x & (1 == 0)`. Fix: `(x & 1) == 0`.

> [!watch]
> **Writing** `1 << k - 1` **for the low-bit mask.** Symptom: a mask that is half as long as expected. Cause: `-` binds tighter than `<<`. Fix: `(1 << k) - 1`, and use `1ULL` for `k` above 30.

> [!watch]
> **Shifting by the width or more.** Symptom: unexpected results, or the same result as a shift by `k mod 32`. Cause: undefined behaviour for `k ≥ w`. Fix: special-case `k == w`, as in `k >= 64 ? ~0ULL : (1ULL << k) - 1`.

> [!watch]
> **Using** `~x` **and expecting a small number.** Symptom: `~5` prints `−6`, or a mask has 60 stray ones. Cause: `~` flips all bits of the word, including those above your field. Fix: mask the result with `& lowBits(w)`.

> [!watch]
> **Mixing up** `&` **with** `&&`. Symptom: `if (x & y)` is true for numbers that you meant to treat as separate flags, or `2 & 1` is 0 where you expected true. Cause: bitwise works column by column; logical works on whole numbers as true or false. Fix: use `&&` for conditions on truth values and `&` for bit work.

> [!watch]
> **Packing a field without checking its range.** Symptom: a month of 16 changes the year. Cause: the value spills into the next field. Fix: assert the range before packing, or mask with `& 0xF`.

> [!watch] **Mixing up xor and power.** Symptom: `2 ^ 10` gives 8 instead of 1024. Cause: in C++ `^` compares bits; it is no exponent. Fix: `1 << 10` for powers of two, and your own multiplication loop for other bases. `pow` works with decimals and can be off by one.


### Check yourself

1. **Q1:** What are `12 & 10`, `12 | 10` and `12 ^ 10`?

<details class="answer">
<summary>Show answer</summary>

`12 = 1100` and `10 = 1010`. And: `1000 = 8`. Or: `1110 = 14`. Xor: `0110 = 6`. Check: `12 + 10 = 22 = 6 + 2·8` ✓.

</details>

2. **Q2:** What is `100 & 15`, and what is `100 >> 4`?

<details class="answer">
<summary>Show answer</summary>

`100 = 01100100`. `100 & 15` keeps the low 4 bits `0100 = 4`, which is `100 mod 16`. `100 >> 4 = 0110 = 6`, which is `⌊100 / 16⌋`. Together `100 = 6·16 + 4`.

</details>

3. **Q3:** Which mask keeps bits 3 to 6 (four bits starting at bit 3)?

<details class="answer">
<summary>Show answer</summary>

`((1 << 4) - 1) << 3 = 15 << 3 = 120 = 01111000`. Or, to read the field, shift first and then mask: `(x >> 3) & 15`.

</details>

4. **Q4:** Why is `x & 1 == 0` wrong, and what does it actually compute?

<details class="answer">
<summary>Show answer</summary>

`==` binds tighter than `&`. It computes `x & (1 == 0)`, that is `x & 0`, which is always 0. The test is always false. Fix: `(x & 1) == 0`.

</details>

5. **Q5:** How many bits does the packed date format use, and why does it still sort correctly?

<details class="answer">
<summary>Show answer</summary>

`12 + 4 + 5 = 21` bits. The year is in the highest bits and the day in the lowest, so comparing two packed numbers compares year first, then month, then day. That is date order.

</details>

6. **Q6:** What are `13 & 1`, `13 >> 1` and `13 << 1`, and what do they mean in ordinary arithmetic?

<details class="answer">
<summary>Answer</summary>

1, 6 and 26. The first is the remainder modulo 2, the second is the half rounded down, the third is the double. For non-negative numbers this always holds, as long as the double still fits.

</details>

### Variants and extensions

- **Rotate.** A rotation moves the bits that fall off one end back to the other. `std::rotl` and `std::rotr` in `<bit>` do it for you.
- **Byte swapping.** Combining shifts and masks reorders the four bytes of a word, as in network byte order.
- **Bit fields in structs.** C++ lets you declare `unsigned month : 4;` and the compiler packs the fields, though the layout is compiler dependent.
- **Single-bit work.** Setting, clearing and flipping bit `i` use `1 << i` and the operators above ([[BITS-01.04]]).
- **Lowest set bit.** `x & −x` isolates it, a trick that depends on two's complement ([[BITS-02]]).
- **Sets.** A mask can stand for a set, with `|`, `&` and `& ~` as union, intersection and difference ([[BITS-01.07]]).

### What to practise next

- **Drill 1:** fill in the truth table for `a & ~b` and `~a | b` by hand, and say in words what each one means for two attendance sheets.
- **Drill 2:** write `lowBits(k)` for `k` from 0 to 64 and test every value against a loop that builds the mask by setting bits one at a time ([[CON-03.07]]).
- **Drill 3:** pack three fields into a `long long`, write a function that returns each field, and test round-trips on 100,000 random triples.

### Quick recap

- `&` is "both", `|` is "any", `^` is "different", `~` flips all bits, and the shifts slide the row.
- The first four work column by column, so identities on single bits hold for whole numbers.
- `a + b = (a ^ b) + 2·(a & b)`, and De Morgan's laws hold for `&`, `|` and `~`.
- Masks select bits: `1 << i` is bit `i`, and `(1 << k) − 1` is the low `k` bits. `x & ((1 << k) − 1)` is `x mod 2^k`.
- `x << k` multiplies by `2^k`; `x >> k` divides by `2^k`, rounding down.
- Bitwise operators bind more loosely than `==`: write `(x & 1) == 0`.
- Use `1ULL` for wide masks, and never shift by the width of the type or more.
