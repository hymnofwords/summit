---
id: DP-08.04
title: "Spotting CHT in a formula"
level: L6
hard: false
prereqs: [DP-08.03]
cues: ["spot convex hull trick", "split array into blocks cost square of sum", "batching problem", "prefix sums as query points", "optimise n^2 partition DP"]
---

> [!story] The moving company
> A company loads boxes in order into vans. A van's cost is the square of its total weight plus a hiring fee. The boxes must not be reordered. Where should the van changes go?
>
> Nothing in the story mentions lines, yet the cheapest answer is found by looking for the lowest one.

The hardest part of this technique is noticing that it applies. Look for a partition or transition whose cost depends on a **difference of prefix sums**, raised to the second power, or multiplied by a property of the start.

### The picture: three piles of terms

> [!picture] Sorting the algebra
> Expand and sort: only `j`, only `i`, and `j` times `i`.
>
> | In the story | In the algebra |
> |---|---|
> | start of the last van | index `j` |
> | end of the last van | index `i` |
> | its weight | `P_i - P_j` |
> | the fee | a constant |
> | the best split so far | `dp[j]` |

![Expand the formula and sort the terms into three piles.](img/spot.svg)

### The idea in plain words

Let `P` be the prefix sums. The last block is `j+1 .. i` with cost `(P_i - P_j)^2 + C`, and `dp[i] = min over j < i of dp[j] + (P_i - P_j)^2 + C`. This is the stepping-stone shape with prefix sums as heights.

### A tiny example by hand

Values `2, 2, 3` with fee 5.

> [!pause] Before the table: predict
> Is one van for everything, costing `49 + 5 = 54`, the best?

> [!pause] Look at the values and predict
> Will the prefix sums be sorted?

<details class="answer">
<summary>Then check</summary>

Yes, since every value is positive.

</details>

{{trace: DP-08/spot.trace.md}}

No. The table gives 9, 18 and 32: the best plan uses three vans or a split that totals 32.

### The precise version

Slope `-2 P_j`, intercept `dp[j] + P_j^2`, query point `P_i`. If all values are non-negative, `P` never decreases, so slopes are non-increasing and queries non-decreasing: the deque hull of the second lesson applies unchanged. With negative values use a Li Chao tree.

{{code: DP-08/spot.teach.cpp region=solve}}

Rules to remember:

1. **Check the sign of the values** before assuming monotonicity.
2. **Insert** `j = 0` with `dp[0] = 0` first.
3. **Query before inserting** the current index.
4. **Verify with a brute force** over all splits.

### Why it works

**In one breath.** Every split is a choice of the last cut, and the best over all last cuts is the lowest of the lines at `P_i`.

**In more detail.** An optimal split of the first `i` values ends with a block starting after some cut `j`; the part before must itself be optimal for the first `j` values, or it could be improved. So the recurrence is exact. The rewriting into lines is algebra. With non-negative values the prefix sums are sorted, which gives both orders the deque needs.

**Check on the tiny example.** For `i = 3`: candidates `0 + 49`, `9 + 25`, `18 + 9`; the smallest is 27, plus 5 is 32. ✓

### What it costs

`O(n)` with the deque, against `O(n^2)` directly and `O(2^n)` by trying all splits.

### Example problem E1: loading vans

> **Problem.** Split the values into consecutive blocks, each costing the square of its sum plus `c`. Print the smallest total.
>
> Limits: `n ≤ 10` in the tests; values from 0 to 9.
>
> Example: one zero value with `c = 0` costs 0.

**Plan.** Prefix sums and the monotone hull.

**Testing.** The result was compared with trying every set of cuts, with zeros, large fees and no fee.

**Contest version.**

{{code: DP-08/spot.contest.cpp region=snippet}}

### A signal list

- A recurrence over all earlier `j` and `n` up to `10^5` or more.
- A cost containing `(P_i - P_j)^2`, or `a_i · b_j`, or `(i - j) · w_j`.
- A story about batches, machines, groups, fences or delivery runs where order is fixed.
- A sum of sizes times a sum of times.

### When order can be chosen

Sometimes the items may be reordered. An exchange argument often shows that some sort is optimal, after which the blocks are consecutive and the hull applies. A classic example: rectangles of land bought in groups, each group costing the largest width times the largest height. Discard dominated rectangles, sort by width, and the group cost becomes `height of first × width of last`, a product of one `j` term and one `i` term.

### Limited number of blocks

With exactly `k` blocks, keep one layer of the table per block count and one hull per layer, for `O(nk)`. When the answer is convex in `k`, a penalty on each block found by binary search removes the factor `k`.

### Worked example: four boxes, all the lines

Boxes with weights `4, 1, 1, 5` go into vans in this order. A van costs the square of its weight plus a fee of 6. The prefix sums are `P = 0, 4, 5, 6, 11`.

| `i` | candidates for the last cut `j` | `dp[i]` | line it adds: slope, intercept |
|:---:|:---|:---:|:---|
| 0 | | 0 | 0, 0 |
| 1 | 22 | 22 | -8, 38 |
| 2 | 31, 29 | 29 | -10, 54 |
| 3 | 42, 32, 36 | 32 | -12, 68 |
| 4 | 127, 77, 71, 63 | 63 | |

Take `i = 3` in line form. The point is `P_3 = 6`. The three lines give `0`, `-48 + 38 = -10` and `-60 + 54 = -6`. The lowest is `-10`, from `j = 1`. Add the outer terms `6² + 6 = 42`, and you get 32. ✓ In words: box 1 travels alone, boxes 2 and 3 together: `22 + 2² + 6 = 32`.

For `i = 4` the last box goes alone and the total is 63. The plan is `4 | 1 1 | 5`, with costs `16 + 4 + 25` and three fees: `45 + 18 = 63`. ✓

**What would a greedy driver do?** Filling vans up to some weight looks sensible, but the best load depends on the fee. With a fee of 0 every box travels alone. With a very large fee all go together. The DP finds the balance by itself.

### Worked example: exactly k vans, and a trick with the fee

Now the company owns exactly `k` vans and there is no fee. One could keep a table per number of vans. For our four boxes the lowest costs are:

| vans | 1 | 2 | 3 | 4 |
|:---|:---:|:---:|:---:|:---:|
| cost | 121 | 61 | 45 | 43 |
| saved by one more van | | 60 | 16 | 2 |

Each further van saves less than the one before. Such a row of numbers is called **convex**, and it allows a detour. Bring the fee back, as a dial you may turn. With fee `C` the DP chooses the number of vans itself:

- With a fee between 2 and 16 it chooses 3 vans, because the third saves 16 and the fourth saves only 2.
- With a fee between 16 and 60 it chooses 2 vans.

You want exactly 2 vans? Search for a fee by halving, until the plan uses 2. Take `C = 30`: the DP with fee gives 121. Subtract the two fees again: `121 - 60 = 61`. That is the entry in the table, found without building the table.

So one dimension of the DP turns into a binary search, and `O(n·k)` becomes `O(n log V)`. This is often called the **aliens trick**, after an olympiad task in 2016. It needs convexity. For squares of sums with non-negative weights it holds. For another cost, check it with a small table first.

**A trap.** At a fee of exactly 16, plans with 2 and 3 vans cost the same. So decide on one rule, such as "among equal plans take the one with fewest vans", and compute the final answer as `best(C) - k·C` with the wanted `k`, not with the number the DP reports.

### From the story to the program in five questions

1. **What is the last step?** Here: the last van.
2. **What does it cost, in prefix sums?** `(P_i - P_j)² + C`.
3. **Is there exactly one mixed product?** Yes, `-2 P_j P_i`.
4. **Are slopes and points sorted?** Yes, if no weight is negative.
5. **How large do the numbers get?** With `P` up to `10^9` the square is `10^18`. It fits into 64 bits, but the products in the hull test do not. Use `__int128` there.

If the answer to question 3 is no, look at divide and conquer optimisation in [[DP-09]]. It needs no lines, only that the best cut never moves left.

If the answer to question 4 is no, only the structure changes. The lines stay the same, and a Li Chao tree takes them in any order.

### Where the picture breaks

> [!picture] Where the vans differ
> Weights are never negative.
>
> | The picture says | What to remember |
> |---|---|
> | totals only grow | negative values break the sorted order |
> | order is fixed | if not, justify a sort first |
> | square of weight | other powers may not separate |
> | one constraint | a capacity limit needs a window too |

### Mistakes and misconceptions

> [!watch] The deque with negative values
> For 2, -3, 4 the prefix sums are 2, -1, 3. The queries go to the left once, and lines popped from the front are missing. The result is too large, without an error. For negative values use a Li Chao tree.

> [!watch] Forgetting `P_0 = 0`
> The first block begins before the first element. Without the line for `P_0` with `dp = 0`, there is no way to put elements 1 to `i` into one van. For one element there is no answer at all. Insert this line before the loop.

> [!watch] Inserting the line before the query
> Then `j = i` is allowed: an empty block with the cost `C`, on top of a `dp[i]` that is still 0. Every answer becomes `C`. First ask, then compute, then insert.

> [!watch] `dp` in 32 bits
> With 100,000 values of 1,000 the prefix sum is 10^8 and its square 10^16. `int` overflows after a few elements. Store `P`, `dp` and all lines as `long long`, and check whether `m · x` needs more.

> [!watch] Assuming that a greedy split is best
> For 2, 2, 3 and the fee 5, one van costs 54. Three vans cost `9 + 9 + 14 = 32`. "Fill a van while it is cheaper than a new one" compares only the next step, and may miss the best plan. Keep the DP; test an idea against it on small inputs.

> [!watch] Leaving out the slow version
> The cuts `j` and `j + 1` differ by one element, and the program with the wrong one prints values that look sensible. Write the double loop in five lines, and compare both on a thousand small random inputs.

> [!watch] Taking the order for granted because of the squares
> "Squares are positive, so everything rises" confuses two things. The **queries** are the prefix sums, and they rise only if every value is at least 0. The squares say nothing about that. Test the input limits before you choose the deque.

### Check yourself

**1. Predict.** Cost of one block `5, 5` with `c = 0`?

<details class="answer">
<summary>Square of sum</summary>

100: `(5 + 5)² + 0`.

</details>

**2. True or false.** With zeros in the data, slopes can be equal.

<details class="answer">
<summary>Repeated prefix</summary>

True. A prefix sum with a 0 does not grow, and two lines get the same slope. Then only the lower one may be kept; dividing by the difference of slopes would divide by 0.

</details>

**3. Find the bug.** `hull.add` before `query` in the loop.

<details class="answer">
<summary>Empty block</summary>

The line of `i` itself is already in the hull when `i` asks. Then `i` can follow itself, with an empty block. First ask, then insert.

</details>

**4. What changes if....** blocks have at most `L` items?

<details class="answer">
<summary>Window</summary>

Lines older than `L` must be removed; use a segment tree of hulls or a Li Chao with deletion.

</details>

**5. Compute by hand.** `(7 - 4)^2 + 5`.

<details class="answer">
<summary>Arithmetic</summary>

`3² + 5 = 14`. The square is the price of the block, the 5 is the fixed fee.

</details>

**6. Explain it back.** Why are prefix sums useful here?

<details class="answer">
<summary>Difference</summary>

The sum of a block is `P[i] − P[j]`. After squaring, there is a part with `i`, one with `j`, and the mixed one `−2 P[i] P[j]`, and that is a line in `P[i]`.

</details>

### Worked example: from story to line

A printer must print pages in order. Printing a batch that ends at page `i` and starts after page `j` costs a setup `S` plus the batch's total ink `A_i - A_j` times the number of the last page `i`. Find the cheapest way to print all pages.

Write it: `dp[i] = min over j < i of dp[j] + S + (A_i - A_j)·i`. Expand: `A_i·i + S + min over j of ( (-A_j)·i + dp[j] )`. The slope is `-A_j`, the intercept `dp[j]`, the point `i`. With non-negative ink, `A` increases, so slopes fall, and `i` increases: the deque applies.

Notice that no square appeared anywhere. The signal is the **product** of something known at `j` and something known at `i`.

### A quick check before coding

Try to write the cost as `f(j) + g(i) + u(j)·v(i)`. If you can, you are done. If there is a `max` or an absolute value in it, see whether a sort or two passes remove it. If there are two products, consider whether one of them can be folded into `dp[j]` by changing what the state means.

**7. True or false.** Every batching problem needs a hull.

<details class="answer">
<summary>Small n</summary>

False: with `n` of a few thousand the double loop is enough.

</details>

### Change one thing

The cost is `(sum - L)^2` for a target length `L`. Predict. Use the point `x = P_i - L` and slope `-2 P_j`; the intercept stays `dp[j] + P_j^2`.

### Variants and extensions

- **Divide and conquer optimisation** when lines are not available.
- **Intervals.** `min over k of dp[l][k] + dp[k][r]` has no line in it. Look for Knuth's condition instead ([[DP-09.03]]).
- **Aliens trick** for a fixed number of blocks.
- **Costs such as `|x − a|`.** If the value is a convex function of `x` with corners, store the corners ([[DP-10.02]]).

### What to practise next

- Rewrite two batching problems as lines.
- Test with all splits.
- Continue with rollback.

### Quick recap

- Prefix sums turn block costs into differences.
- Squares give one mixed product.
- Non-negative values give sorted order.
- Always verify on small input.
