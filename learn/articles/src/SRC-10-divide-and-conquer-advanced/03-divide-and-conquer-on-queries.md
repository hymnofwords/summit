---
id: SRC-10.03
title: "Divide and conquer on queries"
level: L7
hard: false
prereqs: [SRC-10.02]
cues: ["divide and conquer on queries", "exclude one item knapsack", "offline queries", "add all but one", "segment of time"]
---

> [!story] The missing ingredient
> A cook has `n` ingredients, each with a weight and a value, and a bag for `c` kilos. One of them will turn out to be spoiled in the market, but the cook does not know which. So they want to know in advance, for each ingredient: what is the best bag **without** it?
>
> A single knapsack takes `n·c` steps. Computing it anew for each ingredient takes `n²·c`. Taking one ingredient **out** of a finished table is impossible when the table stores maxima: nobody can say what the second-best way was.

But **adding** is easy. So we arrange the work in such a way that nothing ever has to be removed.

### The picture: a tree of packed tables

> [!picture] Everyone who is not in my branch is already packed
> Walk down a tree over the ingredients. When you go into one half, pack all of the **other** half first. At a leaf, everything is packed except this one ingredient.
>
> | In the kitchen | In the program |
> |---|---|
> | all ingredients | the root `[0, n)` |
> | going into the left half | `solve(lo, mid, …)` |
> | first packing the right half | `with(best, mid, hi)` |
> | a leaf | exactly one ingredient is missing |
> | the table on the way back | a copy, so nothing must be removed |

![On the way down only additions happen](img/queries.svg)

### The idea in plain words

For ingredient `i`, all others must be added to the table. Many ingredients share most of their "others". The tree makes use of this: the ingredients of the whole right half are added once for **all** questions of the left half together.

### A tiny example by hand

The items (weight 5, value 7) and (5, 8), and a capacity of 5.

{{trace: SRC-10/skip.trace.md}}

At the leaf "first", only the second item is packed: 8.

> [!pause] Predict first
> There are 8 items. How many items are added on the way to one leaf, and in how many steps?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 7 items, in three steps: 4, then 2, then 1.
>
> </details>

### The precise version

`solve(lo, hi, table)` has the condition: **the table contains exactly the items outside `[lo, hi)`**.

- If `hi − lo = 1`, `table[c]` is the answer for the item `lo`.
- Otherwise: copy the table, add the right half, and solve the left one. Copy it again, add the left half, and solve the right one.

{{code: SRC-10/skip.teach.cpp region=solve}}

`with` receives the table by value, so it works on its own copy. The knapsack loop goes from high to low, so that each item is used at most once.

### Why it works

**In one breath.** The condition holds at the root with an empty table, and each step down adds exactly what leaves the range.

**In more detail.** If `[lo, hi)` is cut into two halves, then "outside `[lo, mid)`" is "outside `[lo, hi)`" plus `[mid, hi)`. The program adds exactly these. At a leaf, everything outside `[i, i + 1)` is packed, that is, all except `i`. The knapsack table does not depend on the order in which the items were added.

**Check on the tiny example.** First leaf: only (5, 8) added, `table[5] = 8`. ✓

### What it costs

On each level of the tree, each item is added once: `n` additions with `c` steps. So `O(n·c·log n)`, plus `O(c)` for each of the `2n` copies. For `n = 1,000` and `c = 10^4`: `10^7·10 = 10^8` simple steps, against `10^10` for computing everything anew. Memory: one table per level, `O(c·log n)`.

### Example problem E1: without each one

> **Problem.** For each item, print the best value of a knapsack of capacity `c` if this item must not be used.
>
> Limits in the local tests: `n ≤ 10`.
>
> Example: items (5,7), (5,8) with `c = 5` give `8 7`; a single item gives 0.

**From first reading to a plan.** "For each one without it" is a pattern. First ask whether removal is possible. For **sums** (counting the ways) it is: subtract. For maxima it is not.

**Testing.** All subsets that do not contain the item are tried.

{{code: SRC-10/skip.contest.cpp region=snippet}}

### A simpler way when two halves are enough

"Everything without `i`" is "everything before `i`" plus "everything after `i`". If two finished tables can be combined quickly, prefix and suffix tables are enough. For the largest value of the others: the maximum before and after. For the product of the others modulo `m`: the same. For the knapsack at **one** capacity: `max over x of prefix[x] + suffix[c − x]` costs `O(c)` per item. In total `O(n·c)`, even better than the tree, but with `O(n·c)` memory. The tree wins if combining two tables is expensive but adding a single item is cheap.

### Questions about ranges: cut at the middle

A different type: many questions `[l, r]`, for example "the best bag using only the items `l` to `r`". Nothing is added or removed. The method:

1. Take all questions in the range `[lo, hi)`, and the middle `mid`.
2. Questions that lie completely in one half are passed on.
3. For the others, compute from the middle outwards: `L[i]` is the table with the items `i … mid − 1`, `R[j]` the table with `mid … j`.
4. The answer to `[l, r]` comes from combining `L[l]` and `R[r]`.

Each question is answered at exactly one node. For the knapsack: `O(n·c·log n)` for the tables and `O(c)` per question. The same works for paths in a grid: shortest paths from all cells of the middle column, and each question that crosses this column takes the minimum over it. With `R ≤ C` a grid of `R·C` cells costs about `O(R·R·C·log²)`.

> [!pause] Quick check
> Why is this better than a segment tree of knapsack tables?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Combining two complete tables costs `O(c²)`. Here each table grows by one item in `O(c)`, and combining is needed only for one capacity, in `O(c)`.
>
> </details>

### Searching for all answers at once

The third type: many questions of the kind "what is the `k`-th smallest number in the segment `[l, r]`?". Each alone would be a binary search over the values. We do all searches **together**:

`solve(values from a to b, elements with these values, questions whose answer lies there)`:

1. If `a = b`, all these questions have the answer `a`.
2. Take the middle `m`. Put all elements with a value of at most `m` into a Fenwick tree over the positions.
3. For each question count the elements in `[l, r]`: if there are at least `k`, its answer is at most `m`: to the left. Otherwise subtract the number from `k`: to the right.
4. Clear the tree, and go on with both halves.

Each element and each question is on one path of the tree of values: `O((n + q)·log V·log n)`. This also works if elements are **changed** over time: a change is "remove the old one, insert the new one", and all operations stay in order of time within each group.

**A run by hand.** The numbers `5 1 4 2`, question A: the 2nd smallest of all, question B: the smallest of the last two. The values lie between 1 and 5.

1. `m = 3`: the elements 1 and 2 are marked. A counts 2, enough, so its answer is at most 3. B counts 1, enough, also at most 3.
2. Values 1 to 3, elements 1 and 2, `m = 2`: both are marked again. Both questions go to the left.
3. Values 1 to 2, `m = 1`: only the 1 is marked. A counts 1 < 2, so its answer is 2. B counts 0 < 1, so its answer is 2.

Two questions shared all three rounds.

### Which of the three is it?

| Sign | Method | What the halving runs over |
|---|---|---|
| "for each one, without it" | add the other half | the elements |
| "for each segment" | build outwards from the middle | the positions |
| "for each question, the smallest value such that" | all binary searches at once | the answers |
| edges that exist for a time | time tree, [[GR-14.08]] | time |

### Where the picture breaks

> [!picture] Where the kitchen differs
> The method saves work only if the questions share something.
>
> | The picture suggests | What is true |
> |---|---|
> | copying a table is free | it costs `O(c)`; with very large tables, undo changes instead of copying |
> | only one ingredient is missing | "without `i` and `j`" for all pairs is another problem |
> | the cook asks one after another | all questions must be known in advance, or be all of them |
> | removal is always impossible | for counts it is possible; then no tree is needed |

### Mistakes and misconceptions

> [!watch] Adding the own half
> `solve(lo, mid, with(best, lo, mid))` gives a table at the leaf that contains only the own item, not the others. For the tiny example the program would print `7 8`.

> [!watch] One common table for both halves
> If the right half is added to the original table, the left half can no longer be computed without it. A copy or an undo is necessary.

> [!watch] Taking an item out of a maximum
> "`best[x] − v`" is meaningless when the best way did not use the item. For the items (5,7) and (5,8): the table shows 8, and without the first item it must stay 8.

> [!watch] Removing with a count modulo a prime in the wrong direction
> Two items of weight 1 give the ways `1 2 1` for the totals 0, 1, 2. Take one item out with `ways[x] −= ways[x − 1]`. Upwards you get `1 1 0`, and that is right. Downwards you get `1 1 −1`, since `ways[1]` was still the old value. Removing runs upwards, adding runs downwards.

> [!watch] Not dividing the questions
> In the search for all answers at once, each question must go into exactly one half. Whoever checks all questions at each node has `q·V` steps.

> [!watch] Using the middle for questions of length 1
> For `l = r`, the question never crosses a middle in a proper way. Answer it at the leaf, or define `L[mid]` as the empty table.

> [!watch] Forgetting to reduce `k`
> You look for the 3rd smallest of `3 1 5 4`. The lower half contains 1 and 3, two numbers, so the question goes to the right. There, 4 is the **first**. If you still ask for the 3rd of only two numbers, nothing is found. Going right, continue with `k − count`, here 1.

### Check yourself

**1. Compute by hand.** Items (1,1), (2,3), (3,4), capacity 3. The best without each?

<details class="answer">
<summary>Answer</summary>

Without the first: 4. Without the second: 4. Without the third: `1 + 3 = 4`.

</details>

**2. Predict.** How many copies of the table exist at most at the same time for `n = 1,024`?

<details class="answer">
<summary>Answer</summary>

About 11: one per level of the recursion, and `1,024 = 2^10` has 10 halvings.

</details>

**3. True or false.** The method works for any structure in which adding is possible in any order.

<details class="answer">
<summary>Answer</summary>

True. Nothing is ever taken out, and no other property of the knapsack was used.

</details>

**4. Find the bug.** For the number of ways (not maxima), a learner uses the tree and finds it too slow for `n = 5,000`, `c = 5,000`.

<details class="answer">
<summary>Answer</summary>

`n·c·log n ≈ 3·10^8` would be borderline. But counts can be removed: build the full table once, and take out each item in `O(c)`: `2.5·10^7` steps.

</details>

**5. What changes if.** exactly **two** given items are forbidden per question, with `q` questions?

<details class="answer">
<summary>Answer</summary>

Sort the questions along the tree: for each leaf `i`, only the pairs `(i, j)` matter. Or combine three ranges: before, between and after, which needs tables for ranges. There is no direct reuse.

</details>

**6. Compute by hand.** Search for all answers: elements `3 1 2`, question `k = 2` in `[1, 3]`, values 1 to 4.

<details class="answer">
<summary>Answer</summary>

`m = 2`: the elements 1 and 2 are counted, 2 ≥ 2, so to the left. `m = 1`: 1 < 2, so to the right with `k = 1`. The answer is 2.

</details>

**7. Explain it back.** Why does the tree save so much?

<details class="answer">
<summary>Answer</summary>

Half of the items are packed once for `n/2` questions together, a quarter for `n/4`, and so on. Each item is packed `log n` times, not `n` times.

</details>

### Change one thing

The spoiled ingredient is not a single one: a **block** of three neighbouring ingredients fails. Predict the change.

Stop the recursion a little earlier or combine prefix and suffix tables: "without `i, i+1, i+2`" is prefix up to `i − 1` plus suffix from `i + 3`. With one capacity per question, that costs `O(c)` per block.

### Quick recap

- Cannot remove? Arrange the work so that only additions happen.
- The table contains exactly what lies outside the present range.
- Prefix and suffix are enough if two tables can be combined cheaply.
- Questions about ranges: answer them at the middle they cross.
- Many binary searches can be done together.
