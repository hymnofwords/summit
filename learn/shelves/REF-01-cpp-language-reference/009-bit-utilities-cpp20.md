---
id: REF-01.009
title: "The <bit> header (C++20)"
level: L3
book: TOUR
---

Counting, finding and rounding bits, without own loops. Lesson: [[LNG-19.10]]; bit tricks in general: [[BITS-01]] and [[BITS-02]].

All functions demand an **unsigned** type. For an `int x`, write `popcount((unsigned)x)`.

### The functions, for `x = 40u`

40 is `101000` in binary: as a 32-bit number, there are 26 zeros in front.

| Function | Meaning | Result for 40 |
|---|---|---:|
| `popcount(x)` | number of ones | 2 |
| `countr_zero(x)` | zeros at the right end | 3 |
| `countl_zero(x)` | zeros at the left end | 26 |
| `countr_one(x)`, `countl_one(x)` | the same for ones | 0, 0 |
| `bit_width(x)` | number of binary digits needed | 6 |
| `bit_floor(x)` | largest power of two that is at most `x` | 32 |
| `bit_ceil(x)` | smallest power of two that is at least `x` | 64 |
| `has_single_bit(x)` | is it a power of two? | false |
| `rotl(x, k)`, `rotr(x, k)` | turning in a circle | `rotl(x, 1)` = 80 |
| `bit_cast<T>(x)` | the same bits as another type | |

**Zero is allowed:** `countr_zero(0u)` is 32, `bit_width(0u)` is 0, `bit_floor(0u)` is 0, `bit_ceil(0u)` is 1. With the older `__builtin_ctz(0)`, the result is undefined. This is the greatest advantage of the new functions.

### Old names

| New | Old, g++ |
|---|---|
| `popcount(x)` | `__builtin_popcount(x)`, for 64 bits `…popcountll` |
| `countr_zero(x)` | `__builtin_ctz(x)`, `…ctzll` |
| `countl_zero(x)` | `__builtin_clz(x)`, `…clzll` |
| `bit_width(x) − 1` | `31 − __builtin_clz(x)`, or `__lg(x)` |

With the old names, forgetting the `ll` cuts off the upper 32 bits, without an error. The new functions choose by type.

### Worked example: a sparse table

The query on [3, 12] covers 10 elements. The largest power of two in it: `k = bit_width(10u) − 1 = 4 − 1 = 3`, so 8. The answer is the better one of the blocks from 3 and from `12 − 8 + 1 = 5` ([[DS-07]]).

The size of an iterative segment tree for `n = 100,000`: `bit_ceil(100000u) = 131072`.

Going through all ones of a mask:

`for (unsigned m = mask; m; m &= m - 1) { int i = countr_zero(m); … }`

For 40: `i = 3`, then `40 & 39 = 32`, `i = 5`, then `32 & 31 = 0`: finished.

### Speed

Each function is one or two machine instructions if the compiler is allowed to use them. With `#pragma GCC target("popcnt")`, or `-march=native` locally, `popcount` becomes one instruction. Without it, a small calculation is used, which is a few times slower. See [[LNG-20.04]].

> [!watch] Signed types
> `popcount(5)` does not compile. That is deliberate: for negative numbers, the question would be unclear.

> [!watch] `bit_ceil` that is too large
> If the next power of two does not fit in the type, the behaviour is undefined: `bit_ceil(3000000000u)`.
