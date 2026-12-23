---
id: TR-02.06
title: "DP with subtree sizes"
level: L4
hard: false
prereqs: [TR-02.03, TR-02.04]
cues: ["DP with subtree sizes", "subtree size as part of the state", "sum of distances to all nodes", "sum of distances from every node", "move the root along an edge", "change the answer when the root moves", "n minus two times size", "centroid as the best meeting point", "tree knapsack", "choose k nodes forming a connected subtree", "dp[v][j] with j up to the subtree size", "size-bounded merge", "cut the table at k", "O(n k) tree knapsack", "merge child tables", "connected group of exactly k nodes"]
---

> [!story] The warehouse and the team
> A delivery firm has a warehouse to place in one of `n` towns. Every town gets one delivery a day, and the cost is the number of roads the van drives. The firm wants the warehouse where the total distance to all towns is smallest. Trying every town costs a search each, `O(n^2)` in all. For `n = 200 000` that is `4 * 10^10` steps.
>
> A second firm has a different problem. Every town has a value, which may be negative, and the firm wants a *connected* group of exactly `k` towns, joined by roads inside the group, with the largest total value. The natural first attempt tracks, for every subtree, the best group of *every* size up to the size of the subtree. That is a table of `n` entries per town, and merging two tables of sizes `a` and `b` costs `a * b`. Summed over the tree, that comes to `n^2 / 2` steps again.

Both problems carry a number that grows with the subtree: its **size**. In the first problem the size makes an `O(n)` answer possible, because it tells you what happens to the total when the warehouse moves one road. In the second the size is a cost to control: a table cannot be longer than `k`, and that cap brings the cost down to `O(n k)`.

### The picture: a seesaw on a road

> [!picture] A seesaw with towns on both sides
> Put the warehouse on a seesaw board laid along the road between two neighbouring towns `p` and `v`. Pull the warehouse from `p` to `v`. Every town on the `v` side gets one road nearer. Every town on the other side gets one road further. If more towns are on the `v` side, the total goes down. If fewer, the total goes up. The total changes by `(n - size[v]) - size[v] = n - 2 * size[v]`.
>
> | On the seesaw | In the tree |
> |---|---|
> | the board between `p` and `v` | the road from the parent `p` to the child `v` |
> | the towns on the `v` side | the `size[v]` towns of the subtree of `v` |
> | the towns on the `p` side | the other `n - size[v]` towns |
> | one step along the board | the warehouse moves by one road |
> | each town on the `v` side gets 1 nearer | `size[v]` times `-1` |
> | each town on the other side gets 1 further | `n - size[v]` times `+1` |
> | the board tips toward the heavier side | the best place is where no piece has more than half of the towns |

![The nine towns with the size of each subtree beside it and the total distance to all towns when the warehouse stands there: town 1 has 17, town 2 has 16, town 3 has 20, town 4 has 23, town 5 has 19, town 8 has 25, towns 6 and 7 have 26 and town 9 has 32. Moving from town 1 to town 2 changes the total by 9 minus 2 times 5, which is minus 1.](img/sizes.svg)

### The idea in plain words

**Warehouse: find the total once, then slide.** Compute the total distance from the root directly: it is the sum of all depths. Then move the warehouse down one road at a time. Each move changes the total by `n - 2 * size[v]`, a number you already have after one pass for sizes. Every town gets its total in one more pass. That is the sum of distances for *every* town in `O(n)`, and the smallest of them is the answer.

**Knapsack: tables bounded by** `k`**.** For every town keep a table: entry `j` is the best total of a connected group of exactly `j` towns inside its subtree that contains the town itself. To build the table for a town, start with the town alone and merge in its children one at a time. Never keep entries beyond `j = k`: nothing larger can be used. That cap bounds the total work by `O(n k)`.

**Why the size appears in both.** The size says how many towns are on one side of a road. In the first problem that is the weight of the seesaw. In the second it is the number of entries a table can have.

### A tiny example by hand

Take the line `1-2-3-4`, rooted at 1, `n = 4`.

- The sizes are 4, 3, 2, 1. The depths are 0, 1, 2, 3, so the total from town 1 is 6.
- Move to town 2: `total[2] = 6 + 4 - 2 * 3 = 4`.
- Move to town 3: `total[3] = 4 + 4 - 2 * 2 = 4`.
- Move to town 4: `total[4] = 4 + 4 - 2 * 1 = 6`.

The smallest is 4, at towns 2 and 3. Both have no piece larger than half of 4. Here is the running example, with one row per town.

> [!pause] Before the table: predict
> The warehouse starts at town 1 with total 17. Town 2 has 5 of the 9 towns below it. Will the total go up or down when the warehouse moves from 1 to 2, and by how much?

{{trace: TR-02/sizes.trace.md}}

The step from 1 to 2 is `9 - 2 * 5 = -1`, so the total falls to 16. The step from 2 to 5 is `9 - 2 * 3 = +3`, because only 3 of the towns are below 5, fewer than half. Town 2 is the best place, with 16. The rule at the bottom of the trace says it directly: a child with more than half of all towns below it beats its parent.

The second table in the trace is the knapsack with `k = 3`. Read the row of town 5. Its subtree is `{5, 6, 7}`. Taking just town 5 is worth -2. Taking 5 and one child gives `-2 + 5 = 3` (the child 6). Taking all three gives `-2 + 5 + 3 = 6`. The table of town 3 shows `-1` for two towns: town 3 (value 3) with town 8 (value -4). The best group of three towns in the whole tree is towns 1, 2 and 4, worth `5 - 4 + 6 = 7`.

### The precise version

**Vocabulary.** The **total distance** `total[v]` is the sum of `dist(v, t)` over all towns `t`. A **connected group** is a set of towns in which any two are joined by a route that stays inside the set. Every connected group in a rooted tree has exactly one highest town, the one closest to the root, and the group lies inside the subtree of that town.

**Method A: sums of distances.**
1. Root the tree at town 1 and compute `size[v]` and `depth[v]`.
2. `total[1]` is the sum of all depths.
3. For every other town `v` in an order where parents come first: `total[v] = total[parent[v]] + n - 2 * size[v]`.
4. The answer to "the best place for the warehouse" is the smallest `total`.

{{code: TR-02/snippets.cpp region=reroot-sum}}

**Method B: the knapsack table, bounded by** `k`**.**
1. For every town `v` keep a table `group[v][j]` for `j = 1 .. min(size[v], k)`. Start with `group[v] = [value[v]]` for `j = 1`.
2. For each child `c` of `v`, make a new table `merged`:
   - `merged[a] = group[v][a]` for every `a` (take nothing from this child);
   - `merged[a + b] = max(merged[a + b], group[v][a] + group[c][b])` for every `a` and `b ≥ 1` with `a + b ≤ k` (take a connected group of `b` towns from the child that includes the child itself).
3. The answer is the largest `group[v][k]` over all towns `v`, because the group may have any town as its highest one.

{{code: TR-02/piece.teach.cpp region=solve}}

Rules to remember:

1. **The step is** `n - 2 * size[v]`**, with the size of the child.** The towns on the child's side get nearer; the others get further.
2. **Start from the root total, not from 0.** The step formula only moves a known total.
3. **Use** `long long` **for totals.** A chain of `2 * 10^5` towns has a total near `2 * 10^10`.
4. **A group must contain its highest town.** That is what keeps the group connected as the children are merged in.
5. **Cut every table at** `k`**.** A table beyond `k` entries can never be used, and it costs the whole point of the method.
6. **Look at every town for the answer.** The best group need not contain the root.

### Why it works

**In one breath (warehouse).** When the warehouse crosses one road, every town on the far side gets one nearer and every other town gets one further, and the size tells you how many are on each side.

**Method A in detail.** Let `p` be the parent of `v`. For a town `t` in the subtree of `v`, the route from `p` to `t` goes through `v`, so `dist(p, t) = dist(v, t) + 1`. For any other town `t`, the route from `v` to `t` goes through `p`, so `dist(v, t) = dist(p, t) + 1`. Add over all towns: `total[v] = total[p] - size[v] + (n - size[v])`. That is the step formula.

**Where the best place is.** A town is **balanced** if every piece left by removing it has at most `n / 2` towns. We show that a balanced town has the smallest total. Take a balanced `v` and any other town `u`. Walk from `v` towards `u`, one road at a time. At the first step, the piece in that direction has `s_1 ≤ n / 2` towns, so the total changes by `n - 2 s_1 ≥ 0`. At the next step the piece shrinks to `s_2 ≤ s_1`, and the change is `n - 2 s_2 ≥ 0`, and so on. So the total never goes down along the walk, and `total[u] ≥ total[v]`. A balanced town always exists. Start at the root. While some child has more than `n / 2` towns below it, move into it. When you stop, every child piece has at most `n / 2` towns, and the piece above has `n - size[v] < n / 2`, because you entered `v` only when `size[v]` was above half. (This town is called a *centroid*. A later article uses it for a divide-and-conquer technique.)

**Method B in detail.** *Claim:* `group[v][j]` is the largest total of a connected group of exactly `j` towns that lies inside the subtree of `v` and contains `v`, for `j ≤ k`. A group containing `v` is `v` together with, for each child `c`, either nothing or a connected group inside the subtree of `c` that contains `c` (it must contain `c`, or the pieces would not be joined to `v`). Different children are independent. Merging them one at a time covers every such combination: for the current choice of `a` towns (including `v`) and a new child with `b` towns, the best total is the sum of the two table entries. The *empty* choice for a child is the line `merged[a] = group[v][a]`. By induction from the leaves up, the claim holds for all towns.

**Why the cap is safe.** A group of more than `k` towns is never needed, and a group of at most `k` towns uses at most `k` towns from each child, so cutting at `k` loses nothing.

**Why the cap is fast.** Merging a table with `a` entries and a child's table with `b` entries costs at most `min(a, k) * min(b, k)` steps. The total over the tree is `O(n k)`. Here is why. Call a group of towns *big* if it has at least `k` towns.
- A merge of two groups that are both small (fewer than `k`) costs at most the number of pairs `(x, y)` with `x` in one group and `y` in the other. Each pair of towns is counted at most once overall, and a small merged group has fewer than `2k` towns, so each town is paired with fewer than `2k` partners. That gives at most `n * k` steps.
- A merge of a big group with a small one costs at most `k` times the size of the small one. A town is on the small side of such a merge only once, because after the merge it lies in a big group for ever. That gives at most `n * k` steps.
- A merge of two big groups costs at most `k * k`. Each such merge produces a group with at least `2k` towns, and the big groups are disjoint, so there are fewer than `n / k` of them in all, and fewer than `n / k` merges. That gives at most `(n / k) * k^2 = n k` steps.

So the total is at most `3 n k`. The next table counts the steps of the merge on trees with 4 000 towns and five different shapes, for `k = 10, 100, 1000`.

{{code: TR-02/knap.run.md}}

The number of steps is *exactly the same* for all five shapes. I also tried 1 200 random trees of 25 to 40 towns (`learn/work/TR-02/demos/variations-06.py`), and in each combination of `n` and `k` there was only one value. In all of them it equals the sum of `min(j, k - 1)` for `j` from 1 to `n - 1`. This is an observation checked by running code, not something proved here. The column on the right shows what the merge would cost without the cut: `n(n - 1) / 2` steps, more than 200 times the work for `k = 10`.

**Check on the tiny example.** On the line `1-2-3-4` the total from town 1 is 6, and the step to town 2 is `4 - 2 * 3 = -2`, so `total[2] = 4`. A direct count from town 2: distances 1, 0, 1, 2, which add to 4. ✓.

### What it costs

Method A takes `O(n)` time and memory: one pass for the order, sizes and depths, one for the totals. Totals can reach about `n^2 / 2`, so use `long long`. Method B takes `O(n k)` time. Memory is `O(n k)` if every table stays, and the program above frees the table of a child as soon as it is merged, which brings the peak down for many shapes. For `n = k = 2 * 10^5` the method is not useful (`O(n^2)`), and a different idea is needed.

Compare Method A with the first attempt: `6 * 10^5` steps against `4 * 10^10`.

### Example problem E1: the best depot

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. A depot will be built in one town. Print the smallest possible sum, over all towns, of the number of roads from the depot to the town.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: for the nine towns of the running example the answer is 16. For a line of four towns it is 4.

**First attempt.** Search from every town and add up the distances. That is `O(n^2)`.

**Plan.**
1. Root the tree at town 1 and compute `size[v]` and `depth[v]`.
2. `total[1]` is the sum of the depths.
3. For every other town in parents-first order, `total[v] = total[parent[v]] + n - 2 * size[v]`.
4. Print the smallest total.

{{code: TR-02/depot.teach.cpp region=solve}}

The program was compared with a brute force that searches from every town. The random inputs have 1 to 9 towns, three shapes and shuffled labels. The hand-made inputs include one town (0), two joined towns (1), a line of three towns in two labellings (2), a star with three leaves (3), a line of five (6), the nine towns of the running example (16), a line of six (9), and a seven-town tree with a hub of three leaves and a tail (9).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/depot.contest.cpp region=snippet}}

### Example problem E2: the best connected group

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. Town `i` has a value `a_i`, which may be negative. Choose exactly `k` towns that form a connected group, meaning any two of them are joined by a route that uses only chosen towns. Print the largest possible total value.
>
> Limits: `1 ≤ k ≤ n ≤ 2000`, `-10^9 ≤ a_i ≤ 10^9`.
>
> Example: for the nine towns with values 5, -4, 3, 6, -2, 5, 3, -4, 6 and `k = 3` the answer is 7 (towns 1, 2 and 4). With `k = 9` it is 18, the sum of all values.

**Plan.**
1. Root the tree at town 1 and build the parents-first list.
2. For every town, from the bottom up, build the table by merging its children, cutting at `k`.
3. After building the table of `v`, update the answer with `group[v][k]` when it exists.

{{code: TR-02/piece.teach.cpp region=solve}}

The program was compared with a brute force that tries every set of `k` towns and keeps the connected ones. The random inputs have 1 to 10 towns, values from -9 to 9, a random `k`, three shapes and shuffled labels. The hand-made inputs include one town worth -5 (-5), two towns worth -3 and -4 with `k = 1` (-3) and `k = 2` (-7), a line of three worth 5, -9, 5 with `k = 2` (-4) and `k = 3` (1), a star of four towns with `k = 2` (3), the running example with `k = 4` (10) and `k = 9` (18), and a line of five worth `-10^9` each with `k = 3` (`-3 * 10^9`).

**Cost.** `O(n k)`.

**Contest version.**

{{code: TR-02/piece.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the seesaw stops helping
> The seesaw explains the warehouse. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the warehouse moves one road at a time | the formula is for a *single* road; to jump further, add the steps along the route |
> | the heavier side wins | only for the *sum* of distances; for the farthest town (the last two sections) the best place is the centre, which can be a different town |
> | every road has the same length | with lengths `w`, each step is `w * (n - 2 * size[v])` |
> | there is one best place | with an even `n` two neighbouring towns may tie |
> | the table of a town is a price list | tables must be cut at `k`, or the price lists grow with the subtree and the merge becomes quadratic |

### Mistakes and misconceptions

> [!watch] Using the wrong step
> With `total[v] = total[p] + n - size[v]` the total of town 2 on the running example comes out as 21, but it is 16. The towns on the child's side get *nearer*, so they subtract: the step is `n - 2 * size[v]`.

> [!watch] Starting the totals at zero
> The step formula moves a known total. If `total[1]` is left at 0, every value is off by the same amount, which can hide the error on a sample where only the order matters. Compute the root total as the sum of depths.

> [!watch] Overflow
> On a chain of `2 * 10^5` towns the total from one end is about `2 * 10^10`. A 32-bit `int` overflows at about `2.1 * 10^9`. Use `long long`.

> [!watch] Letting the tables grow with the subtree
> Without the cut at `k` the merge on a chain of 4 000 towns costs 7 998 000 steps, against 35 955 steps with `k = 10`. For `n = 2 * 10^5` the same mistake costs `2 * 10^10`.

> [!watch] Forgetting to take nothing from a child
> If you build `merged` only from the pairs `(a, b)`, the groups that skip a child are lost. On two towns worth -3 and -4 with `k = 1`, the answer must be -3 (the first town alone), but the table of town 1 loses its entry and the program prints -4.

> [!watch] Letting a group skip its highest town
> If the tables allow a group that does not contain `v`, groups from different children can be added together without `v` joining them, and the group is no longer connected. On the line of three towns worth 5, -9, 5 with `k = 2`, such a program prints 10 (the two ends), but the best connected pair has total -4.

> [!watch] Reading only the root's table
> The best group may sit entirely inside a subtree. On the line of three towns worth -9, 5, 5 with `k = 2`, the best group is towns 2 and 3, worth 10. The root's table gives -4. Take the largest `group[v][k]` over all towns.

### Check yourself

**1. Predict.** On the line `1-2-3-4` rooted at 1, write `total[v]` for every town.

<details class="answer">
<summary>Start from the sum of depths</summary>

`total[1] = 0 + 1 + 2 + 3 = 6`. The sizes are 4, 3, 2, 1. So `total[2] = 6 + 4 - 6 = 4`, `total[3] = 4 + 4 - 4 = 4`, `total[4] = 4 + 4 - 2 = 6`. The smallest total is 4, at towns 2 and 3.

</details>

**2. True or false.** If a child `v` has more than half of all the towns in its subtree, the warehouse is better at `v` than at its parent.

<details class="answer">
<summary>Look at the sign of the step</summary>

True. The step is `n - 2 * size[v]`, which is negative exactly when `size[v] > n / 2`. The total goes down when you move into `v`.

</details>

**3. Find the bug.** A program uses `total[v] = total[p] + n - size[v]`. What does it print for the line `1-2-3-4`, and what is the right answer?

<details class="answer">
<summary>Work out total[2] with the wrong step</summary>

`total[1] = 6`. `total[2] = 6 + 4 - 3 = 7`, `total[3] = 7 + 4 - 2 = 9`, `total[4] = 9 + 4 - 1 = 12`. The smallest is 6, but the right answer is 4. The program never lets the total fall, because it forgets that the child's side gets nearer.

</details>

**4. What changes if...** every road has length `w`?

<details class="answer">
<summary>How much nearer does each town get?</summary>

Each town on the child's side gets nearer by `w`, and every other town gets further by `w`. The step is `w * (n - 2 * size[v])`, and the root total is the sum of weighted depths. Use `long long`; with weights up to `10^9` the totals can be about `10^9 * n^2`, which can overflow even 64 bits for large `n`, so check the limits.

</details>

**5. Compute by hand.** Fill the knapsack tables for the line `1-2-3` with values 5, -9, 5 and `k = 2`, and find the answer.

<details class="answer">
<summary>Start with town 3, then merge it into town 2</summary>

Town 3: `[-, 5]` (one town). Town 2: start `[-, -9]`, merge child 3: entry 1 stays -9, entry 2 is `-9 + 5 = -4`, so `[-, -9, -4]`. Town 1: start `[-, 5]`, merge child 2: entry 1 stays 5, entry 2 is `5 + (-9) = -4`, and entry 3 is cut. So `[-, 5, -4]`. The largest `group[v][2]` over all towns is -4.

</details>

**6. Explain it back.** In three sentences, say why the tables must be cut at `k`, and what the cut buys.

<details class="answer">
<summary>Count the work of one merge</summary>

A table longer than `k` can never be used in an answer of size `k`, so its extra entries only cost time. Merging two tables of sizes `a` and `b` costs `a * b` steps, so with the cut a merge costs at most `k * k`, and a counting argument shows the total over the tree is at most `3 n k` instead of `n^2 / 2`.

</details>

### Change one thing

Run the knapsack on the running example for `k = 3`, `k = 4` and `k = 5`. Predict first: does the best group for `k = 4` contain the best group for `k = 3`?

It does not always have to, and here it does not for `k = 5`. The best group for `k = 3` is towns 1, 2, 4 (total 7). For `k = 4` it is towns 1, 2, 3, 4 (total 10), which adds town 3 to the old group. For `k = 5` it is towns 1, 2, 4, 5, 6 (total 10), which drops town 3 and adds towns 5 and 6, so it is a different shape. Output of the check, from `learn/work/TR-02/demos/variations-06.py`:

```text
k 3 (7, (1, 2, 4))
k 4 (10, (1, 2, 3, 4))
k 5 (10, (1, 2, 4, 5, 6))
```

A greedy rule that grows the best group by one town at a time can therefore go wrong. The table, which keeps the best group of every size, cannot.

### Variants and extensions

- **Weighted roads.** Multiply the step by the road length, as in check 4.
- **Distances to a subset.** Count only the marked towns: replace `size[v]` by the number of marked towns in the subtree, and `n` by the number of marked towns.
- **Sum of distances for every town.** Method A already gives it. Printing all totals is a different question from printing the smallest.
- **Several facts per town.** DP over a subtree with a *count* as part of the state, such as "exactly `j` towns chosen", is the tree knapsack. The state is `(town, j)`.
- **The farthest town and the sum of distances together.** The farthest town needs the centre. The sum needs the balanced town. They are usually different towns.
- **Faster merges.** When `k` is as large as `n`, techniques that merge the shorter table into the longer one are used (small to large, in a later article).
- **Rerooting in general.** Moving the root along a road and updating a value is the heart of the technique called rerooting. The seesaw step is its simplest case.

### What to practise next

- Draw a tree of ten towns, compute the totals by the step formula, and check three of them by counting distances directly.
- Change the knapsack so that it counts the number of connected groups of exactly `k` towns. Which line changes?
- Move on to the next article in the Trees track, which starts from binary lifting and ancestors.

### Quick recap

- The total distance from a town changes by `n - 2 * size[v]` when the warehouse moves from a parent to a child.
- Compute the total at the root as the sum of depths, then slide down in one pass. All totals take `O(n)`.
- The best place has no piece larger than half of the towns; this is a centroid.
- The tree knapsack keeps, for each town, the best connected group of `j` towns that contains the town, for `j` up to `k`.
- Merge children one at a time, allow "take nothing from this child", and cut every table at `k`. The cost is `O(n k)`.
- The best group may lie anywhere, so the answer is the largest `group[v][k]` over all towns.
