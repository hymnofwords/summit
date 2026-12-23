---
id: REF-01.001
title: "Types, conversions and integer promotion"
level: L1
book: TOUR
---

Every value in C++ has a type, and mixing types starts silent conversions. This card lists the rules that decide what really happens. The lessons behind it: [[LNG-04]] and [[LNG-05]].

### The types that matter

| Type | Bits here | Largest value | Typical use |
|---|---:|---:|---|
| `bool` | 8 | 1 | yes or no |
| `char` | 8 | 127 | letters, small numbers |
| `short` | 16 | 32,767 | saving memory in big tables |
| `int` | 32 | about 2.1·10^9 | counts, indexes |
| `long long` | 64 | about 9.2·10^18 | sums, products |
| `unsigned` | 32 | about 4.3·10^9 | bit patterns |
| `unsigned long long` | 64 | about 1.8·10^19 | bit patterns, hashes |
| `__int128` | 128 | about 1.7·10^38 | products of two 64-bit numbers |
| `double` | 64 | about 1.8·10^308 | measurements; exact for whole numbers up to 2^53 |

`long` has 32 bits on Windows and 64 on most Linux systems. Avoid it. `size_t` is unsigned.

### What happens in `a + b`

1. **Small types grow.** `char`, `short` and `bool` become `int` before anything is calculated. So `'a' + 1` is the number 98, not the letter `b`.
2. **The wider type wins.** With `int` and `long long`, the `int` is converted. With a whole number and a `double`, the whole number is converted.
3. **Same width, one unsigned: unsigned wins.** This is the dangerous rule.
4. **Then it is calculated in that type.** The type of the variable that receives the result plays no part.

### Worked example

`int a = 100000; long long p = a * a;`

Both factors are `int`, so rule 4 says: the product is calculated in `int`. 10^10 does not fit: overflow, before anything is stored. Repair: `1LL * a * a`. Now the first product has the types `long long` and `int`, and rule 2 converts.

A second one: `vector<int> v; if (v.size() - 1 < 5)`. `v.size()` is 0 and unsigned. `0 − 1` becomes 18,446,744,073,709,551,615. The condition is false, although `−1 < 5` is true. Repair: `(int)v.size() - 1`.

### Conversions one by one

| From, to | What happens |
|---|---|
| `double` to `int` | the decimals are cut off, towards 0: `-2.7` becomes `-2` |
| `double` too large for `int` | undefined |
| `long long` to `int` | the lower 32 bits remain; since C++20 this is fixed |
| negative to unsigned | plus `2^32` or `2^64` |
| number to `bool` | 0 becomes `false`, everything else `true` |
| `int` to `double` | exact |
| `long long` to `double` | rounded above 2^53 |

**Braces refuse to lose anything.** `int x{3.7};` is an error, while `int x = 3.7;` quietly gives 3. `int x{big}` for a `long long` variable breaks the same rule; g++ gives a warning there.

### Rules for everyday use

- `long long` for every sum and every product, unless the limits allow less.
- Never compare `.size()` with something that can be negative.
- A literal has a type too: `1 << 40` is wrong, `1LL << 40` is right.
- `auto x = 0;` is an `int`. For sums: `0LL`. In `accumulate(…, 0)`, the 0 decides the type of the whole sum.
- Switch on `-Wall -Wextra -Wconversion -Wsign-compare` while learning.

> [!watch] The cast in the wrong place
> `(long long)(a * b)` converts the finished, already overflowed product. `(long long)a * b` converts before multiplying.
