---
id: BITS-01.04
title: "Checking and setting bit i"
level: L2
hard: false
prereqs: [BITS-01.03]
cues: ["checking and setting bit i", "test bit i", "set bit i", "clear bit i", "toggle bit i", "flip a bit", "(x >> i) & 1", "x | (1 << i)", "x & ~(1 << i)", "x ^ (1 << i)", "extract a field of bits", "write a field", "swap two bits", "bit array", "bitset by hand", "list the set bits", "1ULL << i"]
---

### Four edits on a single switch

The last section built a toolkit of operators and masks. Now put it to its most common use: **looking at and changing one bit** of a number, leaving the others alone. There are four moves, and every bit trick in a contest program is built from them.

- **Test** bit `i`: is it 1?
- **Set** bit `i`: make it 1, whatever it was.
- **Clear** bit `i`: make it 0, whatever it was.
- **Toggle** bit `i`: flip it.

All four use the same helper, the mask `1 << i`, which has a one at position `i` and zeros everywhere else. What changes is the operator you combine it with.

- Set: `x | (1 << i)`. ORing with a one forces a 1, and ORing with zeros changes nothing.
- Clear: `x & ~(1 << i)`. The inverted mask has a zero at `i` and ones everywhere else, so ANDing keeps every bit but `i`, and wipes `i`.
- Toggle: `x ^ (1 << i)`. XORing with a one flips, and XORing with zeros does nothing.
- Test: `(x >> i) & 1`, or equivalently `(x & (1 << i)) != 0`.

Then there are **groups** of bits: read a field of `len` bits starting at `lo`, write a new value into it, or set a whole range at once. After that comes the next step up in scale: a row of thousands of yes-or-no flags stored in an array of 64-bit words, which uses one bit per flag and takes one eighth of the memory of an array of `bool`.

> [!picture]
> **Everyday picture: a row of coat hooks and a one-finger poker.** A row of hooks on a wall, each either holding a coat (1) or empty (0). You have a poker that touches exactly one hook, the one at position `i`. You can ask "is there a coat?", hang a coat, remove a coat, or swap the state, and every other hook stays as it was. The poker is the mask `1 << i`.
>
> | At the wall | In the program |
> |---|---|
> | the row of hooks | the bits of `x` |
> | the hook at position `i` | bit `i` |
> | the poker | the mask `1 << i` |
> | look at the hook | test: `(x >> i) & 1` |
> | hang a coat | set: `x \| mask` |
> | take the coat off | clear: `x & ~mask` |
> | swap empty and full | toggle: `x ^ mask` |

![A row of eight hooks holding the pattern 01101001. Below it is the mask 1 shifted left by 2, which is 00000100 and touches hook 2 only. The bottom row is x or mask, which is 01101101, so hook 2 is now on and every other hook is unchanged.](img/hooks.svg)

### The idea in plain words

**The mask touches one position.** `1 << i` is 1 followed by `i` zeros. Every operation below combines `x` with this mask, and the choice of operator picks the effect. The rule to remember is what each operator does to **the positions where the mask has a 1** (the positions where it has a 0, `x` is left alone in all of `|`, `^`, and in `&` with the inverted mask):

| Operator with `mask` | At the one-positions | Elsewhere |
|---|---|---|
| `x \| mask` | forced to 1 | unchanged |
| `x & ~mask` | forced to 0 | unchanged |
| `x ^ mask` | flipped | unchanged |
| `x & mask` | kept (all others cleared) | cleared |

**Test, then act, or act directly.** To make bit `i` 1, you do not need to test first: `x | mask` is already correct whether the bit was on or off. Likewise `x & ~mask` clears it either way. Only toggling needs no test as well, because it does the right thing whatever the previous state. If you need to **assign** a value `v` (0 or 1), clear first and then OR in `v << i`: `(x & ~mask) | ((ull)v << i)`.

**Fields.** A field is `len` consecutive bits starting at bit `lo`. To read it: shift it down to the bottom, then mask its width: `(x >> lo) & ((1 << len) − 1)`. To write a new value `v`: build a mask `hole = ((1 << len) − 1) << lo`, clear the hole in `x`, and OR in `(v << lo) & hole`. The last `& hole` protects the neighbours if `v` is too wide. To set a range of bits from `l` up to `r − 1`: `x | (low(r) & ~low(l))`, where `low(k) = (1 << k) − 1`.

**Swapping two bits.** If the two bits are equal, nothing changes. If they differ, toggling both swaps them. So: `if (bit i != bit j) x ^= (1 << i) | (1 << j)`.

**Walking through the set bits.** To list the positions of the ones in `x`, test each position from 0 to 63. This costs 64 steps whatever the value. A faster way, by removing the lowest set bit each time, appears in the next article ([[BITS-02]]).

**A bit array.** To store `n` flags, use an array of `⌈n / 64⌉` words. Flag `i` lives in word `i >> 6` (that is, `i / 64`), at bit `i & 63` (that is, `i % 64`). The four edits become one line each. Memory drops by a factor of 8 against an array of `bool` and by a factor of 64 against an array of `int`. The standard library has `std::bitset<N>` for fixed sizes known at compile time; the hand-made version is useful when the size is a variable, or when you want to operate on whole words.

**Choose the mask type before shifting.** On this platform `1 << 40` shifts a 32-bit `int` too far. Assigning the result to a wider variable comes too late. Write `1ULL << i` for positions 0 through 63 and store the flags in a 64-bit unsigned word.

### The precise version

The four single-bit edits, plus assigning a chosen value:

{{code: BITS-01/bitedit.cpp region=four-edits}}

Reading and writing a group of bits, and setting a range:

{{code: BITS-01/bitedit.cpp region=fields}}

Swapping two bits, and listing the positions of the ones:

{{code: BITS-01/bitedit.cpp region=swap-and-list}}

A long row of flags packed into 64-bit words:

{{code: BITS-01/bitedit.cpp region=bit-array}}

{{trace: BITS-01/bitedit.trace.md}}

The first table starts from `x = 01101001` and applies five operations, showing the mask used and the result. The second table reads and writes the three-bit field starting at bit 2, and sets bits 1 to 4. The following lines swap two bits, list the one-positions of 105 (0, 3, 5, 6), and show that 1,000 flags need only 16 words, 128 bytes. The program also compared every routine with `std::bitset` and `vector<bool>` on thousands of random operations.

### Example 1 · Four edits on 01101001

Start with `x = 01101001 = 105`. The set bits are at positions 0, 3, 5 and 6.

- **Test bit 3:** `(x >> 3) & 1`. Shifting down gives `01101`, and its last bit is 1. Bit 3 is on.
- **Set bit 2:** `x | 00000100 = 01101101 = 109`. Bit 2 was off and is now on.
- **Clear bit 0:** `x & 11111110 = 01101000 = 104`. Bit 0 was on and is now off.
- **Toggle bit 7:** `x ^ 10000000 = 11101001 = 233`. Bit 7 was off and is now on.
- **Assign bit 6 = 0:** `(x & ~01000000) | 0 = 00101001 = 41`.

Notice that setting a bit that is already on, or clearing a bit that is already off, changes nothing. These operations are **idempotent**: doing them twice is the same as doing them once. Toggle is the opposite: doing it twice brings you back to where you started.

### Example 2 · Fields: three bits from bit 2

The field of three bits starting at bit 2 of `01101001` is bits 4, 3 and 2: `0 1 0`, that is 2.

- Read: `(x >> 2) & 7`. Shifting down by 2 gives `011010`, and the low three bits are `010 = 2` ✓.
- Write 6 (`110`) into the field: the hole is `00011100`. Clear it: `01101001 & 11100011 = 01100001`. Then OR in `110 << 2 = 00011000`. The result is `01111001 = 121`.

Reading the field back from the result gives `(121 >> 2) & 7 = 011110 & 111 = 110 = 6` ✓, and bits outside the field, positions 0, 1, 5, 6 and 7, are as before: `01_ _ _ _01`.

Setting a range: bits 1 to 4 (that is, from `l = 1` up to but not including `r = 5`). `low(5) = 00011111`, `low(1) = 00000001`, and `low(5) & ~low(1) = 00011110 = 30`. OR it in to switch on all four positions at once.

What if the new value is too wide? Writing 13 (`1101`, four bits) into a three-bit field would spill into bit 5. The `& hole` in the code keeps only the low three bits (`101 = 5`) and leaves the neighbour untouched. Whether that silent truncation is what you want is a separate question: asserting the range is the safer choice.

### Example 3 · A thousand flags in sixteen words

A problem marks, flips and tests up to 1,000 on/off flags, and you want a compact structure.

Use `⌈1000 / 64⌉ = 16` words, which is 128 bytes. Flag 500 lives in word `500 >> 6 = 7` at bit `500 & 63 = 52`, since `7·64 + 52 = 500` ✓. Flag 63 is in word 0, bit 63; flag 64 is in word 1, bit 0. The boundary between words is the place to test for off-by-one errors.

Setting flag 999: word 15, bit `999 − 960 = 39`. In code: `words[999 >> 6] |= 1ULL << (999 & 63)`. Here the shift count is 39, so the left operand and the destination word both need at least 40 bits.

Counting a word at a time is where this structure shines: to know how many flags are on, add `popcount` of each of the 16 words. To merge two sets of flags, OR the words pairwise: 16 operations instead of 1,000. The same idea scales to a million flags in about 16,000 words, and a union of two such sets takes microseconds.

> [!why]
> **Why each edit leaves the other bits alone.** Look at one column at a time. In every column where the mask has a 0, OR with 0 returns the old bit, AND with 1 (the inverted mask) returns the old bit, and XOR with 0 returns the old bit. In the single column where the mask has a 1, OR forces 1, AND with 0 forces 0, and XOR flips. The columns never interact, so what happens at position `i` cannot affect any other position. This is the same independence that made the truth tables in the last section enough to prove every identity.

### What it costs

| Operation | Time | Notes |
|---|---|---|
| test, set, clear, toggle one bit | `O(1)` | a shift and one logical operation |
| read or write a field | `O(1)` | a shift, a mask and an `or` |
| list the one-bits by scanning | `O(w)` | 64 steps whatever the value |
| bit array of `n` flags | `O(⌈n / 64⌉)` words of memory | one eighth of a byte array |
| merge two bit arrays | `O(⌈n / 64⌉)` | one `|` per word |

For a million flags the bit array uses about 125 kilobytes; a byte array would use a megabyte, and an `int` array four.

### Where the picture breaks

- **A hook holds one coat.** A real wall has bigger things than yes or no. A field of several bits is more like a shelf that holds a small number, and the picture only covers the single-bit case.
- **The poker is not a finger.** It is a number of the same width as `x`. A mask of the wrong width, such as `1` instead of `1ULL`, silently touches the wrong hooks.
- **Hooks are numbered from the right.** On the wall you see hook 0 on the right and hook 7 on the left, which feels backwards but matches `2^i`.
- **A wall does not wrap.** On a real wall, hook 64 does not exist. The shift `1ULL << 64` is undefined, so a bit array must split a long row across several words.
- **Coats do not have two states for "unknown".** A bit is on or off. If a problem needs "not yet decided", you need a second bit array or a different structure.

### Common mistakes

> [!watch]
> **Confusing the sign bit with a shift past the word.** On this platform `1u << 31` sets the highest bit of a 32-bit unsigned word. A count of 32 is already outside its valid range. For position 32 use `1ULL << 32` and store the result in a 64-bit word.

> [!watch]
> **Forgetting the** `~` **when clearing.** Symptom: `x & (1 << i)` wipes every bit except `i`. Cause: ANDing with the mask keeps, not clears. Fix: `x & ~(1 << i)`.

> [!watch]
> **Testing with** `x & (1 << i) == 1`. Symptom: the test is false for every `i` above 0. Cause: `x & (1 << i)` equals `2^i`, not 1; and `==` binds first anyway. Fix: `((x >> i) & 1) == 1` or `(x & (1ULL << i)) != 0`.

> [!watch]
> **Writing a field value that is too wide.** Symptom: a neighbouring field changes. Cause: the value spills past the field. Fix: mask with the field width and assert the range.

> [!watch]
> **Converting a flag count to words with** `n / 64`. Symptom: the last flags land outside the array. Cause: integer division rounds down. Fix: `(n + 63) / 64` words.

> [!watch]
> **Swapping two bits by toggling both without a test.** Symptom: equal bits get flipped instead of left alone. Cause: toggling both is a swap only when they differ. Fix: check `bit i != bit j` first.

> [!watch] **Shifting an** `int` **one for a 64-bit word.** Symptom: bits above 30 are never set, or many are set at once. Cause: in `x |= 1 << 40` the `1` is an `int`, and a shift by 40 is not allowed for it, even if `x` is a `long long`. Fix: write `1LL << 40`, or `1ULL << 40` for unsigned words.


### Check yourself

1. **Q1:** What does `x |= 1 << 4` do to `x = 00101001`?

<details class="answer">
<summary>Show answer</summary>

It sets bit 4: `00101001 | 00010000 = 00111001`.

</details>

2. **Q2:** Which expression clears the lowest three bits of `x`?

<details class="answer">
<summary>Show answer</summary>

`x & ~7`. The mask `7 = 111` selects the low three bits, `~7` has zeros there and ones elsewhere. For `x = 101101` the result is `101000`.

</details>

3. **Q3:** In a bit array, which word and bit hold flag 200?

<details class="answer">
<summary>Show answer</summary>

Word `200 >> 6 = 3`, bit `200 & 63 = 8`. Check: `3·64 + 8 = 200` ✓.

</details>

4. **Q4:** How many flags can 20 words of 64 bits hold, and how many bytes is that?

<details class="answer">
<summary>Show answer</summary>

`20 · 64 = 1,280` flags, in `20 · 8 = 160` bytes.

</details>

5. **Q5:** Swap bits 1 and 4 of `x = 10110`.

<details class="answer">
<summary>Show answer</summary>

Bit 1 is 1 and bit 4 is 1: they are equal, so nothing changes, `10110`. For `x = 10100`, bit 1 is 0 and bit 4 is 1, so toggle both: `x ^ 10010 = 00110`.

</details>

6. **Q6:** `x = 1100`. You apply `x ^= 1 << 2` twice. What do you get after the first time and after the second?

<details class="answer">
<summary>Answer</summary>

First `1000`, then `1100` again. Toggling changes bit 2 each time, so two toggles cancel. Setting with `|` twice would leave the bit on.

</details>

### Variants and extensions

- `std::bitset<N>`. The standard library type has `set`, `reset`, `flip`, `test`, `count` and `to_ullong`, for sizes fixed at compile time.
- **Iterating the one-bits quickly.** Removing the lowest set bit each time visits only the ones ([[BITS-02]]).
- **Sets of items.** A word of flags is a set of small integers, and the operators are union, intersection and difference ([[BITS-01.07]]).
- **Bitsets for speed.** Whole-word operations on flag arrays can speed up some searches by a factor of 64 ([[DS-16]]).
- **Prefix counts.** Combining per-word popcounts with prefix sums answers "how many flags below `i`" in `O(1)` ([[DS-02]]).
- **Fenwick trees.** A tree whose cells depend on the lowest set bit of the index ([[DS-07]]).

### What to practise next

- **Drill 1:** write `getField` and `setField`, and test with random values that bits outside the field never change ([[CON-03.07]]).
- **Drill 2:** build a `BitArray` and compare it against `vector<bool>` after 100,000 random set, clear and flip operations.
- **Drill 3:** write `swapBits` and test every pair `(i, j)` on a few random 16-bit values against a version that reads and writes each bit separately.

### Quick recap

- One mask, `1 << i`, does all single-bit work. Choose the operator: `|` sets, `& ~` clears, `^` toggles, `>> i` then `& 1` tests.
- Setting and clearing are idempotent. Toggling twice undoes itself.
- A field is read with a shift then a mask, and written by clearing a hole and OR-ing in the shifted value.
- Swap two bits by toggling both, but only if they differ.
- A bit array stores flag `i` in word `i >> 6` at bit `i & 63`, and takes `(n + 63) / 64` words.
- Use `1ULL` whenever a shift can pass 30, and keep the data unsigned.
