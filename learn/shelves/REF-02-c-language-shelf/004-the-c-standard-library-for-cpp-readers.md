---
id: REF-02.004
title: "The C library for C++ readers"
level: L2
book: MC
pages: [127, 150]
---

Many solutions, above all older ones, use functions from C. This card translates them. All are also available in C++.

### Memory (`<string.h>`, `<stdlib.h>`)

| C | Meaning | C++ |
|---|---|---|
| `malloc(n * sizeof(int))` | memory without initial values | `vector<int> v(n)` |
| `calloc(n, sizeof(int))` | the same, filled with 0 | `vector<int> v(n)` |
| `realloc(p, bytes)` | change the size, may move | `v.resize(m)` |
| `free(p)` | give back | happens by itself |
| `memcpy(to, from, bytes)` | copy, areas must not overlap | `copy` |
| `memmove` | the same, overlapping allowed | `copy_backward` |
| `memset(a, 0, sizeof a)` | fill all **bytes** | `fill` |

**`memset` works with bytes.** `memset(a, 1, sizeof a)` for `int` gives `0x01010101 = 16,843,009` and not 1. Useful values: 0; `−1` (all bits 1); `0x3f`, which gives `0x3f3f3f3f = 1,061,109,567`: a large number that can be doubled without overflow in `int`.

### Strings

A C string is an array that ends with a 0 byte. `"abc"` needs 4 bytes.

| C | Meaning |
|---|---|
| `strlen(s)` | length, counted anew each time: `O(n)` |
| `strcmp(s, t)` | negative, 0 or positive |
| `strcpy`, `strcat` | copy, append; without any check of the size |
| `strchr(s, 'x')`, `strstr(s, t)` | search |
| `strtol(s, &end, 10)` | text to number, tells where it stopped |

`for (int i = 0; i < strlen(s); ++i)` can cost `O(n²)`. With `string`, `.size()` is `O(1)`.

### Input and output (`<stdio.h>`)

`scanf("%d %lld %lf", &a, &b, &x)`: with `&`, and with `%lf` for `double`. The return value is the number of values read: `while (scanf("%d", &x) == 1)`. For `printf`, see [[REF-01.004]].

### Worked example: sorting with `qsort` and with `sort`

`int cmp(const void* a, const void* b) { int x = *(const int*)a, y = *(const int*)b; return (x > y) − (x < y); }`

`qsort(v, n, sizeof(int), cmp);` against `sort(v, v + n);`.

For 4, 1, 3, both give 1 3 4. `qsort` calls `cmp` through a pointer for each comparison, while `sort` inserts the comparison directly and is usually much faster for this reason. `qsort` also makes no promise about its worst case.

### Other useful things

- `<ctype.h>`: `isdigit`, `isalpha`, `toupper`. Only for values from 0 to 255.
- `<limits.h>`: `INT_MAX`, `LLONG_MIN`.
- `<math.h>`: `hypot(x, y)`, `atan2(y, x)`, `cbrt`, `fmod`, `lround`.
- `<assert.h>`: `assert(x > 0)`.
- `<time.h>`: `clock()`.

> [!watch] `abs` from C
> `abs` from `<stdlib.h>` takes an `int`. For `long long`, use `llabs`, or `std::abs` from `<cstdlib>`.
