---
id: SRC-10.02
title: "CDQ divide and conquer (3D partial order)"
level: L7
hard: false
prereqs: [SRC-10.01]
cues: ["CDQ divide and conquer", "3D partial order", "offline dominance counting", "Fenwick tree", "dimension reduction"]
---

> [!story] The three-way comparison
> A job agency rates applicants by experience, language and price. Applicant A is **at least as good** as B if A is not worse in any of the three. For each applicant the agency wants to know how many others are not better in any point.
>
> With **one** criterion you sort. With two you sort by one and use a Fenwick tree for the other. With three, one dimension is left over. A tree of trees could handle it, but it is long, slow and hungry for memory.

The trick bears the name of Chen Danqi, "CDQ": let the **halving** take care of one of the dimensions.

### The picture: only from left to right

> [!picture] The left half serves the right one
> After sorting by the first criterion, everyone in the left half is not better in it than anyone in the right half. So the first criterion is settled for all pairs across the middle.
>
> | At the agency | In the program |
> |---|---|
> | sorting by criterion 1 | the order of `u` from the map |
> | left half, right half | `[lo, mid)` and `[mid, hi)` |
> | walking along criterion 2 | the pointer `i` in the merge |
> | counting by criterion 3 | the Fenwick tree |
> | clearing the board for the next pair of halves | subtracting everything that was added |

![Clear the board after each step, but only what was written on it](img/cdq.svg)

### The idea in plain words

Three conditions, three tools: **sorting** settles the first, **merging** the second, a **Fenwick tree** the third. The recursion makes sure that every pair of applicants is separated into a left and a right half exactly once, and there it is counted.

### A tiny example by hand

The points (1,1,1), (2,2,2) and (3,3,3):

{{trace: SRC-10/cdq.trace.md}}

The first split separates {111} from {222, 333}. Then 222 and 333 receive one each from 111. In the split of the right half, 333 receives one more from 222.

> [!pause] Predict first
> Add the point (2, 1, 3). What are its count and the new count of 333?
>
> <details class="answer">
> <summary>Answer</summary>
>
> (2,1,3) dominates only 111: 1. And 333 now has 3, since (2,1,3) is not better in any point.
>
> </details>

### The precise version

For each point `p`, count the other points `q` with `q_1 ≤ p_1`, `q_2 ≤ p_2` and `q_3 ≤ p_3`.

1. Merge equal points and remember how often each occurs (`weight`).
2. Sort by the first coordinate; for equal ones, by the second and third.
3. `solve(lo, hi)`: solve both halves. Afterwards each half is sorted by the second coordinate.
4. Go through the right half. For each `p` there, first insert all left points with `q_2 ≤ p_2` into the Fenwick tree at place `q_3`, with their weight. Then add the sum up to `p_3` to the count of `p`.
5. Remove what was inserted. Merge the halves by the second coordinate.

{{code: SRC-10/cdq.teach.cpp region=solve}}

### Why it works

**In one breath.** Every ordered pair of different points meets exactly once across a middle, and there two of its three conditions are settled by the order.

**In more detail.** Take different points `q` and `p` such that `q` is not better than `p` in any coordinate. Then `q` stands before `p` in the sorted order, because the first coordinate where they differ is smaller in `q`. So there is exactly one node of the recursion where `q` is in the left and `p` in the right half. There `p` counts `q` if `q_2 ≤ p_2` (pointer) and `q_3 ≤ p_3` (tree). Conversely, every `q` counted there has `q_1 ≤ p_1`.

**Why merge equal points?** Two equal points count each other. But in the order one stands before the other, so only one of them would get its count. After merging, `weight − 1` is added at the end.

**Why solve first and combine afterwards?** Here the order does not matter, since the counts do not influence each other. The halves are solved first because the merge needs them sorted by the second coordinate.

**Check on the tiny example.** 333: 1 + 1 = 2. ✓

### What it costs

`log2 n` levels, on each `n` insertions and questions with `O(log V)`: `O(n·log n·log V)`. For `n = 10^5` and `V = 2·10^5` that is `10^5·17·18 ≈ 3·10^7` steps. Memory: `O(n + V)`.

### Example problem E1: the applicants

> **Problem.** For each point, print how many other points are at most as large in all three coordinates.
>
> Limits in the local tests: `n ≤ 40`, coordinates up to 6.
>
> Example: `111, 222, 333` gives `0 1 2`; two equal points count each other.

**From first reading to a plan.** Count the conditions: three inequalities per pair. Are all points known in advance? Yes, so an offline method is allowed.

**Testing.** All pairs, with small coordinates, so that many are equal.

{{code: SRC-10/cdq.contest.cpp region=snippet}}

### One node, step by step

The left half holds (1, 2, 3) and (1, 4, 1), the right half (2, 3, 3) and (2, 5, 2), each sorted by the second coordinate.

| Right point | inserted before it | tree holds | sum up to its third value |
|---|---|---|:---:|
| (2, 3, 3) | (1, 2, 3), since 2 ≤ 3 | one point at 3 | 1 |
| (2, 5, 2) | (1, 4, 1), since 4 ≤ 5 | points at 1 and 3 | 1 |

The point (2, 5, 2) sees both in the first two coordinates, but only one has a third value of at most 2. The pointer never goes back. After the node, both insertions are subtracted, and the tree is empty for the next node.

### Time as a dimension

The most important application is not geometry. Take a list of operations: "add `v` at the point `(x, y)`" and "what is the sum in the rectangle?". An addition influences a question if it happens **earlier** and lies to the left and below. That is three conditions: time, `x`, `y`.

- The operations already stand in order of time. So the first sort is not needed.
- A rectangle question splits into four corner questions with signs.
- In each node, only additions of the **left** half act on questions of the **right** half.

So a problem with changes turns into one without changes. This works whenever the contributions can be added up independently.

> [!pause] Quick check
> "Insert a number, and tell how many numbers smaller than it were inserted before within the last `k` insertions." How many conditions are there, and which method do you choose?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two conditions: position between `i − k` and `i − 1`, and a smaller value. A Fenwick tree with removal of old elements is enough. No CDQ needed.
>
> </details>

### CDQ for a DP: the order matters

Now you look for the **longest chain** of points in which each next one is at least as large in all three coordinates. `dp[p] = 1 + max dp[q]`. Here the right half needs **finished** values of the left one. The left half gets them only if everything that acts on it has already been done. So the order must be:

1. solve the left half,
2. pass on from left to right,
3. solve the right half.

For step 2 both halves must be sorted by the second coordinate. But the right half is not yet solved, so it is sorted separately, and afterwards put back into the first order. The Fenwick tree stores maxima. It cannot be cleared by subtracting: set the touched places back to 0.

[[SRC-10.05]] uses the same order for convolutions, and it also serves the convex hull trick when neither lines nor questions arrive in order ([[DP-08]]).

### More dimensions, other tools

For four conditions, you can nest CDQ in CDQ, or use bitsets: for each dimension sort, and compute for each point the set of points not larger in this dimension, in blocks. The intersection of `k` sets of `n` bits costs `k·n/64` per point. For `n = 5·10^4` that is about `n²·k/64 ≈ 1.6·10^8` steps for `k = 4`, simple and fast. For `n = 10^5` and three dimensions, CDQ wins.

### Where the picture breaks

> [!picture] Where the agency differs
> The method needs the complete list and influences that add up.
>
> | The picture suggests | What is true |
> |---|---|
> | applicants may arrive during the day | all must be known in advance; online needs a tree of trees or a persistent structure |
> | the left half influences the right one only | yes, and exactly that is the point; equal elements need care |
> | clearing the board is a small matter | clearing the **whole** board at each node costs `n·V` |
> | it is a sorting trick only | any order works as first dimension, above all time |

### Mistakes and misconceptions

> [!watch] Clearing the tree with `fill`
> At each of the `n` nodes of the recursion, `V` places would be cleared: `10^5·2·10^5 = 2·10^10`. Subtract only what was added.

> [!watch] Clearing by the wrong end
> The loop runs to `i`, not to `mid`. Left points that were never inserted would otherwise become negative.

> [!watch] Forgetting equal points
> For twice (1,1,1), the right answer is 1 and 1. Without merging, it is 0 and 1.

> [!watch] Sorting only by the first coordinate
> Suppose (1, 3, 1) stands before (1, 1, 1). Then (1, 3, 1) must count the other point. But that one is in the right half, and the right half never acts on the left one. The program gives 0 in place of 1. Sort by all three coordinates.

> [!watch] Using `<` in the merge
> The point (1, 2) lies in the left half and the question (2, 2) in the right one. Both have the second coordinate 2, so the point counts. With `<`, the loop stops before inserting it, and the answer is 0 instead of 1. "At most" includes equality: insert while `left.y <= right.y`.

> [!watch] Sorting the right half before it has been solved, in the DP version
> After sorting by the second coordinate, the first order is destroyed, and the later halving has no meaning. Restore the order.

> [!watch] Coordinates that are too large for the tree
> A Fenwick tree needs places from 1 to `V`. For values up to 10^9, replace them by their ranks. Also shift values that begin at 0.

### Check yourself

**1. Predict.** How many times is each element inserted into the Fenwick tree at most?

<details class="answer">
<summary>Answer</summary>

Once per level in which it is in a left half: at most `log2 n` times.

</details>

**2. Compute by hand.** Points (1,2,3), (2,1,3), (2,2,3). What are the counts?

<details class="answer">
<summary>Answer</summary>

0, 0 and 2. The first two are each larger in one coordinate, and the third is at least as large as both everywhere.

</details>

**3. True or false.** With two conditions, CDQ needs no tree.

<details class="answer">
<summary>Answer</summary>

True. Sorting and merging settle both. Counting inversions is exactly that.

</details>

**4. Find the bug.** For "earlier in time", a program sorts operations of equal `x` arbitrarily, additions after questions.

<details class="answer">
<summary>Answer</summary>

An addition at the same `x` must count for the question. Within equal `x` the left half's additions must be inserted first: use `<=` in the pointer condition.

</details>

**5. What changes if.** the counted points are weighted?

<details class="answer">
<summary>Answer</summary>

Nothing but the numbers: add the weight in the tree. The weights for equal points are already used that way.

</details>

**6. Compute by hand.** How many corner questions do 1,000 rectangle questions give, and how many operations in total with 5,000 additions?

<details class="answer">
<summary>Answer</summary>

4,000 questions, four corners for each rectangle. With the additions, there are 9,000 operations.

</details>

**7. Explain it back.** Why is each pair counted exactly once?

<details class="answer">
<summary>Answer</summary>

Going down the recursion, two elements stay in the same range until one node separates them. That happens once.

</details>

### Change one thing

You only need the number of points **not dominated by any other**. Predict a simpler method.

Go through the points in falling order of the first coordinate, and keep the "staircase" of the best (second, third) pairs in an ordered set. A point is dominated if the staircase has a pair that is at least as good. That is `O(n log n)` without CDQ.

### Quick recap

- One dimension by sorting, one by merging, one by a Fenwick tree.
- Each pair meets once: the left half acts on the right half.
- Merge equal points and clear only what was written.
- Time can be a dimension: changes disappear.
- For a DP the order is: left half, pass on, right half.
