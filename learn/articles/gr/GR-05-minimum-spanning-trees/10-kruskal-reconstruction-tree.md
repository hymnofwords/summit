---
id: GR-05.10
title: "Kruskal reconstruction tree"
level: L5
hard: false
prereqs: [GR-05.07, GR-05.09]
cues: ["Kruskal reconstruction tree", "reconstruction tree", "Kruskal tree", "merge tree with edge weights on inner nodes", "minimax query by lowest common ancestor", "bottleneck query many times", "towns reachable with edges of cost at most D", "climb while the parent value is at most the limit", "binary lifting over the merge tree", "2n minus 1 nodes", "leaves are towns inner nodes are merges", "heap property on the tree", "subtree of a node is a connected group", "offline versus online threshold queries", "persistent DSU alternative"]
---

> [!story] The family tree of the groups
> A historian studies how villages merged into districts, districts into regions, and regions into one country. For every merger she writes down one card: the year it happened and the two parts it joined. She never erases a card. Later, people ask her questions. "In which year did village A and village B first belong to one district?" She finds the card of their *closest common ancestor* in the merger history. "How many villages were in the district of village C in year 1850?" She starts at C and climbs while the cards say "before 1850".

The cards are the nodes of the **Kruskal reconstruction tree**. Kruskal's algorithm forgets the history of its merges and keeps only the current groups. This tree keeps all of it, and so it answers many questions about "the groups at any limit" without running the algorithm again.

### The picture: leaves, merge nodes, and values that grow upwards

> [!picture] The merge history as a tree
> Draw the `n` towns as leaves. Every successful merge of Kruskal creates **one new node** and places it above the two groups it joined. The new node stores the cost of the road that made the merge. The final tree has `n` leaves and `n - 1` inner nodes: `2n - 1` nodes in all for a connected graph.
>
> | In the historian's story | In the program |
> |---|---|
> | a village | a leaf with value 0 |
> | a card for one merger | a new inner node |
> | the year written on the card | the cost of the road, stored as the node's value |
> | the two parts that merged | the two children of the node |
> | the district at some year | the subtree of the highest node whose value is at most the limit |
> | the first year two villages shared a district | the value at their lowest common ancestor |
> | "no earlier card" | the climb stops: the parent's value is above the limit |

![The Kruskal reconstruction tree of the six towns. Leaves one to six at the bottom. Node seven with value two above towns two and three. Node eight with value three above town one and node seven. Node nine with value four above towns four and five. Node ten with value four above town six and node nine. The root, node eleven with value five, above nodes eight and ten.](img/krt.svg)

{{trace: GR-05/krt.trace.md}}

### The idea in plain words

**Building.** Run Kruskal. Keep, for every group, the number of its **top node**, the highest node built over it so far. When a road joins two different groups, create a new node `x`. Give it the road's cost as its value, make the top nodes of the two groups its children, and make `x` the top node of the merged group. A leaf is its own top node at the start.

**Values only grow upwards.** Kruskal reads roads in non-decreasing order, so a node made later has a value at least as large as every node below it. The values obey a heap order: along any climb the values never fall.

**A group is a subtree.** At any moment, a Kruskal group is exactly the set of leaves under its top node. So "the group of town `v` when only roads of cost at most `D` are allowed" is the set of leaves under the **highest ancestor of** `v` **whose value is at most** `D`. That ancestor is found by climbing from `v` while the next parent has value at most `D`. Because values grow upwards, you can jump with binary lifting instead of climbing step by step.

**Minimax at the lowest common ancestor.** For two towns `a` and `b`, the first moment they share a group is the moment their two top nodes are joined under a new node: that node is their lowest common ancestor, and its value is the bottleneck of the pair ([[GR-05.07]]). So the minimax query becomes a lowest-common-ancestor query on a tree, which [[TR-03]] solves in `O(log n)` with a lifting table.

**Disconnected graphs.** If the graph is not connected, the structure is a forest: several roots. Towns in different trees have no route. The leaf count under a root is the size of the component.

**Why not run a fresh union-find for every query?** One query would cost a full Kruskal. With `q` queries on a graph of `m` roads that is `q * m`. The tree is built once, and each query costs `O(log n)`.

**Online.** The tree answers queries one at a time, in any order, without knowing them in advance. An alternative is to sort the queries by limit and answer them during one Kruskal run; it is simpler but offline ([[DS-14]]).

### A tiny example by hand

Four towns: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5.

**Build.** Sorted: `2-3` (1), `1-4` (2), `3-4` (3), `1-2` (4), `1-3` (5).
1. `2-3` (1) joins towns 2 and 3. New node 5 with value 1; children 2 and 3. The group `{2,3}` has top node 5.
2. `1-4` (2) joins towns 1 and 4. New node 6 with value 2; children 1 and 4.
3. `3-4` (3) joins the groups with top nodes 5 and 6. New node 7 with value 3; children 5 and 6. This is the root.
4. `1-2` and `1-3` are inside one group: skipped.

**Query "reach from town 2 with limit 2".** Parent of 2 is node 5 (value 1 ≤ 2): move up. The parent of 5 is node 7 (value 3 > 2): stop. Node 5 has 2 leaves, so 2 towns can be reached: towns 2 and 3.

**Query "minimax of towns 1 and 2".** The lowest common ancestor of leaves 1 and 2 is node 7, value 3. The best route has a worst road of 3: `1-4`, `4-3`, `3-2` has costs 2, 3, 1.

### The precise version

**Build.** A union-find over the towns plus an array `top[]` that tells, for the root of each union-find group, the highest tree node over that group.

{{code: GR-05/snippets.cpp region=krt-build}}

**Climb for a threshold.** Start at the leaf, climb while the parent's value is at most the limit, and read the leaf count of the node you stop at.

{{code: GR-05/snippets.cpp region=krt-climb}}

For large `n`, replace the one-step climb by a lifting table `up[j][x]`, the `2^j`-th ancestor of `x`. Jump from the largest `j` down to 0, accepting a jump when the ancestor exists and its value is at most the limit. Values grow upwards, so the test "value at most limit" is monotone along the chain, and the greedy jump works.

Rules to remember:

1. **One new node per successful merge.** Skipped roads create nothing.
2. **The new node is the parent of the two top nodes**, not of the two towns that the road joins.
3. **Values on inner nodes, 0 on leaves.** Leaves never block a climb.
4. **Climb while the parent is allowed.** Compare the *parent's* value with the limit, never the current node's.
5. **Equal costs.** Roads of equal cost make nodes of equal value on a chain. A limit equal to that value climbs through all of them.
6. **Memory is** `2n`**, not** `m`. The tree has at most `2n - 1` nodes, and a lifting table of `log n` rows has `2n log n` cells.

### Why it works

**In one breath.** The subtree under a node is exactly the Kruskal group right after that node was created, and the values never decrease towards the root.

**Subtree equals group.** By induction on the merges. A leaf is a group of one town. When Kruskal merges two groups whose top nodes `p` and `q` have the groups as their leaves, the new node `x` has children `p` and `q`, so its leaves are the union of the two leaf sets, which is the new group.

**Monotone values.** The node `x` is created after both of its children and with the cost of a road read no earlier than the roads that created them. So `value[x] ≥ value[p]` and `value[x] ≥ value[q]`.

**Climb for a limit.** Let `D` be the limit. The group of `v` at limit `D` is the group after the last merge of cost at most `D`, in Kruskal's order. That group is the top node of `v` at that moment, the highest ancestor of `v` with value at most `D`, since later nodes on the chain have values above `D` and the values are monotone. So the climb that stops at the first parent above `D` ends there.

**Minimax at the lowest common ancestor.** Let `c` be the lowest common ancestor of leaves `a` and `b`, with value `w`. The two leaves are in different subtrees of the children of `c`, so they were in different groups before `c` was created and in the same group right after. By [[GR-05.07]] the bottleneck of the pair is the cost of the merge that first puts them in one group, which is `w`.

**Check on the tiny example.** The root has value 3 and the minimax of towns 1 and 2 is 3. Towns 1 and 4 have lowest common ancestor node 6 with value 2, the cost of the direct road `1-4`.

### What it costs

Build: sorting `O(m log m)`, union-find `O(m α(n))`, creating `n - 1` nodes `O(n)`. A lifting table: `O(n log n)` time and memory. Each query: `O(log n)`.

For many pair queries, the alternative without the tree is a minimum spanning tree plus a lifting table with maxima on every jump: the same time, with `n log n` extra values per jump. The reconstruction tree stores the maximum in the lowest common ancestor itself, so it needs only one value per node.

### Example problem E1: how many towns can I reach?

> **Problem.** `n` towns and `m` roads `a b w` are given, followed by `q` queries `v D`. For each query, print the number of towns that can be reached from town `v` (counting `v`) using only roads of cost at most `D`.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ q ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`, `0 ≤ D ≤ 10^9`.
>
> Example: the six-town network from the traces with queries `(1, 3)`, `(6, 4)`, `(6, 5)`, `(1, 0)` prints `3`, `3`, `6`, `1`, one per line.

**Plan.**
1. **Build the reconstruction tree** with Kruskal, a union-find and the `top` array.
2. **Build the lifting table** over the parents.
3. **For each query** jump from the leaf `v` while the ancestor exists and its value is at most `D`.
4. **Print the number of leaves** under the node reached.

{{code: GR-05/reach.teach.cpp region=solve}}

The program was compared with a brute force that, for each query, rebuilds a union-find from the roads with cost at most the limit and counts the group of the town. The random inputs have 1 to 8 towns, 0 to 11 roads (self-loops and parallel roads included) with costs from 1 to 9 and 1 to 6 queries with limits from 0 to 10. The hand-made inputs include one town with no road (1), two towns with one road and limits below, equal to and above the cost, a triangle with costs 2, 2, 1 queried at limits 0, 1, 2, two separate pairs joined by roads of cost 5, a chain with costs 1, 2, 3, 4 and a graph with a self-loop.

**Cost.** `O((n + m) log n + q log n)`.

**Contest version.**

{{code: GR-05/reach.contest.cpp region=snippet}}

### Example problem E2: minimax queries

> **Problem.** `n` towns and `m` roads `a b w` are given, followed by `q` queries `a b`. For each query print the smallest possible dearest road on a route from `a` to `b`: `0` if `a = b`, and `-1` if no route exists.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ q ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces with queries `(1, 6)`, `(4, 6)`, `(2, 3)`, `(5, 5)` prints `5`, `4`, `2`, `0`, one per line.

**Plan.**
1. **Build the reconstruction tree** and a lifting table; record the depth of every node.
2. **For a query with** `a = b` print 0. If `a` and `b` are in different trees of the forest (a union-find check), print `-1`.
3. **Otherwise find the lowest common ancestor**: lift the deeper node to the depth of the other, then lift both while their ancestors differ.
4. **Print the value** at the lowest common ancestor.

{{code: GR-05/lcaminimax.teach.cpp region=solve}}

The program was compared with a brute force that, for each query, tries every limit up to the dearest road, rebuilding connectivity with the roads within the limit. The random inputs have 1 to 8 towns, 0 to 11 roads (self-loops and parallel roads included) with costs from 1 to 9 and 1 to 6 random pairs, including pairs of equal towns. The hand-made inputs include a single town asked about itself (0), two towns with no road asked both ways (`-1`) and about themselves (0), two towns with one road (4 in both directions), a triangle with costs 2, 2, 1 (answers 2, 2, 1), two separate pairs (5, 6 and `-1` across), a chain with costs 1, 2, 3, 4 (4, 4, 3) and a graph with a self-loop (2, `-1`).

**Cost.** `O((n + m) log n + q log n)`.

**Contest version.**

{{code: GR-05/lcaminimax.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the family tree stops helping
> The merge history explains the tree. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the tree is the spanning tree | it is not: leaves are towns, inner nodes are merges, and it has `2n - 1` nodes with no roads on them |
> | a card per road | a card per *successful* merge: skipped roads create nothing |
> | the parent is a town | the parent is a node that stands for a whole group |
> | the root has the largest value | true for one tree; a forest has several roots with different values |
> | the lowest common ancestor is a town | it is a merge node; its value is the answer, not its number |
> | any limit works the same | the climb needs values to grow upwards, which is why the roads are sorted first |

### Mistakes and misconceptions

> [!watch] Linking the towns instead of the top nodes
> The children of a new node are the top nodes of the two groups, not the towns at the ends of the road. Linking towns breaks the subtree-equals-group fact.

> [!watch] Arrays for `n` nodes
> Each merge creates a node, so four towns give 7 nodes. With arrays of size `n + 1`, node 5 is the last that fits, and the rest overwrites foreign memory. Reserve `2n`.

> [!watch] Reading the value of the wrong node
> A minimax answer is the value of the lowest common ancestor, not of either leaf (which is 0) and not of the root.

> [!watch] Skipping the forest check
> If `a` and `b` lie in different trees, a lifting search would climb to the missing root and give nonsense. Check the connectivity first.

> [!watch] Comparing the current node instead of the parent
> The climb for a limit tests the value of the *next* node. Testing the current node stops one step too late or too early.

> [!watch] A lifting table that is too short
> A tree can be a long chain: depth up to `n - 1`. With `n = 2 * 10^5` you need 18 rows, so 20 is safe.

> [!watch] Reading the tree path as a route
> The way from town 2 to town 1 in this tree goes over nodes 5 and 7. These are merges, not towns, and the number of steps says nothing about the number of roads. The tree tells the **dearest** road and the group reachable below a limit. For the route itself use the spanning tree.

### Check yourself

**1. Node count.** A connected graph has 10 towns. How many nodes does the reconstruction tree have?

<details class="answer">
<summary>Show answer</summary>

19: ten leaves and nine merges, `2 · 10 - 1`.

</details>

**2. Value order.** A node has value 7. Can its parent have value 5?

<details class="answer">
<summary>Show answer</summary>

No. The parent is created later, with a road read no earlier, so its value is at least 7.

</details>

**3. The group at a limit.** What are the towns reachable from `v` with limit `D`?

<details class="answer">
<summary>Show answer</summary>

The leaves under the highest ancestor of `v` whose value is at most `D`; the leaf `v` itself if the parent's value is above `D`.

</details>

**4. The answer to a pair.** The lowest common ancestor of leaves `a` and `b` has value 12. What is the bottleneck, and what does it say about the direct road between them?

<details class="answer">
<summary>Show answer</summary>

The bottleneck is 12. A direct road `a-b`, if present, costs at least 12.

</details>

**5. Different trees.** `a` and `b` have no route. What does the structure show?

<details class="answer">
<summary>Show answer</summary>

They are leaves of two different trees of a forest, and the two roots differ. There is no common ancestor.

</details>

**6. Equal costs.** Three roads of cost 4 merge four towns into one group. How many nodes have value 4, and does the order matter?

<details class="answer">
<summary>Show answer</summary>

Three nodes with value 4, in a chain. The order changes the shape but not the answers: any limit of at least 4 climbs through all three.

</details>

### Variants and extensions

- **Maximum version.** Sort descending to answer widest-path queries ([[GR-05.06]]).
- **Path queries on the minimum tree.** A lifting table with the maximum on every jump gives the same answers with more memory ([[TR-03]]).
- **Subtree queries.** After an Euler tour of the reconstruction tree ([[TR-04]]), "the group of `v` at limit `D`" is a contiguous range of leaves, so sums, minima or counts over the group are range queries.
- **Offline alternative.** Sort queries by limit and answer them during one Kruskal run ([[DS-14]]); less memory, but no online answers.
- **Second-best path maxima.** The value at the lowest common ancestor replaces the path maximum in [[GR-05.08]] for large `n`.
- **Counting pairs.** The sizes of the two children of a node give `s * t` pairs with that bottleneck ([[GR-05.07]]).

### What to practise next

- Build the tree of the six-town network by hand and check the table in the trace.
- Answer every pair of the six towns with the tree, and compare their sum with 65 from [[GR-05.07]].
- Revisit [[TR-03]] to see how the lifting table behind the climb is built.

### Quick recap

- The Kruskal reconstruction tree has the towns as leaves and one new node for every successful merge, carrying the road's cost.
- A node's subtree is exactly the group Kruskal had right after that merge.
- Values never fall towards the root, so "the group at limit `D`" is the subtree of the highest ancestor with value at most `D`.
- The bottleneck of two towns is the value at their lowest common ancestor.
- The tree has at most `2n - 1` nodes; queries cost `O(log n)` with a lifting table.
- A disconnected graph gives a forest: check connectivity before the lowest common ancestor.
