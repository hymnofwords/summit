---
id: REF-12.001
title: "How we write things: notation used in every article"
level: L0
---

Every article uses the same signs in the same way. Here is the full list, with an example for each. Come back when a sign puzzles you.

> [!picture] The key of a map
> A map is only useful if a blue line means the same on every page.
>
> | Map | Learn articles |
> |---|---|
> | The key at the edge | This page |
> | Blue is always water | `n` is always the number of items |
> | A foreign map with other colours | A book with its own notation: a "Notation in the books" note translates it |

### Positions and ranges

- Arrays start at 0. The first element of `a` is `a[0]`, the last is `a[n − 1]`. "Index 2" is the third element.
- A few structures start at 1: the Fenwick tree, the heap in an array, the recursive segment tree with root 1. The article warns you at that point.
- `[l, r]` includes both ends and holds `r − l + 1` elements. `[2, 5]` is 2, 3, 4, 5: four elements.
- `[l, r)` leaves out the right end and holds `r − l` elements. C++ iterators work this way. `[2, 5)` is 2, 3, 4.
- An empty range has no elements. As `[l, r)` it is written `[l, l)`.
- In grids the row comes first: `grid[r][c]`, with `r` from 0 to `R − 1`.

### Letters

| Letter | Usual meaning |
| --- | --- |
| `n` | number of items: length of an array, number of vertices |
| `m` | number of edges, or the second side of a grid |
| `q` | number of queries |
| `k` | a small parameter from the statement |
| `t` | number of test cases |
| `u`, `v`, `w` | two vertices and the weight of their edge |
| `MOD` | the modulus, always named: 998244353 or 10^9 + 7 |

### Signs from mathematics

| Sign | How to read it | Example |
| --- | --- | --- |
| `⌊x⌋`, `⌈x⌉` | round down, round up | `⌊2.7⌋ = 2`, `⌈2.1⌉ = 3`, `⌊−2.5⌋ = −3` |
| `Σ` | add up | `Σ i` for `i = 1 … 4` is 10 |
| `Π` | multiply up | `Π i` for `i = 1 … 4` is 24 |
| `a ∣ b` | `a` divides `b` | `3 ∣ 12` |
| `x mod m` | the remainder from 0 to `m − 1` | `−7 mod 3 = 2` |
| `a ≡ b (mod m)` | same remainder modulo `m` | `17 ≡ 5 (mod 12)` |
| `C(n, k)` | number of ways to choose `k` out of `n` | `C(5, 2) = 10` |
| `n!` | `1 · 2 · … · n`, and `0! = 1` | `4! = 24` |
| `a ⊕ b` | XOR | `6 ⊕ 3 = 5` |
| `∈`, `⊆`, `∪`, `∩` | is in, is part of, union, intersection | `{1, 2} ∩ {2, 3} = {2}` |
| `E[X]` | average value of `X` in the long run | one die: `E[X] = 3.5` |
| `log`, `ln` | base 2, and base `e ≈ 2.718` | `log 1024 = 10`, `ln 1024 ≈ 6.93` |

### Cost

- `O(n log n)` tells you how the work grows, not how many seconds it takes. The rules are in [[CPX-01.01]].
- The planning figure is about `10⁸` simple steps per second. So `n = 2·10⁵` with `O(n log n)`, about `3.5·10⁶` steps, is far below one second. `O(n²)`, about `4·10¹⁰`, is far above.

### Numbers and types

- Powers look like 10^5 or `10⁵`. A product has a raised dot: `2·10⁵`.
- `int` goes up to about `2.1·10⁹`, `long long` up to about `9.2·10¹⁸` ([[LNG-04.02]]).
- In C++ the remainder of a negative number can be negative: `−7 % 3` gives `−1`. We write `((x % m) + m) % m` when we need `x mod m` ([[MTH-01.02]]).
- `.size()` has no sign. `v.size() − 1` of an empty vector is a huge number. We turn it into an `int` first.

### Pseudocode

Pseudocode uses `←` for "store in", `=` for "is equal", and indentation for blocks. `for i from 0 to n − 1` includes both ends.

```pseudo
best ← a[0]
for i from 1 to n − 1
    if a[i] > best
        best ← a[i]
```

### Proofs

A proof says what it proves, gives the idea in one sentence, and goes on in steps, each with a reason. In the end it is tried on a small example. The kinds of proof are in [[MTH-02]].

> [!watch] Mixing the two kinds of ranges
> You compute `r − l` for a range that includes both ends and lose one element. Test with `l = r`: such a range has one element, and `r − l + 1` gives 1.

> [!watch] Reading a book with other habits
> CLRS starts arrays at 1, and *Concrete Mathematics* writes `[P]` for "1 if P is true, else 0". Look at the first example in the book before you copy a formula.
