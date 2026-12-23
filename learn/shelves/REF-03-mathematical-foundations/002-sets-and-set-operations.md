---
id: REF-03.002
title: "Sets and set operations"
level: L2
book: MCS
pages: [101, 143]
---

A **set** is a collection without order and without repetitions. Bit masks ([[BITS-03]]) and `std::set` ([[LNG-17.04]]) are its two faces in programs.

### Words and symbols

| Symbol | Meaning | With masks |
|---|---|---|
| `x ∈ A` | belongs to | `A >> x & 1` |
| `A ⊆ B` | subset | `(A & B) == A` |
| `A ∪ B` | in at least one | `A \| B` |
| `A ∩ B` | in both | `A & B` |
| `A \ B` | in A but not in B | `A & ~B` |
| `A △ B` | in exactly one | `A ^ B` |
| `Ā` | complement | `~A & all` |
| `\|A\|` | number of elements | `popcount(A)` |
| `P(A)` | set of all subsets | `0 … 2^n − 1` |
| `A × B` | all pairs | two loops |
| `∅` | empty set | 0 |

### Laws

- `A ∩ (B ∪ C) = (A ∩ B) ∪ (A ∩ C)`, and the same with both symbols exchanged.
- De Morgan: the complement of `A ∪ B` is `Ā ∩ B̄`.
- `|A ∪ B| = |A| + |B| − |A ∩ B|`, for more sets see [[CMB-02.03]].
- `|A × B| = |A|·|B|`, `|P(A)| = 2^|A|`.

### Worked example

`A = {0, 1, 3}`, `B = {1, 2, 3}` among 0 … 4. As masks: `A = 01011₂ = 11`, `B = 01110₂ = 14`.

| | set | mask |
|---|---|---:|
| `A ∪ B` | {0, 1, 2, 3} | 15 |
| `A ∩ B` | {1, 3} | 10 |
| `A \ B` | {0} | 1 |
| `A △ B` | {0, 2} | 5 |
| `Ā` | {2, 4} | 20 |

Check: `3 + 3 − 2 = 4` ✓. And `15 − 10 = 5`: the symmetric difference is the union without the intersection.

### Proving that two sets are equal

Show both directions: each element of `A` lies in `B`, and each element of `B` lies in `A`. In contests, this is the normal way to show that a description fits: "the reachable positions are exactly those with an even sum" needs "only those" and "all of those".

### Sets of sets

`{∅}` is not empty: it has one element, the empty set. `P(∅) = {∅}` has `2^0 = 1` element. That is why, when counting subsets, the empty one must be considered: does the statement allow it?

**Russell's paradox.** "The set of all sets that do not contain themselves": does it contain itself? Both answers contradict themselves. So not every description gives a set. Modern mathematics only allows building new sets from existing ones.

> [!watch] Element and subset confused
> `1 ∈ {1, 2}` and `{1} ⊆ {1, 2}` are right. `{1} ∈ {1, 2}` is wrong.
