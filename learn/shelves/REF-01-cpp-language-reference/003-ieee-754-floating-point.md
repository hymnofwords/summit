---
id: REF-01.003
title: "Floating-point numbers (IEEE 754)"
level: L2
book: LEC
pages: [7, 16]
---

A `double` is a number in scientific notation with a fixed number of digits, only in base 2. Nearly every surprise with decimals follows from this one sentence. The lessons: [[LNG-04.05]] and [[LNG-04.06]].

### How it is built

`value = (−1)^s · 1.f · 2^(e − 1023)`

| Part | `float` | `double` | `long double` (g++, 64-bit x86) |
|---|---:|---:|---:|
| sign `s` | 1 bit | 1 bit | 1 bit |
| exponent `e` | 8 bits | 11 bits | 15 bits |
| fraction `f` | 23 bits | 52 bits | 64 bits |
| reliable decimal digits | about 7 | about 15 to 16 | about 18 to 19 |
| all whole numbers exact up to | 2^24 ≈ 1.7·10^7 | 2^53 ≈ 9·10^15 | 2^64 ≈ 1.8·10^19 |

The distance to the next number grows with the size: near 1, a `double` has steps of about 2.2·10^−16, near 10^9 about 10^−7, and near 10^16 a step of 2.

### Worked example: 0.1 + 0.2

0.1 in base 2 is `0.000110011001…`, without end. So it is rounded, and so is 0.2. Their sum is rounded again. The result is 0.30000000000000004, while the number nearest to 0.3 is 0.29999999999999999. So `0.1 + 0.2 == 0.3` is `false`.

But `0.5 + 0.25 == 0.75` is `true`: halves and quarters are exact in base 2. All fractions with a power of two below are exact, if they are not too long.

### What is certain

- `+`, `−`, `·`, `/` and `sqrt` give the exact result, **rounded once** to the nearest `double`. The relative error of one step is at most about 1.1·10^−16.
- Whole numbers up to 2^53, their sums, differences and products are exact as long as the results stay below 2^53.
- `a + b == b + a`. But `(a + b) + c` can differ from `a + (b + c)`.

### Special values

| Value | Comes from | Behaviour |
|---|---|---|
| `inf`, `−inf` | `1.0/0.0`, too large results | larger or smaller than everything |
| `nan` | `0.0/0.0`, `sqrt(-1)`, `inf − inf` | every comparison is false, even `x == x` |
| `−0.0` | `−1.0 · 0.0` | equal to `0.0`, but is printed as `-0` |

### Where digits are lost

**Subtracting nearly equal numbers.** `sqrt(1e16 + 1) − 1e8` gives 0, the true value is about 5·10^−9. Rearranged: `1/(sqrt(1e16 + 1) + 1e8)` gives 5·10^−9. The small step was not wrong; it only revealed the earlier rounding.

**Adding small to large.** `1e16 + 1 == 1e16`. When adding many numbers of different sizes, begin with the small ones.

**Quadratic equation.** For `x² − 10^8·x + 1 = 0`, the smaller root by the usual formula has only a few right digits. Calculate the larger one, `x1`, and then `x2 = 1/x1`.

### Rules for contests

1. If it can be done with whole numbers, use whole numbers: squared distances, fractions multiplied crosswise.
2. Compare with a tolerance that fits the size: `|a − b| ≤ eps·max(1, |a|, |b|)`.
3. For a binary search on decimals, use a fixed number of rounds (60 to 100), not `while (hi − lo > eps)`.
4. Print with `setprecision(10)` or more.
5. For rounding, use `llround(x)`; `(long long)x` cuts off, so 2.9999999 becomes 2.
6. After `sqrt` of a whole number, correct: `while (r*r > n) --r; while ((r+1)*(r+1) <= n) ++r;`

> [!watch] Fast-math flags
> `-Ofast` and `-ffast-math` allow the compiler to rearrange and to assume that there is no `nan`. Tests such as `x != x` then stop working.
