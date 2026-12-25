---
id: TR-03.04
title: "Distance between nodes"
level: L5
hard: false
prereqs: [TR-03.03]
cues: ["distance between two nodes in a tree", "path length in a tree", "dist = d(a) + d(b) - 2 d(lca)", "weighted tree distance", "is a node on the path", "meeting point of three nodes"]
---

> [!story] The delivery between villages
> Villages are joined by roads with no loops, so there is exactly one route between any two. A courier asks, thousands of times a day, how long the route between two villages is. Searching the map each time costs as much as the whole map.
>
> If each village knows its distance from the capital, one subtraction and one lookup of the meeting point answer every question.

In a tree there is one simple path between `a` and `b`. It climbs from `a` to their lowest common ancestor `c` and descends to `b`. With `d(x)` the distance from the root, the path length is `d(a) + d(b) - 2 d(c)`.

### The picture: two roads from the capital

> [!picture] Shared road, counted twice
> Drive from the capital to each village. The first part of both drives is the same road. Adding the two distances counts that shared road twice, so subtract it twice.
>
> | On the road map | In the tree |
> |---|---|
> | the capital | the root |
> | distance from the capital | `d(x)` |
> | the fork where the drives part | `c = lca(a, b)` |
> | shared road, counted twice | `2 d(c)` |
> | the route between villages | `d(a) + d(b) - 2 d(c)` |

![The path from node 8 to node 4 goes up to the root and down again; edge weights are written beside the edges.](img/dist.svg)

### The idea in plain words

**Measure everything from the root once.** Depth counts edges; weighted depth adds the edge lengths. Both come from one walk of the tree. A query then needs the LCA and three lookups.

### A tiny example by hand

> [!pause] Before the table: predict
> What is the weighted distance between 8 and 5? Compute it from the table's last column.

{{trace: TR-03/dist.trace.md}}

The LCA of 8 and 5 is the root, so nothing is subtracted: `15 + 11 = 26`. For `8` and `7` the LCA is 7, and `15 + 9 - 2 x 9 = 6`, the weight of that one edge.

### The precise version

1. From the root, set `depth[child] = depth[parent] + 1` and `dist[child] = dist[parent] + w`.
2. For a query, `c = lca(a, b)`.
3. Edges on the path: `depth[a] + depth[b] - 2 depth[c]`.
4. Length of the path: `dist[a] + dist[b] - 2 dist[c]`.

{{code: TR-03/dist.teach.cpp region=solve}}

Rules to remember:

1. **Two different arrays.** `depth` drives the jumps; `dist` is for lengths.
2. **Use** `long long` **for** `dist`**.** A chain of `2 * 10^5` edges of weight `10^9` reaches `2 * 10^14`.
3. **Negative weights are fine here,** since the path is unique.
4. **Vertex values differ from edge weights:** see below.

### Why it works

**In one breath.** The root paths to `a` and `b` share exactly the root path to their LCA.

**Proof.** The path from the root to `a` passes through `c`, and so does the path to `b`. Below `c` they diverge for good, by the meaning of *lowest*. So `dist[a] = dist[c] + L1` and `dist[b] = dist[c] + L2`, where `L1` and `L2` are the two halves of the path between them. Adding and rearranging gives `L1 + L2`.

**Check on the tiny example.** `a = 8, b = 4, c = 1`: `15 + 6 - 0 = 21`, the sum of the edges `6, 5, 3, 1, 4, 2`. ✓

### What it costs

Preprocessing `O(n log n)`, each query `O(log n)`, or `O(1)` with the method of [[TR-03.07]].

### Example problem E1: the courier

> **Problem.** Weighted tree rooted at 1. For each query print the number of roads and the total length between `a` and `b`.
>
> Limits: `1 ≤ n, q ≤ 10^5`, weights up to `10^9`.
>
> Example: roads `1-2 (5)`, `2-3 (7)`, `3-4 (2)`, query `1 4` gives `3 14`.

**Plan.** One walk, then one LCA per query.

**Testing.** The program was compared with a brute force that walks both nodes to the LCA and adds the edges.

**Contest version.** The query is the whole snippet.

{{code: TR-03/dist.contest.cpp region=snippet}}

### Vertex values instead of edge weights

If the values sit on the nodes, and `s[x]` is the sum from the root down to `x` inclusive, the path sum is

`s[a] + s[b] - s[c] - s[parent(c)]`.

The node `c` belongs to the path once, so subtract it once through `s[c]`, and its ancestors, counted twice, through `s[parent(c)]`. For the root `s[parent] = 0`.

In the tiny tree with node values equal to the labels, the path 4 to 5 has nodes `4, 2, 5`, sum `11`. With `s[4] = 7`, `s[5] = 8`, `s[2] = 3`, `s[1] = 1`: `7 + 8 - 3 - 1 = 11`. ✓

The same pattern works for any invertible operation, such as XOR: `x[a] ^ x[b]` gives the XOR of edge weights on the path, with no LCA at all, because the shared part cancels itself.

### Questions built from distances

**Is** `x` **on the path from** `a` **to** `b`**?** Exactly when `dist(a, x) + dist(x, b) = dist(a, b)`, with edge counts.

**Where do three nodes meet?** The node minimising the total distance to `a, b, c` is the deepest of `lca(a, b)`, `lca(b, c)`, `lca(a, c)`.

**How far is** `x` **from the path** `a-b`**?** `(dist(a, x) + dist(b, x) - dist(a, b)) / 2`.

**The diameter** of a set of nodes: the farthest node from any node of the set is one end of a longest path, so two passes of distance queries find it.

With nodes 4, 5 and 8 in the tiny tree: the pairwise LCAs are `2, 1, 1`, so the meeting node is `2`. Distances from 2 are `1, 1, 4`, total `6`.

### Worked example: three friends meet

Three friends live at 4, 5 and 8. Which place makes their total way shortest, and how long is it?

Count edges. `dist(4, 5) = 2`, `dist(4, 8) = 6`, `dist(5, 8) = 6`. The three paths together cover each edge of the connecting tree exactly twice. So the total is `(2 + 6 + 6) / 2 = 7`.

The meeting place is where the three paths cross. Among the three LCAs `LCA(4,5) = 2`, `LCA(4,8) = 1`, `LCA(5,8) = 1`, two are always equal, and the odd one out is the crossing: node 2. Check: `1 + 1 + 5 = 7`. ✓

For four or more nodes, visit them in the order of the DFS and add up the distances round the circle: half of it is the size of the connecting tree.

### Worked example: a tree with one extra road

A new road joins nodes 5 and 8, length 1. Now the graph has a cycle, and the formula alone is no longer enough. But a shortest way uses the new road either not at all or once, in one of two directions. So take the smallest of

- `dist(a, b)`,
- `dist(a, 5) + 1 + dist(8, b)`,
- `dist(a, 8) + 1 + dist(5, b)`.

From 4 to 7: directly `2 + 3 = 5`. Over the new road: `dist(4, 5) + 1 + dist(8, 7) = 2 + 1 + 1 = 4`. So 4 is the answer.

With `k` extra roads, first compute the distances between their `2k` ends, once with Floyd–Warshall. Then each question tries all pairs of ends: `4k²` steps. For `k` up to about 10 that is quick.

### Worked example: the average distance

The sum of all distances does not need a single LCA. Each edge with `s` nodes below lies on `s · (n - s)` paths. The tiny tree has subtree sizes `3, 4, 1, 1, 3, 2, 1` below its seven edges, so `15 + 16 + 7 + 7 + 15 + 12 + 7 = 79`. Divided by 28 pairs that is about 2.8.

### Where the picture breaks

> [!picture] Where the two drives stop helping
> Subtraction needs a single route and an operation that can be undone.
>
> | The picture says | What to remember |
> |---|---|
> | one route between villages | with cycles, use shortest paths |
> | subtract the shared road | for maximum or minimum, nothing can be subtracted; use jump tables |
> | roads never change | with updates to weights, use an Euler tour with a Fenwick tree |
> | distances from one capital | any root works, the formula is the same |

### Mistakes and misconceptions

> [!watch] Subtracting the fork only once
> From 8 to 7 there is one road of length 6. With `15 + 9 - 9` you get 15. Both root distances contain the way from the root down to the fork, and none of it lies on the path. Subtract it **twice**.

> [!watch] Weighted distances in `int`
> A chain of 200,000 roads of length 10^9 reaches 2·10^14. The first small tests pass, and the large ones print negative kilometres. Use `long long` for the distances and also for the sum of the two.

> [!watch] Using the edge formula for values on nodes
> For the path 4, 2, 5 with node values 10, 20, 30 the sum should be 60. The edge formula removes everything down to node 2 twice, node 2 included, and gives 40. Subtract `s[c]` once and `s[parent of c]` once.

> [!watch] Using subtraction for max
> The edge 4–2 has weight 2, and the edge 2–1 above it has weight 4. The largest edge from the root is 4 for both nodes. `4 − 4 = 0`, but the largest edge between them is 2. A sum can be taken apart, a maximum forgets the smaller parts. Store the maximum of each jump ([[TR-03.05]]).

> [!watch] Giving weighted distances to the LCA
> The jumps are 1, 2, 4 … **edges** long. If you level the nodes by kilometres, 8 and 5 differ by 4 and node 8 jumps past the right place. Depth in edges finds the fork; distances come in only afterwards.

> [!watch] Path test with weighted distances and zero weights
> Node x hangs on a by an edge of length 0, and a and b are 5 apart. Then `d(a,x) + d(x,b) = 0 + 5` equals `d(a,b)`, and x seems to lie on the path, although it hangs beside it. Do this test with the number of **edges**: `1 + 2` is not 1.

> [!watch] Mixing up edges and nodes on the path
> From 4 to 5 the path is 4, 2, 5: two edges, but three nodes. "How many towns do you pass, both ends included?" is the distance plus 1. Check with `a = b`: distance 0, one node.

### Check yourself

**1. Predict.** Edge distance between 4 and 5?

<details class="answer">
<summary>Through their parent</summary>

`2`: one edge up to node 2 and one down.

</details>

**2. True or false.** The formula depends on which node is the root.

<details class="answer">
<summary>Same path</summary>

The value does not depend on it, since the path is the same. The three single terms do change.

</details>

**3. Find the bug.** Vertex sums use `s[a] + s[b] - 2 s[c]`.

<details class="answer">
<summary>Is c on the path?</summary>

It removes node `c` twice, although `c` lies on the path. Use `s[a] + s[b] - s[c] - s[parent(c)]`.

</details>

**4. What changes if...** you want XOR of edge weights on the path?

<details class="answer">
<summary>Self-cancelling</summary>

`x[a] ^ x[b]`. The common part appears twice, and XOR cancels it by itself. You do not even need the LCA.

</details>

**5. Compute by hand.** Weighted distance between 6 and 7.

<details class="answer">
<summary>One edge</summary>

`9 - 4 = 5`.

</details>

**6. Explain it back.** Why is the shared part exactly `d(c)`?

<details class="answer">
<summary>Lowest</summary>

From the root to `c`, both paths are the same. Below `c` they go into different branches and never meet again.

</details>

### Worked example: counting how often each edge is used

A courier makes many trips, and you want the total load on each road. Walking every trip is too slow. Mark `+1` at `a`, `+1` at `b` and `-2` at `lca(a, b)`. Then sum marks up each subtree. The sum at node `v` is the number of trips that use the edge from `v` to its parent.

Take trips `4-5` and `8-4` in the tiny tree. For the first, mark 4 and 5 with `+1` and node 2 with `-2`. For the second, mark 8 and 4 with `+1` and node 1 with `-2`. Summing upward: node 4 holds `2`, so edge `4-2` is used twice. Node 5 holds `1`. Node 2 holds `2 + 1 - 2 = 1`, so edge `2-1` is used once, by the second trip.

This technique is often called differences on a tree. It is the tree form of adding to a range and then taking prefix sums.

### Worked example: distance to a set

To answer "how far is `x` from the nearest of a few special nodes", compute `dist(x, s)` for each special node `s` and take the smallest. That costs one LCA per special node, fine when the set is small. When the set is large, one multi-source breadth-first search from all special nodes is better, and no LCA is needed.

### The weighted diameter check

A handy test of your distance code: the longest distance over all pairs must equal the diameter found by two walks. In the tiny tree with weights, start from node 1: the farthest node is 8 at distance `15`. From 8 the farthest node is 5, at `26`. So the diameter is `26`, the path `8-7-6-3-1-2-5`.

### Change one thing

Edge weights change during the queries. Predict what breaks. Distances from the root change for a whole subtree, so keep them in a range-update structure over the Euler tour order. The LCA table does not change, because the shape is the same.

### Variants and extensions

- **XOR.** Let `X(v)` be the XOR from the root. Then the path `a–b` has `X(a) ⊕ X(b)`, because the common part cancels.
- **Updates** with a Fenwick tree on the tour.
- **Centre and diameter.** The diameter of a joined tree has its ends among the four old ends. Distances decide which ([[TR-09.06]]).
- **Sum of distances** over many pairs by counting edge use.

### What to practise next

- Compute three path lengths by hand and check with a walk.
- Code the vertex-value variant.
- Continue with minimum and maximum on a path.

### Quick recap

- `dist(a,b) = d(a) + d(b) - 2 d(lca)`.
- Vertex sums: `s[a] + s[b] - s[c] - s[par c]`.
- Only invertible operations subtract.
- Use 64-bit totals.
