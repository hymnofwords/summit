---
id: LNG-19.10
title: "<bit> utilities"
level: L3
hard: false
prereqs: [LNG-19.09]
cues: ["<bit> utilities", "popcount", "countr_zero", "countl_zero", "bit_width", "bit_ceil", "bit_floor", "has_single_bit", "rotl and rotr", "__builtin_popcount truncates long long", "x & -x lowest set bit", "iterate submasks", "Gosper's hack", "floor of log2 without floating point", "gray code"]
---

> [!story] The popcount that lost a bit
> Omar counts how many of the 64 switches in a mask are on. He writes `__builtin_popcount(mask)`, where `mask` is a `long long`, and tests it with a mask that has bit 40 and bit 0 set. The answer is 1, not 2.
>
> The builtin called `__builtin_popcount` takes an `unsigned int`, which has 32 bits. His 64-bit mask was cut down to its low 32 bits on the way in, and bit 40 was thrown away. The compiler did not warn. The fix is one letter: `__builtin_popcountll`. The better fix is the C++20 function `popcount` from the `<bit>` header, which looks at the real type of its argument and cannot make this mistake.

Bit tricks are everywhere in contest code: subsets as masks, flags, sparse tables, Fenwick trees, hashing. For years they were written with compiler builtins whose names and argument types had to be remembered (`__builtin_clz`, `__builtin_ctzll`, `__lg`). C++20 added the `<bit>` header with plain names that work for every unsigned type and are defined even for the awkward input zero. This section covers those functions, the classic tricks that use them (the lowest set bit, submasks, Gosper's hack for masks with k bits), and the traps.

### The picture: eight piano keys

> [!picture] Eight piano keys
> A short stretch of a piano has eight keys. A key held down is a 1, a free key is a 0. Counting how many keys are held down is `popcount`. Counting free keys from the right end up to the first held key is `countr_zero`. Counting free keys from the left end down to the first held key is `countl_zero`. The position of the leftmost held key, counted from 1, is `bit_width`. Lifting the lowest held key is `x & (x - 1)`.
>
> | At the keyboard | In C++ |
> |---|---|
> | a key held down | a bit set to 1 |
> | how many keys are held | `popcount(x)` |
> | free keys at the right end before the first held key | `countr_zero(x)`: the position of the lowest set bit |
> | free keys at the left end before the first held key | `countl_zero(x)` |
> | how far up the keyboard the highest held key is | `bit_width(x)`, which equals floor(log2 x) + 1 |
> | lifting the lowest held key | `x &= x - 1` |
> | holding only the lowest held key | `x & -x` |
> | shifting the whole chord, the leftmost key wrapping to the right end | `rotl(x, s)` |

![Eight piano keys for x = 40, with keys 3 and 5 held down. popcount is 2, countr_zero is 3, countl_zero is 2 and bit_width is 6.](img/keys.svg)

### The idea in plain words

The header `<bit>` has these functions. All of them need an **unsigned** integer type (`unsigned`, `unsigned long long`, `unsigned char`, …) and work in constexpr.

| Function | Meaning | For 40 = 00101000 (8 bits) |
|---|---|---|
| `popcount(x)` | number of 1 bits | 2 |
| `countr_zero(x)` | zeros at the low end | 3 |
| `countl_zero(x)` | zeros at the high end (depends on the type's width) | 2 |
| `countr_one(x)`, `countl_one(x)` | the same, counting ones | 0, 0 |
| `bit_width(x)` | smallest number of bits that holds x; 0 for 0 | 6 |
| `bit_floor(x)` | the largest power of two not above x | 32 |
| `bit_ceil(x)` | the smallest power of two not below x | 64 |
| `has_single_bit(x)` | true if x is a power of two | false |
| `rotl(x, s)`, `rotr(x, s)` | rotate bits left or right by s | — |
| `bit_cast<T>(v)` | reinterpret the bytes of v as type T | — |

With an unsigned zero, `popcount(0u)`, `bit_width(0u)` and `bit_floor(0u)` return 0. The smallest power of two at least zero is 1, so `bit_ceil(0u)` returns 1. Both `countr_zero(0u)` and `countl_zero(0u)` return the width of `unsigned`, here 32. The suffix `u` matters because these functions require unsigned operands. The older builtins `__builtin_ctz(0)` and `__builtin_clz(0)` have undefined behaviour.

### A tiny example by hand

A program listed the functions for seven 8-bit numbers.

{{trace: LNG-19/bits.trace.md}}

In the **8-bit** table, 40 is `00101000`. It has two ones, two leading zeros, three trailing zeros and width 6. With a 32-bit `unsigned`, `countl_zero(40u)` gives 26 because the representation has 24 more zeros on the left. The rounded powers are 32 and 64 in either width. For 64 itself, both powers are 64. For 255, the ceiling is 256. This fits the type of `255u`, but calling `bit_ceil` with an 8-bit unsigned argument of 255 would violate its range requirement.

### The precise version

**The facts in one function.**

{{code: LNG-19/snippets.cpp region=bit-basics}}

The example calls `bitFacts` with positive inputs. Zero also has defined results for every operation in the helper. The important restriction is at the upper end. For a 32-bit `unsigned`, keep `x ≤ 2^31` so the result of `bit_ceil(x)` fits.

**The lowest set bit.** The expression `x & -x` (written `x & (~x + 1)` for an unsigned number) keeps only the lowest 1. Subtracting it, or using `x &= x - 1`, clears it. Together they walk through the set bits of a mask, lowest first.

{{code: LNG-19/snippets.cpp region=bit-lowbit}}

`setBits(mask)` returns the positions of the 1 bits in increasing order. Each pass of the loop costs O(1), so the loop takes O(popcount) steps, not O(width). The same idea is the heart of the Fenwick tree ([[DS-07]]), which moves by `i & -i`.

**All submasks.** To visit every submask `s` of a mask `m` (every `s` whose bits are a subset of m's bits), start at `s = m` and repeat `s = (s - 1) & m`. The loop ends after it visits 0.

{{code: LNG-19/snippets.cpp region=bit-submasks}}

A mask with p bits set has 2^p submasks, and this loop produces each exactly once, from the largest to 0. Summed over all masks of n bits, the total work is 3^n, which is the cost of the "subset of a subset" dynamic programmes of [[DP-04]].

**Logarithms without floating point.**

{{code: LNG-19/snippets.cpp region=bit-log2}}

`floorLog2(x)` is `bit_width(x) - 1` for x ≥ 1. `ceilLog2(x)` is `bit_width(x - 1)` for x ≥ 2 and 0 for x = 1. A `double` version, `log2(x)`, first converts `x` to a `double`, which keeps only 53 bits. For `x = 2^60 − 1` the conversion rounds up to 2^60, and `(int)log2(x)` gives 60 instead of 59. The bit version is exact for every `unsigned long long`.

**Rotation and Gray code.**

{{code: LNG-19/snippets.cpp region=bit-rotate-gray}}

`rotl(x, s)` rotates a value left by `s` places, with the bits that fall off the top coming back at the bottom. For an 8-bit value, `rotl(0b10000001, 1)` is `0b00000011`. The Gray code `i ^ (i >> 1)` lists numbers so that neighbours differ by one bit.

**Three traps.** First, `<bit>` functions **reject signed types**: `popcount(x)` for an `int x` is a compile error ("constraints not satisfied"). Cast to the unsigned type, `popcount((unsigned)x)`, after making sure `x` is not negative. Second, the old builtins take specific types: `__builtin_popcount` takes an `unsigned int` and `__builtin_popcountll` takes an `unsigned long long`. A `long long` passed to the first loses its high half. A test program gave 2 for `__builtin_popcount` of a `long long` with bits 40, 2 and 0 set, while `popcount` of the unsigned 64-bit value gave the true 3. Third, `countl_zero` depends on the width of the **type**: for the number 40, it is 26 as an `unsigned` and 58 as an `unsigned long long`.

### Why it works

A processor has instructions for these operations (`popcnt`, `tzcnt`, `lzcnt`), and the compiler uses them when the target allows it. Without those flags, it uses a short sequence of shifts and masks. Either way, the function is O(1) for a machine word.

The tricks follow from how binary subtraction works. Subtracting 1 from `x` flips the lowest 1 to 0 and turns all the zeros below it into ones. So `x & (x - 1)` clears exactly the lowest 1, and `x & -x`, which uses two's complement (`-x` equals `~x + 1`), keeps exactly the lowest 1. The submask loop `(s - 1) & m` does the same inside `m`: it subtracts 1 and then removes the bits that are not allowed.

**Check on the tiny example.** For x = 40 = 101000 in binary, `x - 1` is 39 = 100111. The AND `40 & 39` is 100000, which is 32: the lowest 1 (at position 3) was removed. And `40 & -40` is 001000 = 8, the lowest 1 by itself. `countr_zero(40u)` is the position of that bit, 3.

### What it costs

| Operation | Cost |
|---|---|
| `popcount`, `countr_zero`, `countl_zero`, `bit_width` | O(1): one or a few machine instructions |
| walking the set bits of a mask | O(number of set bits) |
| all submasks of m | O(2^popcount(m)) |
| all submasks of all masks of n bits | O(3^n) |
| all masks of n bits with exactly k ones, by Gosper's hack | O(C(n, k)) steps |

For n = 20 and k = 10 that is C(20, 10) = 184,756 masks, compared with 2^20 = 1,048,576 for a scan that tests every mask.

### Example problem E1: all masks with exactly k ones

> **Problem.** You get n and k with 1 ≤ n ≤ 20 and 0 ≤ k ≤ n. Consider all n-bit masks (numbers from 0 to 2^n − 1) with exactly k bits set. Print how many there are, their sum, and the largest one.

**Plan.**
1. The smallest such mask has its k lowest bits set: `(1 << k) - 1`. The largest is that mask shifted up by n − k.
2. Gosper's hack turns a mask into the **next larger** mask with the same number of ones, without testing the masks in between. Visit masks from the smallest until the value reaches 2^n.
3. The step: let `lowest = m & -m` be the lowest 1, `ripple = m + lowest` (the lowest block of ones carries over into one new 1 above it), and `ones = ((m ^ ripple) >> 2) / lowest` (the ones that dropped out of the block, put back at the bottom). The next mask is `ripple | ones`.
4. For k = 0 the only mask is 0: stop before the step, since `m + lowest` would be 0 and `lowest` is 0.

{{code: LNG-19/gosper.teach.cpp region=solve}}

Take n = 4, k = 2. The first mask is 0011 (3). Its lowest bit is 1, `ripple` is 0100, `m ^ ripple` is 0111, shifted by two it is 0001, divided by the lowest bit it is 0001, so the next is 0101 (5). Then 0110 (6), 1001 (9), 1010 (10), 1100 (12), and the next step gives 10001 (17), which is above the limit of 16, so the loop ends. Count 6, sum 3 + 5 + 6 + 9 + 10 + 12 = 45, largest 12.

The division by `lowest` could be written as a shift by `countr_zero(m)`: that is the `<bit>` way. It does the same on a machine that divides slowly.

The program was checked against a brute-force program that loops over all 2^n masks and counts their bits one at a time, on 1,000 random small inputs and 9 hand-made inputs. The random inputs take n up to 10 most of the time and up to 20 one time in four, with k anywhere from 0 to n. The hand-made inputs cover n = 1 with k = 0 and k = 1, n = 5 with k = 0 and k = 5, n = 20 with k = 10, 1, 19, 20 and 0.

**Cost.** O(C(n, k)) steps, at most about 1.8·10^5 for n = 20, plus O(1) per step.

**Contest version.** For n ≤ 20 the plain scan of all 2^n masks is fast enough, about 10^6 steps. Use `popcount` to test each mask.

{{code: LNG-19/gosper.contest.cpp region=snippet}}

It passed the same tests. For n = 20 it does about a million `popcount` tests, a few milliseconds. Gosper's hack matters when n is near 30 or when the same walk is repeated many times.

### Where the picture breaks

- **A piano has a fixed width.** `countl_zero` depends on the width of the type. A keyboard of eight keys and a keyboard of 64 keys count different numbers of free keys.
- **Keys are pressed one at a time.** Bit operations act on all bits at once: `x & y` presses and releases all keys in one move.
- **There is no negative key.** Signed types add a sign bit and `-x` has meaning in two's complement, which the picture does not show. The `<bit>` functions refuse signed types for that reason.
- **A key is either up or down.** `bit_ceil` and `bit_floor` talk about powers of two, which the keyboard picture can show only as a chord with a single key down.

### Mistakes and misconceptions

> [!watch] Using the builtin with the wrong width
> `__builtin_popcount` on a `long long` drops the high 32 bits. Use `popcount` on an unsigned type, or `__builtin_popcountll`.

> [!watch] Calling the functions with a signed number
> `std::popcount(x)` with `int x` does not compile. If you convert −1 to `unsigned`, you get 32 ones, which may surprise you. Convert on purpose, `popcount((unsigned)x)`, and make sure that `x` is not negative.

> [!watch] Using countl_zero for the position of the top bit
> `countl_zero(x)` counts from the top of the **type**, not from the number. The position of the top set bit is `bit_width(x) - 1`.

> [!watch] bit_ceil of a number that is too large
> `bit_ceil(x)` is undefined when the next power of two does not fit the type. For a 32-bit `unsigned`, any `x` above 2^31 is a problem. Widen first.

> [!watch] Shifting by the width or more
> `1 << 32` for a 32-bit `int` is undefined. Use `1ull << k` for k up to 63, and keep k below the width.

> [!watch] Forgetting that submask loops include 0
> `for (s = m; s; s = (s - 1) & m)` stops before 0 and skips it. The loop with the break after 0 visits all 2^popcount(m) submasks.

> [!watch] log2 on doubles for exact powers
> `(int)log2(x)` rounds `x` to a `double` first: for `x = 2^60 − 1` it gives 60, not 59. Use `bit_width(x) - 1`.

### Check yourself

**1. Predict.**
`cout << popcount(13u) << ' ' << countr_zero(12u) << ' ' << bit_width(12u);` What is printed?

<details class="answer">
<summary>Show answer</summary>

`3 2 4`. 13 is 1101 (three ones). 12 is 1100 (two zeros at the low end, and its width is four bits).

</details>

**2. Find the bug.**
`long long mask = (1LL << 40) | 5; cout << __builtin_popcount(mask);` prints 2. What is the correct number, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

The mask has three ones (bit 40, bit 2 and bit 0), so the answer is 3. The builtin takes an `unsigned int` and loses bit 40. Use `popcount((unsigned long long)mask)` or `__builtin_popcountll(mask)`.

</details>

**3. Walk the bits.**
List, in order, the positions that `setBits(0b101100)` returns.

<details class="answer">
<summary>Show answer</summary>

`2, 3, 5`. The lowest set bit is at position 2 (value 4); clearing it leaves 101000, whose lowest set bit is at 3, then 5.

</details>

**4. Count the submasks.**
How many submasks does the mask 0b1011 have, and in what order does `s = (s - 1) & m` visit them?

<details class="answer">
<summary>Show answer</summary>

Three bits set, so 2^3 = 8 submasks. The order is 1011, 1010, 1001, 1000, 0011, 0010, 0001, 0000.

</details>

**5. Complexity.**
Give the cost of visiting every submask of every mask of n = 15 bits, and compare with 4^15.

<details class="answer">
<summary>Show answer</summary>

The total is 3^15 = 14,348,907, since each bit is outside the mask, in the mask but not in the submask, or in both. 4^15 = 1,073,741,824 would be the cost of testing every pair of masks.

</details>

**6. Round to a power of two.**
Give `bit_floor(100u)`, `bit_ceil(100u)` and `has_single_bit(100u)`.

<details class="answer">
<summary>Show answer</summary>

64, 128 and false. 100 lies between 64 and 128, and it is not itself a power of two.

</details>

### Variants and extensions

- **Mask-based dynamic programming.** The bit tools above are the working parts of subset DP ([[DP-04]], [[BITS-02]]). The binary basics are in [[BITS-01]], and the bitset tricks are in [[LNG-17]].
- `bitset<N>`. A fixed-size array of bits with `count()`, `_Find_first()`, shifts and logic, useful when N is large.
- **Next permutation of bits.** Gosper's hack is "the next mask with the same popcount". For other families of masks, use `countr_zero` to jump.
- `bit_cast`. Reads a `double` as a 64-bit number without undefined behaviour: `bit_cast<unsigned long long>(1.0)` is 0x3ff0000000000000.
- `endian`. `std::endian::native` tells you whether the machine is little- or big-endian. Contests rarely care.

### What to practise next

- **Drill 1:** write `isPowerOfTwo` three ways: with `has_single_bit`, with `x & (x - 1)`, and with `popcount`. Test on 0, 1, 2, 3, 1024.
- **Drill 2:** enumerate all subsets of a 5-element set with a `for` loop over `0 .. (1 << 5) - 1`, then again by the submask loop from the full mask.
- **Drill 3:** use Gosper's hack to print all masks with n = 5, k = 3 in increasing order, and check that there are ten.

### Quick recap

- `<bit>` gives `popcount`, `countr_zero`, `countl_zero`, `bit_width`, `bit_floor`, `bit_ceil`, `has_single_bit`, `rotl`, `rotr`.
- Pass unsigned values. At zero, `bit_width(0u)` is 0, `bit_ceil(0u)` is 1 and `countr_zero(0u)` is the type’s width.
- `x & (x - 1)` clears the lowest 1. `x & -x` keeps it. Submasks: `s = (s - 1) & m`.
- `floor(log2 x)` is `bit_width(x) - 1`: exact, and no floating point.
- `__builtin_popcount` takes 32 bits: a `long long` loses its high half.
- Gosper's hack visits exactly the masks with k ones, in increasing order, in O(C(n, k)).
