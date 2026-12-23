## The 60-second version

**Choose a range-query structure based on the operation and whether the data changes.** A static sum is the difference of two prefix totals. A static minimum can be obtained from two overlapping power-of-two blocks in a sparse table. For changing arrays with additive point updates, a Fenwick tree maintains a compact collection of aligned sums. For other associative operations with point updates, a segment tree is often the right fit.

Fenwick trees also support frequency counting and order statistics. Scan a sequence and count earlier larger values to count inversions. With nonnegative frequencies, descend Fenwick blocks to locate the kth active element in logarithmic time.

Use zero-based external indices and half-open ranges [l,r) across these lessons. A one-based inclusive range [L,R] converts to [L-1,R). Internal Fenwick positions are one-based. Document any different convention used by an external problem.

## Use this when

Many queries ask for sums or minima of subarrays. If no values change, preprocessing can turn repeated scans into constant-time queries. The operation determines which preprocessing works. Prefix sums need a way to cancel the earlier prefix. Sparse-table overlap needs idempotence, as in minimum.

Values change between queries. A static precomputed answer can become stale, so use a structure designed for updates. Fenwick supports point additions and range sums compactly. A segment tree supports point replacements for many associative operations, including minimum. If updates affect whole ranges, investigate whether a difference structure or lazy tree matches the exact request.

You need to count previous values satisfying a comparison, count inversions or maintain a changing ordered multiset. Compress ordered keys into consecutive ranks. Maintain frequencies at those ranks. A prefix query counts earlier or currently active items below a boundary, and a rank descent finds an item from a valid cumulative count.

## When you're stuck on a problem like this

1. Write the query's exact range convention. Convert incoming endpoints once. A half-open interval [l,r) has length r-l and excludes r.
2. Decide whether the underlying array is static. A correction to one element can invalidate many prefixes or sparse blocks. Use a dynamic structure when updates and queries interleave.
3. Identify the operation's algebra. Addition permits subtraction of a prefix. Minimum combines associatively and is idempotent, allowing overlap. Other operations may require disjoint blocks or a general tree.
4. For Fenwick sums, draw the block [i-lowbit(i),i) at each internal position. Prefix moves left through disjoint blocks. Updates move right through all blocks containing the changed element.
5. Decide whether a point change is an addition or replacement. The Fenwick add interface takes a delta. To assign a new value, compute new-old in a sufficiently wide type.
6. For comparisons among large or negative keys, compress distinct keys in increasing order. The compressed ranks preserve comparisons and equality but do not preserve distances between raw values.
7. For kth queries, verify nonnegative frequencies and a valid one-based rank. Prefix sums must be nondecreasing. Use a strict comparison with the target when skipping a prefix.
8. Estimate preparation, query work, update work and storage together. An O(1) query with a large static table may be unnecessary when there are few requests. A slow update can dominate when changes are frequent.

To rebuild a Fenwick tree from memory, draw eight indices. Label each positive internal index with its lowest set bit. The node represents the block of that length ending at its index. A prefix query takes the block ending at its boundary, then moves to the boundary immediately before that block. An update begins at the changed item's one-based position and follows containing blocks. Both loops change an index according to its binary representation and visit only logarithmically many nodes.

For rank descent, start from the highest power of two at most n. Imagine building the largest prefix boundary with count below your target rank, one bit at a time. Because the current boundary was built using larger powers, the next trial block is aligned exactly with the Fenwick node you inspect. This makes each step a constant-time cumulative-count comparison instead of a separate prefix query.

## Cheat card

| Contract | Structure | Complexity |
|---|---|---|
| static sum | prefix sums | O(n) build, O(1) query |
| static minimum | sparse table | O(n log n) build/space, O(1) query |
| point add, sum range | Fenwick | O(n) space, O(log n) update/query |
| count strict inversions | compressed frequency Fenwick | O(n log n) |
| kth active item | Fenwick lifting | O(log n) with nonnegative counts |
| point replace and range minimum | segment tree | O(n) space, O(log n) update/query |

Fenwick prefix(r) sums [0,r). Range(l,r) is prefix(r)-prefix(l). Add(i,d) adds a delta. Internal lowbit uses positive indices. Kth(k) accepts a one-based rank and returns a zero-based index, or -1 for an invalid rank. A count of inversions can reach n(n-1)/2, so use a type large enough for that bound.

### Book shelf

[[book:CPH:93|Competitive Programmer's Handbook, PDF pages 93-98]] develops static range queries and binary indexed trees. [[book:GCP:139|Guide to Competitive Programming, PDF pages 139-144]] discusses prefix sums, sparse tables and dynamic sum queries. [[book:CP4-1:134|Competitive Programming 4 Book 1, PDF pages 134-143]] presents Fenwick trees for cumulative frequencies and range queries. [[book:CP4-2:221|Competitive Programming 4 Book 2, PDF pages 221-223]] develops static range-minimum sparse tables. [[book:PAPS:207|Principles of Algorithmic Problem Solving, PDF pages 207-209]] explains prefix cancellation and sparse-table preprocessing.

### Before practice

The four tasks separate static preprocessing, interleaved additions, inversion counts and dynamic cumulative ranks. For each task, state which operations the structure supports before writing code. Construct small independent checks: scan a range directly, enumerate index pairs, or expand a tiny frequency multiset by hand. Check negative values for sums, equal keys in inversion counts, empty sum intervals, zero-frequency levels and invalid ranks. The highest set bit descent should only be used with nonnegative frequencies. Verify a large case without expanding its stock counts into individual items.


### Practice assignment

#### Task 01: Station reports

Read n,q followed by n signed readings, then q nonempty zero-based half-open ranges l,r. For each print the sum and minimum of the range.

**Constraints.** 1 <= n,q <= 200000; absolute values <= 1000000000; 0 <= l < r <= n.

**Output.** Print two integers per query, sum then minimum.

**Sample input**

```input
6 1
5 2 8 1 6 3
1 5

```

**Sample output**

```output
17 1
```

In readings 5,2,8,1,6,3, range [1,5) has sum 17 and minimum 1.

<details class="spoiler">
<summary>A hint for task 01</summary>

Prepare prefix sums and a sparse minimum table.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
9
0 1

```

```output
9 9
```

```input
2 1
-5 -2
0 2

```

```output
-7 -5
```

```input
3 2
1 1 1
0 3
1 2

```

```output
3 1
1 1
```

```input
3 1
2 8 1
2 3

```

```output
1 1
```

</details>

<details class="spoiler">
<summary>Task 02: Correct the ledger</summary>

Read n,q and n signed entries. For each operation, 1 i d adds signed delta d to index i; 2 l r asks the sum of [l,r). Print every query result.

**Constraints.** 1 <= n,q <= 200000; values and deltas have absolute value <= 1000000000; valid zero-based indices and ranges.

**Output.** Print one integer per range query.

**Sample input**

```input
8 3
3 1 4 2 5 0 6 2
2 1 5
1 2 5
2 1 5

```

**Sample output**

```output
12
17
```

The initial range [1,5) of 3,1,4,2,5,0,6,2 sums to 12; after adding 5 at index 2 it sums to 17.

<details class="spoiler">
<summary>A hint for task 02</summary>

Use Fenwick build and add with a half-open range.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 2
0
1 0 -1
2 0 1

```

```output
-1
```

```input
1 1
5
2 0 0

```

```output
0
```

```input
2 1
-2 -4
2 0 2

```

```output
-6
```

```input
2 2
1 2
1 0 -1
2 0 1

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Packing order</summary>

Read n then n signed values. Count pairs of indices i < j for which a[i] > a[j]. Equal values do not count.

**Constraints.** 1 <= n <= 200000; absolute values <= 1000000000.

**Output.** Print the exact inversion count.

**Sample input**

```input
5
4 1 3 1 2

```

**Sample output**

```output
6
```

The list 4,1,3,1,2 has six inversions.

<details class="spoiler">
<summary>A hint for task 03</summary>

Compress ranks and count earlier values strictly greater.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
1

```

```output
0
```

```input
3
5 5 5

```

```output
0
```

```input
3
3 2 1

```

```output
3
```

```input
3
-1 0 -2

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Stock by rank</summary>

Read n,q and n nonnegative stock frequencies. Operation 1 i d changes a frequency by signed delta d, preserving nonnegativity. Operation 2 k queries the zero-based price-level index of the kth active item, where k is one-based. Print -1 if k is nonpositive or above the total.

**Constraints.** 1 <= n,q <= 200000; initial frequencies <= 1000000000; delta absolute value <= 1000000000; all queries and updates follow the contract.

**Output.** Print the index or -1 for each rank query.

**Sample input**

```input
8 1
2 0 1 3 0 0 4 1
2 7

```

**Sample output**

```output
6
```

For frequencies 2,0,1,3,0,0,4,1, rank seven is at price-level index six.

<details class="spoiler">
<summary>A hint for task 04</summary>

Use Fenwick binary lifting with a strict prefix comparison.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 2
0
2 1
2 0

```

```output
-1
-1
```

```input
1 3
3
2 1
2 3
2 4

```

```output
0
0
-1
```

```input
2 3
1 2
2 1
1 0 -1
2 1

```

```output
0
1
```

```input
3 3
0 2 0
2 2
1 1 -2
2 1

```

```output
1
-1
```

</details>

</details>

### Where to return if you get stuck

Task 01: revisit [[DS-07.01]].

Task 02: revisit [[DS-07.02]].

Task 03: revisit [[DS-07.03]].

Task 04: revisit [[DS-07.04]].
