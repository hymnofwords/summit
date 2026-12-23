---
id: TR-01.05
title: "Simple counting on trees"
level: L3
hard: false
prereqs: [TR-01.04]
cues: ["counting on trees", "count nodes in a subtree", "black nodes below a node", "subtree sum", "count per subtree", "edge contribution", "contribution technique", "sum of distances over all pairs", "pairs that cross an edge", "size times n minus size", "answer many subtree queries", "offline subtree counts", "count paths through an edge", "bottom-up count", "sum over all pairs in a tree", "count leaves below a node", "each edge is used by"]
---

> [!story] The toll bridges
> A kingdom has a network of bridges that forms a tree. Every journey between two towns uses a unique route, and the king wants to know the total number of bridge crossings made if every pair of towns exchanges one visit. Adding up all the routes pair by pair takes far too long. A clerk has a better idea: look at one bridge at a time. If a bridge splits the kingdom into a western part with 4 towns and an eastern part with 3, then every pair with one town on each side crosses it, and there are `4 · 3 = 12` such pairs. Do that for every bridge, add the numbers, and the total is known.

This section shows two habits that solve most "count something on a tree" problems. The first is to compute a **count per subtree** once and answer any number of questions from it. The second is the **contribution view**: instead of asking what each pair, path or node contributes, ask how often each edge or node is used, and add up. Both rest on the subtree size from the last section.

### The picture: a bridge splits the kingdom

> [!picture] One bridge at a time
> Remove a bridge and the tree falls into two parts. The pairs of towns with one town in each part are exactly the pairs whose route uses that bridge.
>
> | In the kingdom | In the tree |
> |---|---|
> | a town | a node |
> | a bridge | an edge |
> | the part of the kingdom below a bridge | the subtree of the lower node, `size[v]` towns |
> | the rest of the kingdom | `n - size[v]` towns |
> | a journey between two towns | a pair of nodes, one route |
> | a pair that crosses this bridge | one node in each part |
> | the number of pairs that cross | `size[v] · (n - size[v])` |
> | the total number of crossings | the sum over all bridges |

![A tree of seven nodes with the edge between one and three cut. Four nodes are on the left and three on the right, so twelve pairs cross it.](img/bridge.svg)

The trace takes a seven-node tree with the edges `1-2`, `1-3`, `2-4`, `2-5`, `3-6`, `6-7` and lists, for every edge, the sizes of the two sides and the product. Then it checks the sum against a direct search that measures every one of the 21 pairs.

{{trace: TR-01/count.trace.md}}

The six products add up to 52. The check, which starts a breadth-first search from each node and adds the distances to all later nodes, also gives 52. The edge view reached the same number with a single pass over the tree.

### The idea in plain words

**Count per subtree.** Many questions are of the form "how many nodes below `v` have a property". Give every node a starting value (1 for black, 0 for white, or 1 for a leaf and 0 otherwise). Then `count[v] = start[v] + Σ count[child]`, computed in the same reverse pass as the size. After one `O(n)` pass, every query "how many in the subtree of `v`" is a table lookup.

**Offline or online.** Because the answers for all nodes are ready after one pass, the questions can come in any order, and any number of them cost `O(1)` each. You do not need to sort them or batch them.

**The contribution view.** When a quantity is a sum over many objects (pairs, paths), ask for each *element* of the tree how many objects it takes part in. The total is the sum of these numbers.

**Sum of distances over all pairs.** The distance between two nodes is the number of edges on their route. So the sum of all distances is the number of (pair, edge) combinations where the pair's route uses the edge. For one edge, those pairs are exactly the pairs with one end on each side. The count is `size · (n - size)`, where `size` is the number of nodes on the lower side. Add it up over the `n - 1` edges.

**Why this beats listing pairs.** There are `n(n - 1)/2` pairs, and a direct method touches each. The edge view touches each of the `n - 1` edges once, which is a drop from `10^10` to `10^5` for `n = 10^5`.

**Averages.** Divide the total by the number of pairs, `n(n - 1)/2`. The run shows that the average distance on a random tree is about 20, on a path it is about `n/3`, and on a star it is 2.

**The idea generalises.** The same two moves handle "number of paths of length 2" (sum over nodes of `C(degree, 2)`), "number of nodes with an even depth" (a count per depth parity), "sum of the weights below each node", and more.

### A tiny example by hand

The tree of the trace, rooted at 1: node 1 has children 2 and 3; node 2 has children 4 and 5; node 3 has child 6; node 6 has child 7.

- **Sizes:** `size[2] = 3` (2, 4, 5), `size[3] = 3` (3, 6, 7), `size[4] = size[5] = 1`, `size[6] = 2` (6, 7), `size[7] = 1`.
- **Edge contributions:** edge above 2: `3 · 4 = 12`. Above 3: `3 · 4 = 12`. Above 4: `1 · 6 = 6`. Above 5: `6`. Above 6: `2 · 5 = 10`. Above 7: `6`.
- **Total:** `12 + 12 + 6 + 6 + 10 + 6 = 52`.
- **A count per subtree:** make nodes 2, 5 and 7 black. Then `count[7] = 1`, `count[6] = 1`, `count[3] = 1`, `count[5] = 1`, `count[4] = 0`, `count[2] = 1 + 0 + 1 = 2`, `count[1] = 0 + 2 + 1 = 3`. The question "how many black nodes under 3" is answered by `count[3] = 1`.

### The precise version

The sizes come from the two passes of the last section. With them, the sum of distances is a loop over the non-root nodes:

{{code: TR-01/snippets.cpp region=edge-pairs}}

The count per subtree is the same reverse pass, started from a colour array instead of all ones. The test programs below use exactly this. Rules to remember:

1. **Use the same two-pass skeleton.** Only the starting values and the combining rule change.
2. **Count per subtree is a lookup after one pass.** Answer queries by indexing.
3. **For edge contributions, pick the lower node of each edge** (the child) and use its size. Every edge has exactly one lower node, so no edge is counted twice.
4. **Use 64-bit integers for totals.** On a path of `10^5` nodes the sum of distances is about `1.7 · 10^14`.
5. **Count unordered pairs once.** `size · (n - size)` counts each pair once. If the problem asks for ordered pairs, double it.
6. **Check small cases by brute force.** The contribution view is easy to get off by one; verify it on a tree of 5 or 6 nodes.

### Why it works

**In one breath.** A route between two nodes passes through an edge exactly when the two nodes are on different sides of it, so summing "crossings" over pairs and summing "pairs" over edges count the same set of (pair, edge) combinations.

**The full argument.**

*Count per subtree.* The subtree of `v` is `v` together with the disjoint subtrees of its children. So the number of marked nodes in it is the mark of `v` plus the numbers in the children's subtrees. The reverse pass of the last section evaluates this for every node, each exactly once, after all its children.

*Edge contributions.* Take an edge `e` between `v` and `parent[v]`. Removing `e` splits the tree into `T(v)` and the rest, as shown before. The unique route between two nodes `x` and `y` contains `e` if and only if `x` and `y` are on different sides. If both are in `T(v)`, the route stays inside `T(v)` and never leaves it by the only edge that connects `T(v)` to the outside; the same holds if both are outside. If they are on different sides, the route must cross, and the only crossing edge is `e`. So the number of unordered pairs whose route uses `e` is `size[v] · (n - size[v])`.

*The sum.* The distance between `x` and `y` equals the number of edges on their route. Let `S` be the sum over all pairs of the number of edges on the route. Count the set of (pair, edge) combinations where the edge is on the pair's route. Counting by pairs gives `S`. Counting by edges gives `Σ size[v] · (n - size[v])`. The two counts are equal.

**Check on the tiny example.** The route from 4 to 7 is `4, 2, 1, 3, 6, 7`, which uses the edges above 4, above 2, above 3, above 6 and above 7: five edges. In the table these five edges contribute to the pair `(4, 7)` once each, and the pair does not appear in the contribution of the edge above 5. The total over all 21 pairs is 52 in both counts.

### What it costs

One count per subtree costs `O(n)`. Each query is `O(1)`. The sum of distances costs `O(n)`. On a path of `10^5` nodes the answer is `166666666650000`, about `1.7 · 10^14`, which needs 64 bits. The run gives the totals for four shapes of 100000 nodes.

{{code: TR-01/pairs.run.md}}

The average distance of a pair is about `n/3` on a path, about 20 on a random tree, about 27 on a complete binary tree, and 2 on a star. The last column shows the most crowded edge. On the path it is the middle edge, used by `50000 · 50000 = 2.5 · 10^9` pairs, and on the star every edge is used by only `99999` pairs.

### Example problem E1: black nodes below

> **Problem.** A tree has `n` nodes, rooted at node 1. Each node is black (`1`) or white (`0`). Then come `q` questions, each a node `v`. For each, print the number of black nodes in the subtree of `v`.
>
> Limits: `1 <= n, q <= 10^5`.
>
> Sample input: `7`, then the colours `1 0 1 0 1 0 1`, then the edges `1 2`, `1 3`, `2 4`, `2 5`, `3 6`, `3 7`, then `4` and the questions `2`, `3`, `1`, `7`. Sample output: `1`, `2`, `4`, `1`.

The subtree of 2 holds nodes 2, 4, 5, with colours 0, 0, 1, so one black node. The subtree of 3 holds 3, 6, 7, with colours 1, 0, 1: two black nodes. The whole tree has four black nodes. Node 7 is black on its own.

**Plan.**
1. **Start** `count[v]` at the colour of `v`.
2. **Reverse pass:** add `count[order[i]]` to its parent.
3. **Answer** each question by printing `count[v]`.

{{code: TR-01/blacks.teach.cpp region=solve}}

The program was compared with a slow one that has no pass at all. For each question it checks, for every node `u`, whether `v` lies on the way from node 1 to `u` (using all pairwise distances), and adds the colours of those `u`. The random inputs have 1 to 9 nodes in four families of shape, with colours that are all black, evenly mixed or mostly white, and 1 to 6 random questions. The hand-made inputs include one node that is black, one that is white, two nodes, a star of five that is all black and is asked about every node, a chain of six with only the last node black, and the sample.

**Cost.** `O(n + q)`.

**Contest version.** The colour array becomes the starting count, and answers are lookups.

{{code: TR-01/blacks.contest.cpp region=snippet}}

### Example problem E2: the sum of all distances

> **Problem.** A tree has `n` nodes. For every pair of different nodes, take the number of edges on the route between them. Print the sum of these numbers over all unordered pairs.
>
> Limits: `1 <= n <= 10^5`.
>
> Sample input: `7` and the edges `1 2`, `1 3`, `2 4`, `2 5`, `3 6`, `6 7`. Sample output: `52`.

The table in the trace lists each edge's number of pairs: 12, 12, 6, 6, 10, 6. They sum to 52. A one-node tree has no pairs, so the answer is 0.

**Plan.**
1. **Root at 1** and compute subtree sizes.
2. **Add** `size[v] · (n - size[v])` for each non-root `v`.
3. **Print** the sum, as a 64-bit number.

{{code: TR-01/alldist.teach.cpp region=solve}}

The program was compared with a slow one that measures every pair. It computes all distances with a Floyd–Warshall pass and adds them up for all `u < v`. The random inputs have 1 to 9 nodes in four families of shape. The hand-made inputs include one node, two nodes with the edge written either way, three nodes with node 1 at one end, a star whose centre is node 3, a chain of six, a complete binary tree of seven, and an eight-node tree.

**Cost.** `O(n)`. The size array must be `long long`, or the product `size · (n - size)` overflows for large `n`.

**Contest version.** The size update and the contribution in one loop over the reversed order.

{{code: TR-01/alldist.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A kingdom has bridges you can see
> The bridge picture is clear. Several details need attention.
>
> | The kingdom says | The program must also handle |
> |---|---|
> | each pair crosses a bridge at most once | true in a tree, but the total counts a pair once for every edge on its route, so long routes add more |
> | there are few towns | `size · (n - size)` reaches `2.5 · 10^9` for `n = 10^5`, which does not fit in 32 bits |
> | everyone is a possible start | pairs `(u, v)` and `(v, u)` are the same pair here. Some problems want ordered pairs, which doubles the answer |
> | the sizes are found by looking | sizes are valid only for the chosen root; the product is symmetric, so the sum of distances does not depend on the root |
> | a count per subtree is cheap | it needs one number per node and one pass; with many different colourings of the nodes you would need one pass for each |

### Mistakes and misconceptions

> [!watch] Computing the contribution in 32 bits
> `size[v] * (n - size[v])` with `int` operands overflows when `n` is about `10^5`. Declare the sizes as `long long`, or cast one factor before multiplying.

> [!watch] Counting a pair twice
> If you also add the contribution from the other end of each edge, every pair is counted twice. Use the lower node of each edge only.

> [!watch] Mixing up "below" and "outside"
> The subtree of `v` holds the nodes at or below `v`. The nodes outside it number `n - size[v]`, or `total - count[v]` for a count. That set is not "the nodes above `v`", which would be only the ancestors. Draw a small case before you code it.

> [!watch] Forgetting that a question can ask about the root
> For `v = 1`, the answer is the total number of black nodes. The array already has it, but a special case that skips the root can print nothing.

> [!watch] Running a new search for every question
> A search per question costs `O(n)` each, so `10^5` questions on `10^5` nodes take `10^{10}` steps. One pass answers all of them.

> [!watch] Trusting the formula without a brute-force check
> The idea is short and its details (lower node, `n - size`) are easy to misremember. Check it against a direct count on a tree with 5 or 6 nodes before using it.

> [!watch] Forgetting the length of the edge
> An edge with 3 nodes on one side and 4 on the other lies on 12 paths. For the sum of all distances it counts `12 · w`, not 12, if it has the length `w`. With all lengths 1 the samples do not show it. Multiply by the length.

### Check yourself

**1. A star.** A star has `n = 10` nodes. What is the sum of all distances?

<details class="answer">
<summary>Show answer</summary>

Each of the 9 edges has a leaf on one side and 9 nodes on the other, so it is used by `1 · 9 = 9` pairs. The total is `9 · 9 = 81`. As a check: 9 pairs of distance 1 (centre and leaf) and 36 pairs of distance 2 (two leaves) give `9 + 72 = 81`.

</details>

**2. A path.** A path has 5 nodes. What is the sum of all distances?

<details class="answer">
<summary>Show answer</summary>

The four edges have a side of 1, 2, 3 and 4 nodes. The products are `1 · 4 = 4`, `2 · 3 = 6`, `3 · 2 = 6`, `4 · 1 = 4`. The total is 20. Direct count: distances `1` for 4 pairs, `2` for 3 pairs, `3` for 2 pairs, `4` for 1 pair: `4 + 6 + 6 + 4 = 20`.

</details>

**3. Questions.** `10^5` questions about subtree counts are asked on a tree of `10^5` nodes. How long does the method take?

<details class="answer">
<summary>Show answer</summary>

`O(n + q)`, about `2 · 10^5` basic steps: one pass to compute the counts, then one lookup per question.

</details>

**4. Ordered pairs.** If the problem sums the distance over ordered pairs `(u, v)` with `u != v`, what do you print for the sample tree?

<details class="answer">
<summary>Show answer</summary>

104. Every unordered pair appears twice, as `(u, v)` and `(v, u)`, so the sum is `2 · 52`.

</details>

**5. Root independence.** Does the sum of all distances depend on the root you choose?

<details class="answer">
<summary>Show answer</summary>

No. Distances are properties of the tree, not of the root. The sizes `size[v]` do depend on the root, but for a given edge the pair of sizes on its two sides is the same set `{a, n - a}` either way, so the product is the same.

</details>

**6. Spot the bug.** A program computes `total += size[v] * (n - size[v])` with `size` an `int` array and `n = 100000` on a path rooted at one end. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The product reaches `50000 · 50000 = 2.5 · 10^9`, which exceeds the largest 32-bit signed integer, `2147483647`. The result wraps around to a wrong (possibly negative) number. Use `long long` for the sizes or cast before multiplying.

</details>

### Variants and extensions

- **Weighted edges.** If edge `e` has length `w_e`, add `w_e · size · (n - size)` instead.
- **Average distance** from one node to all the others is a different question and needs rerooting ([[TR-05]]).
- **Pairs at distance exactly 2.** Every such pair has a unique middle node, so the number is `Σ C(degree, 2)` over all nodes.
- **Sum over subtrees.** The sum of the weights in each subtree, the number of leaves below each node and the number of nodes with a given colour are all one reverse pass with other starting values.
- **Counting paths through a node** and combining counts from different children is the next level of this idea ([[TR-02]]).

### What to practise next

- Go on to [[TR-01.06]]: binary trees and their three walks.
- Compute the sum of all distances for a complete binary tree of 7 nodes by hand, both by pairs and by edges.
- Change the sample tree so that node 1 is a leaf and check that the sum stays at 52.

### Quick recap

- A count per subtree is the size computation with other starting values: one reverse pass, then every query is a lookup.
- The contribution view counts, for each edge, the pairs that use it: `size · (n - size)`.
- The sum of all distances is the sum of these products over the non-root nodes.
- The result does not depend on the root, though the sizes do.
- Use 64-bit integers: the numbers reach `10^{14}`.
- Check on a small tree against a direct count.
