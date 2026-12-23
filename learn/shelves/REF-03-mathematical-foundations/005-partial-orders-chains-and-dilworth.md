---
id: REF-03.005
title: "Partial orders, chains and Dilworth's theorem"
level: L4
book: MCS
pages: [429, 457]
---

In a **partial order**, some pairs can be compared and others cannot. Examples: "divides", "is contained in", "must be done before", "both coordinates at most as large".

### Words

| Word | Meaning |
|---|---|
| comparable | `x ≤ y` or `y ≤ x` |
| **chain** | all elements comparable with each other |
| **antichain** | no two comparable |
| minimal | nothing smaller exists |
| minimum | smaller than everything else (stronger than minimal) |
| topological order | a full order that respects all relations |
| height | length of the longest chain |
| width | size of the largest antichain |

### Two theorems

**Mirsky.** The smallest number of antichains into which one can divide everything is the height.

*Why.* Put `x` into the group with the number "length of the longest chain ending at `x`". Two comparable elements have different numbers, so each group is an antichain. Fewer are impossible: each element of the longest chain needs its own group.

**Dilworth.** The smallest number of chains into which one can divide everything is the width.

*Why at least:* every element of the largest antichain needs its own chain. That it is enough follows from Kőnig's theorem ([[GR-10.06]]).

### Worked example: divisors

{1, 2, 3, 4, 6, 12} with "divides".

- Longest chain: 1, 2, 4, 12: height 4.
- Largest antichain: {2, 3} or {4, 6} or {3, 4}: width 2.
- Two chains: 1, 2, 4, 12 and 3, 6 ✓.
- Four antichains: {1}, {2, 3}, {4, 6}, {12} ✓.

### Use in contests

**How many falling sequences are needed at least to cover a row of numbers?** The order: `i` before `j` if `i < j` and `a_i ≤ a_j`. An antichain is a strictly falling sequence. By Mirsky, the answer is the length of the longest non-falling subsequence: `O(n log n)`.

**The least number of paths that cover a DAG**, if paths may share vertices: by Dilworth, the largest set of vertices that cannot reach each other. Calculated by a matching on the transitive closure ([[GR-10.05]]).

**Erdős–Szekeres.** A sequence of `r·s + 1` different numbers contains a rising subsequence of length `r + 1` or a falling one of length `s + 1`. Otherwise, height at most `r` and width at most `s` would allow only `r·s` elements.

**Sperner.** The largest family of subsets of `n` elements in which none contains another has `C(n, ⌊n/2⌋)` members.

### Making it an order for sorting

`sort` needs more than a partial order: "not comparable" must itself be transitive ([[LNG-15.04]]). For "divides", 2 and 3 are not comparable, 3 and 4 neither, but 2 and 4 are. So one cannot sort by it. Use a topological order.

> [!watch] Minimal and minimum
> In {2, 3, 4, 6}, both 2 and 3 are minimal. A minimum does not exist.
