## The 60-second version

A **segment tree** lets you query a range while individual array values change. With sums or minima, each range query and each single-element update costs `O(log n)`. A scan can take `O(n)` per query. A prefix sum table can take `O(n)` to repair after one change.

The trick: store the answer not only for every element but also for every half, quarter and eighth of the array, as a binary tree. The root covers everything, each box covers a block of neighbours, and its two children cover the two halves of that block. Any range is assembled from at most two stored pieces per level, and a change to one element repairs one box per level.

What a box stores is up to you, as long as two neighbouring boxes can be **glued**: a sum, a minimum, a gcd, "the minimum and how often it appears", or the four numbers (total, best prefix, best suffix, best inside) that give the best run of neighbours. The glue must be associative, but it does not have to be commutative: the left box always goes first.

The tree can also be **walked down** from the root, choosing a half at each step: the k-th 1 of a 0/1 array, the position of the minimum, the first value of at least x from position p. Each walk is O(log n). The k-th-unit walk assumes non-negative counts and a positive rank.

Turned sideways, with one leaf per **value** instead of per position, the tree becomes a tally board: it counts inversions, nested segments, and the k-th highest score on a leaderboard. Values up to 10^9 are first replaced by their ranks (index compression).

Two ways to write it: the recursive tree with 4n boxes, which is the easiest to extend, and the bottom-up tree with 2n boxes and two short loops.

## Use this when

**An array changes, and questions ask about ranges of it.**
- "Set a[i] = v" or "add v to a[i]" mixed with "sum / minimum / maximum / gcd / xor of a[l..r]", with n and q up to about 2·10^5 or 10^6.
- If the array never changes, use prefix sums (sums) or a sparse table (minimum, maximum) instead: they are simpler and answer in O(1).
- For point updates and range sums, a Fenwick tree (DS-07) is shorter.

**The answer for a range is built from the answers of its two halves.**
- "How many times does the minimum appear?", "the best total of consecutive days", "the longest run of 1s", "is the bracket sequence balanced?": find the small bundle of numbers that glues, and store it in each box.
- If the answer needs information about the overlap of values between halves, a simple count per node is insufficient. Distinct counts over a small set of possible values can use bitsets. For more general cases, see DS-10, DS-11 and DS-16.

**You need a position, not a total.**
- "The k-th free seat", "the k-th one", "the shelf holding the k-th book": walk down a sum tree.
- "The first position from p with a value of at least x", "the first spot tall enough": walk down a maximum tree, trying the left half first.
- "Where is the minimum?": walk down a minimum tree.

**The question is about values: "how many earlier elements are bigger?"**
- Inversions, "how many smaller to the right", nested segments, rank of a score, the k-th highest of a changing multiset: a tree over (compressed) values, filled as you sweep.
- If values arrive with the messages, read the whole input first and compress everything (offline).

**Not this article:**
- "Add v to every element of a[l..r]" together with range questions: lazy propagation (DS-09).
- Inserting or deleting elements in the middle: implicit treaps (DS-15).

## When you're stuck on a problem like this

Ask these in order.

1. **Does the array change between questions?** If not, a segment tree is probably overkill. Prefix sums or a sparse table are faster to write and run.
2. **What exactly does one question ask?** Write it as "a function of a[l..r]". If it is a sum, minimum, maximum, gcd, and, or, or xor, a one-number tree does it.
3. **If one number is not enough, what would gluing two halves need?** Ask "the answer for the joined range is either in the left, in the right, or across the middle; what do I need to know for the 'across' case?". Add those fields, then check that the new fields glue too.
4. **Is my glue associative, and do I always pass the left part first?** Test it on three tiny pieces in both groupings.
5. **What do I return for "nothing"?** For sums 0, for minimums a value at least as large as every element, for gcd 0 on non-negative cards. If no safe value exists, use the query that never asks a child outside the range.
6. **Does the question ask "where", not "how much"?** Then walk down the tree instead of binary searching with sum questions. Decide which half the answer is in using only that half's box.
7. **Does my walk need to come back?** The k-th walk never does. A walk with a starting position p does: if the left half finds nothing, try the right half.
8. **Is the question really about values?** "Earlier and bigger", "rank", "k-th smallest" suggest a tree over values. Compress first, and count before you mark.
9. **Do the values fit in the tree?** A dense tree over a billion possible values is impractical. Compress the actual values when you know them in advance. For future values supplied in the input, read the messages first, then replay them in order. With genuinely online new values, consider the dynamic structures of DS-15 (L6).
10. **Are my sums in `long long`?** Totals of 2·10^5 values of 10^9 reach 2·10^14, and inversion counts reach 2·10^10.
11. **Is the vector big enough?** 4n for the recursive tree, 2n for the bottom-up one.
12. **Does a slow version agree?** Compare with a direct scan on small random tests, including n = 1, all equal values, and the largest values.

## Cheat card

**When.** Point updates mixed with range questions; any answer that glues from two halves; "where is the k-th / first ..."; counting by values.

**Steps (recursive tree, root = node 1, children 2k and 2k + 1).**
1. Build: a leaf stores `leaf(a[i])`; a parent stores `merge(left, right)`.
2. Query [l, r]: inside → use the box; only in one half → ask that child; in both → merge(left answer, right answer).
3. Update a[i]: go down to the leaf, change it, re-merge every box on the way back up.
4. Walk for the k-th unit of non-negative counts: reject k outside 1..total. At each box, if the left half has ≥ k, go left; otherwise subtract it and go right.
5. Tree over values: compress (sort, unique, `lower_bound`), then sweep: query, then add 1.

**Costs.**

| Operation | Time | Memory |
|---|---|---|
| Build | O(n) | 4n boxes (2n bottom-up, for n ≥ 1) |
| Range query | O(log n), at most 4 boxes per level | |
| Point update | O(log n), one box per level | |
| Walk down | O(log n) | |
| Inversions with a tree over values | O(n log n) | |

**Snippets.** `segtree.contest.cpp` (`Seg`: sum, set), `merge.contest.cpp` (`Seg<T>` for any card, with `MinCount` and `Stretch`), `descend.contest.cpp` (`Walk`: kth, first(x, p), minpos), `bottomup.contest.cpp` (`BU<T>`: 2n boxes, any n).

**The three most common bugs.**
1. **A vector of 2n for the recursive tree.** Node numbers go up to almost 4n; n = 6 already needs node 13. Use 4n.
2. **A wrong "nothing" value or a one-number card that does not glue.** 0 in a min tree, 1 in a gcd tree, or "best" without prefix and suffix. Check the glue on {1, 1} and on all-negative arrays.
3. **Forgetting to subtract, or to come back, in a walk.** `k -= sum[left]` before going right; in first(x, p), try the right half when the left returns −1.
### Practice assignment · Five problems

Each task asks for a complete C++20 program. The problems practise choosing a merge, enriching a node for a crossing run, walking by counts, handling equal coordinates in a sweep, and distinguishing two maximum-sum conventions. Use the supplied cases to check your implementation and invent another case before moving on.

**Run your code locally.** Open `learn/work/DS-08/Practice`, write your solution in `01.cpp` through `05.cpp`, and run `node check.mjs 01` from that folder. The local checker includes a full-size case for each task. Matching those cases is a useful check of your program; it does not certify every possible input.

#### 01 · Reservoir reports

There are `n` measuring stations in a line, each recording a signed change in water volume. Read `n q` (`1 ≤ n, q ≤ 2·10^5`), then `n` integers `a[i]` (`-10^9 ≤ a[i] ≤ 10^9`). Then read `q` operations, one per line:

- `1 i v` sets station `i` to `v` (`0 ≤ i < n`, `-10^9 ≤ v ≤ 10^9`).
- `2 l r` asks for the total, the smallest reading, and the number of stations with that smallest reading within the inclusive interval (`0 ≤ l ≤ r < n`).

Print the three integers separated by spaces for every type 2 operation. Equal minimums count separately. Print nothing for an update.

**Sample input**

```input
5 5
5 2 2 8 2
2 0 4
1 1 6
2 1 4
1 4 -3
2 3 4
```

**Sample output**

```output
19 2 3
18 2 2
5 -3 1
```

The first report uses all five readings. After the first correction, the range from station 1 to 4 has two different stations with reading 2. The last correction makes the negative reading the minimum.

<details class="spoiler">
<summary>Hint for 01</summary>

Store a sum, a minimum and its frequency. Combine sums by addition, keep the card with the smaller minimum, and add frequencies when the two minimums agree. Think about a neutral card for the empty range. Use a 64-bit sum.

</details>

<details class="spoiler">
<summary>More tests for 01</summary>

**One station, including a correction to zero.**

```input
1 3
-5
2 0 0
1 0 0
2 0 0
```

```output
-5 -5 1
0 0 1
```

**Tied minimums and a new smaller value.**

```input
3 4
4 4 4
2 0 2
1 1 2
2 0 2
2 1 1
```

```output
12 4 3
10 2 1
2 2 1
```

**The total exceeds a 32-bit signed integer.**

```input
5 3
1000000000 1000000000 1000000000 1000000000 1000000000
2 0 4
1 2 -1000000000
2 0 4
```

```output
5000000000 1000000000 5
3000000000 -1000000000 1
```

**Negative readings and overlapping questions.**

```input
6 4
-3 -2 -3 -1 -4 -4
2 0 3
2 1 5
1 4 -1
2 3 5
```

```output
-9 -3 2
-14 -4 2
-6 -4 1
```

</details>

#### 02 · Signal panels

A display consists of `n` panels. Each displays an integer signal. Read `n q` (`1 ≤ n, q ≤ 2·10^5`) and then `n` integers (`-10^9 ≤ a[i] ≤ 10^9`). Each of the `q` operations is one of:

- `1 i v` changes panel `i` to v (`0 ≤ i < n`, `-10^9 ≤ v ≤ 10^9`).
- `2 l r` asks for the length of the longest non-empty consecutive run of equal signals contained in `a[l..r]` (`0 ≤ l ≤ r < n`).

Print one integer for each type 2 operation. A matching signal elsewhere in the range does not extend a run unless every signal in between agrees.

**Sample input**

```input
6 5
1 1 2 2 2 1
2 0 5
1 5 2
2 1 5
1 1 2
2 0 5
```

**Sample output**

```output
3
4
5
```

Initially the three neighbouring 2s form the longest run. Changing the final panel to 2 extends it. Changing panel 1 to 2 extends it again.

<details class="spoiler">
<summary>Hint for 02</summary>

A node must know its length, its first and last signals, the length of the matching prefix and suffix, and the best run inside. A crossing run exists only if the last signal of the left child equals the first signal of the right child. The parent prefix extends across the boundary only when the entire left child is one run. Mirror that rule for the suffix. Preserve left-to-right order if you use a bottom-up tree; an empty card needs special handling.

</details>

<details class="spoiler">
<summary>More tests for 02</summary>

**A single panel.**

```input
1 3
7
2 0 0
1 0 -3
2 0 0
```

```output
1
1
```

**Two changes connect runs in a non-power-of-two array.**

```input
5 5
1 2 1 2 1
2 0 4
1 1 1
2 0 4
1 3 1
2 0 4
```

```output
1
3
5
```

**One changed panel splits a long run.**

```input
7 4
4 4 4 4 4 4 4
2 0 6
1 3 2
2 0 6
2 2 4
```

```output
7
3
1
```

**A run crosses several internal boundaries.**

```input
6 4
2 2 3 3 2 2
2 0 5
1 2 2
1 3 2
2 0 5
```

```output
2
6
```

</details>

#### 03 · Parcel queue

A collection point has `n` shelves in a row. Shelf i holds `a[i]` parcels (`0 ≤ a[i] ≤ 10^9`). The queue of parcels is ordered by shelf number, and parcels on the same shelf are interchangeable. Read `n q` (`1 ≤ n, q ≤ 2·10^5`) and the initial counts, then `q` operations:

- `1 i c` adds c parcels to shelf i (`0 ≤ i < n`, `0 ≤ c ≤ 10^9`).
- `2 k` asks you to remove the k-th parcel in the current queue (`1 ≤ k ≤ 4·10^14`). Print the index of its shelf and remove exactly one parcel from that shelf. If fewer than k parcels exist, print `-1` and leave the counts as they were.

Only the second operation prints output. Shelf indices start at zero. A parcel removed by one message is absent from all later queries.

**Sample input**

```input
5 6
0 3 0 2 1
2 4
2 4
2 5
1 0 2
2 2
2 1
```

**Sample output**

```output
3
3
-1
0
0
```

Initially shelves 1, 3 and 4 hold parcels. The first removal comes from shelf 3, and the next request for rank 4 must be interpreted using the new counts. Failed requests leave the queue alone.

<details class="spoiler">
<summary>Hint for 03</summary>

Store counts in a sum tree. At each branch use the left count to decide which half contains rank k. On a right step subtract the left count. Check the root count before starting. Once you have the index, decrement its leaf by one and repair the path to the root. Counts and ranks need 64-bit integers.

</details>

<details class="spoiler">
<summary>More tests for 03</summary>

**An empty queue and a failed request.**

```input
1 4
0
2 1
1 0 1
2 1
2 1
```

```output
-1
0
-1
```

**Zeros between occupied shelves.**

```input
6 4
1 0 0 1 0 1
2 3
2 2
2 1
2 1
```

```output
5
3
0
-1
```

**The requested rank exceeds 32-bit capacity.**

```input
4 4
1000000000 1000000000 1000000000 1000000000
2 4000000000
2 4000000000
1 0 1000000000
2 2000000000
```

```output
3
-1
0
```

**Repeated requests after removals.**

```input
5 5
0 2 0 0 4
2 2
2 1
2 1
2 3
2 3
```

```output
1
1
4
4
-1
```

</details>

#### 04 · Strict containers

Read `n` (`1 ≤ n ≤ 2·10^5`), then n pairs `l r` (`-10^9 ≤ l < r ≤ 10^9`). Each pair describes an interval. Intervals are distinct records even if some coordinates agree. Count the ordered pairs of different records (A, B) for which `l_A < l_B` and `r_B < r_A`. In other words, B starts strictly after A and ends strictly before A. Sharing either endpoint does not count. Output one integer.

**Sample input**

```input
5
1 9
1 7
2 7
3 6
3 6
```

**Sample output**

```output
7
```

The two records starting at 1 cannot contain each other. The interval from 1 to 9 contains all three later-starting records; the interval from 1 to 7 contains the two records from 3 to 6. The interval from 2 to 7 also contains the two records from 3 to 6. The identical records do not contain each other.

<details class="spoiler">
<summary>Hint for 04</summary>

Sort by start coordinate and compress the end coordinates. In a group of equal starts, query every record against the previously inserted records before inserting any member of the group. Count end coordinates strictly greater than the current end. The final count may exceed 32 bits.

</details>

<details class="spoiler">
<summary>More tests for 04</summary>

**One interval creates no pair.**

```input
1
0 1
```

```output
0
```

**Every start is equal.**

```input
3
0 5
0 4
0 3
```

```output
0
```

**Every end is equal.**

```input
4
0 5
1 5
2 5
3 5
```

```output
0
```

**Negative coordinates, repeated ends and strict nesting.**

```input
6
-10 10
-5 8
-5 7
0 6
1 3
1 3
```

```output
13
```

</details>

#### 05 · Expedition credits

An expedition records signed credits for each of `n` consecutive days. Read `n q` (`1 ≤ n, q ≤ 2·10^5`) then `n` integers (`-10^9 ≤ a[i] ≤ 10^9`). There are q operations:

- `1 i v` changes the credit on day i (`0 ≤ i < n`, `-10^9 ≤ v ≤ 10^9`).
- `2 l r` asks for two numbers for the inclusive range (`0 ≤ l ≤ r < n`). First, the largest sum of a **non-empty prefix** starting exactly at l. Second, the largest sum of any consecutive stretch inside the range, **allowing the empty stretch** with sum zero.

Print both numbers, separated by a space, for each type 2 operation. Print nothing for type 1. The first number may be negative; the second never is.

**Sample input**

```input
5 5
-4 7 -2 3 -6
2 0 4
2 2 4
1 0 2
2 0 3
2 4 4
```

**Sample output**

```output
4 8
1 3
10 10
-6 0
```

On the initial range, the first prefix cannot skip the initial -4, but the best stretch can. The last query is a single negative day, for which the two conventions give different answers.

<details class="spoiler">
<summary>Hint for 05</summary>

Use the non-empty best-stretch card from [[DS-08.02]]. Its prefix already gives the first answer. For the second answer, compare its best field with zero. If you implement the bottom-up query, keep the two accumulators in order and use an explicit empty-card flag to avoid adding `LLONG_MIN` to a real sum.

</details>

<details class="spoiler">
<summary>More tests for 05</summary>

**A negative singleton before an update.**

```input
1 3
-7
2 0 0
1 0 3
2 0 0
```

```output
-7 0
3 3
```

**Every credit is negative.**

```input
3 4
-2 -3 -1
2 0 2
2 1 1
1 1 -9
2 0 2
```

```output
-2 0
-3 0
-2 0
```

**The maximum lies in a suffix or across a boundary.**

```input
6 4
4 -8 5 6 -1 2
2 0 5
2 1 4
1 1 2
2 0 5
```

```output
8 12
3 11
18 18
```

**Large positive and negative sums.**

```input
5 3
1000000000 1000000000 1000000000 1000000000 1000000000
2 0 4
1 2 -1000000000
2 0 4
```

```output
5000000000 5000000000
3000000000 3000000000
```

</details>
#### Where to return if you get stuck

For 01, revisit the merge rules and neutral card in [[DS-08.02]]. For 02, revisit its crossing-run derivation and the order-sensitive query in [[DS-08.05]]. For 03, trace the rank and sum left at every step of [[DS-08.03]]. For 04, trace ties in [[DS-08.04]] before writing the sweep. For 05, trace the non-empty prefix and best fields in [[DS-08.02]], then decide where an empty stretch is allowed. After using a hint, solve a changed input yourself before moving on.
