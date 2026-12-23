---
id: REF-03.004
title: "How large is a set? Counting by pairing"
level: L3
book: MCS
pages: [303, 344]
---

Two sets have the same size if their elements can be paired without leftovers. This idea counts finite sets without formulas, and even compares infinite ones.

### The three rules

- **Bijection:** `A ↔ B` one to one gives `|A| = |B|`.
- **k to one:** if every element of `B` has exactly `k` partners in `A`, then `|A| = k·|B|`.
- **Double counting:** count the same pairs once by rows and once by columns.

### Worked example: subsets and paths

How many ways lead from the bottom left to the top right of a grid with 3 steps to the right and 2 upwards? Each path is a word such as `RRURU`. Each word is fixed by the places of the two `U`. So path ↔ word ↔ 2 out of 5 places: `C(5, 2) = 10`.

**k to one:** in how many ways can 5 people sit at a round table, if only the neighbours count (turned round is the same)? `5! = 120` rows, and each round table belongs to exactly 5 rows: `120/5 = 24`.

**Double counting:** in every graph, the sum of the degrees is twice the number of edges. Both count the pairs (vertex, edge at it).

### Checking a bijection

1. Give the map `f` and say what it does.
2. Give the way back `g`.
3. Show `g(f(x)) = x` and `f(g(y)) = y`.

In programs: calculate both for all small cases and compare. A failure shows immediately where the map is wrong.

### Infinite sets

- The even numbers can be paired with all natural numbers: `n ↔ 2n`. An infinite set can be as large as a real part of itself.
- Whole numbers, pairs of natural numbers, fractions, all words over an alphabet: all **countable**, meaning they can be written as a list. Pairs by diagonals: (0,0), (0,1), (1,0), (0,2), (1,1), (2,0), …
- The real numbers cannot. **Cantor's diagonal argument:** given any list of infinite rows of digits, build a new one that differs from row `n` at the place `n`. It is not in the list.
- In general, `P(A)` is always larger than `A`, for infinite sets as well.
- If there is an injective map from `A` to `B` and one from `B` to `A`, then there is a bijection (Schröder–Bernstein).

The diagonal argument also shows that there are problems that no program solves: there are countably many programs, but more than countably many yes/no functions. The most famous one is the halting problem ([[REF-15.009]]).

> [!watch] Paired, but not completely
> Two objects with the same image, or an object without one, and the count is wrong. Test for `n = 1, 2, 3`.
