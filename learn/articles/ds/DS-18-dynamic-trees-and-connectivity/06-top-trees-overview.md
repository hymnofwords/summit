---
id: DS-18.06
title: "Top trees (overview) and the static top tree"
level: L7
hard: true
prereqs: [DS-18.02]
cues: ["dynamic programming on a tree with point updates", "change a vertex weight and recompute the tree answer", "dynamic DP without matrices", "what is a top tree", "rake and compress"]
---

A tree DP is easy once. Now the weights **change** and the answer is wanted after every change. Recomputing costs `O(n)` each time. Top trees bring this to `O(log n)`.

### The idea in plain words

A tree can be shrunk to a single piece by repeating two moves:

- **Compress:** two pieces in a row along a path become one longer piece.
- **Rake:** two pieces hanging from the same place become one.

Each piece is a **cluster**. A cluster keeps a small summary, just enough to combine it with a neighbour. If you record the order of the moves, you get a binary tree of clusters: the **top tree**. A vertex change affects only the clusters above it. Make the binary tree shallow and an update touches few of them.

### Two kinds of top tree

A **full top tree** (Alstrup and co-authors) also lets edges be linked and cut. It is long to write. Link-cut trees ([[DS-18.02]]) cover most contest needs when the shape changes.

A **static top tree** is for a tree whose shape never changes. Only values change. It is short, and it is what you will actually use.

### Building it so it stays shallow

1. Split the tree into heavy paths: at each vertex, follow the child with the largest subtree.
2. At each spine vertex, the other children are **light**. Solve each one as its own cluster, then **rake** them together.
3. Along the spine, **compress** the vertex clusters from top to bottom.
4. In steps 2 and 3, always split the list where the **vertex counts** are about equal, not the number of items.

Step 4 matters. Balancing by weight means each time you go up, the cluster grows by a constant factor, or you cross a light edge, which also at least doubles the size. So the depth is `O(log n)`.

### The worked problem

A rooted tree has a weight on every vertex, possibly negative. After each weight change, print the largest sum of a path that **starts at the root and goes down**. Such a path has at least the root.

What must a cluster remember? Think of it as a stretch of spine with everything hanging below.

- `sum`: the total of the spine vertices, needed to walk **through** the cluster,
- `best`: the best path that starts at its top and ends anywhere inside.

Then:

| move | sum | best |
|---|---|---|
| vertex with raked children `c` | `w` | `w + max(0, c.best)` |
| rake `a`, `b` | not used | `max(a.best, b.best)` |
| compress `a` above `b` | `a.sum + b.sum` | `max(a.best, a.sum + b.best)` |

The compress rule says: the best path either stops in the upper part, or walks the whole upper spine and continues into the lower part.

### A small example

A chain with weights `3, -5, 4` from the top. The clusters are `(3, 3)`, `(-5, -5)` and `(4, 4)`. Compress the last two: sum `-1`, best `max(-5, -5 + 4) = -1`. Compress the first with that: sum `2`, best `max(3, 3 + (-1)) = 3`. Stopping at the root is best. Change the middle weight to `-1` and the answer becomes `3 - 1 + 4 = 6`.

### The program

Input: `n q`, the parent of each vertex `1..n-1` (each smaller than the vertex), the weights, then `q` lines `v x` meaning "set the weight of v to x".

{{code: DS-18/top.contest.cpp}}

For very deep trees, replace the recursion in `measure` and `path` with a loop over vertices from `n-1` down to 0.

### Why it works

Each combine rule is exact and needs only the two summaries. So a change at one vertex can only change the summaries of clusters that contain it, which are its ancestors in the top tree. There are `O(log n)` of them. Updates cost `O(log n)` and the query is `O(1)`.

### Using it for your own problem

Ask three questions. What must a path cluster know to be joined below another? What must hanging clusters know to be merged? How does a vertex turn its hanging summary into a path cluster? If all three have constant-size answers, you have an `O(log n)` solution. The same skeleton handles largest independent set, where each summary is a small table of "top chosen or not, bottom chosen or not".

### Common mistakes

- **Balancing by item count.** Ten tiny light children and one huge one would give a deep tree. Split by vertex count.
- **Compressing in the wrong order.** `compress(a, b)` means `a` is **above** `b`. The rule is not symmetric.
- **Raking in the spine vertex itself.** Raked clusters are the light subtrees only. The heavy child continues the spine.
- **Updating only the vertex node.** Recompute every ancestor in the top tree, which is not the same as every ancestor in the original tree.
- **Allowing an empty path.** Here the path must contain the root, so `best` at a vertex starts from its own weight.

### Check yourself

1. Why does compress need `sum` while rake does not?

<details class="answer">
<summary>Answer</summary>

A path can walk through a spine cluster into the next one. Hanging subtrees are alternatives; no path goes through one into another.

</details>

2. Why balance by vertex count?

<details class="answer">
<summary>Answer</summary>

It keeps the depth logarithmic even when one light child is huge and the others are tiny.

</details>

3. Can this structure cut an edge?

<details class="answer">
<summary>Answer</summary>

No. The static version handles value changes only.

</details>
