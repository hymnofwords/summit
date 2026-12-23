## The 60-second version

**What makes a list expensive to sort?** For adjacent swaps, count inversions, pairs of positions `i < j` whose values are in the wrong order. For a merge, count how many values you must read and copy. For counting sort, check how many different keys the table must accommodate. In a contest, start with `std::sort` unless the problem gives you a reason to choose another method.

- **Bubble sort** swaps neighbours until nothing moves. After `k` rounds the `k` largest values are in place. Each swap removes exactly one inversion, so the swaps equal the inversions, up to `n(n − 1)/2` ([[SRT-01.01]]).
- Any sort restricted to adjacent swaps needs at least `n(n − 1)/2` swaps on a reversed list of distinct values. Each swap removes at most one inversion ([[SRT-01.01]]).
- **Insertion sort** keeps a sorted prefix and shifts larger values right. Cost is `n` plus the inversions, so it is fast on nearly sorted data and on tiny arrays ([[SRT-01.02]]).
- **Merge sort** sorts both halves and merges them. The merge takes the smaller front value each time. Cost is `n log₂ n` on every input, with a scratch array, and it is stable ([[SRT-01.03]]).
- Count inversions in `n log n` during the merge: when a right value goes first, it adds `mid − i`. Use `long long` ([[SRT-01.03]]).
- **Quick sort** partitions around a pivot. Always taking the last value on sorted input gives quadratic time. Random pivots help with order, and a three-way split helps with ties. **Quickselect** follows the side containing the desired rank ([[SRT-01.04]]).
- **Counting sort** counts values in `0..m` and writes them out in order. It costs `n + m`. For records, prefix sums give a stable placement. **Radix sort** repeats a stable pass per digit ([[SRT-01.05]]).
- For `n` distinct items, a comparison sort must distinguish `n!` orders. With two possible answers per comparison, some input needs at least `log₂(n!)` comparisons. Counting sort uses the keys as indices instead ([[SRT-01.06]]).
- Choose: small whole numbers, counting. Only one value from the order, `nth_element`. Ties must keep order, `stable_sort`. Otherwise `sort`. Check any sort with `is_sorted` and `is_permutation` ([[SRT-01.07]]).
- **Partitioning** splits into groups in one pass. The Dutch flag uses three pointers and four zones. Three-way quick sort stops equal values from costing `n²` ([[SRT-01.08]]).

## Use this when

**You are on Ladder days 106 to 113.** These days are the sorting and simple greedy block, shared with [[GRD-01]]. If you only need to choose a tool, read [[SRT-01.07]] first. If a task asks for an order-based count, read [[SRT-01.01]] and [[SRT-01.03]]. Day 111 is a contest day and day 112 is a review day: use the four tasks below on day 113.

**A statement asks how out of order an array is.** Count inversions with merge sort: [[SRT-01.03]].

**You need the median or the k-th value of a large array.** Quickselect or `nth_element`: [[SRT-01.04]], [[SRT-01.07]].

**The values are small whole numbers, or the array has many repeats.** Count: [[SRT-01.05]], [[SRT-01.08]].

**You wrote a sort and want to test it.** `is_sorted` and `is_permutation` on random small inputs: [[SRT-01.07]].

**Not this article:**
- How to call `std::sort` with a comparator and sort structs: [[LNG-15]].
- Using sorting to solve greedy problems (matching, scheduling): [[GRD-01]].
- Heaps and priority queues: later data-structure articles.
- Binary search on sorted data: [[SRC-03]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Do I need the whole order?** One value, the median, the top ten, a count of distinct values: lighter tools exist ([[SRT-01.07]]).
2. **Are the values small whole numbers?** Then count instead of comparing ([[SRT-01.05]]).
3. **Must ties keep their order?** `sort` does not promise it. Use `stable_sort` or break ties by position ([[SRT-01.07]]).
4. **Is a counter big enough?** Inversions reach about `2·10¹⁰` for `n = 2·10⁵`: `long long` ([[SRT-01.01]]).
5. **Is the comparator strict?** `<`, never `<=`, and consistent ([[LNG-15.04]]).
6. **Does a hand-written sort handle the ends?** Empty array, one value, all equal, sorted, reversed ([[SRT-01.04]]).
7. **Does quick sort slow down on sorted or repeated input?** Random pivot and a three-way split ([[SRT-01.04]], [[SRT-01.08]]).
8. **Is the result checked?** In order *and* the same values as the input ([[SRT-01.07]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| sort, general | `sort(a.begin(), a.end());` |
| sort, ties keep order | `stable_sort(a.begin(), a.end(), cmp);` |
| the `k`-th smallest (counting from 1) | `nth_element(a.begin(), a.begin() + (k - 1), a.end()); a[k - 1]` |
| the `k` smallest in order | `partial_sort(a.begin(), a.begin() + k, a.end());` |
| is it sorted | `is_sorted(a.begin(), a.end())` |
| same values as before | `is_permutation(x.begin(), x.end(), y.begin(), y.end())` |
| sort the positions by value | `sort(idx.begin(), idx.end(), [&](int x, int y) { return a[x] != a[y] ? a[x] < a[y] : x < y; });` |
| count values `0..m` | `++count[x];` with `vector<int> count(m + 1)` |
| first place of each key | prefix sums of the counts, then place records in input order |
| merge two sorted vectors | `merge(a.begin(), a.end(), b.begin(), b.end(), out.begin());` |
| inversions crossing the middle | `count += mid - i` when a right value is taken first |
| two groups by a test | `stable_partition(a.begin(), a.end(), test);` |
| three groups, one pass | pointers `low`, `mid`, `high`; after a swap with `high`, move only `high` |

**Numbers to remember.** At most `n(n − 1)/2` inversions. For comparison sorting, `log₂(n!) ≈ n log₂ n − 1.44 n`. Counting sort takes `O(n + m)` time for keys in `0..m`.

**The three most common mistakes.** A count of inversions in an `int`. `sort` where ties must keep their order. Counting sort over a range far larger than `n`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise counting inversions with a merge or a tree (01), a stable placement by a small key (02), selecting the `k`-th value (03), and a three-way split that keeps order (04). Plan about an hour and a half for all four. For each, say which tool from [[SRT-01.07]] you chose and why.

**Run your code locally.** Open `learn/work/SRT-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Out of order pairs

Read `n` (`1 ≤ n ≤ 2 · 10^5`), then `n` integers `a₁ … aₙ` with `|aᵢ| ≤ 10^9`. Count the pairs of positions `i < j` with `aᵢ > aⱼ`. Equal values are **not** out of order. Print the count.

**Sample input**

```input
5
2 4 1 3 5
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

A double loop is correct and far too slow: `n²/2` is `2 · 10¹⁰` steps for the largest input. Count while merge sorting, as in [[SRT-01.03]]: when a value from the right half is taken before the remaining left values, it is smaller than each of them, so add the number of left values left. Take from the right only if it is **strictly** smaller, so equal values add nothing. A Fenwick tree over the ranks of the values is another route. The answer can reach about `2 · 10¹⁰`, so keep the counter in `long long`. Check the sample by hand: the pairs are `(2, 1)`, `(4, 1)` and `(4, 3)`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Equal values are not out of order

```input
4
7 7 7 7
```

```output
0
```

**Test 2** — Already sorted

```input
5
1 2 3 4 5
```

```output
0
```

**Test 3** — Reversed

```input
5
5 4 3 2 1
```

```output
10
```

**Test 4** — Large values and negatives

```input
3
1000000000 -1000000000 0
```

```output
2
```

</details>

#### 02 · Stable ranking

Read `n` (`1 ≤ n ≤ 10^5`), then `n` lines. Each line has a rank `r` (`0 ≤ r ≤ 1000`) and an id (`1 ≤ id ≤ 10^6`). Print the ids on one line, separated by spaces, ordered by rank from the smallest, with records of the **same rank in the order they were given**.

**Sample input**

```input
6
2 11
0 12
2 13
1 14
0 15
2 16
```

**Sample output**

```output
12 15 14 11 13 16
```

<details class="spoiler">
<summary>Hint for 02</summary>

The key is a small whole number, so a counting sort fits: count the records of each rank, take prefix sums to get the first output place of each rank, then place the records in input order ([[SRT-01.05]]). Rank 0 is a rank like any other, so the count array has 1001 cells. `stable_sort` on the rank alone also works. Plain `sort` on the rank does **not** promise to keep ties in order, and `sort` on the pair `(rank, id)` orders ties by id, which is a different rule. For the sample, rank 0 holds the ids 12 and 15 in that order, rank 1 holds 14, rank 2 holds 11, 13 and 16.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Ties keep the input order

```input
5
3 9
3 8
3 7
3 6
3 5
```

```output
9 8 7 6 5
```

**Test 2** — Rank 0 is a rank

```input
3
0 4
0 3
0 5
```

```output
4 3 5
```

**Test 3** — The largest rank

```input
3
1000 1
0 2
1000 3
```

```output
2 1 3
```

**Test 4** — One record

```input
1
7 42
```

```output
42
```

</details>

#### 03 · The k-th smallest

Read `n` and `k` (`1 ≤ k ≤ n ≤ 2 · 10^5`), then `n` integers with `|aᵢ| ≤ 10^9`. Print the `k`-th smallest value, counting from 1, where equal values count separately. For the values `1 2 2 2 3`, the third smallest is `2`.

**Sample input**

```input
7 3
8 3 5 1 9 2 7
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Sorting everything works at this size, and it is the safe answer. The lighter tool is a selection: partition around a pivot, keep only the side that contains position `k − 1`, and repeat ([[SRT-01.04]]), or call `nth_element` with the middle iterator `begin() + (k − 1)`. Positions in the array count from 0 while `k` counts from 1, so write `k − 1` once and use it everywhere. Equal values are separate items, so do not remove duplicates. For the sample, the sorted row is `1 2 3 5 7 8 9`, and the third value is `3`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Equal values count separately

```input
5 3
1 2 2 2 3
```

```output
2
```

**Test 2** — The smallest

```input
4 1
9 3 7 4
```

```output
3
```

**Test 3** — The largest

```input
4 4
9 3 7 4
```

```output
9
```

**Test 4** — Extreme values

```input
4 2
-1000000000 1000000000 -1000000000 1000000000
```

```output
-1000000000
```

</details>

#### 04 · Three baskets

Read `n`, `L` and `H` (`1 ≤ n ≤ 2 · 10^5`, `L ≤ H`), then `n` integers with `|aᵢ| ≤ 10^9`. Split the values into three groups: **below** `L` (values `< L`), **middle** (`L ≤ value ≤ H`, both ends included) and **above** `H`. Print the three group sizes on the first line. On the second line print all the values, the below group first, then the middle, then the above, with each group in the **order the values were given**.

**Sample input**

```input
8 3 6
5 8 3 1 6 9 2 4
```

**Sample output**

```output
2 4 2
1 2 5 3 6 4 8 9
```

<details class="spoiler">
<summary>Hint for 04</summary>

Give each value a group number with one test: `x < L` is group 0, `x <= H` is group 1, anything else is group 2. Then either append each value to one of three vectors and print them in turn, or call `stable_partition` twice ([[SRT-01.08]]). The Dutch flag with swaps is also one pass, but it does **not** keep the order inside a group, so it fails this task. Both ends of the middle range belong to the middle group. For the sample with `L = 3` and `H = 6`, the below group is `1 2`, the middle is `5 3 6 4` and the above is `8 9`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Both ends belong to the middle

```input
3 5 5
5 5 5
```

```output
0 3 0
5 5 5
```

**Test 2** — Order inside each group is kept

```input
7 3 5
9 4 1 8 4 2 6
```

```output
2 2 3
1 2 4 4 9 8 6
```

**Test 3** — Nothing in the middle

```input
3 10 20
1 2 3
```

```output
3 0 0
1 2 3
```

**Test 4** — A single value

```input
1 0 0
0
```

```output
0 1 0
0
```

</details>
