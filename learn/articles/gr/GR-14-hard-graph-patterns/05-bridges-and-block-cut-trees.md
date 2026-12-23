---
id: GR-14.05
title: "Bridges and block-cut trees"
level: L8
hard: false
prereqs: [GR-14.04]
cues: ["bridges", "articulation points", "block-cut tree", "2-edge-connected components", "augmenting connectivity"]
---

> [!story] The flood plan
> An island has villages and roads. All villages are connected. In a storm, **one** road may be flooded. How many new roads must be built at least so that after the loss of any single road all villages can still reach each other?
>
> Some roads are harmless: there is a way round. Others are the only connection between two parts, a **bridge** in the sense of graph theory. Only these are a danger. And a clever new road can secure many bridges at once: all those that lie on the way between its ends.

### The picture: islands of safety on a tree

> [!picture] Shrink what is already safe
> Villages that remain connected after any single loss form a safe region. Draw each region as one point. What remains are the bridges, and they form a tree.
>
> | On the island | In the program |
> |---|---|
> | a safe region | a 2-edge-connected component |
> | a critical road | a bridge, `low[to] > in[v]` |
> | the shrunken map | the bridge tree |
> | a region with only one bridge | a leaf |
> | a new road between two regions | closes a cycle and secures the whole tree path |

![Each new road takes care of two leaves](img/bridges.svg)

### The idea in plain words

Every leaf of the tree needs a new road, since its only bridge must get an alternative. One road has two ends, so it serves at most two leaves. So with `L` leaves, at least `L/2` roads are needed, rounded up. And if you connect the leaves cleverly, this is enough.

### A tiny example by hand

A star: village 0 in the middle, three villages round it.

{{trace: GR-14/bridges.trace.md}}

Three leaves need `⌈3/2⌉ = 2` new roads.

> [!pause] Predict first
> How many are needed for a path with 10 villages?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One, between the two ends. It turns the path into a ring.
>
> </details>

### The precise version

1. A depth-first search gives each vertex a time `in[v]`. `low[v]` is the smallest time that can be reached from the subtree of `v` using at most one edge back.
2. The tree edge `v → to` is a bridge exactly when `low[to] > in[v]`.
3. Remove the bridges. The remaining components are the safe regions.
4. Let `L` be the number of regions with exactly one bridge. If there is only one region: answer 0. Otherwise `(L + 1)/2`, rounded down.

{{code: GR-14/bridges.teach.cpp region=solve}}

The search skips only the edge with the **number** by which it came, not every edge to the parent. So two parallel roads are recognised as safe.

### Why it works

**Why bridges form a tree.** If the shrunken graph had a cycle, no edge of this cycle would be a bridge.

**At least `⌈L/2⌉`.** For each leaf, a new road must end in this region. Each road has two ends.

**At most `⌈L/2⌉`.** Choose a root that is not a leaf (for `L = 2` with only two regions, connect them with each other). Write down the leaves in the order in which a depth-first search meets them: `l_1, …, l_L`. Let `h = ⌊L/2⌋`. Connect `l_i` with `l_(i+h)` for `i = 1 … h`, and if `L` is odd, `l_L` with `l_1`. Now consider any bridge. Below it lie the leaves of one interval `l_a, …, l_b`, not all leaves. If the interval is short, the partner of `l_a` lies outside. If it has more than `h` leaves, then the leaves outside are fewer than `h + 1`, and one of them has its partner inside. In each case a new road crosses the bridge, so it lies on a cycle.

**In one breath.** Connect each leaf with the one half a round further, and no bridge has both ends of all its roads on one side.

**Check on the tiny example.** `L = 3`, `h = 1`: roads 1–2 and 3–1. Each of the three bridges is now on a cycle. ✓

### What it costs

`O(n + m)`.

One walk finds the bridges, the cut vertices and the blocks together. For a connected graph the block-cut tree has at most `2n − 1` nodes. After that, a question such as "must every route pass `v`?" is a question about a path in a tree. It costs `O(log n)` with binary lifting.

### Example problem E1: the flood plan

> **Problem.** A connected graph is given. Print the smallest number of edges whose addition leaves no bridge.
>
> Limits in the local tests: `n ≤ 7`. Loops and parallel edges are possible.
>
> Example: a star with three leaves gives 2; a ring gives 0.

**From first reading to a plan.** "After the loss of **any** single edge" leads to bridges. "Fewest new edges" leads to the leaves of the tree.

**Testing.** All sets of additional edges are tried, in order of size. Each result is checked by deleting every single edge.

{{code: GR-14/bridges.contest.cpp region=snippet}}

### A larger example, step by step

Seven villages, with the roads 0–1, 1–2, 2–0, 2–3, 3–4, 4–5, 5–3 and 0–6. The search starts at 0 and takes the roads in this order.

| Village | `in` | `low` | reason |
|:---:|:---:|:---:|---|
| 0 | 0 | 0 | start |
| 1 | 1 | 0 | through 2 |
| 2 | 2 | 0 | road 2–0 leads back |
| 3 | 3 | 3 | nothing leads above 3 |
| 4 | 4 | 3 | through 5 |
| 5 | 5 | 3 | road 5–3 leads back |
| 6 | 6 | 6 | no other road |

Now compare for each tree edge. For 2–3: `low[3] = 3 > in[2] = 2`, a bridge. For 0–6: `6 > 0`, a bridge. For 3–4: `low[4] = 3 > 3` is false, so it is safe.

The regions are {0, 1, 2}, {3, 4, 5} and {6}. The tree is a path with three regions, so `L = 2`, and one new road is enough: from 6 to one of 3, 4, 5. A road from 6 to 2 would secure only one of the two bridges.

### The same for vertices: the block-cut tree

Now a whole **village** may fail. A village whose loss disconnects the others is an **articulation point**. A **block** is a largest part without an articulation point of its own. Blocks can share articulation points, so they cannot be shrunk to points.

**The construction.** Take a round vertex for each village and a square one for each block. Connect a village with all blocks that contain it. The result is a tree, for a connected graph.

**What it can do.**

- *Must every way from `a` to `b` pass through `c`?* Exactly when `c` lies on the path from `a` to `b` in this tree.
- *How many villages are unavoidable between `a` and `b`?* The number of round vertices on the tree path.
- *Which villages lie on some path without repetition from `a` to `b`?* All villages of the square vertices on the path. Give each square the value "size of the block" and each round vertex −1, and add along the path.
- *How many pairs lose each other if `c` fails?* For the subtrees at `c` with the sizes `s_1, s_2, …`: the sum of `s_i·s_j` over all pairs.

In code, a block is taken from the stack when `low[to] >= in[v]`. Note the difference: **greater** for bridges, **greater or equal** for articulation points. A cycle that closes exactly at `v` saves the edge but not the vertex `v`.

> [!pause] Quick check
> Two triangles share exactly one village. How many bridges, articulation points and blocks are there?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No bridge, one articulation point (the shared village), two blocks.
>
> </details>

### Queries on the bridge tree

With the tree and lowest common ancestors ([[TR-03]]), many questions take `O(log n)` each:

- **How many bridges lie between `a` and `b`?** The distance of their regions in the tree.
- **How many bridges remain if a road from `a` to `b` is added?** All bridges minus this distance.
- **Where does one new road help the most?** Between the two ends of a longest path in the tree.
- **Roads are added one after another.** Merge regions along the tree path with a DSU. Each bridge disappears at most once, so everything together is almost linear.

### Directing the roads

All roads are to become one-way so that everyone can still reach everyone. That is possible exactly when there is no bridge (Robbins). The construction: direct tree edges of the depth-first search downwards and all other edges upwards. If bridges exist, the largest group that remains connected both ways is the largest safe region.

### Where the picture breaks

> [!picture] Where the island differs
> The formula is about edges, one loss and free choice of new roads.
>
> | The picture suggests | What is true |
> |---|---|
> | all new roads are allowed | with a list of possible roads and prices, the problem is hard in general |
> | two losses are handled in the same way | for two edges, triples and random hashing are needed; see [[GR-08.05]] |
> | the island is connected | with several parts, isolated regions and single leaves need their own formula |
> | safe against lost roads = safe against lost villages | two triangles with a common village are safe only against lost roads |

### Mistakes and misconceptions

> [!watch] Skipping the parent by its vertex number
> With two parallel roads between 0 and 1, the second is a way round. If every edge to the parent is skipped, the program reports a bridge.

> [!watch] Using `>=` for bridges
> In a triangle, the last edge returns to the start: `low = in[v]`. With `>=`, the first tree edge would be called a bridge.

> [!watch] Rounding down
> For `L = 3`, `3/2 = 1` in integers. One road leaves one leaf alone. Write `(L + 1)/2`.

> [!watch] Forgetting the case without bridges
> A ring has one region and no leaf, so `(0 + 1)/2 = 0`: correct by luck. But a program that counts regions with **at most** one bridge as leaves returns 1.

> [!watch] Counting villages with one road
> Two rings are joined by a bridge. No village has only one road, so you find 0 leaves and say "nothing to build". After shrinking, the tree has two leaves, and one road is needed. Count the leaves of the **shrunk** tree.

> [!watch] The root as an articulation point
> The rule `low[to] >= in[v]` is always true at the root. The root is an articulation point only if it has at least two children in the search tree.

> [!watch] `low[v] = min(low[v], low[to])` for edges back
> For bridges this does no harm. For articulation points it is wrong: a path could then use two back edges through an ancestor. Use `in[to]`.

### Check yourself

**1. Compute by hand.** A tree with 5 leaves: how many new roads?

<details class="answer">
<summary>Answer</summary>

3. Each road serves at most two leaves, so `5 / 2`, rounded up.

</details>

**2. Predict.** A ring of 4 villages, and at each of two opposite villages hangs one more village. How many new roads?

<details class="answer">
<summary>Answer</summary>

One region with two bridges, and two leaves. One road between the two outer villages.

</details>

**3. True or false.** If a graph has no articulation point and at least three vertices, it has no bridge.

<details class="answer">
<summary>Answer</summary>

True. At least one end of a bridge would have another neighbour and would be an articulation point.

</details>

**4. Find the bug.** A program decides "all ways from `a` to `b` pass `c`" by testing whether `c` is an articulation point.

<details class="answer">
<summary>Answer</summary>

`c` may separate other villages, but not `a` from `b`. It must lie **on the tree path** between them.

</details>

**5. What changes if.** the new roads must be **printed**, not only counted?

<details class="answer">
<summary>Answer</summary>

Take one village from each leaf region, in the order of the depth-first search from an inner region, and connect `l_i` with `l_(i+h)`.

</details>

**6. Compute by hand.** A star with a middle and 4 villages: how many pairs of villages lose each other if the middle fails?

<details class="answer">
<summary>Answer</summary>

The subtrees have the size 1 each: `6` pairs.

</details>

**7. Explain it back.** Why does each new road help only on the tree path between its ends?

<details class="answer">
<summary>Answer</summary>

It closes a cycle there. All bridges on this path are now on a cycle. The other bridges are not part of it.

</details>

### Change one thing

You may build exactly **one** new road and want as few bridges as possible afterwards. Predict the algorithm.

Compute the bridge tree and its longest path (two searches). Connect the regions at its ends. The number of bridges falls by the length of this path.

### Quick recap

- Bridges: `low[to] > in[v]`; skip the arriving edge by its number.
- Shrink the safe regions: a tree of bridges remains.
- `⌈L/2⌉` new edges remove all bridges; pair the leaves half a round apart.
- For the loss of vertices: round and square vertices form the block-cut tree.
- Questions about "every way" become questions about tree paths.
