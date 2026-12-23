---
id: BITS-02.02
title: "Popcount and builtins"
level: L3
hard: false
prereqs: [BITS-02.01]
cues: ["popcount", "number of set bits", "count ones in binary", "__builtin_popcount", "__builtin_popcountll", "std::popcount", "parity of bits", "__builtin_parity", "__builtin_clz", "__builtin_ctz", "leading zeros", "highest set bit", "floor of log2", "bit_width", "subsets of size k", "sort by number of ones", "bit builtins in GCC", "C++20 bit header", "undefined for zero"]
---

> [!story] The cinema row
> The night manager of a small cinema walks to the back of the hall with a torch and looks at row F, which has sixteen seats. She wants three facts. How many people sit in the row? How many empty seats are there before the first person, counting from the door on the right? And from the left wall? She does not walk along the row and count. She has a gadget that looks at the row once and tells her all three. In C++ the row is a number, a seat is a bit, a person is a `1`, and the gadgets are the builtins `popcount`, `ctz` and `clz`.

A mask often stands for a set: a row of seats, a menu of dishes, a group of cities. Two questions come up again and again. How many elements does the set have? Where are its smallest and largest elements? The processor can answer each in a single instruction, and the compiler exposes them as builtin functions. This article lists them with their exact meanings, shows the traps that cost contestants points, and uses them in two problems: sorting numbers by their number of ones, and counting pairs whose xor has an odd number of ones.

### The picture: a cinema row

> [!picture] Count the people, then walk in from either end
> A row of sixteen seats is a 16-bit number. A seat with a person in it is a `1`, an empty seat is a `0`. Seats are numbered from the right, so the seat at index `0` is the one next to the right door.
>
> | In the cinema | In the program |
> |---|---|
> | the row | the number `x` (here 16 bits wide, for the picture) |
> | a person in a seat | a set bit |
> | the number of people | `popcount(x)` |
> | empty seats from the right door to the first person | `ctz(x)`, the trailing zeros |
> | empty seats from the left wall to the first person | `clz(x)`, the leading zeros of the word |
> | the seat number of the last person on the left | `highest index = 63 - clzll(x)` for a 64-bit word |
> | a completely empty row | `x = 0`: popcount is 0, but `ctz` and `clz` have no answer |

![A row of sixteen seats numbered fifteen down to zero from left to right, with a person in seats five and three. The note says popcount is 2, ctz is 3 and clz is 10 in a 16-bit word, and the highest person sits in seat 5.](img/seats.svg)

The table below runs the builtins on a few numbers. The last column is the index of the highest set bit, which is `31 - clz(x)` for a 32-bit number.

{{trace: BITS-02/popcount.trace.md}}

For `40 = 101000` the popcount is 2 and there are 3 zeros at the end, so the lowest set bit is at index 3 and the highest at index 5. Row `1023 = 1111111111` has ten ones, so parity 0 and no trailing zeros.

### The idea in plain words

**Popcount.** The number of ones in the binary form. `popcount(5) = 2` because `5 = 101`. It is the size of the set.

**Parity.** `parity(x)` is `popcount(x) mod 2`, so 1 for an odd number of ones and 0 for an even number.

**Trailing zeros,** `ctz`. The number of zero bits at the right end. For `x != 0` it is also the index of the lowest set bit.

**Leading zeros,** `clz`. The number of zero bits at the left end of the machine word. Its meaning depends on the word size. For a 32-bit `unsigned int`, `clz(1) = 31`. For a 64-bit `unsigned long long`, `clzll(1) = 63`.

**The highest set bit.** Its index is `W - 1 - clz(x)` for a word of width `W`. For 64 bits: `63 - __builtin_clzll(x)`. The value of that bit is `1ULL << index`. The index is also `floor(log2(x))` for `x > 0`. The number of bits needed to write `x` is `index + 1`, which `std::bit_width(x)` returns.

**Which spelling to use.** GCC and Clang provide builtins with a suffix for the width.

| Question | 32-bit | 64-bit | C++20 `<bit>` |
|---|---|---|---|
| number of ones | `__builtin_popcount` | `__builtin_popcountll` | `std::popcount` |
| parity | `__builtin_parity` | `__builtin_parityll` | `std::popcount(x) & 1` |
| trailing zeros | `__builtin_ctz` | `__builtin_ctzll` | `std::countr_zero` |
| leading zeros | `__builtin_clz` | `__builtin_clzll` | `std::countl_zero` |
| bits needed | | | `std::bit_width` |

The `<bit>` functions work on any unsigned type, pick the right width from the type, and define the case `x = 0`: `popcount` is 0, `countr_zero` and `countl_zero` return the width of the type, and `bit_width` is 0. If your judge uses C++20, prefer them. The builtins are the fallback for older compilers, and they have undefined behaviour at 0 for `ctz` and `clz`.

### A tiny example by hand

Take `x = 44 = 101100`, treated as a 32-bit number.

- The ones are at indices 2, 3 and 5. So `popcount = 3`, and `parity = 1`.
- The lowest one is at index 2, so `ctz = 2`.
- The highest one is at index 5, so `clz = 31 - 5 = 26` for 32 bits.
- The bits needed: `bit_width = 6`.

Now the same number in a 64-bit word. The popcount and `ctz` do not change. The `clz` becomes `63 - 5 = 58`. This is the cause of many wrong answers, because `clz` depends on the width. It is safer to compute the index of the top bit, `W - 1 - clz`, and keep the width in one named constant.

### The precise version

The functions below are a reference sheet. Each one wraps one builtin and states the case where it is not allowed.

{{code: BITS-02/snippets.cpp region=builtins}}

Rules to remember:

1. `popcount` and `parity` are safe for 0.
2. `ctz` and `clz` are undefined for 0 with the builtins. Test `x != 0` first, or use the `<bit>` versions.
3. The suffix `ll` is needed for 64-bit values. Without it the argument is cut to 32 bits.
4. Pass an unsigned value, or one you know is not negative. A negative `int` is converted to its 32-bit pattern: `__builtin_popcount(-1) = 32`.
5. Choose the width before shifting. On a 64-bit unsigned word `1ULL << k` is valid for k from 0 through 63. A wider destination cannot repair a shift that was already evaluated in a narrower type.

### Why it works

**In one breath.** The hardware stores a number as a fixed row of bits, and the instructions `POPCNT`, `TZCNT` and `LZCNT` read that row directly. The builtins are the names the compiler gives to them.

**The full argument.** The claims worth checking are the two about the highest bit.

*Claim 1: the highest set bit of `x > 0` is at index `W - 1 - clz(x)`.* The `clz(x)` leading zeros fill the places `W - 1` down to `W - clz(x)`. The next place is `W - 1 - clz(x)`, and it holds a `1` by the definition of "leading zeros": the run of zeros stops exactly at the first `1`.

*Claim 2: that index is `floor(log2 x)`.* A number whose highest set bit is at index `h` satisfies `2^h ≤ x < 2^(h+1)`, because all lower bits together add up to less than `2^h`. Taking `log2` gives `h ≤ log2 x < h + 1`. So `h = floor(log2 x)`. This gives an integer-exact `log2` with no floating point.

*Claim 3: `popcount(a ^ b) mod 2 = (popcount(a) + popcount(b)) mod 2`.* At each place, `a ^ b` has a one when exactly one of `a`, `b` has one. The places where both have a one add two to `popcount(a) + popcount(b)` but nothing to `popcount(a ^ b)`. So `popcount(a) + popcount(b) = popcount(a ^ b) + 2 · popcount(a & b)`. The last term is even, so the parities of the two sides agree. This claim is used in problem E2.

**Check on the tiny example.** For `x = 44`: the highest index is `31 - 26 = 5`, and `2^5 = 32 ≤ 44 < 64`. The `floor(log2 44)` is 5 as well.

### What it costs

On a processor with the hardware instruction, each builtin takes one clock cycle or a few. On CPUs that lack it, or when the compiler is not told to use it, GCC falls back to a short helper function that uses table lookups or shifts: still tiny compared with a loop of 60 steps, but not a single instruction. The measured numbers in [[BITS-02.03]] compare it to a loop. A popcount over `10^7` numbers runs in about 10 to 30 milliseconds either way.

### Example problem E1: sort by the number of ones

> **Problem.** Sort `n` integers by the number of ones in their binary form (fewest first). Among numbers with the same count, the smaller number comes first. Print the sorted list.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i <= 10^18`.
>
> Sample input: `5` then `7 8 3 5 1`. Sample output: `1 8 3 5 7`.

The popcounts are 3, 1, 2, 2 and 1. The numbers with one `1` are 8 and 1, which sort as 1, 8. With two ones: 3 and 5. With three: 7. The answer is `1 8 3 5 7`.

**Plan.**
1. **Key.** The sort key of each number is the pair (popcount, value).
2. **Compare.** Compare the popcounts first, and the values if they are equal.
3. **Sort.** Sort with `std::sort` and this comparison.

{{code: BITS-02/popsort.teach.cpp region=solve}}

The comparison is a strict weak ordering: it never says that `a` comes before `b` and `b` before `a`, and it compares the same pair of keys consistently. This matters because `std::sort` may crash with a comparison that is inconsistent.

The program was compared with a brute-force program that counts the ones with a shifting loop and sorts by insertion. The 1,000 random inputs have 1 to 9 numbers that are below 16, below 1,000 or up to `10^18`. The hand-made inputs include a single 0, a list with `0`, `10^18` and two numbers near it, numbers `3 5 6 9 10 12` that all have two ones, a list of three equal numbers and `15 16 17 14`.

**Cost.** `O(n log n)` for the sort, and each comparison costs two popcounts.

**Contest version.** Build pairs once so the popcount is not recomputed inside the sort, and let the pair comparison do the rest.

{{code: BITS-02/popsort.contest.cpp region=snippet}}

### Example problem E2: pairs with an odd xor weight

> **Problem.** Count the pairs `i < j` for which `a_i xor a_j` has an odd number of ones.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i <= 10^18`.
>
> Sample input: `4` then `1 2 3 4`. Sample output: `3`.

Checking all pairs takes `n²/2 = 2 · 10^10` steps, which is too slow. The claim in the "Why it works" section removes the need.

**Plan.**
1. **Classify.** Give each number its parity: `popcount(a) mod 2`.
2. **Use the claim.** `a_i xor a_j` has odd weight exactly when the parities of `a_i` and `a_j` differ.
3. **Count.** If `e` numbers have parity 0 and `o` have parity 1, the number of mixed pairs is `e · o`.

For `1 2 3 4`: the parities are 1, 1, 0 and 1. So `e = 1` and `o = 3`, giving `3` pairs: `(1, 3)`, `(2, 3)` and `(3, 4)`. Check one: `1 xor 3 = 2`, which has one `1`. Odd, so it counts.

{{code: BITS-02/parityxor.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every pair and counts the ones of the xor with a loop. The 1,000 random inputs have 1 to 10 numbers that are below 8, below 1,000 or up to `10^18`. The hand-made inputs include a single number, two zeros, the pair `0 1`, `1 2 3 4`, three numbers near `10^18` and five equal numbers.

**Cost.** `O(n)` time and `O(1)` memory. The answer is up to `10^10` and needs `long long`.

**Contest version.** Count in one pass. For each number, add the count of earlier numbers with the other parity, then count this one.

{{code: BITS-02/parityxor.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A cinema row has a fixed number of seats, a number does not
> The row of the picture has 16 seats, and the manager knows that. A C++ number has the width of its type, and a program that forgets this gets wrong `clz` results.
>
> | The cinema says | The program must also know |
> |---|---|
> | the row has 16 seats | a type has 32 or 64 bits, and `clz` counts the unused high places too |
> | an empty row is easy to see | `ctz(0)` and `clz(0)` are undefined for the builtins |
> | the manager counts people | the builtin counts ones in the bit pattern, so a negative `int` is counted by its pattern, `popcount(-1) = 32` |
> | one wall is the "left" | the leftmost seat is the most significant bit, which depends on the width of the word |

### Mistakes and misconceptions

> [!watch] `__builtin_popcount` on a `long long` cuts the number
> The function without a suffix takes an `unsigned int`. If you pass `1LL << 40`, only the low 32 bits are looked at, and the answer is 0 instead of 1. Always write `__builtin_popcountll` for 64-bit values, or `std::popcount` on an unsigned 64-bit type.

> [!watch] `clz` depends on the width
> `__builtin_clz(1)` is 31, `__builtin_clzll(1)` is 63. When you convert to the index of the highest bit, subtract from the right width: `31 - clz` for 32 bits, `63 - clzll` for 64 bits. A common bug is `31 - __builtin_clzll(x)`, which is off by 32.

> [!watch] Shifting an `int` by 31 or more
> In C++20 with 32-bit int, `1 << 31` sets the sign bit. It gives a negative value. A shift by 32 or more is undefined, even if you assign to a 64-bit variable. Compare `1ULL << 40`, which gives 1,099,511,627,776. Check a variable shift count before evaluating the expression.

> [!watch] `ctz(0)` and `clz(0)` are undefined
> The builtins do not return the width of the type. With optimisation on, the compiler may even assume your code never calls them with 0, and delete a check that came after the call. Test before you call, or use `std::countr_zero`.

> [!watch] Counting ones with a loop in the hot path
> A loop `while (x) { c += x & 1; x >>= 1; }` takes up to 64 steps. With `10^7` calls it is many times slower than the builtin. Use the builtin, or the loop that clears the lowest bit, which is shown in [[BITS-02.03]].

> [!watch] A comparator must compare the same keys both ways
> When you sort by popcount, write one comparison that checks popcount first and value second. A comparison that returns `ones(a) < ones(b) || a < b` is wrong: it can say `a < b` and `b < a` at the same time, and `std::sort` may crash or loop.

> [!watch] The number of ones is not the number of digits
> For `x = 8`, which is `1000`, the popcount is 1, but the number has 4 binary digits. If you want the length, use `64 - __builtin_clzll(x)` for `x > 0`, or `std::bit_width(x)`. A test with 1, 3 or 7 does not show the mistake, because there both numbers agree.

### Check yourself

**1. Evaluate by hand.** For `x = 100`, give the popcount, the parity, the index of the lowest set bit and the index of the highest set bit.

<details class="answer">
<summary>Show answer</summary>

`100 = 1100100`. The ones are at indices 2, 5 and 6. So the popcount is 3, the parity is 1, the lowest index is 2 and the highest index is 6.

Check the highest index: `2^6 = 64 ≤ 100 < 128 = 2^7`.

</details>

**2. Spot the width error.** A program computes the top bit index of a 64-bit number as `31 - __builtin_clzll(x)`. For `x = 8` it prints `-29`. What is the right expression?

<details class="answer">
<summary>Show answer</summary>

For a 64-bit word, `__builtin_clzll(8)` is 60, since `8 = 1000` has four significant bits and 60 places in front of them. The constant 31 belongs to 32-bit words, so `31 - 60 = -29`. The right index of the top bit is `63 - 60 = 3`.

Write the width once, for example `const int W = 64;`, and always use `W - 1 - __builtin_clzll(x)`.

</details>

**3. Predict.** What is `__builtin_popcount(-1)`? What is `__builtin_popcountll(-1LL)`?

<details class="answer">
<summary>Show answer</summary>

`-1` as a 32-bit pattern is all ones, so the first answer is 32. For `-1LL` all 64 bits are one, so the second answer is 64. The builtins count the bit pattern, not the value.

</details>

**4. Find the flaw.** A student sorts numbers by popcount with the comparison `return ones(a) < ones(b) || a < b;`. Why is it wrong?

<details class="answer">
<summary>Show answer</summary>

Take `a = 3` (two ones) and `b = 4` (one one). Asking "does 3 come before 4": `ones(3) < ones(4)` is false, but `3 < 4` is true, so the answer is yes. Asking "does 4 come before 3": `ones(4) < ones(3)` is true, so the answer is yes again. Both directions say "first", so the order is not consistent, and `std::sort` may crash or loop.

The right comparison tests the popcount first and uses the value only on a tie: `if (ones(a) != ones(b)) return ones(a) < ones(b); return a < b;`.

</details>

**5. Count the pairs.** The list is `3 5 6 9`. How many pairs `i < j` have an xor with an odd number of ones?

<details class="answer">
<summary>Show answer</summary>

Every one of the four numbers has two ones, so every parity is 0. With `e = 4` and `o = 0` there are `4 · 0 = 0` pairs.

Check one pair: `3 xor 5 = 6 = 110`, which has two ones, an even number.

</details>

**6. Design.** You need, for each of `10^6` queries, the number of bits needed to write `x` (up to `10^18`) in binary. Which expression do you use?

<details class="answer">
<summary>Show answer</summary>

`std::bit_width(x)` for an unsigned 64-bit `x`, or `64 - __builtin_clzll(x)` for `x > 0` with the builtin. Each call is one instruction, so the total is about a million instructions. For `x = 0` the `<bit>` version returns 0, which is the sensible answer; the builtin version must not be called on zero.

</details>

### Variants and extensions

- **Subsets of a fixed size.** To visit all masks of `n` bits with exactly `k` ones, loop over all masks and test `popcount(mask) == k`. That costs `2^n` and works for `n ≤ 20`. The code is in [[BITS-02.06]].
- **Popcount as a key.** The popcount works well as a bucket index: numbers with the same popcount can be put in the same group, which is useful when the cost of a mask depends on its size.
- **Parity as a checksum.** The parity of a word tells whether an odd number of its bits flipped. [[BITS-01]] shows the folding trick to compute it without a builtin.
- **Popcount tables.** For a hot loop on a compiler without `POPCNT`, a table of the popcounts of all 16-bit numbers answers a 64-bit popcount with four lookups.
- **More bit tricks.** Several named tricks are built on the same builtins. They are collected in [[BITS-03]].

### What to practise next

- Continue with [[BITS-02.03]], which gives a loop that visits only the set bits.
- Write small functions for `floor(log2 x)` and for the next power of two at least `x`, using only the builtins, and test them on `1`, `2`, `3`, `2^40` and `2^40 + 1`.
- Try the popcount sort again with `std::vector<pair<int, ull>>` and check that it gives the same list as the comparator version.

### Quick recap

- `popcount` is the number of ones, `ctz` and `clz` count the zeros at the right and left ends of the word. The width of the word matters for `clz`.
- The index of the highest set bit is `W - 1 - clz(x)`, which is `floor(log2 x)`, and `bit_width(x)` is that index plus one.
- Use the `ll` builtins for 64-bit values, or the C++20 `<bit>` functions, which choose the width from the type and are defined at zero.
- `popcount(a ^ b)` has the same parity as `popcount(a) + popcount(b)`, so counting pairs with an odd xor weight is a product of two counts.
- Sort by popcount with one comparison that tests the popcount first and the value second.
