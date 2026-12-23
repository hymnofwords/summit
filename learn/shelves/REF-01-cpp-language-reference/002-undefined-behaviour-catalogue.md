---
id: REF-01.002
title: "A catalogue of undefined behaviour"
level: L1
book: MC
pages: [56, 88]
---

**Undefined behaviour** means: the standard makes no promise at all about what the program does. It may print the right answer on your machine and rubbish on the judge. It may even remove an `if` that you wrote, because the compiler is allowed to assume that undefined things never happen.

### The catalogue

| What | Example | Repair |
|---|---|---|
| overflow of a signed number | `INT_MAX + 1` | `long long`, or calculate modulo |
| index out of range | `a[n]`, `a[-1]` | check borders; `a.at(i)` while testing |
| reading an uninitialised variable | `int s; s += x;` | `int s = 0;` |
| division by 0, also `% 0` | `x / 0` | test first |
| `INT_MIN / -1` | the result does not fit | `long long` |
| shifting too far | `1 << 32`, `1 << -1` | `1LL << 32`, only 0 to 63 |
| changing a value twice without an order | `i = i++ + ++i` | one change per statement |
| using a dangling reference | `int& f() { int x; return x; }` | return a value |
| invalid iterator | erase, then continue with the old iterator | `it = s.erase(it)` |
| a non-`void` function without `return` | a forgotten branch | `-Wreturn-type` |
| `front()`, `top()`, `pop()` on an empty container | `q.pop()` | `if (!q.empty())` |
| `*s.end()`, `--s.begin()` | after `lower_bound` without a test | compare with `end()` first |
| a comparator with `<=` | `sort` with `a <= b` | strictly `<` ([[LNG-15.04]]) |
| recursion that is too deep | 10^6 calls in a chain | a loop, or a larger stack |
| `memset` on a type with constructors | `memset(&v, 0, …)` | assign a fresh value |
| `__builtin_clz(0)` | | test for 0, or `countl_zero` |
| two threads, one writes, no lock | | not in contests |

**Not** undefined, but often surprising: overflow of an **unsigned** number (it wraps round), a right shift of a negative number (since C++20 it divides and rounds down), and the order in which function arguments are evaluated (unspecified: some order, but you do not know which).

### Worked example: the vanished test

`bool willOverflow(int x) { return x + 1 < x; }`

The idea: at the largest `int`, `x + 1` jumps to a negative number, and the function returns `true`. With `-O2`, g++ returns `false` for every `x`. Its reasoning: signed overflow never happens in a correct program, so `x + 1 < x` can never be true. The test has been removed.

Repair: compare **before** calculating: `return x == INT_MAX;`. The same holds for products: `if (a > LIMIT / b)` in place of `if (a * b > LIMIT)`.

### Finding it

`g++ -std=c++20 -g -Wall -Wextra -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG`

- `undefined` reports overflow, bad shifts and division by 0, with the line number.
- `address` reports out-of-range accesses, use after deletion, and dangling references.
- `_GLIBCXX_DEBUG` checks iterators and comparators of the standard library.

On Windows with MinGW, the two sanitizers are often missing. `_GLIBCXX_DEBUG` and `-ftrapv` work there as well. See [[LNG-01.05]] and [[CON-03]].

> [!pause] Quick check
> A program prints the right answer locally and a wrong one on the judge, for the same input. What do you suspect first?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Undefined behaviour: an uninitialised variable or an index out of range. Both depend on what happens to lie in memory.
>
> </details>

> [!watch] "It works, so it is allowed"
> A single correct result proves nothing here. A new compiler version or another flag can change it.
