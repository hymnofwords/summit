---
id: TR-06.06
title: "Long paths: sharing tables that are indexed by depth"
level: L7
hard: false
prereqs: [TR-06.05, TR-06.02]
cues: ["dp indexed by depth", "number of vertices at each depth of every subtree", "long-path decomposition", "deepest child", "O(n) instead of small to large", "pairs of vertices at distance k"]
---

> [!story] The family reunion
> At a family reunion, every person wants to know in which generation below them the most people were born. Your own children are generation 1, the grandchildren generation 2, and so on. With a million people in the family tree, nobody can afford to count again for every person.
>
> Each person could keep a list: one number per generation. A parent builds the list from the lists of the children, moved down by one. Copying all of these lists is too expensive. The question of this section is: **whose list can the parent take over without copying?**

### The picture

> [!picture] One long shelf
> Each person needs a row of slots, one per generation. The child with the **longest** row lends its row to the parent. The parent stands one slot further left and writes "1", for itself, into this slot. All other children are poured into the parent's row slot by slot.
>
> | At the reunion | In the program |
> |---|---|
> | the row of slots of `v` | `level[pos[v]], level[pos[v]+1], …` |
> | the child with the longest row | `deep[v]`, the child with the tallest subtree |
> | the parent stands one slot further left | `pos[deep[v]] = pos[v] + 1` |
> | pouring a short row | the loop over `height[c]` slots |

![The deepest child shares its shelf with the parent, moved by one slot; short children are poured in](img/longpath.svg)

### The idea in plain words

Small to large keeps the **largest** child, measured by the number of vertices ([[TR-06.01]]). Here the tables have one entry per depth. So the size that counts is the height, not the number of vertices. Keep the child with the greatest height, and pour the others.

The surprise is the cost. Pouring a child costs its height. Each vertex lies on exactly one "long path", and each long path is poured only once, at its top. So all pouring together costs `n` steps. Not `n log n`: exactly linear.

### A tiny example by hand

The tree with the root 0 and the edges 0-1, 0-2, 1-3, 1-4, 3-5, 5-6, 2-7.

The heights, counted in vertices: 6 has 1, 5 has 2, 3 has 3, 4 has 1, 1 has 4, 7 has 1, 2 has 2, 0 has 5.

The long paths: `0-1-3-5-6` with the length 5, `4` with 1, and `2-7` with 2. Together `5 + 1 + 2 = 8`, all vertices.

| vertex | poured children | its row afterwards |
|:---:|:---:|---|
| 6 | | 1 |
| 5 | | 1 1 |
| 3 | | 1 1 1 |
| 1 | 4, one slot | 1 **2** 1 1 |
| 2 | | 1 1 |
| 0 | 2, two slots | 1 **2** **3** 1 1 |

Vertex 0 has 1, 2, 3, 1 and 1 vertices in the depths 0 to 4. The most are in depth 2. Only three slots were poured in the whole tree.

> [!pause] Which vertices cost pouring steps?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Those on long paths that do not contain the root: 4, 2 and 7. Each of them is poured once, at the top of its path.
>
> </details>

### The precise version

1. Compute the parents and heights in an order that visits parents first. `deep[v]` is a child with the greatest height.
2. Give each vertex a position on one shared shelf. The root's path gets the first `height[0]` slots. The deepest child gets the slot right after its parent. Every other child starts a new path and gets `height[c]` fresh slots.
3. Process the vertices from bottom to top. When `v` is reached, the slots from `pos[v] + 1` on already contain the row of `deep[v]`. Write 1 into `pos[v]`. Pour each other child `c`: add its slot `d` to the slot `d + 1` of `v`.

{{code: TR-06/longpath.main.cpp region=setup}}

All rows together need exactly `n` slots, so one array is enough. No pointers, no moving of vectors.

### Why it works

**The shift is free.** Depth `d` below the child is depth `d + 1` below the parent. Since the child's slots begin one place to the right, the same memory cell has the right meaning for both. Nothing moves.

**Nobody is disturbed.** When the parent writes, it changes the row of its deepest child. That is allowed only because the child has already been answered. So **the row of `v` is valid only at the moment `v` is processed.** Read off the answer then.

**The cost.** Pouring the child `c` costs `height[c]`, the length of the long path that begins at `c`. Each vertex lies on exactly one long path. So the sum over all poured paths is at most `n`.

**In one breath.** Each vertex is poured at most once, together with its whole long path.

### Example problem E1: the fullest generation and pairs at distance k

> **Problem.** For each vertex, print the depth below it with the most vertices, and the smaller depth on a tie. Then print the number of pairs of vertices with exactly `k` edges between them.
>
> Limits: `n ≤ 10^6`.

**From first reading to a plan.** For the first part, keep `widest[v]`, the best depth. The deepest child hands over its own, plus one. A slot can only become the best when it is changed, so it is enough to compare the slots that were poured, and depth 0.

For the second part, count each pair at its highest vertex. When `c` is poured into `v`, a vertex at depth `d` below `c` has the distance `d + 1` to `v`. It needs a partner at depth `k - 1 - d` in the row of `v`, as it was **before** the pouring. So: count first, then pour. That is the same order as in [[TR-06.04]].

The pairs that consist of `v` and a vertex below it on the deep side are counted once at the start, with `mine[k]`.

{{code: TR-06/longpath.main.cpp region=merge}}

> [!pause] Why must the program check `rest < height[v]`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The slots behind the row of `v` belong to other paths. Reading them would count strangers. On the shared shelf no memory error warns you.
>
> </details>

### A second example by hand: pairs at distance 3

In the tree above, `k = 3`. At vertex 1, the row before pouring is `1 1 1 1` for the depths 0 to 3. The entry at depth 3 is vertex 6: the pair (1, 6). Then 4 is poured: its slot 0 needs a partner at depth `3 - 1 - 0 = 2`, which is vertex 5. That is the pair (4, 5). At vertex 0, the row is `1 1 2 1 1`. Depth 3 holds vertex 5: the pair (0, 5). Pouring 2: slot 0 is vertex 2 and needs depth 2, the vertices 3 and 4. Slot 1 is vertex 7 and needs depth 1, vertex 1. So there are three more pairs. The total is 6 ✓.

### Compared with its relatives

| Method | Keep the child with | Cost | Good for |
|---|---|---|---|
| small to large | the most elements | `O(n log n)` | any keys: colours, values |
| sack | the most vertices | `O(n log n)` | global counters, questions about any statistic |
| long paths | the greatest height | `O(n)` | tables indexed by depth only |
| centroid | | `O(n log n)` | paths of all kinds, also weighted |

For counting pairs at a distance of exactly `k`, long paths beat the centroid decomposition: linear, and shorter to write. For "at most `k`", you need prefix sums over the row. They can be kept too, as suffix sums, because adding to a slot near the front changes only the slots before it.

### A second use: rows with a maximum

The rows do not have to hold counts. Suppose each vertex has a weight, and for each depth you want the largest sum on a path down to this depth. Then the deepest child's entries would all have to grow by the weight of `v`. Changing all of them would destroy the linear cost.

The way out is an offset. Store `value - offset[path]`, and add the weight to the offset only. It is the same trick as the sticky note at the top of a lazy tree. With it, long paths solve a family of tasks: "choose `k` vertices so that …, with all distances at least `D`", "the best path with a number of edges between `L` and `R`" (with a segment tree on the shelf), and tree DPs whose state is the distance to the nearest chosen vertex.

A DP with the state "distance to the nearest chosen vertex below" has at most `height[v]` states per vertex. That is the sign: **if the number of states is bounded by the height, think of long paths.**

### A third use: the k-th ancestor in O(1)

Long paths give a well-known trick for ancestors. For each path of length `h`, also store the `h` vertices **above** its top. To find the `k`-th ancestor, jump by the largest power of two that is at most `k`, using a doubling table. The path that you land on has at least that length below you, so the rest of the way lies inside its stored list. The query needs one jump and one lookup. The preparation is `O(n log n)`. For most tasks normal binary lifting is fast enough ([[TR-03.02]]).

### Where the picture breaks

> [!picture] Where the shelf misleads
>
> | The picture suggests | What is true |
> |---|---|
> | every person keeps a list | after the parent has written, the list of the deepest child is gone |
> | the longest row is the largest family | a star with 1,000 leaves has a height of 2; a bare path of 3 vertices is "longer" |
> | a path crosses few long paths | up to about `√n` of them, not `log n`; for path queries use heavy paths ([[TR-07.02]]) |

### Mistakes and misconceptions

> [!watch] Keeping the child with the most vertices
> Child A is a star with 1,000 leaves and the height 2, child B a chain of 500. The table is as long as the **height**. If you keep A, 500 entries of B must be poured. The answers are right, but the linear time is lost. Choose the deepest child.

> [!watch] Reading the row of a child after the parent
> Answers must be taken when the vertex is processed. Questions about `v` have to be attached to `v` in advance.

> [!watch] Pouring before counting
> You pour the short child into the table of the long one, and then count pairs. Now pairs within the same child are also counted, although their path does not pass through `v`. For each child: first compare with the table, then pour.

> [!watch] A deep recursion
> A path with a million vertices breaks a recursive DFS. The code uses an order array instead ([[TR-02.05]]).

> [!watch] Forgetting the vertex itself
> `mine[0] = 1` must be set before the light children are counted, or the pairs of `v` with its descendants are missing.

> [!watch] Not clearing the shelf between two tests
> The places are only added to, never set. In the second test the numbers of the first are still there, and all counts are too large. With one test in the sample nobody notices. Fill the used part with zeros for each test.

> [!watch] Ties in "the fullest generation"
> The best depth of the deep child, plus one, may tie with depth 0 or with a poured slot. Decide once which one wins, and compare in both places.

### Check yourself

**1. Compute by hand.** A path of 5 vertices with the root at one end. How many slots are poured?

<details class="answer">
<summary>Answer</summary>

None. There is only one long path.

</details>

**2. Predict.** A star with the root in the middle and 6 leaves. How many slots are poured?

<details class="answer">
<summary>Answer</summary>

5. One leaf shares its shelf, and the other five are poured with one slot each.

</details>

**3. True or false.** The memory for all rows together is `n` numbers.

<details class="answer">
<summary>Answer</summary>

True. Each long path has as many slots as vertices, and the paths split the tree.

</details>

**4. Find the bug.** `pos[deep[v]] = pos[v]` and the program prints wrong depths.

<details class="answer">
<summary>Answer</summary>

The shift is missing. The child's depth 0 is the parent's depth 1, so its slots must begin one place later.

</details>

**5. Explain it back.** Why is the total cost `n` and not `n log n`?

<details class="answer">
<summary>Answer</summary>

A poured child costs the length of its long path, and that whole path is never poured again as part of another child: further up, only longer rows go on or the row is part of a kept shelf. Each vertex pays once.

</details>

**6. What changes if.** the edges have lengths, and you want pairs at a total distance of exactly `K`?

<details class="answer">
<summary>Answer</summary>

Then the row would be indexed by a distance and not by a depth, and its length is no longer bounded by the height. Use small to large with maps or the centroid decomposition ([[TR-08.03]]).

</details>

**7. Estimate.** `n = 10^6`. What takes the most time?

<details class="answer">
<summary>Answer</summary>

Not the pouring, which is a million additions. Reading the input and walking through the adjacency lists in random order cost more.

</details>

### Change one thing

Every vertex now asks only about the depths up to 10. Predict whether long paths are still needed.

No. Rows of length 11 can be copied for every child: `11 n` steps. Long paths pay when the rows may be long.

### Quick recap

- For tables indexed by depth, keep the child with the greatest height.
- The parent shares the child's memory, moved by one slot.
- Pouring costs the length of a long path, so the total is `O(n)`.
- A row is valid only while its vertex is being processed.
- States bounded by the height are the sign to look for.
