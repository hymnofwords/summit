## The 60-second version

Halving is more than a way to sort. In these five lessons, the cut in the middle does a different job each time:

- **It separates pairs.** Every pair lies left, right or across. Only the last kind is left to be handled: [[SRC-10.01]].
- **It takes over a dimension.** After sorting, "left before right" settles one condition, so three conditions need only one simple tree: [[SRC-10.02]].
- **It replaces removing by adding,** or answers many questions at once: [[SRC-10.03]].
- **It also exists in trees,** at the balance point: [[SRC-10.04]].
- **It brings order into a DP** that depends on itself: [[SRC-10.05]].

The common question is always: **what can one half do for the other, all at once?**

## Use this when

- **You count or optimise over pairs, segments or paths,** and `n²` is too slow.
- **All data and questions are known in advance.**
- **A heavy data structure would work,** but you want something shorter.
- **A DP has the form** `f_i = Σ f_j·g_(i−j)`.

**Not this article:**

- Merge sort and simple halving: [[SRT-01.03]].
- The time tree in its simplest form: [[DS-14.06]].
- D&C optimisation for DP with monotone borders, and Knuth's trick: [[DP-09]].
- The time tree for edges that come and go: [[GR-14.08]].

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Write down the conditions for a pair.** How many inequalities are there, and which one can be settled by an order?
2. **Assume that both halves are solved.** What is missing? Only that is your real problem.
3. **What would you like to know about each half?** Sorted values, best values at the edges, a table?
4. **Do the halves need each other?** If the right one needs finished values of the left one: left, pass on, right.
5. **Is there something that can be added but not removed?** Then pack the other half first.
6. **Is it a tree?** Paths through a balance point are pairs of depths.
7. **Add up the costs per level.** If one level costs `n` or `n log n`, you are finished.

## Cheat card

| You see | Tool | Cost |
|---|---|---|
| pairs with a condition on place and value | merge and count | `n log n` |
| three conditions per pair | CDQ with a Fenwick tree | `n log² n` |
| changes and questions, known in advance | time as the first dimension | one `log` more |
| for each `i`: everything without `i` | add the other half | additions × `log n` |
| questions about segments, combining is expensive | outwards from the middle | `n·T·log n` |
| `k`-th smallest for many segments | all binary searches at once | `(n + q) log²` |
| pairs of vertices, condition on the path | centroid | `n log n` to `n log² n` |
| `f_i` from all earlier ones, by distance | D&C with NTT | `n log² n` |

**Running times to know by heart**

| Recurrence | Result |
|---|---|
| `T(n/2) + 1` | `log n` |
| `T(n/2) + n` | `n` |
| `2T(n/2) + 1` | `n` |
| `2T(n/2) + n` | `n log n` |
| `2T(n/2) + n log n` | `n log² n` |
| `2T(n/2) + n²` | `n²` |
| `T(a) + T(n − a) + min(a, n − a)` | `n log n` |
| `T(n − 1) + n` | `n²` |

**The mistakes that cost the most time**

1. Clearing a whole array at every node.
2. Losing or doubling pairs of equal elements.
3. In a DP: solving the right half before the left one has passed on its values.
4. A wrong border: `mid` belongs to exactly one half.
5. A base case that is missing for ranges of length 0 or 1.
6. Combining at a cost of the whole range when only the smaller part should be touched.

**Before you submit.** Compare with the double loop for `n ≤ 8`, many equal values and all sizes, not only powers of two. Then measure the time for `n` at the limit with three inputs: random, sorted, all equal. For trees: a path, a star and a random tree.

**How to practise this topic.** Write the inversion counter from memory until it takes less than five minutes. Then change it: count for each element, count pairs with `a[i] > 2·a[j]`, count segments with a sum in a range. All three need only two or three changed lines. After that, CDQ is the same program with a Fenwick tree inside, and the online convolution is the same program with a product in place of the merge. Draw the recursion tree for `n = 8` once for each of them, and write on every node what is passed on. Then answer three questions for each tree. Which pairs meet at the root? Which information must be ready before they meet? What has to be cleared afterwards? Mistakes in contests are nearly always a wrong answer to one of these three. If you can do that, you have understood the method, and the rest is typing.

**An example of the whole process.** "Count the segments whose sum lies between `L` and `R`." A segment is a pair of prefix sums `P_i, P_j` with `i < j` and `L ≤ P_j − P_i ≤ R`. The place gives the first condition, and halving settles it. Both halves can be sorted by value. For each `P_j` on the right, the fitting `P_i` form an interval between `P_j − R` and `P_j − L`. As `P_j` grows, both ends move only to the right: two pointers. So each level costs `n`, together `n log n`, with a plain array and no tree at all.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/SRC-10/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The two librarians

Count pairs i < j with a[i] > a[j].

`n`, then the array.

**Sample input**

```input
4
3 1 4 2

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Count while merging.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1
5

```

```output
0
```

**Test 2** — An edge case

```input
2
3 3

```

```output
0
```

**Test 3** — A random case

```input
5
5 4 3 2 1

```

```output
10
```

**Test 4** — A larger case

```input
4
1 2 3 4

```

```output
0
```

**Test 5** — Another large case

```input
6
2 2 1 1 3 0

```

```output
9
```

</details>

<details class="spoiler">
<summary>Task 02 · The nearest wells</summary>

#### 02 · The nearest wells

Print the smallest squared distance between two points.

`n`, then n points.

**Sample input**

```input
3
0 0
0 10
0 11

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 02</summary>

Recurse, then scan the strip.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2
0 0
3 4

```

```output
25
```

**Test 2** — An edge case

```input
2
1 1
1 1

```

```output
0
```

**Test 3** — A random case

```input
4
-5 0
5 0
0 100
1 100

```

```output
1
```

**Test 4** — A larger case

```input
3
0 0
100 0
50 1

```

```output
2501
```

**Test 5** — Another large case

```input
4
0 0
2 5
3 0
9 9

```

```output
9
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The job applicants</summary>

#### 03 · The job applicants

For each point print how many other points are no larger in all three coordinates.

`n K`, then n triples with values 1..K.

**Sample input**

```input
3 3
3 3 3
2 2 2
1 1 1

```

**Sample output**

```output
2 1 0
```

<details class="spoiler">
<summary>Hint for 03</summary>

CDQ.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1
1 1 1

```

```output
0
```

**Test 2** — An edge case

```input
2 1
1 1 1
1 1 1

```

```output
1 1
```

**Test 3** — A random case

```input
3 3
1 2 3
2 3 1
3 1 2

```

```output
0 0 0
```

**Test 4** — A larger case

```input
4 2
1 1 2
1 2 1
2 1 1
2 2 2

```

```output
0 0 0 3
```

**Test 5** — Another large case

```input
3 4
1 2 2
3 2 4
3 3 1

```

```output
0 1 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The missing singer</summary>

#### 04 · The missing singer

For each item print the best knapsack value without it.

`n C`, then n lines `w v`.

**Sample input**

```input
2 5
5 7
5 8

```

**Sample output**

```output
8 7
```

<details class="spoiler">
<summary>Hint for 04</summary>

Add the other half.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 5
1 9

```

```output
0
```

**Test 2** — An edge case

```input
3 10
4 5
4 6
4 7

```

```output
13 12 11
```

**Test 3** — A random case

```input
3 1
2 9
2 9
2 9

```

```output
0 0 0
```

**Test 4** — A larger case

```input
4 7
3 4
4 5
2 3
5 8

```

```output
11 11 9 9
```

**Test 5** — Another large case

```input
3 6
2 3
2 3
2 3

```

```output
6 6 6
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The village walks</summary>

#### 05 · The village walks

Count pairs of tree vertices at distance at most k.

`n k`, then n-1 edges.

**Sample input**

```input
4 2
0 1
0 2
0 3

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 05</summary>

Centroids.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 3

```

```output
0
```

**Test 2** — An edge case

```input
2 0
0 1

```

```output
0
```

**Test 3** — A random case

```input
2 1
0 1

```

```output
1
```

**Test 4** — A larger case

```input
5 2
0 1
1 2
2 3
3 4

```

```output
7
```

**Test 5** — Another large case

```input
6 3
0 1
0 2
1 3
1 4
2 5

```

```output
13
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The chain letter</summary>

#### 06 · The chain letter

f0 = 1 and f_i is the sum of g_j f_{i-j}. Print f modulo 998244353.

`n`, then g_1..g_{n-1}.

**Sample input**

```input
4
1 1 0

```

**Sample output**

```output
1 1 2 3
```

<details class="spoiler">
<summary>Hint for 06</summary>

Solve left, push, solve right.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1

```

```output
1
```

**Test 2** — An edge case

```input
2
5

```

```output
1 5
```

**Test 3** — A random case

```input
5
1 0 0 0

```

```output
1 1 1 1 1
```

**Test 4** — A larger case

```input
6
1 1 1 1 1

```

```output
1 1 2 4 8 16
```

**Test 5** — Another large case

```input
7
2 1 3 0 1 4

```

```output
1 2 5 15 41 113 318
```

</details>

</details>

### Where to return if you get stuck

- Tasks 01 and 02: [[SRC-10.01]].
- Task 03: [[SRC-10.02]].
- Task 04: [[SRC-10.03]].
- Task 05: [[SRC-10.04]].
- Task 06: [[SRC-10.05]].
