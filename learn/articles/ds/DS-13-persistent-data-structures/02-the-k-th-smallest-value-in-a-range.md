---
id: DS-13.02
title: "The k-th smallest value in a range"
level: L6
hard: false
prereqs: [DS-13.01]
cues: ["k-th smallest in a range", "prefix version trees", "merge sort tree alternative", "count values in range by rank", "subtract two segment trees"]
---

> [!story] Two photographs of the same shelf
> A librarian photographs the shelf of returned books each evening: so many novels, so many travel guides, so many cookery books. How many cookery books were returned between Tuesday and Friday? Nobody has to look at the days in between. Take the photograph of Friday and subtract the one of Monday.
>
> If the photograph is a segment tree over the values, then a **difference of two trees** describes a range of the array. And one can walk down in this difference as in a single tree.

### The picture: Friday minus Monday

> [!picture] Counting by subtraction
> Each evening there is one photograph of everything so far. What came in between is the difference.
>
> | In the library | In the program |
> |---|---|
> | the kinds of books, sorted | the values, compressed to ranks 0, 1, 2, … |
> | a photograph | a persistent tree that counts the values of the first `i` elements |
> | the photograph of Friday | `root[r]` |
> | the photograph of Monday | `root[l − 1]` |
> | "in this half of the shelf, 3 have been added" | sum of the left child in one tree minus the other |

![The counts for a range are one prefix minus a shorter one.](img/kth.svg)

### The idea in plain words

First think of a single tree that counts how often each value occurs. To find the k-th smallest, go down from the root: are there at least `k` elements in the left half (the smaller values)? Then go left. Otherwise subtract them and go right.

For a range `l … r` you would need a tree of its own. But you can calculate every count in it: (count in the first `r` elements) − (count in the first `l − 1`). So walk down in **both** trees at the same time and subtract at each step.

### A tiny example by hand

The values 3 1 2 1, the range 2 to 4:

{{trace: DS-13/kth.trace.md}}

In the range lie two 1s and one 2. The second smallest is 1, the third is 2.

> [!pause] Predict first
> How many trees do you need for `n` elements?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `n + 1`: one for each prefix, including the empty one. But thanks to sharing they need only `O(n·log n)` nodes.
>
> </details>

### The precise version

1. Sort the different values. The rank of a value is its place in this list.
2. `root[0]` is the empty tree. `root[i]` is `root[i − 1]` with +1 at the rank of `a[i]`.
3. Query `(l, r, k)`: begin with `lo = root[l − 1]`, `hi = root[r]`. In each step, `inLeft = sum(hi.left) − sum(lo.left)`.
   - `k ≤ inLeft`: both go to the left.
   - Otherwise: `k −= inLeft`, and both go to the right.
4. The leaf is the rank. The answer is the value belonging to it.

{{code: DS-13/kth.teach.cpp region=solve}}

The code counts the places from 0. That is why `root[l]` and `root[r + 1]` stand there.

### Why it works

**Counts can be subtracted.** The number of elements of the range with ranks between `x` and `y` is the number in the first `r` minus that in the first `l − 1`. This holds for each node of the tree, since all trees have the same division of the ranks.

**The walk keeps a promise.** At each node: the wanted element is the `k`-th smallest among the elements of the range whose ranks belong to this node. At the root this is the question itself. In both cases of step 3 it remains true.

**In one breath.** All trees have the same shape, so a difference of trees is a tree again.

**Check on the tiny example.** `k = 3`, ranks: 1, 2, 3. Left half (values 1 and 2): `3 − 0 = 3`. `3 ≤ 3`: left. Then the value 1: `2 − 0 = 2 < 3`: right with `k = 1`. The answer is 2 ✓.

### What it costs

Building: `n` changes with `O(log n)` each. A query: one way down, `O(log n)`. In a local run with 100,000 elements and 100,000 queries, everything together took 0.09 seconds. For the memory: about `17.7·10^5` nodes, 28 MB.

### Example problem E1: k-th smallest in a range

> **Problem.** For each query `l r k`, print the k-th smallest value among positions `l` to `r`.
>
> Limits: `n, q ≤ 10` in the tests; values may be negative or repeat.
>
> Example: a single element 7 answers 7.

**From first reading to a plan.** No changes, many ranges, a question about the order of the values. Prefix trees over compressed ranks.

**Testing.** The result was compared with sorting a copy of the range, with many duplicates and extreme values.

{{code: DS-13/kth.contest.cpp region=snippet}}

### A second query with every step

The values are 5 2 7 2 4 6. The different ones, sorted: 2, 4, 5, 6, 7 with the ranks 0 to 4. The query: places 2 to 5, `k = 3`. The range contains 2, 7, 2, 4.

The tree over the ranks 0 to 4 is divided into 0–2 and 3–4, and 0–2 into 0–1 and 2.

| node (ranks) | in the first 5 | in the first 1 | in the range | step |
|---|:---:|:---:|:---:|---|
| left of the root: 0–2 | 4 (5, 2, 2, 4) | 1 (5) | 3 | `3 ≤ 3`: left |
| left: 0–1 | 3 (2, 2, 4) | 0 | 3 | `3 ≤ 3`: left |
| left: 0 | 2 (2, 2) | 0 | 2 | `3 > 2`: right, `k = 1` |
| leaf: 1 | | | | the value 4 |

The answer is 4 ✓: sorted, the range is 2, 2, **4**, 7.

> [!pause] Quick check
> And `k = 4` in the same range? Only the first step is needed to see the direction.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `4 > 3`: right, `k = 1`, ranks 3–4. The value there is 7.
>
> </details>

### More questions with the same trees

The two roots `lo` and `hi` are like a frequency tree of the range. Everything a frequency tree can do is now possible for each range:

- **How many are at most `x`?** The sum over the ranks up to `x`.
- **The next larger value after `x`:** count how many are at most `x`, call it `c`. Then look for the `(c + 1)`-th smallest.
- **The median:** `k = (length + 1)/2`.
- **Is there a value that occurs more than half the time?** Go down to the side that has more than half. If neither has, there is none. Otherwise test at the leaf.
- **The sum of the `k` smallest:** store the sum of the values in each node as well. Whenever you go right, add the sum of the left part.
- **The smallest number that is not in the range (mex):** this needs another version, see below.

**The sum of the 3 smallest** in the example: in the third step (going right), the two 2s are added: 4. At the leaf, one more 4: 8 ✓ (`2 + 2 + 4`).

### The k-th smallest on a path in a tree

"The k-th smallest value on the way from `u` to `v`." Let the tree of a vertex contain the way from the root to it: `root[v] = root[parent of v]` plus its value. With the common ancestor `c` ([[TR-03.03]]):

`count on the path = root[u] + root[v] − root[c] − root[parent of c]`

So walk down with four roots in place of two. The common ancestor is contained in both ways and is subtracted once by `root[c]`. Everything above is contained twice and is subtracted by both.

### The smallest missing number

Here counting per value is of no use, because a count of 0 in the range cannot be found by walking down. In place of this, store for each value the **last place** at which it occurs, in the version for the prefix `r`, and in each node the minimum of its values. The value `x` is missing in the range from `l` to `r` exactly when its last place up to `r` is smaller than `l`. So in version `r`, look for the smallest `x` with "last place < `l`": go left if the minimum there is `< l`, otherwise right.

For 0 1 0 2 and the range 3 to 4: the last places are 0 at 3, 1 at 2, 2 at 4. The first value with a last place below 3 is 1. The range contains 0 and 2, so 1 is missing ✓.

In the version for the first 4 places, the tree over the values 0 to 3 holds the last places 3, 2, 4 and 0 (never). The left half has the minimum 2, which is below 3: go left. There, value 0 has the last place 3, not below 3: go right, to the value 1 ✓.

### With changes

"Set `a[i] = x`" between the queries. A change concerns all prefixes from `i` on: up to `n` trees. So a persistent tree is the wrong tool. Three alternatives:

1. A Fenwick tree whose nodes are frequency trees: each change concerns `log n` of them, and a query walks down with `log n` roots at the same time: `O(log² n)`.
2. Offline: parallel binary search or CDQ ([[DS-14.04]], [[SRC-10.03]]).
3. Blocks of size `√n` for small limits ([[DS-11]]).

### Where the picture breaks

> [!picture] Where the librarian differs
> A photograph shows each book. The tree shows only numbers.
>
> | The picture suggests | What is true |
> |---|---|
> | the difference of two photographs is a third one | it is never built; one subtracts only along one way |
> | each photograph costs as much as the first | only `log n` new nodes |
> | one sees **which** books came | only how many of each kind; the places in the array are not stored |
> | books can be taken away again | a prefix only grows; changes in the middle are expensive |

### Mistakes and misconceptions

> [!watch] `root[l]` in place of `root[l − 1]` (counted from 1)
> Then the element at the place `l` itself is missing. For `l = r`, the range would be empty.

> [!watch] Walking differently in the two trees
> In the tree for `r` you go left, in the one for `l − 1` right. Then you subtract the count of the values 5 to 8 from the count of 1 to 4. Both must always go to the **same** half; decide from the difference.

> [!watch] The rank printed in place of the value
> Test with a single element 7: the answer must be 7, not 0.

> [!watch] Not lowering `k` when going right
> In the range lie two values on the left and three on the right, and `k = 3`. In the right half you need its **first** one: `3 − 2 = 1`. If you go on looking for the third, you land too far right.

> [!watch] `k` larger than the range
> The range has 3 elements, and `k = 5` is asked. The walk always goes right and returns the largest value of all, without complaint. If the statement does not exclude this, test `k ≤ r − l + 1` first.

> [!watch] Compression only of the array when `x` comes from the queries
> For "how many are at most `x`", use `upper_bound` on the sorted values. `x` itself need not occur.

> [!watch] `n·log2(10^9)` nodes without compression
> With 30 levels in place of 17, it takes nearly twice as much memory.

### Check yourself

**1. Compute by hand.** The values 4 4 1, the range 1 to 3, `k = 2`?

<details class="answer">
<summary>Answer</summary>

4. Sorted: 1, 4, 4.

</details>

**2. Compute by hand.** For 5 2 7 2 4 6: the smallest value larger than 4 in the range 3 to 6?

<details class="answer">
<summary>Answer</summary>

The range is 7, 2, 4, 6. At most 4 are two. The third smallest is 6.

</details>

**3. Predict.** All values are equal. How high is the tree?

<details class="answer">
<summary>Answer</summary>

One level: only one rank. Each query returns this value at once.

</details>

**4. True or false.** The order of the elements within the range matters for the answer.

<details class="answer">
<summary>Answer</summary>

False. The trees count how often a value occurs, not where.

</details>

**5. Find the bug.** A program builds `root[i]` from `root[0]` in place of `root[i − 1]`.

<details class="answer">
<summary>Answer</summary>

Then each tree contains only one element, and the difference is meaningless.

</details>

**6. What changes if.** there are only 10 different values?

<details class="answer">
<summary>Answer</summary>

Then prefix sums per value are simpler: 10 arrays, and `O(10)` per query.

</details>

**7. Explain it back.** Why does one need no tree for the range itself?

<details class="answer">
<summary>Answer</summary>

Each of its counts is a difference of two numbers that already exist. During the walk, only one such difference per level is needed.

</details>

### Change one thing

You want the k-th smallest in **two** ranges together, `l1 … r1` and `l2 … r2`. Predict the change.

Walk down with four roots: `inLeft = (hi1 − lo1) + (hi2 − lo2)`. If the ranges overlap, the common elements count twice. If that is not wanted, form the union first: it is one range or two disjoint ones.

### Quick recap

- One tree per prefix; the version `i` counts the values of the first `i` elements.
- Range = version `r` minus version `l − 1`.
- Walk down in both trees at once: `O(log n)`.
- For paths in trees: four roots.
- With changes in the array, the method does not fit.
