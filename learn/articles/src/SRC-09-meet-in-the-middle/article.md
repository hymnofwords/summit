## The 60-second version

**Meet-in-the-middle divides independent choices into two balanced parts and joins their results efficiently.** A subset of n indexed items has 2^n possibilities. Splitting into two halves gives lists of about 2^(n/2) subset sums. For each left sum x, a matching right sum must equal target-x.

- Use binary search on sorted right sums for an existence question ([[SRC-09.01]]).
- Keep repeated sums and count equal_range for exact counts. Use lower_bound and upper_bound to count sums within a closed interval ([[SRC-09.02]]).
- For four independent lists, form pair sums from two lists and match them against the other pair of choices. In a single-array four-sum question, enforce distinct indices explicitly ([[SRC-09.03]]).

The split is powerful only when the join is cheaper than checking every pair. Balance the halves and preserve the information needed by the join.

## Use this when

The constraint is around forty independent binary decisions, and a full 2^n enumeration is impossible. Splitting at twenty choices on each side can yield lists of about a million entries. Evaluate memory and sorting work against the actual constraints. For much larger n, the half-enumeration may also be infeasible.

The values may be large or negative, making a sum-indexed dynamic program impractical. Enumerating half sums does not require an array indexed by numeric sum. Negative values work naturally because the join uses a complement and the sorted order.

The task counts indexed subsets with an exact total, counts totals within a window, or searches for the closest total. A searchable half list supports all three. The query type changes which iterator or count is needed. An equality answer needs equal_range if multiplicity matters. A range answer uses lower_bound and upper_bound. A nearest answer compares the first value at least the target and its predecessor when those exist.

The problem has four choices from independent lists. Two pair-sum lists turn the four nested loops into a two-sum style join. If the choices come from one array, matching pair sums without tracking indices can reuse an item. An ordered sweep is one way to preserve distinctness while building a pair-frequency structure.

## When you're stuck on a problem like this

1. Identify the independent choices. Does every full solution decompose uniquely into a left and a right choice? If there are interactions across halves, what information must each half retain to test compatibility?
2. Estimate the size of both summary lists. For binary decisions about n/2 positions there are about 2^(n/2) results. For two independent arrays of length n, pair sums produce n^2 results.
3. Write the compatibility relation. For a target sum, x+y=t means y=t-x. For a range, require L-x<=y<=R-x. For additional restrictions such as an exact number of selected items, include the size in the state.
4. Decide whether you need existence, a witness or a count. For existence you may remove duplicate values. For counting, duplicate numeric summaries represent different choices and must remain distinct or carry frequencies. For a witness, preserve a mask or index pair.
5. Include the empty choice in each half when subsets may be empty. The full empty subset occurs precisely when both halves choose nothing. If the question forbids it, exclude that one combination when its total is acceptable.
6. Estimate arithmetic. Subset sums can be larger than individual elements. Complements may exceed the original target's magnitude. Counts can reach 2^n or the product of list sizes.
7. Decide how to join. Sorting with binary search is simple and deterministic. Hashing may give faster expected equality lookup. A two-pointer join over sorted lists may count equal-value runs in linear time after sorting.
8. Confirm the result with an independent method on small inputs. Enumerate all indexed subsets or four-choice tuples directly. Include negative values, duplicate values, zeros, empty sets and exact interval endpoints. A membership test alone cannot verify multiplicities.

To reconstruct the proof, start with an arbitrary valid full subset and take its intersections with the two disjoint halves. That gives one compatible pair of choices. Conversely a compatible pair of half choices combines to one valid full subset. In a counting task, the mappings must be unique in both directions. This is why you must keep repeated sums. The numeric totals may coincide, but the underlying indexed subsets are different.

A useful debugging technique is to list all half sums for an array of four items. Verify their counts sum to 2^2 on each side. Then compare the complement lookup with all sixteen possible full subsets. Change an input value to zero. The number of distinct sums may decrease while the number of choices stays the same. Your counting code must preserve this distinction.

## Cheat card

| Request | Join |
|---|---|
| exact existence | binary_search(right, target-x) |
| exact count | equal_range(right, target-x) |
| closed interval count | upper_bound(R-x) minus lower_bound(L-x) |
| closest total | lower_bound(target-x) and predecessor |
| exactly k selected | lookup only right summaries with size k-left_size |
| four independent lists | combine C+D, query target-a-b |

Generate half sums by starting at {0}; for each item append old sums plus its value using a frozen old length. Balanced binary halves with sorting and binary search cost O(n 2^ceil(n/2)) time and O(2^ceil(n/2)) storage. For four lists of length n, the pair-sum method costs O(n^2 log n) time and O(n^2) memory. In a single-array problem, use an index-ordered sweep to ensure that stored pairs precede the queried pair.

### Book shelf

[[book:CPH:64|Competitive Programmer's Handbook, PDF pages 64-65]] introduces the subset-sum split. [[book:GCP:299|Guide to Competitive Programming, PDF pages 299-301]] develops half-enumeration and counting applications. [[book:PAPS:150|Principles of Algorithmic Problem Solving, PDF pages 150-151]] explains the time-space tradeoff. [[book:CP4-2:143|Competitive Programming 4 Book 2, PDF pages 143-146]] discusses meet-in-the-middle in state-space search and bidirectional exploration. The graph technique uses a different meeting invariant from the numeric pair join.

### Before practice

The exercises ask for exact existence, exact counts, independent four-list counts and counts over a closed interval. Each requires preserving the right form of summary. Begin with the smallest possible half lists. Check a request with n=0, a matching empty subset, and repeated zero values. If a reference program enumerates everything for small inputs, use it only as an oracle. The contest solution must respect the maximum half-list size and avoid combining every pair individually. Keep the full large test in the local pack and look at the short public cases while reasoning.


### Practice assignment

#### Task 01: Energy balance

Read n,t and n signed adjustments. Print YES if some subset of indexed items (possibly empty) has sum exactly t, otherwise NO.

**Constraints.** 0 <= n <= 40; absolute adjustment and target at most 10^12.

**Output.** Print YES or NO.

**Sample input**

```input
4 11
3 8 -2 7

```

**Sample output**

```output
YES
```

The items 3,8,-2,7 can form eleven using 3 and 8.

<details class="spoiler">
<summary>A hint for task 01</summary>

Split into balanced halves and search the right list for a complement.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 0


```

```output
YES
```

```input
3 0
0 0 0

```

```output
YES
```

```input
3 8
1 2 3

```

```output
NO
```

```input
3 -3
-5 2 3

```

```output
YES
```

</details>

<details class="spoiler">
<summary>Task 02: Donor choices</summary>

Read n,t and n signed amounts. Count all subsets of distinct indices with sum t, including the empty subset if t=0.

**Constraints.** 0 <= n <= 40; absolute values and t at most 10^12.

**Output.** Print the exact count.

**Sample input**

```input
4 5
2 2 3 3

```

**Sample output**

```output
4
```

For 2,2,3,3 and target five, there are four index subsets.

<details class="spoiler">
<summary>A hint for task 02</summary>

Keep every occurrence of an equal sum.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 0


```

```output
1
```

```input
3 0
0 0 0

```

```output
8
```

```input
3 3
1 2 3

```

```output
2
```

```input
3 -3
-5 2 3

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Four receipts</summary>

Read n,t, then four lists of n signed prices each. Count tuples of indices selecting exactly one price from every list whose sum equals t.

**Constraints.** 1 <= n <= 1000; absolute prices and t at most 10^9.

**Output.** Print the count.

**Sample input**

```input
2 6
1 3
2 4
-1 2
0 1

```

**Sample output**

```output
2
```

For lists [1,3], [2,4], [-1,2], [0,1] and target six, two tuples match.

<details class="spoiler">
<summary>A hint for task 03</summary>

Store sums of the last two lists.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0
0
0
0
0

```

```output
1
```

```input
1 0
1
1
1
1

```

```output
0
```

```input
2 0
0 0
0 0
0 0
0 0

```

```output
16
```

```input
2 2
-1 2
-1 2
-1 2
-1 2

```

```output
6
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Permitted window</summary>

Read n,L,R and n signed values. Count indexed subsets, including the empty subset when appropriate, whose sum lies in the closed interval [L,R].

**Constraints.** 0 <= n <= 40; -10^12 <= L <= R <= 10^12; absolute values at most 10^12.

**Output.** Print the exact count.

**Sample input**

```input
4 5 9
1 2 4 8

```

**Sample output**

```output
5
```

The values 1,2,4,8 have exactly one subset for each sum from five through nine, so the answer is five.

<details class="spoiler">
<summary>A hint for task 04</summary>

Use lower_bound for the lower endpoint and upper_bound for the upper endpoint.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0 0 0


```

```output
1
```

```input
2 0 0
0 0

```

```output
4
```

```input
2 1 2
2 2

```

```output
2
```

```input
3 -6 -1
-5 -1 6

```

```output
3
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[SRC-09.01]].

Task 02: see [[SRC-09.02]].

Task 03: see [[SRC-09.03]].

Task 04: see the interval extension in [[SRC-09.02]].
