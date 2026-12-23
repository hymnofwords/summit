---
id: BITS-01.01
title: "Binary representation"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["binary representation", "binary", "base 2", "bits", "place value", "decimal to binary", "binary to decimal", "bit length", "power of two", "how many bits", "highest set bit", "2^k", "unsigned", "next power of two", "number of digits in base 2"]
---

### Numbers as rows of switches

Every number in a computer is stored as a row of **bits**. A bit is a single switch that is either off (0) or on (1). The row of switches is the number. Nothing else is stored.

You already use the same idea every day with ten digits instead of two. The decimal number 305 means "3 hundreds, 0 tens and 5 ones". Each position has a **place value** (1, 10, 100, …), each digit says how many of that place value to take, and the number is the total. Binary works the same way. The only differences are that each place value is double the one to its right (1, 2, 4, 8, 16, …), and each digit can only be 0 or 1, meaning "take it" or "leave it".

So the binary number `101011` means: take 32, leave 16, take 8, leave 4, take 2, take 1. The total is `32 + 8 + 2 + 1 = 43`.

Why does a contest programmer care? Three reasons.

- **Speed.** An operation on a whole row of 64 bits takes one machine step. Later sections turn that into sets, parity checks and tiny tables that fit in a single integer.
- **Limits.** Knowing that an `int` has 32 bits explains where `2147483647` comes from, and why `1 << 31` misbehaves. Most overflow bugs are bit-width bugs.
- **Counting.** `n` bits can show exactly `2^n` different patterns. That is the number of subsets of `n` items, and it tells you immediately which brute-force searches are possible.

This section gives you the picture of a number as a row of bits, plus four small tools: convert to binary, convert back, find how many bits a number needs, and recognise powers of two.

> [!picture]
> **Everyday picture: a panel of lamps, each worth double the one on its right.** Imagine eight lamps in a row. The rightmost is worth 1, the next 2, then 4, 8, 16, 32, 64 and 128. A lit lamp adds its value to the total, and an unlit lamp adds nothing. The pattern of lit lamps is the number.
>
> | On the panel | In the program |
> |---|---|
> | one lamp | one bit |
> | the lamp's value (1, 2, 4, …) | the place value `2^i` of bit `i` |
> | lit or unlit | the bit is 1 or 0 |
> | the total of the lit lamps | the number |
> | adding a lamp on the left | one more bit: the largest number doubles, plus one |
> | the number of lamps | the width, such as 8, 32 or 64 |

![Eight lamps worth 128, 64, 32, 16, 8, 4, 2 and 1 from left to right. The lamps worth 32, 8, 2 and 1 are lit, so the panel shows 43, written 00101011.](img/lamps.svg)

### The idea in plain words

**Bits are numbered from the right, starting at 0.** The rightmost bit is bit 0 and is worth `2^0 = 1`. Bit `i` is worth `2^i`. A number with bits `b_(w−1) … b_1 b_0` has the value `b_(w−1)·2^(w−1) + … + b_1·2 + b_0`. This numbering looks backwards when you write a number out, but it makes the formulas simple: the weight of bit `i` is `2^i`, with no `w − 1 − i` anywhere.

**Decimal to binary: divide by two and keep the remainders.** The last bit of a number says whether it is odd. Take it off by halving: `n = 2·(n / 2) + (n % 2)`. The remainder is bit 0, and the quotient holds all the other bits, shifted one place to the right. Repeat on the quotient. The remainders come out from the right-hand end, so read them backwards. For 43 the remainders are 1, 1, 0, 1, 0, 1, so 43 is `101011`.

**Binary to decimal by doubling.** Start with `v = 0` and read the bits from left to right. Each new bit shifts the old value one place left and adds the new digit, so `v = 2·v + bit`. For `101011`, the six steps give `1`, `2·1 + 0 = 2`, `2·2 + 1 = 5`, `2·5 + 0 = 10`, `2·10 + 1 = 21`, `2·21 + 1 = 43`. Check by adding the place values `32 + 8 + 2 + 1 = 43`.

**Width decides the range.** With `w` bits you can show every number from `0` up to `2^w − 1`, which is `w` ones in a row. That is `2^w` different numbers in all, counting zero. Eight bits show 0 to 255. Thirty-two bits show 0 to `4294967295`. Sixty-four bits show 0 to `18446744073709551615`. On the contest platform, a 32-bit signed `int` covers `−2^31 … 2^31 − 1`, and `long long` is `−2^63 … 2^63 − 1`.

**How many bits does a number need?** A positive number `n` needs `⌊log2 n⌋ + 1` bits. The same value is the position of the highest set bit, plus one. Each extra bit doubles the range, so a number a little below `2^k` needs `k` bits, and `2^k` itself needs `k + 1`. Practical rules of thumb: `10^3` needs 10 bits, `10^6` needs 20 bits, `10^9` needs 30 bits and `10^18` needs 60 bits. These are worth remembering, because they say how many steps a loop that halves the number will take, and how many levels a structure over bits will have.

**Powers of two have exactly one set bit.** `1`, `2`, `4`, `8` are `1`, `10`, `100`, `1000` in binary: a single 1 followed by zeros. The next power of two at or above `n` is found by trying `1, 2, 4, …` until the value reaches `n`, which takes at most 63 doublings.

### The precise version

Converting a number to a string of `width` bits, highest bit first:

{{code: BITS-01/binary.cpp region=to-binary}}

Reading such a string back into a number by doubling and adding:

{{code: BITS-01/binary.cpp region=from-binary}}

How many bits a positive number needs, and without a floating-point logarithm:

{{code: BITS-01/binary.cpp region=bit-length}}

Recognising powers of two, and finding the next one:

{{code: BITS-01/binary.cpp region=powers-of-two}}

{{trace: BITS-01/binary.trace.md}}

The first table lists eight numbers in 8 bits, with the place values that add up to each one. The second table converts 43 by halving: six steps, six remainders, read from the bottom. The third compares `bitLength` with `⌊log2 n⌋ + 1` for numbers from 1 to a billion. The fourth shows which numbers are powers of two and the next power at or above each. The last line shows the largest value of `int`, `unsigned` and `long long`. The program also checked every routine against `std::bitset` and the compiler's builtins on 3,000 random numbers.

### Example 1 · Writing 100 in binary and reading it back

Halve 100 and keep the remainders.

- `100 / 2 = 50`, remainder **0**.
- `50 / 2 = 25`, remainder **0**.
- `25 / 2 = 12`, remainder **1**.
- `12 / 2 = 6`, remainder **0**.
- `6 / 2 = 3`, remainder **0**.
- `3 / 2 = 1`, remainder **1**.
- `1 / 2 = 0`, remainder **1**.

Read from the bottom: `1100100`. That is 7 bits. Check with the lamps: `64 + 32 + 4 = 100` ✓. Padded to 8 bits the pattern is `01100100`, the row in the first table.

Now go the other way by doubling and adding. The bits are `1 1 0 0 1 0 0`.

- Start at 0. Bit `1`: `2·0 + 1 = 1`.
- Bit `1`: `2·1 + 1 = 3`.
- Bit `0`: `2·3 + 0 = 6`.
- Bit `0`: `2·6 + 0 = 12`.
- Bit `1`: `2·12 + 1 = 25`.
- Bit `0`: `2·25 + 0 = 50`.
- Bit `0`: `2·50 + 0 = 100` ✓.

Notice that the numbers visited going down (100, 50, 25, 12, 6, 3, 1) are exactly the numbers visited going up (1, 3, 6, 12, 25, 50, 100) in reverse. The two methods are the same walk in opposite directions.

### Example 2 · How many bits, and what fits where

A problem says the values go up to `10^9`. How many bits does the largest value need, and does it fit in an `int`?

`2^29 = 536,870,912` and `2^30 = 1,073,741,824`. Since `536,870,912 ≤ 10^9 < 1,073,741,824`, the number `10^9` has its highest set bit at position 29, so it needs **30 bits**. The range of `int` is up to `2^31 − 1 = 2,147,483,647`, so a single value fits. But the sum of two values, up to `2·10^9`, still fits, and the sum of three, up to `3·10^9`, does not. That is why many sums of `10^9`-sized values need `long long`, even though each value alone is fine.

Now a counting use. A contest gives `n = 20` items and asks you to try every subset. Each item is in or out, which is one bit per item, so the subsets are the `2^20 = 1,048,576` patterns of 20 bits. A million patterns, each checked in a few steps, is fast. With `n = 40` the same idea gives `2^40 ≈ 10^12` patterns, far too many. Counting bits tells you which side of the line you are on before you write any code.

One more: a loop that halves `n` until it reaches 0 runs `bitLength(n)` times. For `n = 10^18` that is 60 times, so such a loop is nearly free.

### Example 3 · The next power of two

A problem asks for a table of size equal to the smallest power of two at least `n`, for `n = 100`.

Try the powers in turn: 1, 2, 4, 8, 16, 32, 64, 128. The first one that reaches 100 is **128**. In binary, `100 = 1100100` has 7 bits, and `128 = 10000000` has 8: the next power of two is a 1 placed one position above the highest set bit, unless the number is already a power of two.

Edge cases to keep in mind:

- `n = 64` is already a power of two (`1000000`), and the answer is 64 itself, not 128. The loop condition is `p < n`, not `p ≤ n`.
- `n = 1` gives 1, since `2^0 = 1`.
- `n = 0` is not a positive number. State the convention you use (for example "treat it as 1").
- For `n` above `2^63`, the answer does not fit in 64 bits. Check the limit before the loop doubles past it.

> [!why]
> **Why halving gives the bits.** Write the number as `n = 2q + r` with `r` equal to 0 or 1. Then `n` is odd exactly when `r = 1`, and `q` is `n` with its lowest bit removed: shifting every other bit one place to the right. By the same argument `q` has its own lowest bit, which is bit 1 of `n`, and so on. After `⌊log2 n⌋ + 1` steps the quotient is 0 and no bits are left. The doubling method is the same equation read in reverse: `n = 2q + r` says to build `n` from `q` by doubling and adding `r`. Both are a direct consequence of what a place value is, so there is no trick to remember: only the definition.

### What it costs

| Task | Time | Notes |
|---|---|---|
| number to binary text | `O(w)` or `O(log n)` | one step per bit |
| binary text to number | `O(w)` | one doubling per bit |
| bit length of `n` | `O(1)` with the builtin, `O(log n)` by a loop | `64 − __builtin_clzll(n)` for `n > 0` |
| is `n` a power of two | `O(1)` | one test; see section 3 |
| next power of two | `O(log n)` by doubling | at most 63 steps |
| a subset search over `n` bits | `O(2^n · work)` | feasible up to `n ≈ 20` to `25` |

Memory is `O(1)` for every row except the text output. Ranges to remember: `int` up to about `2.1·10^9`, `unsigned` up to `4.3·10^9`, `long long` up to about `9.2·10^18`.

### Where the picture breaks

- **Lamps do not run out.** A real panel has a fixed number of lamps, and so does an integer type. If the total passes the largest pattern, the extra is lost and the number wraps round. A panel with no spare lamp cannot show that overflow warning.
- **A panel has no negative lamps.** The picture only shows numbers from 0 up. The next section explains how the same row of lamps can stand for negative numbers as well.
- **You read lamps from the left.** On a panel the biggest lamp is on the left, but bit 0 is on the right. People often count positions from the left by mistake and are off by `w − 1 − i`.
- **A lamp is a whole machine switch, not a printed digit.** The text `"101011"` is a string of characters, not a number. Counting its length gives the number of characters, which may include leading zeros that carry no value.
- **The panel shows one number.** Real programs often store many small numbers in one word. The row of lamps is then cut into fields, which later sections do on purpose.

### Common mistakes

> [!watch]
> **Counting bit positions from the left.** Symptom: the wrong lamp is lit, or the answer is off by a mirror image. Cause: the picture on paper has the high bit first, but bit `i` is worth `2^i` counted from the right. Fix: number bits from 0 at the right-hand end and write the weight under each bit.

> [!watch]
> **Using** `1 << i` **for** `i` **of 31 or more on an** `int`. Symptom: negative or zero results, or a trap in a checked build. Cause: `1` is an `int`, which has only 31 value bits. Fix: use `1LL << i` or `1ULL << i` whenever `i` can reach 31.

> [!watch]
> **Taking the length of the binary text as the bit length.** Symptom: an extra character or a few leading zeros. Cause: a converter that pads to a fixed width. Fix: strip leading zeros, or compute the length from the highest set bit.

> [!watch]
> **Calling** `log2` **for the bit length.** Symptom: an answer off by one for exact powers of two. Cause: floating-point rounding, for example `log2(2^53 + 1)` is not exact. Fix: use `63 − __builtin_clzll(n)` or a loop on integers.

> [!watch]
> **Forgetting that zero has no highest bit.** Symptom: a crash or garbage from `__builtin_clz(0)`. Cause: the builtin is undefined for a zero argument. Fix: test `n == 0` before calling it, and define the answer you want for that case.

> [!watch]
> **Mixing up the number of patterns and the largest number.** Symptom: an off-by-one in a range such as "all values below `2^k`". Cause: `k` bits give `2^k` patterns, but the largest is `2^k − 1`. Fix: write the range as `[0, 2^k)` and check the endpoints with `k = 1` and `k = 2`.

> [!watch] **Reading a binary text as a decimal number.** Symptom: the input `101` is treated as one hundred and one. Cause: `cin >> x` always reads in base 10. Fix: read a `string` and build the value with `x = 2 * x + (c - '0')`, or call `stoll(s, nullptr, 2)`. Test with `101`, which must give 5.


### Check yourself

1. **Q1:** Write 37 in binary.

<details class="answer">
<summary>Show answer</summary>

`37 = 32 + 4 + 1`, so the bits at positions 5, 2 and 0 are on: `100101`. By halving: 37 → 18 (1), 9 (0), 4 (1), 2 (0), 1 (0), 0 (1), read backwards: `100101`.

</details>

2. **Q2:** What decimal number is `11010`?

<details class="answer">
<summary>Show answer</summary>

Double and add: 1, 3, 6, 13, 26. It is 26, which is `16 + 8 + 2`.

</details>

3. **Q3:** How many bits does 1000 need, and what is the largest number with that many bits?

<details class="answer">
<summary>Show answer</summary>

`2^9 = 512 ≤ 1000 < 1024 = 2^10`, so it needs 10 bits. The largest 10-bit number is `2^10 − 1 = 1023`.

</details>

4. **Q4:** A contest tries all subsets of `n = 22` items. How many subsets is that, and is it feasible?

<details class="answer">
<summary>Show answer</summary>

`2^22 = 4,194,304`. A few million patterns with a short check each is comfortably fast. At `n = 30` it would be about `10^9`, and at `n = 40` it would be hopeless.

</details>

5. **Q5:** Which numbers between 1 and 100 are powers of two?

<details class="answer">
<summary>Show answer</summary>

1, 2, 4, 8, 16, 32 and 64: seven numbers, each with a single set bit. The next one, 128, is above 100.

</details>

6. **Q6:** You append a 0 to the binary writing of a number. What happens to its value? And if you append a 1?

<details class="answer">
<summary>Answer</summary>

With a 0 it doubles, because every bit moves up one place. With a 1 it becomes `2x + 1`. For `101 = 5` you get `1010 = 10` and `1011 = 11`.

</details>

### Variants and extensions

- **Other bases.** The same two methods convert to any base `b`: divide by `b` and keep remainders, or multiply by `b` and add. Base 16 (hexadecimal) groups four bits per digit, which is why `0xFF` is 255 and `0x10` is 16.
- **Fixed-width tables.** `std::bitset<N>` stores `N` bits, prints them with `to_string`, and counts them with `count`. It is handy for checking your own code.
- **Number of set bits.** Counting the ones in a number is a task of its own, treated in the second bit-operations article ([[BITS-02]]).
- **Binary search on the answer.** Halving a range until it shrinks to one value takes `⌈log2 n⌉` steps, the same bit-length arithmetic ([[SRC-03]]).
- **Fenwick trees.** A structure whose cell `i` covers a range sized by the lowest set bit of `i` uses place values as its design ([[DS-07]]).
- **Sorting by bits.** Radix sort looks at a few bits at a time, from the lowest group to the highest.

### What to practise next

- **Drill 1:** convert 77, 128, 255 and 1000 to binary by hand. Check each with the lamp totals.
- **Drill 2:** write `bitLength` by a loop and by `__builtin_clzll`. Test they agree for every `n` from 1 to `10^6`, and for a few large values ([[CON-03.07]]).
- **Drill 3:** write `nextPowerOfTwo` and test it on every `n` from 1 to 5,000, comparing with a loop that tries each power.

### Quick recap

- A number is a row of bits. Bit `i`, counted from the right starting at 0, is worth `2^i`.
- To print binary, halve and keep the remainders, then read them backwards. To read binary, double and add.
- `w` bits show `2^w` patterns, from 0 to `2^w − 1`. A positive `n` needs `⌊log2 n⌋ + 1` bits.
- Remember: `10^3` needs 10 bits, `10^6` needs 20, `10^9` needs 30, `10^18` needs 60.
- Powers of two have exactly one set bit; the next power of two at or above `n` is found by doubling.
- `1 << i` is an `int` shift. For `i ≥ 31` write `1LL << i` or `1ULL << i`.
- `n` items give `2^n` subsets, which is the quick feasibility test for brute force.
