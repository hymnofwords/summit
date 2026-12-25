---
id: TR-03.05
title: "Min or max on a path"
level: L5
hard: false
prereqs: [TR-03.03]
cues: ["maximum edge on a path", "minimum on a tree path", "bottleneck between two nodes", "heaviest edge", "second best spanning tree", "max on path queries without updates"]
---

> [!story] The weak bridge
> A network of roads forms a tree, and each road has a height limit's opposite: a weight it must bear. A haulage firm asks, for many pairs of towns, what is the **heaviest-rated** road on the one route between them. Walking the route each time is too slow.
>
> A jump of 8 roads can remember, when it is built, the largest rating inside it. A route then needs only a handful of remembered numbers.

Sums can be undone with subtraction, so root distances answered sum queries. A maximum cannot be undone. But the jump table can carry it, because the maximum of a long jump is the larger of the maxima of its halves.

### The picture: milestones with a record

> [!picture] A record plaque on every express road
> Each express lift has a plaque listing the heaviest road it passes. A long ride's plaque is the heavier of the two plaques of its halves.
>
> | On the road | In the table |
> |---|---|
> | a single road up | `mx[v][0]` = weight of edge to parent |
> | a long stretch of `2^j` roads | `mx[v][j]` |
> | the plaque of two halves | `max(mx[v][j-1], mx[up[v][j-1]][j-1])` |
> | your route | a few stretches from each end up to the fork |
> | the answer | the largest plaque read |

![On the path from 8 to 5, the edge between 2 and 5 of weight 7 is the heaviest.](img/pathmax.svg)

### The idea in plain words

**Build a second table beside the first.** While computing `up[v][j]`, also compute the largest weight on that jump. For a query, climb both nodes to their LCA and take the maximum over every jump used. The two climbs cover the path exactly.

### A tiny example by hand

The weights sit on edges toward the root: node 2 carries 4, node 3 carries 1, node 4 carries 2, node 5 carries 7, node 6 carries 3, node 7 carries 5, node 8 carries 6.

> [!pause] Before the table: predict
> What is the 2-step plaque of node 8? Of node 4?

{{trace: TR-03/pathmax.trace.md}}

Node 8 climbs four steps to the root with best `6`. Node 5 climbs two steps with best `7`. The path's heaviest edge is `7`.

### The precise version

**Build.** In order from the root:
- `mx[v][0]` = weight of the edge `(v, parent)`, or `0` for the root.
- `mx[v][j] = max(mx[v][j-1], mx[up[v][j-1]][j-1])`.

**Query.** `c = lca(a, b)`. For each of `a` and `b`, climb `depth[v] - depth[c]` edges by bits, taking the maximum of the plaques used. The result is the maximum over both.

{{code: TR-03/pathmax.teach.cpp region=solve}}

Rules to remember:

1. **Edge weights belong to the child end.** The root has no edge.
2. **The neutral value** must be harmless: `0` for maximum of non-negative weights, `-infinity` in general, `+infinity` for minimum.
3. `a == b` **gives an empty path.** Decide what the statement wants; here `0`.
4. **Combine with the same operation** used to build.

### Why it works

**In one breath.** The jumps used in the climb are disjoint and together cover exactly the edges from the node to the LCA.

**Proof.** The path from `a` to `c` has `k = depth[a] - depth[c]` edges. Writing `k` in binary, the jumps used are consecutive stretches of lengths `2^j`, so they partition those edges. Each plaque is the maximum over its stretch, by induction on `j`. The maximum over a partition is the maximum of the parts. The two sides give the whole path `a` to `b`.

**Check on the tiny example.** `a = 8`: `k = 4`, one jump with plaque `6`. `b = 5`: `k = 2`, plaque `7`. Maximum `7`. ✓

### What it costs

Build `O(n log n)` time and memory, twice the plain table. Query `O(log n)`.

**Overlapping stretches are allowed.** For maximum and minimum, covering an edge twice does no harm. That permits an `O(1)` query after an Euler tour and a sparse table, or two overlapping jumps of equal size. For sums, overlap would double count.

### Example problem E1: the weak bridge

> **Problem.** For each query, print the largest edge weight on the path between `a` and `b`, or `0` if `a = b`.
>
> Limits: `1 ≤ n, q ≤ 10^5`, weights up to `10^9`.
>
> Example: roads `1-2 (5)`, `2-3 (7)`, `3-4 (2)`: query `1 4` gives `7`, `4 2` gives `7`, `3 3` gives `0`.

**Plan.** Build the two tables, then climb.

**Testing.** The program was compared with a walk along the path on random trees, including chains and queries where one node is an ancestor of the other.

**Contest version,** folding the maximum into the LCA loop:

{{code: TR-03/pathmax.contest.cpp region=snippet}}

**The last step.** When `a` and `b` differ after the loop, one edge remains on each side, from `a` and from `b` to their common parent. Forgetting those two edges is the most common bug.

### Minimum, sum, gcd and more

Replace `max` by any associative operation: minimum, gcd, bitwise OR, or a pair such as (largest, second largest). For an operation where order matters, such as matrix products or composing functions, keep two tables, one for each direction, and combine the climb from `b` in reverse order.

**Second-largest distinct value.** Store a pair `(first, second)` and merge two pairs by taking the two largest distinct values among the four. This is the key step in finding the second-best spanning tree: for each edge not in the tree, the best swap removes the largest tree edge on its path that is strictly smaller than the new edge's weight.

### A use: cheapest swap in a spanning tree

Given a minimum spanning tree and one extra edge `(u, v, w)`, forcing that edge into a tree costs `w - (largest edge on the tree path u to v)` more than the minimum. With the tables, each of the other edges costs `O(log n)`.

In the tiny tree, an extra edge `8 - 5` of weight 9 would cost `9 - 7 = 2` extra, by removing the edge of weight 7.

### Worked example: the two heaviest edges

For "second best" questions you need the largest value on a path **and** the largest one strictly below it. Store a pair in every cell. Two pairs are merged like this: take the four numbers, drop repeats, keep the two largest.

Path from 8 to 5 in the tiny tree. Side of 8: the edges carry 6, 5, 3, 1.

- `mx[8][1]` joins 6 and 5: pair `(6, 5)`.
- `mx[6][1]` joins 3 and 1: pair `(3, 1)`.
- The jump of 4 steps from 8 joins both: `(6, 5)`.

Side of 5: the edges carry 7 and 4: pair `(7, 4)`. Together from `6, 5, 7, 4`: `(7, 6)`. ✓

Why **strictly** below? For the second-best spanning tree you add an edge of weight 7 to a path whose largest edge is also 7. Exchanging these two changes nothing, so you need the next smaller one, 6.

### Worked example: a weight limit

"Can a lorry of weight `w` drive from `a` to `b`?" In a graph with many roads the best route is the one whose weakest bridge is strongest. That route always lies in the **maximum** spanning tree. So build this tree once, and ask for the minimum on the tree path.

Why? Suppose some route outside the tree had a stronger weakest bridge. Remove the weakest edge from the tree path. The tree falls into two parts, and the other route must cross between them, with an edge stronger than the removed one. Then the tree would not have been maximal.

So a question about a **graph** has become a question about a tree path, and that is what lifting answers.

### Where the picture breaks

> [!picture] Where the plaques stop helping
> Plaques are engraved once.
>
> | The picture says | What to remember |
> |---|---|
> | weights never change | with updates, use heavy-light decomposition with a segment tree, [[TR-07]] |
> | only extremes | other operations must be associative |
> | plaques combine in any order | matrices and functions need the direction kept |
> | one value per stretch | counting values below a threshold needs a merge-sort tree or offline sorting |

### Mistakes and misconceptions

> [!watch] Forgetting the final two edges
> After the lifting loop, the edges from `a` and `b` to the LCA have not been counted.

> [!watch] Storing the edge weight at the parent
> Node 2 has the children 4 and 5, with edges of weight 2 and 7. One slot at node 2 keeps only the last one written, so the path 1-2-4 may report 7. Each node except the root has exactly one edge upwards. Store the weight at the **child**.

> [!watch] Starting a minimum at 0
> All weights are positive, so `min(0, w)` is 0 for every query. The start value must never win: a very large number for the minimum, a very small one for the maximum. The same goes for the slots of jumps that leave the tree.

> [!watch] Ignoring the jumps that level the nodes
> From 8 to 6, node 8 is lifted by two edges, 6 and 5, and then the two nodes meet. If you start collecting only afterwards, the result is empty. Every jump covers edges, so update `best` at each one.

> [!watch] Using up[v][j] before updating best
> You climb one step from node 8. Its edge has weight 6. If you move first, `v` is node 7, and you read its plaque: 5. The edge with 6 is lost, and one edge above the goal is counted. Read the plaque at the old `v`, then move.

> [!watch] Assuming that weights are never negative
> On a path with the weights -5 and -3 the maximum is -3. With the start value 0 you print 0, a weight that does not exist. Start with the smallest possible number, or with the weight of the first edge.

> [!watch] Changing a weight and keeping the table
> If edge 3-6 gets a new weight, all jumps that cross it are out of date: up to `n log n` slots. The table is for trees that do not change. With updates between the queries, use heavy-light decomposition and a segment tree.

### Check yourself

**1. Predict.** Largest edge from 4 to 3?

<details class="answer">
<summary>Edges 2, 4, 1</summary>

`4`. The path is 4, 2, 1, 3 with the weights 2, 4 and 1.

</details>

**2. True or false.** For maximum, the two halves of a jump may overlap.

<details class="answer">
<summary>Idempotent</summary>

True. The largest of a set does not change if some elements are counted twice. For sums it would.

</details>

**3. Find the bug.** `best = max(best, mx[v][j]); ` after `v = up[v][j]`.

<details class="answer">
<summary>Which stretch?</summary>

After the move, `mx[v][j]` belongs to the stretch **above** the new node. Read the maximum first, then jump.

</details>

**4. What changes if...** you want the minimum?

<details class="answer">
<summary>Operation and neutral</summary>

Use `min` in both places, and a very large number as the start value and for missing jumps.

</details>

**5. Compute by hand.** Heaviest edge on 8 to 6.

<details class="answer">
<summary>Edges 6 and 5</summary>

`6`: the two edges have the weights 6 and 5.

</details>

**6. Explain it back.** Why can sums use root distances while maxima cannot?

<details class="answer">
<summary>Inverse</summary>

Addition has subtraction to remove the shared part; maximum has no inverse.

</details>

### Worked example: the second-best spanning tree

A graph's minimum spanning tree has weight `M`. The second-best spanning tree differs from it by one swap: add a non-tree edge `(u, v, w)` and remove one edge on the tree path from `u` to `v`. The new weight is `M + w - removed`. To keep it smallest, remove the heaviest path edge.

If the second-best tree must be strictly heavier than `M`, the removed edge must be strictly lighter than `w`. When the heaviest edge equals `w`, the swap gives `M` again. Then you need the heaviest edge **smaller than** `w` on the path, which is why each jump stores two values: the largest, and the largest value below it.

Merging two such pairs: collect the four numbers, take the largest as `first`, then take the largest that is smaller than `first` as `second`. For `(7, 4)` and `(6, 2)` the result is `(7, 6)`. For `(7, 4)` and `(7, 2)` it is `(7, 4)`, not `(7, 7)`.

### Worked example: order matters

Suppose each edge applies the function `x -> a x + b`, and you want the effect of travelling from `u` to `v`. Composing functions is associative but not commutative. Keep `upward[v][j]`, the composition when walking up the stretch, and `downward[v][j]`, the composition when walking down it. The answer is the upward composition from `u` to the LCA, followed by the downward composition from the LCA to `v`. The downward pieces from the `v` side are collected bottom to top, so apply them in reverse order.

### Memory

Two tables of `18 x 2 * 10^5` integers are about 29 MB. A third table for the second-largest value adds 14 MB. Storing the plaques in the same struct as the ancestor keeps each lookup to one cache line.

### Change one thing

The weights sit on nodes instead of edges. Predict the change. Let `mx[v][0]` be the value of `v`, climb as before, and include the value of the LCA once at the end.

### Variants and extensions

- **Bottleneck spanning tree** queries on a general graph, using the MST first.
- **Kruskal reconstruction tree** turns such queries into an LCA.
- **If edge weights change.** The jump tables would have to be rebuilt. Use heavy chains with a segment tree ([[TR-07.04]]).
- **Offline union-find** sorted by weight answers "is the maximum below x".

### What to practise next

- Fill the plaques for a chain of five weighted edges.
- Add the minimum beside the maximum.
- Continue with functional graphs.

### Quick recap

- A second table holds the aggregate of each jump.
- Climb both ends to the LCA and combine.
- Do not forget the last two edges.
- Neutral value must be harmless.
