---
id: TR-01.04
title: "Depth and subtree size by DFS"
level: L3
hard: false
prereqs: [TR-01.03]
cues: ["depth of a node", "subtree size", "size of the subtree", "dfs on a tree", "height of a tree", "number of descendants", "bottom-up accumulation", "top-down accumulation", "visiting order reversed", "sum of subtree sizes", "sum of depths", "count nodes below", "cut an edge and compare sizes", "most even split of a tree", "iterative dfs on a tree", "recursion depth", "preorder array", "size array"]
---

> [!story] Counting the people below you
> The chief of a company wants two numbers for every employee: how many steps they are from the top, and how many people sit below them in the chain, themselves included. The first number is easy to hand down from the top: the chief is at step 0, and everyone reporting to someone at step `d` is at step `d + 1`. The second number is easy to pass up from the bottom: a person with nobody under them counts 1, and anyone else counts 1 plus the totals of the people reporting directly to them. Two passes over the company, one downwards and one upwards, give both numbers for everyone.

Depth and subtree size are the two most common values computed on a rooted tree. Many problems use them as raw material: sums of distances, the best place to cut a tree, how many nodes are affected by a change. This section computes both in `O(n)` with a depth-first search, in two versions: the recursive one that is quick to write, and the one with no recursion that survives a path of 100000 nodes.

### The picture: depth down the side, size beside each node

> [!picture] Depth goes down, size comes up
> Write the depth in a column on the left and the subtree size beside each node.
>
> | In the company | In the tree |
> |---|---|
> | steps from the chief | `depth[v]` |
> | "people at or below me" | `size[v]` |
> | a person with nobody below | a leaf: `size = 1` |
> | passing a number down to those who report to me | `depth[child] = depth[v] + 1` |
> | adding up what my reports tell me | `size[v] = 1 + sum of size[child]` |
> | the number of people the chief's team contains | `size[root] = n` |

![A tree of eight nodes with depth written in a column on the left and the subtree size next to each node. The root has size 8, node 4 has size 3 and node 7 has size 2.](img/headcount.svg)

The trace has two passes on an eight-node tree. Pass 1 records the nodes in an order where a parent always comes before its children, and finds the depths. Pass 2 walks that order from the back and adds each node's finished size to its parent.

{{trace: TR-01/size.trace.md}}

Look at the order of pass 2: `5, 6, 2, 3, 8, 7, 4`. Node 2 is taken only after both of its children, 5 and 6, have added their sizes to it, so when node 2 passes its own size up, the size is final (3). The same holds for every node, because every child appears after its parent in the order and so before it when we go backwards. The last line checks a pattern worth remembering: the sum of all subtree sizes (20) equals the sum of `depth + 1` over all nodes (20).

### The idea in plain words

**Depth.** The depth of the root is 0. When you step from a node `v` to a child `w`, `depth[w] = depth[v] + 1`. Any search that sets this when it first meets `w` computes depths in one pass.

**Subtree size.** The subtree of `v` is `v` plus the subtrees of its children, and these are disjoint. So `size[v] = 1 + sum of size[child]`. This is a recursion on the tree, and the base case is a leaf, which has size 1.

**Two ways to evaluate it.**

- *Recursive.* A function `dfs(v, parent)` sets `size[v] = 1`, then for every neighbour `w != parent` calls `dfs(w, v)` and adds `size[w]` to `size[v]`. It is short, but its depth is the height of the tree, and on a long path it may crash. Typical limits are about `10^5` frames, depending on the machine.
- *Order and reverse.* Pass 1: a stack search records the visiting order and sets parent and depth. Pass 2: walk the order from the end, and for every node add its size to its parent's. No recursion, `O(n)`, and about as short.

**Why a parent before its children is enough.** In the order recorded by pass 1, a node is stored when it is taken from the stack, and its children are pushed only after that. So every child comes later than its parent. Going backwards, a node is reached after all its descendants, because all of them come later in the order.

**The height** of the tree is the largest depth. It is also the deepest the recursion goes, plus one.

**Two sums, one number.** Every node `u` is counted in `size[v]` once for each ancestor `v` of `u`, `u` included. That is `depth[u] + 1` times. So the sum of all sizes equals the sum of all `depth + 1`. The trace shows it on the eight-node tree. This is a useful check on a program: compute both and compare.

**Cutting an edge.** Removing the edge between a non-root node `v` and its parent leaves two pieces: the subtree of `v`, with `size[v]` nodes, and the rest, with `n - size[v]` nodes. There is one such edge for every non-root node, so the sizes tell you everything about every possible cut.

### A tiny example by hand

The tree of the picture: edges `1-2`, `1-3`, `1-4`, `2-5`, `2-6`, `4-7`, `7-8`, rooted at 1.

- **Depths:** node 1 is 0; nodes 2, 3, 4 are 1; nodes 5, 6, 7 are 2; node 8 is 3. The height is 3.
- **Sizes from the bottom:** leaves 3, 5, 6, 8 have size 1. Node 7 has itself and node 8: 2. Node 2 has itself, 5 and 6: 3. Node 4 has itself and node 7's 2: 3. Node 1 has `1 + 3 + 1 + 3 = 8`.
- **Sum of sizes:** `8 + 3 + 1 + 3 + 1 + 1 + 2 + 1 = 20`. **Sum of depth + 1:** `1 + 3 · 2 + 3 · 3 + 4 = 20`.
- **Cuts:** cutting above node 2 leaves 3 and 5; above 3 leaves 1 and 7; above 4 leaves 3 and 5; above 5 and 6 leaves 1 and 7; above 7 leaves 2 and 6; above 8 leaves 1 and 7. The most even is `3` against `5`.

### The precise version

The two passes, with parent, depth, the visiting order and the size of every node:

{{code: TR-01/snippets.cpp region=size-order}}

Rules to remember:

1. **Set depth and parent when you push,** from the node you took off the stack.
2. **Record the order when you pop.** Every parent then precedes its children.
3. **Start every size at 1,** because each node counts itself.
4. **Walk the order backwards and stop before index 0.** The root, at index 0, has no parent to add to.
5. **Use 64-bit sizes if you will sum them.** One size fits in an `int`, but a sum of sizes over a path of `10^5` nodes is about `5 · 10^9`.
6. **If you recurse, pass the parent along.** The test `w != parent` is the only thing that stops the search from walking back up.

### Why it works

**In one breath.** Depth is passed from parent to child along the unique path from the root, and size is the sum of the children's sizes, so processing parents before children for depth and children before parents for size gives every value exactly once.

**The full argument.**

*Depth.* The depth of `v` is the number of edges on the unique path from the root to `v`. The path to a child `w` of `v` is the path to `v` plus the edge `v - w`, so `depth[w] = depth[v] + 1`. The search sets this when it pushes `w`, and by then `depth[v]` is final because `v` was set when it was pushed earlier, by induction on depth.

*Size.* Let `T(v)` be the subtree of `v`. The subtrees of different children of `v` are disjoint: a node in both would have two different paths to the root. Their union with `{v}` is `T(v)`, since every descendant of `v` lies below exactly one child. So `size[v] = 1 + Σ size[w]` over children `w`.

*The reverse pass.* When the loop handles `order[i]`, all nodes after it in the order have been handled. All descendants of `order[i]` come after it, so its size is final, and adding it to the parent contributes the right amount. Every non-root node is handled once, so each size is increased exactly once for each child. The parent of `order[i]` appears earlier in the order, so it is handled later, after this addition has been made.

*The two sums.* Count the pairs `(v, u)` such that `u` is in the subtree of `v`. By rows, this is `Σ size[v]`. By columns, `u` appears for each ancestor `v`, and `u` has `depth[u] + 1` of them including itself. So the two sums are equal.

*Cutting.* The edge between `v` and `parent[v]` is the only link between `T(v)` and the rest, so removing it splits the tree into `T(v)` and the rest, of sizes `size[v]` and `n - size[v]`. Different non-root nodes give different edges, and every edge arises this way.

**Check on the tiny example.** In pass 2 the sequence of updates for the trace is `5 -> 2`, `6 -> 2`, `2 -> 1`, `3 -> 1`, `8 -> 7`, `7 -> 4`, `4 -> 1`. Final sizes: node 2 is `1 + 1 + 1 = 3`, node 7 is `1 + 1 = 2`, node 4 is `1 + 2 = 3`, node 1 is `1 + 3 + 1 + 3 = 8`. All match.

### What it costs

Both passes visit each node once and each edge twice: `O(n)` time. Memory is the parent, depth, order and size arrays: `O(n)`.

The recursive form has one more cost to watch, the stack depth, which is the height. The run builds four trees of 100000 nodes and prints their height, the sum of sizes and the sum of `depth + 1`.

{{code: TR-01/totals.run.md}}

The two sums are equal on every tree, as the double-counting argument says. The path needs recursion 99999 deep, which is more than the default stack of many systems allows, while the random and balanced trees need under 30. A sum of sizes on the path is five billion, which does not fit in a 32-bit integer.

### Example problem E1: height and total size

> **Problem.** A tree with `n` nodes is rooted at node 1. Print its height (the largest depth, the root having depth 0) and the sum of the sizes of all subtrees.
>
> Limits: `1 <= n <= 10^5`.
>
> Sample input: `8` and the edges `1 2`, `1 3`, `1 4`, `2 5`, `2 6`, `4 7`, `7 8`. Sample output: `3 20`.

The depths are 0, 1, 1, 1, 2, 2, 2, 3, so the height is 3, and the sizes are 8, 3, 1, 3, 1, 1, 2, 1, which sum to 20.

**Plan.**
1. **Pass 1:** record the visiting order, parents and depths.
2. **Pass 2:** add sizes from the back of the order.
3. **Print** the largest depth and the sum of sizes, using a 64-bit sum.

{{code: TR-01/depthsum.teach.cpp region=solve}}

The program was compared with a slow one that avoids both passes. It computes all pairwise distances with a Floyd–Warshall pass, takes the largest distance from node 1 as the height, and counts the size of `v` as the number of nodes `u` for which `dist(1, u) = dist(1, v) + dist(v, u)`, which says that `v` lies on the way from node 1 to `u`. The random inputs have 1 to 9 nodes in four families of shape, with shuffled labels and edges written in a random direction and order. The hand-made inputs include one node, two nodes with the edge written either way, three nodes with node 1 at one end, a star centred at node 3, a chain of six, a complete binary tree of seven, and the eight-node sample.

**Cost.** `O(n)`.

**Contest version.** The same two passes, with the height taken from the depth array.

{{code: TR-01/depthsum.contest.cpp region=snippet}}

### Example problem E2: the most even cut

> **Problem.** A tree has `n >= 2` nodes. You must remove exactly one edge, which splits the nodes into two groups of `a` and `n - a`. Print the smallest possible value of `|n - 2a|`, the difference between the two group sizes.
>
> Limits: `2 <= n <= 10^5`.
>
> Sample input: `8` and the edges `1 2`, `1 3`, `1 4`, `2 5`, `2 6`, `4 7`, `7 8`. Sample output: `2`.

Cutting above node 2 gives groups of 3 and 5, a difference of 2. Cutting above node 4 gives the same. The smaller group of a cut can only have 1, 2 or 3 nodes, and 3 is the closest to half of 8.

**Plan.**
1. **Compute the subtree sizes** with the two passes.
2. **For every non-root node** `v` the cut above it gives groups `size[v]` and `n - size[v]`, with difference `|n - 2 · size[v]|`.
3. **Print the minimum** over `v = 2 … n`.

{{code: TR-01/balcut.teach.cpp region=solve}}

The program was compared with a slow one that really removes each edge in turn. For each of the `n - 1` edges it merges the labels of the other edges' ends by repeated passes until they stop changing, counts the nodes whose label equals that of node 1, and takes the difference. The random inputs have 2 to 9 nodes in four families of shape. The hand-made inputs include two nodes with the edge written either way, three nodes, a star of five, a chain of six, a complete binary tree of seven, the eight-node sample, a chain of four, a star of nine centred at node 1, and a chain of ten.

**Cost.** `O(n)`.

**Contest version.** The two passes and the minimum in one block.

{{code: TR-01/balcut.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The chief sees the whole company
> The two passes look effortless on a drawing. A program must still deal with the following.
>
> | The company says | The program must also handle |
> |---|---|
> | the chief is at step 0 | some statements count the root as depth 1; read the definition before comparing |
> | you can count the team of any employee | sizes are only correct for the root you chose. After rerooting they must be recomputed |
> | the company is a few levels deep | a test may be one long chain of 100000 people; recursion may overflow |
> | headcounts are small numbers | a sum over all employees of a chain is 5 · 10^9; use 64-bit integers |
> | you know who reports to whom | with an edge list you must find that out, as in [[TR-01.03]] |

### Mistakes and misconceptions

> [!watch] Depth off by one
> Some problems count the root as level 1. Others count edges, with the root at 0. The formula `depth[w] = depth[v] + 1` is the same, but the starting value differs. Check the statement and the sample.

> [!watch] Adding a size before it is final
> If you add `size[v]` to its parent while some children of `v` have not been added yet, the parent receives too small a number. Process the nodes in reverse order, or add after the recursive call returns.

> [!watch] Walking the order forwards
> In the forward direction a parent is handled before its children, so it passes on only its starting value of 1. The loop must go from the last position down to index 1.

> [!watch] Overflowing a sum of sizes
> One size is at most `10^5`, but the sum of all of them can be about `5 · 10^9`. An `int` wraps around silently.

> [!watch] Recursing on a path
> A recursive search on a path of 100000 nodes may crash with a stack overflow, while on a random tree it is fine. Test on a path before you trust a recursive solution, or use the two-pass version.

> [!watch] Assuming the parent has a smaller number than the child
> Some inputs promise it. Most do not. Computing sizes in decreasing node number is wrong if the promise is not given. The order recorded by the search is always safe.

> [!watch] Counting the node itself in some places and not in others
> A leaf has the size 1 if it counts itself. If you start with 0 there and still add 1 at each inner node, the root of a path of three nodes gets 2 instead of 3. Fix one meaning: "size includes the node itself". The root must then have the size `n`.

### Check yourself

**1. Leaves.** What is the subtree size of a leaf, and what is the subtree size of the root?

<details class="answer">
<summary>Show answer</summary>

A leaf has size 1: only itself. The root has size `n`, because every node is in the subtree of the root.

</details>

**2. Reading sizes.** A node has three children with sizes 4, 1 and 6. What is its size, and how many nodes are in the groups when you cut the edge above it, if `n = 20`?

<details class="answer">
<summary>Show answer</summary>

Its size is `1 + 4 + 1 + 6 = 12`. Cutting above it gives groups of 12 and `20 - 12 = 8`.

</details>

**3. Depth sum.** A path of 4 nodes is rooted at one end. What are the sum of sizes and the sum of `depth + 1`?

<details class="answer">
<summary>Show answer</summary>

The sizes are 4, 3, 2, 1 and the sum is 10. The depths plus one are 1, 2, 3, 4 and the sum is also 10, as it must be.

</details>

**4. Order.** Why must pass 2 go from the end of the order to the start?

<details class="answer">
<summary>Show answer</summary>

Every node appears after its parent in the order, so from the end we meet every descendant of a node before the node itself. That way the node's size is final when it is added to the parent. Going forwards would pass on the initial 1 only.

</details>

**5. Cut with equal halves.** What is the answer of the most even cut for a path of 6 nodes?

<details class="answer">
<summary>Show answer</summary>

0. Cutting the middle edge gives two groups of 3, so `|6 - 2 · 3| = 0`. The answer is 0 whenever some cut gives equal halves.

</details>

**6. Spot the bug.** A program computes `size` with a loop `for (int v = n; v >= 2; --v) size[parent[v]] += size[v];` on a tree given as an edge list rooted at 1. Why is it wrong in general?

<details class="answer">
<summary>Show answer</summary>

The loop is right only if every parent has a smaller number than its children, so that it processes children before parents. In an arbitrary labelling the parent of node 5 might be node 9; then 9 would be handled before its child 5 was finished. Use the visiting order instead.

</details>

### Variants and extensions

- **Weighted depth.** If edges have lengths, set `depth[w] = depth[v] + length(v, w)`. Everything else stays the same.
- **Values other than size.** Any value that is a sum over a subtree (the number of black nodes, the total weight, the number of leaves) uses the same reverse pass, with another starting value than 1 ([[TR-01.05]]).
- **Heights of subtrees.** `height[v] = 1 + max height[child]`, or 0 for a leaf, uses the same reverse pass with a maximum instead of a sum.
- **A visiting order that keeps subtrees together.** If you record the time at which each node is entered and left, the subtree of a node is a continuous block of the order, which makes subtree queries possible ([[TR-04]]).
- **Dynamic programming on trees.** Choosing, for each node, a best option that depends on the options chosen below it, is the next step ([[TR-02]]).

### What to practise next

- Go on to [[TR-01.05]]: simple counting problems that use sizes and depths.
- Write the recursive version, find the smallest path at which it crashes on your machine, then switch to the two-pass version and compare.
- Compute the sum of all depths for a complete binary tree of 15 nodes, by hand and by program.

### Quick recap

- Depth is passed down: `depth[child] = depth[parent] + 1`. Subtree size is passed up: `size[v] = 1 + sum of the children's sizes`.
- A stack search that records the order in which nodes are taken gives an order with every parent before its children.
- Walking that order backwards visits every node after all its descendants, so one loop finishes all sizes.
- The sum of all subtree sizes equals the sum of `depth + 1` over all nodes.
- Cutting the edge above `v` gives groups of `size[v]` and `n - size[v]`.
- Use 64-bit integers for sums, and an explicit stack for deep trees.
