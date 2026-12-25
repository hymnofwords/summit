---
id: DP-11.03
title: "Slope trick, and merging tables on trees"
level: L8
hard: true
prereqs: [DP-11.02]
cues: ["slope trick", "priority queue of breakpoints", "make array non-decreasing", "tree knapsack", "merging DP on trees", "small to large"]
---

> [!story] The terrace farmer and the company chart
> A farmer has a row of terraces at various heights and wants them to rise from left to right, moving one shovel of soil at a time. A DP over every height works, but heights reach a billion.
>
> Across the valley a company must keep exactly `k` employees, always keeping every manager of anyone it keeps. The best set has to be assembled from the best sets of each department.

**Slope trick** stores a convex piecewise linear DP function by its corner points instead of its values. **Merging tree DP** combines children one at a time into a parent table indexed by size.

### Part 1: slope trick

Let `f_i(v)` be the cheapest way to fix the first `i` terraces with the last one at height at most `v`.

### The picture: a valley with corners

> [!picture] A valley with corners
> The cost landscape is a valley made of straight slopes; only the corners need remembering.
>
> | In the picture | In the program |
> |---|---|
> | the landscape | the function `f_i` |
> | a corner | a breakpoint in the heap |
> | slope steepness | how many corners lie to the right |
> | a new terrace | adding the distance to x |
> | flattening the right side | taking the prefix minimum |

![The cost as a function of the last value is convex and piecewise straight.](img/slope.svg)

### The idea in plain words (slope trick)

Adding `|x - v|` puts two corners at `x`; taking "best over all heights up to v" removes the rightmost corner. So keep a max-heap of corners.

### A tiny example by hand (slope trick)

Heights `5 3 4 1`.

> [!pause] Predict before the table: slope trick
> After reading 5 then 3, what is the cost so far?

<details class="answer">
<summary>Then check</summary>

2: the 5 comes down to 3, and both have the height 3.

</details>

{{trace: DP-11/slope.trace.md}}

The total is 5. The heap top is always the smallest best height for the last element.

### The precise version (slope trick)

For each `x`: push `x`; if the top exceeds `x`, add `top - x` to the cost, pop it, and push `x` once more.

{{code: DP-11/slope.teach.cpp region=solve}}

Rules to remember:

1. **Convexity is what allows it.**
2. **The heap holds corners**, not values of `f`.
3. **Cost accumulates only when the top moves.**
4. **Strictly increasing:** subtract `i` from `a_i` first.

### Why it works (slope trick)

**In one breath.** Each step changes the valley in a way described by at most two heap operations.

**In more detail.** Before step `i`, `f` is non-increasing, flat after its last corner `t`. Adding `|v - x|` gives slope `-1` below `x` and `+1` above it on top of `f`. If `x ≥ t`, the minimum stays at the same level, and the new rightmost corner is `x`. If `x < t`, between `x` and `t` the total slope is positive for the last unit of `f`, so the best point moves left and the minimum rises by `t - x`. Taking the prefix minimum removes the upward part, which is the pop.

**Check on the tiny example.** At the value 1 the top is 4, the cost grows by 3 to 5. ✓

### What it costs (slope trick)

`O(n log n)`, independent of the size of the heights.

Each number is pushed at most twice and popped at most once. For a million numbers that is about 3 million heap operations. Heights up to 10^9 cost nothing extra, because the table over all heights is never built.

### Example problem E1: flatten the terraces

> **Problem.** Fewest unit changes to make an array non-decreasing.
>
> Limits: `n ≤ 10^5`, values up to `10^9`; `n ≤ 10` in the tests.
>
> Example: an increasing array costs 0.

**Plan.** The heap.

**Testing.** Compared with a DP over all heights up to 40.

**Contest version.**

{{code: DP-11/slope.contest.cpp region=snippet}}

### Two heaps

When the function does not have the prefix minimum applied, keep a left heap and a right heap of corners and a lazy shift for each, so that operations such as "the height may change by at most 1" are a shift of the two heaps in opposite directions.

### Recovering heights

Record the heap top after each step; walking backwards, each final height is the minimum of that record and the next height.

### Not convex

With a cost of "number of elements changed" the function is not convex, and the answer is instead `n` minus a longest non-decreasing subsequence.

### Part 2: merging DP on trees

Choose exactly `k` vertices forming a connected set with the root, maximising total weight.

### The picture: pouring departments together

> [!picture] Pouring departments together
> Pour one child table into the parent table, trying each split of sizes.
>
> | In the picture | In the program |
> |---|---|
> | a department | a subtree |
> | its table | best weight per size |
> | pouring in a child | a convolution of maxima |
> | keeping no one | take nothing from the child |
> | the manager | must be in every size at least 1 |

![Each merge combines sizes of two parts.](img/treemerge.svg)

### The idea in plain words (tree merging)

`best[u][s]` is the best connected set of size `s` containing `u`. Start with `u` alone and add children one at a time: for each size already held, either skip the child or take `j` vertices from it.

### A tiny example by hand (tree merging)

Root weight 1, children weights 4 and -2.

> [!pause] Predict before the table: tree merging
> Best set of size 2?

<details class="answer">
<summary>Then check</summary>

5: the root and its child of weight 4. A child is allowed only together with the root.

</details>

{{trace: DP-11/treemerge.trace.md}}

Size 3 is forced to take both children: 3.

### The precise version (tree merging)

The merged table has length `len(best) + len(sub) - 1`. Index 0 is unused (minus infinity) because `u` is always included.

{{code: DP-11/treemerge.teach.cpp region=solve}}

Rules to remember:

1. **Merge one child at a time.**
2. **Loop only up to the current sizes.**
3. **Never update in place.**
4. **Minus infinity must survive addition.**

### Why it works (tree merging)

**In one breath.** Every chosen set splits into the part in the children seen so far and the part in the new child, independently.

**In more detail.** A connected set containing `u` takes from each child either nothing or a connected set containing that child. Processing children in turn enumerates all size splits. The cost of merging tables of sizes `a` and `b` is `ab`, which counts pairs of vertices whose lowest common ancestor is `u`. Each pair is counted once over the whole tree, giving `O(n^2)`; capping tables at `k` gives `O(nk)`.

**Check on the tiny example.** After both children the table is 1, 5, 3 for sizes 1 to 3. ✓

### What it costs (tree merging)

`O(nk)` with tables capped at `k`; `n = 10^4` and `k = 500` are comfortable.

That is about 5 million steps. The bound holds only if each table is as long as the subtree is large, and never longer than `k`. If every merge runs through the full `k × k` square, the work grows to `n·k²`, here 2.5·10^9.

### Example problem E2: keep k employees

> **Problem.** Heaviest connected set of exactly `k` vertices containing the root.
>
> Limits: `n ≤ 3000` in contests; `n ≤ 10` in the tests.
>
> Example: negative weights are allowed and may be forced.

**Plan.** Recursive merge.

**Testing.** Compared with all subsets checked for parent closure.

**Contest version.**

{{code: DP-11/treemerge.contest.cpp region=snippet}}

### Why not loop to k everywhere

Looping every child merge to `k` costs `O(n k^2)`. Bounding each index by the size actually present is one line and changes the complexity class.

### Recursion depth

A path of 10^5 vertices overflows the stack in some settings. Process vertices in reverse order of a parent-before-child numbering instead.

### Other merges

Knapsack of items on a tree uses weights instead of counts, and then the pair argument fails: use the Euler tour knapsack, which is `O(nW)`.

### Putting it together

Both ideas replace a large table by a smarter description of it. Slope trick notices that the function is convex, so a list of corners says everything. Tree merging notices that a subtree of `s` vertices only needs a table of length `s+1`, so the total work over all merges is `O(n^2)` rather than `O(n k^2)`.

The two meet in harder problems: a DP on a tree whose value is a convex function of some parameter, where each node merges the children by adding their functions. Adding convex functions means merging their sorted slope lists, and small-to-large merging of heaps makes that fast.

### Recognising them

Slope trick: costs built from absolute values, `max(0, x)` and prefix minima, with a single real-valued state. Tree merge: "choose k vertices" or "per subtree, for each size".

### Worked example: the slope trick as a picture

After reading 5, the valley falls with slope -1 up to 5 and is flat afterwards at cost 0. The heap holds the single corner 5. Reading 3 adds a V shape with its point at 3. The sum has slope -2 left of 3, slope 0 between 3 and 5, and slope +1 beyond. Its bottom is a flat stretch from 3 to 5 at height 2. Taking the prefix minimum removes the rising part, leaving two units of slope that both end at 3, so the heap holds 3 twice.

Reading 4 adds another V at 4. Left of the old corners nothing changes in shape, and the new corner is at 4, to the right of the bottom, so no cost is added: the heap holds 4, 3, 3. Reading 1 adds a V at 1; now the best place for the last value moves far left, and lowering costs the gap between the rightmost corner 4 and the new value 1, which is 3. The total is 5.

### Worked example: which sizes a merge touches

Suppose a parent has two children, each with three vertices. The first merge combines a table of length 2 with a table of length 4, costing `1 · 3` real additions. The second combines length 5 with length 4, costing `4 · 3`. Adding them gives 15 operations, the number of pairs of vertices that meet for the first time at this parent. Had every loop run to `k = 100`, the same two merges would have cost twenty thousand. The bound on indices is what turns a slow solution into a fast one, and it costs nothing to write.

### Worked example: raising is dearer than lowering

Suppose raising by one costs 2 and lowering by one costs 1. Heights `5, 3`. Either lower the 5 to 3, cost 2, or raise the 3 to 5, cost 4, or meet at 4: `1 + 2 = 3`. The best is 2. With equal prices all three would have cost 2. So a test with equal prices alone does not show whether the weights are on the right side.

### Where the picture breaks

> [!picture] Where the two pictures stop
> Shapes matter.
>
> | The picture says | What to remember |
> |---|---|
> | a valley has one bottom | convexity can fail with other costs |
> | corners are cheap | each may carry a weight |
> | departments add up | sets must stay connected |
> | any order of pouring | the result is the same |

### Mistakes and misconceptions

> [!watch] A heap of the wrong order
> For a non-decreasing result, a new low value forces the **largest** earlier heights down. That is the top of a max-heap. With a min-heap, `5 3` compares 3 with itself and reports cost 0 instead of 2. For non-increasing results, turn the signs around.

> [!watch] Pushing the new value only once
> On `3 2 1 1` a single push gives the cost 2, but the answer is 3. When the top is above `x`, the function gets **two** corners at `x`: the one from `|h - x|`, and the lowered top. So: push `x`, and after popping the top, push `x` again.

> [!watch] Asking for strict growth without a shift
> For "strictly increasing", the input `2 2` needs one step, but the plain method says 0. Replace `a[i]` by `a[i] - i`. Then strict growth of the old values is the same as "not decreasing" for the new ones.

> [!watch] Merging into the same array
> Writing `best[i + j]` while still reading `best[i]` lets a child table join twice, as in a knapsack with repeats. The size-2 entry then holds the same child two times. Write into a new array, or go through `i` from high to low.

> [!watch] Looping up to `k` for every child
> With 10^5 vertices and `k = 5,000`, two loops up to `k` per child cost 2.5·10^12. Limit them to the real sizes: `min(k, size so far)` and `min(k, size of the child)`. Then the total is at most about `n · k`.

> [!watch] Marking impossible sizes with 0
> If a subtree has 2 vertices, "best set of size 3" does not exist. With 0 as a marker and negative weights, 0 beats all real answers. Use minus infinity, and never add to it without a check.

> [!watch] Recursing on a deep tree
> A tree of 200,000 vertices in one line needs 200,000 nested calls, and each holds a vector. The stack ends before the answer. Compute a parent-first order with a loop and go through it backwards.

### Check yourself

**1. Predict.** Cost for 3 2 1.

<details class="answer">
<summary>Median</summary>

2. All three become 2: one step for the 3 and one for the 1.

</details>

**2. True or false.** Slope trick depends on value range.

<details class="answer">
<summary>Heap</summary>

False. The heap holds at most two corners per element, whatever the size of the values. A table over heights would depend on it.

</details>

**3. Find the bug.** Adding cost on every step.

<details class="answer">
<summary>Condition</summary>

There is a cost only when the top is larger than `x`. If the top is `x` or less, the new element fits, and nothing changes.

</details>

**4. What changes if....** non-increasing?

<details class="answer">
<summary>Mirror</summary>

Use a heap with the smallest on top, or change the sign of all numbers and run the same program.

</details>

**5. Compute by hand.** Merged length of tables of length 3 and 4.

<details class="answer">
<summary>Sum minus one</summary>

6. Sizes 0 to 2 and 0 to 3 add up to 0 to 5, which are six entries.

</details>

**6. Explain it back.** Why quadratic?

<details class="answer">
<summary>Pairs</summary>

Each pair of vertices is paid for once: at the vertex where their two subtrees are merged. There are about `n²/2` pairs.

</details>

**7. Cost.** n = 10^5 for slope trick?

<details class="answer">
<summary>Log</summary>

Far below a second: `n log n` is about 1.7 million steps.

</details>

### Change one thing

Let each unit of raising cost more than lowering. Predict. Corners get different weights: push the corner several times or store counts.

### Variants and extensions

- **Two heaps.** The corners left and right of the minimum lie in a max-heap and a min-heap ([[DP-10.02]]).
- **Trees.** Each child hands its heap to the parent. A heap that can be merged needs `log n` per join ([[DS-19.05]]).
- **Sets instead of heaps.** Pour the smaller into the larger. Each element moves at most `log n` times ([[TR-06.01]]).
- **Knapsack in a tree.** Number the vertices by DFS. "Skip the whole subtree" is then a jump in the row, and the cost is `n·W`.

### What to practise next

- Trace the heap on paper.
- Merge three children by hand.
- Continue with counting DP.

### Quick recap

- Convex: store corners.
- Prefix minimum pops a corner.
- Merge children by size.
- Bound loops by size.
