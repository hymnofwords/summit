---
id: TR-03.03
title: "LCA by lifting"
level: L5
hard: false
prereqs: [TR-03.02]
cues: ["lowest common ancestor", "LCA", "first common boss", "where two paths to the root meet", "nearest common ancestor", "path between two nodes"]
---

> [!story] The two cousins
> Two people in a large family tree ask for their closest common ancestor. One sits eight generations down, the other five. Walking both upward until they collide works, but for a chain of 200,000 generations and many questions it is too slow.
>
> Jumps of doubled length let both cousins leap upward together and stop one step below the meeting point, in about thirty lookups.

The **lowest common ancestor** (LCA) of `a` and `b` is the deepest node that has both in its subtree. The path between `a` and `b` goes up from `a` to the LCA and down to `b`, so the LCA is the key to path questions.

### The picture: two climbers on a mountain

> [!picture] Climbers who may not meet too early
> Two climbers stand on different ledges of one mountain whose paths join on the way up. First the lower one climbs until both are at the same height. Then both jump together, but only when the jump would leave them in **different** places. When no such jump remains, one more step brings them together.
>
> | On the mountain | In the tree |
> |---|---|
> | the two ledges | nodes `a` and `b` |
> | height | depth |
> | climbing to the same height | lifting the deeper node |
> | jumping only if still apart | `up[a][j] != up[b][j]` |
> | the last single step | the parent of the final `a` |

![Nodes 8 and 5 climb towards node 1, where their paths meet.](img/lca.svg)

### The idea in plain words

**Equalise, then jump while different.** After both nodes are at the same depth, either they are the same node (one was an ancestor of the other) or they are distinct. In the second case the LCA is higher. Jumping to where they would coincide tells you the LCA is at or below that point, so skip such jumps. Taking the rest, from large to small, leaves both nodes as children of the LCA.

### A tiny example by hand

Find the LCA of nodes 8 and 5.

> [!pause] Before the table: predict
> How far must node 8 be lifted? Which jump levels will be skipped?

{{trace: TR-03/lca.trace.md}}

Node 8 is lifted by 2 to node 6, at the depth of node 5. Jumps of 4 and 2 would land both on the same node, so they are skipped. The 1-step jump keeps them apart, at nodes 3 and 2. Their parent is node 1.

### The precise version

**Algorithm** `lca(a, b)`**.**
1. Ensure `depth[a] >= depth[b]`, swapping if needed.
2. Set `a = kth(a, depth[a] - depth[b])`.
3. If `a == b`, return `a`.
4. For `j = LOG-1` down to `0`: if `up[a][j] != up[b][j]`, set `a = up[a][j]` and `b = up[b][j]`.
5. Return `up[a][0]`.

{{code: TR-03/lca.teach.cpp region=solve}}

Rules to remember:

1. **Step 3 is essential.** If one node is an ancestor of the other, the loop would jump past it.
2. **Levels go from high to low.**
3. **The test compares targets,** not the current nodes.
4. **Both nodes move together.**

### Why it works

**In one breath.** The loop finds the highest pair of distinct ancestors at equal depth, and their parent is the answer.

**Proof.** After step 2 both nodes have depth `d`. Let the LCA be at depth `h`. Their ancestors at depth greater than `h` differ, and at depth `h` or less they coincide. The nodes must climb exactly `d - h - 1` edges to stand just below the LCA. The loop considers `j` from high to low and takes a jump of `2^j` only if the landing nodes differ, that is, if the landing depth is still greater than `h`. This is the binary expansion of `d - h - 1`, found bit by bit: a bit is taken exactly when the remaining distance is at least `2^j`. So at the end each node is one edge below the LCA.

**Check on the tiny example.** `d = 2`, `h = 0`, so one step remains, which the level-0 jump performs. ✓

### What it costs

`O(log n)` per query: two passes over the levels. Building the table is `O(n log n)`.

| method | build | query | notes |
|:---|:---|:---|:---|
| walk parents | `O(n)` | `O(depth)` | fine for few queries |
| lifting | `O(n log n)` | `O(log n)` | flexible, carries aggregates |
| Euler tour and sparse table | `O(n log n)` | `O(1)` | see [[TR-03.07]] |
| offline Tarjan | near linear | amortised | see [[TR-03.08]] |

### Example problem E1: the cousins

> **Problem.** Tree rooted at 1. Answer `q` queries, each asking for the LCA of `a` and `b`.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: on the star with centre 1, `LCA(2, 3) = 1` and `LCA(4, 4) = 4`.

**Plan.** Build the table once, answer each query with the two phases.

**Testing.** The program was compared with the parent-walking method on random trees with shuffled labels, including chains where one query node is an ancestor of the other.

**Contest version,** which lifts by testing depths instead of subtracting:

{{code: TR-03/lca.contest.cpp region=snippet}}

**Reading the last line.** If the two nodes are equal after lifting, the loop does nothing and `a` is the answer. Otherwise the answer is the parent.

### A version with no depth array

With DFS entry and exit times `tin` and `tout`, "is `u` an ancestor of `v`" is `tin[u] <= tin[v] and tout[v] <= tout[u]`. Then:

1. If `a` is an ancestor of `b`, return `a`; and the reverse.
2. For `j` from high to low: if `up[a][j]` exists and is **not** an ancestor of `b`, set `a = up[a][j]`.
3. Return `up[a][0]`.

Only one node moves, which is short to code. It needs the Euler times, which [[TR-04]] computes.

### Where the root matters

The LCA depends on the root. For three nodes `a, b, r`, the LCA of `a` and `b` when the tree is rooted at `r` is the one of `lca(a, b)`, `lca(a, r)`, `lca(b, r)` that appears an odd number of times, or equivalently the deepest of the three. So a fixed root and three queries answer any root.

In the tiny tree, with root 8: the three values for `a = 4, b = 5` are `lca(4,5) = 2`, `lca(4,8) = 1`, `lca(5,8) = 1`. The odd one out is `2`, which is also the deepest.

### Worked example: how many pairs meet here?

For how many pairs of different nodes is a given node `c` the LCA? Take all pairs inside the subtree of `c` and remove those that stay inside one child.

Root of the tiny tree: the whole tree has 8 nodes, the child subtrees have 3 and 4. So `28 - 3 - 6 = 19` pairs meet at the root. At node 2: subtree 3, children 1 and 1: `3 - 0 - 0 = 3`. At nodes 3, 6, 7: `6 - 3 = 3`, `3 - 1 = 2`, `1 - 0 = 1`. Together `19 + 3 + 3 + 2 + 1 = 28`, so every pair has been counted once. ✓

This count is the core of many sums over all pairs. "Sum of the values of all LCAs" is then one pass over the tree, without a single LCA query. So before you answer `n²` queries, ask whether you can count from the point of view of the **meeting node**.

### Where the picture breaks

> [!picture] Where the climbers stop helping
> Climbing assumes a single path to the top.
>
> | The picture says | What to remember |
> |---|---|
> | paths join once and stay together | in a general graph, paths may split again; LCA is a tree notion |
> | one mountain | in a forest, two nodes may have no common ancestor; check the roots |
> | climbing both is cheap | for millions of queries, `O(1)` methods matter |
> | the summit is fixed | changing the root changes answers, though three queries recover them |

### Mistakes and misconceptions

> [!watch] Skipping the a == b test
> You ask for `LCA(3, 8)`. Node 8 is lifted to the depth of 3 and lands on 3 itself. No jump keeps the two apart, so the last line returns the parent of 3, which is 1. The right answer is 3. Test `a == b` directly after lifting.

> [!watch] Trying small jumps first
> Let the fork be 5 steps above both nodes, so 4 steps are safe. Small first: 1 fits, 2 fits, and now 4 would be too far. You stop after 3 steps, and the parent is not the fork. Large first: 4 fits, 2 and 1 do not. Go from the highest level down.

> [!watch] Comparing the nodes you stand on
> `if (a != b)` is true at 6 and 5, so the 4-step jump is made and both land on 0, outside the tree. The question is where the jump would **end**: jump only if `up[a][j] != up[b][j]`.

> [!watch] Forgetting to swap
> For the query (5, 8), node 5 has depth 2 and node 8 depth 4. If you always lift `a`, the difference is -2, whose bits are nearly all set, and the jumps leave the tree. Swap first, so that `a` is the deeper one.

> [!watch] Forest without a check
> In a forest both climb to `0`, and `0` is printed as if it were a node.

> [!watch] Levelling with weighted depth
> Node 8 is 15 kilometres from the root and node 5 is 11. Lifting 8 by the difference 4 leads to the root, not to the level of 5. The table counts **edges**. Keep two arrays: depth in edges for the jumps, distance in weights for the answer.

> [!watch] Keeping the answer when the root changes
> With root 1, `LCA(8, 5)` is 1. With root 3, it is 3, since 3 lies on the path between them. The table belongs to one root. You need no new table for another root `r`: of `LCA(a, b)`, `LCA(a, r)` and `LCA(b, r)`, take the deepest.

### Check yourself

**1. Predict.** `LCA(4, 5)` in the tiny tree?

<details class="answer">
<summary>Shared parent</summary>

Node `2`. Both 4 and 5 are its children, so their ways up meet after one step.

</details>

**2. True or false.** `LCA(a, a) = a`.

<details class="answer">
<summary>Step 3</summary>

True. A node counts as its own ancestor, and no other common ancestor is deeper.

</details>

**3. Find the bug.** The function returns `a` at the end, not `up[a][0]`.

<details class="answer">
<summary>Where do the nodes stand?</summary>

When the nodes differ after the jumps, both stand one edge **below** the fork. So the answer is `up[a][0]`. Only if they met after levelling is it `a` itself.

</details>

**4. What changes if...** you need the child of the LCA on the side of `a`?

<details class="answer">
<summary>Stop one step early</summary>

It is the final position of `a`, one edge below the LCA. This works only if neither node is an ancestor of the other.

</details>

**5. Compute by hand.** `LCA(8, 4)`.

<details class="answer">
<summary>Different branches</summary>

Node `1`: 4 lies in the branch of 2, and 8 in the branch of 3.

</details>

**6. Explain it back.** Why skip a jump whose targets coincide?

<details class="answer">
<summary>Lowest, not any</summary>

The common target is a common ancestor, but perhaps not the lowest one. If you stay below it, the last step leads to the lowest.

</details>

### Worked example: a second trace, with an ancestor pair

Find `LCA(8, 3)`. Depths are 4 and 1, so node 8 is lifted by 3: one step to 7, then two steps to 3. Now `a == b == 3`, and the answer is returned at step 3 without entering the loop. Without that test the loop would compare `up[3][j]` with `up[3][j]`, find them always equal, skip every level, and return the parent of 3, which is node 1. That is the classic wrong answer.

Find `LCA(4, 5)`. Depths are equal. Level 2: both targets 0, skip. Level 1: both 1, skip. Level 0: both 2, skip. No jump happens, the nodes stay at 4 and 5, and their parent, 2, is returned.

### Worked example: the loop as binary search

The second phase is a binary search for the number of steps `s` such that the ancestors still differ. Call "the `s`-th ancestors differ" the property. It is true for small `s` and false from some point on. We want the largest `s` where it is true, and building `s` bit by bit from the top finds it. The LCA is one step above. Any monotone property on the path to the root can be searched in the same way.

### Questions that reduce to LCA

- **Distance** between two nodes, in the next section.
- **Is** `x` **an ancestor of** `y`**?** Exactly when `lca(x, y) = x`.
- **Do two paths share a node?** Paths `a-b` and `c-d` intersect exactly when the LCA of one path lies on the other path.
- **The first node on the path from** `u` **to the path** `a-b` is the deepest of `lca(u, a)`, `lca(u, b)`, `lca(a, b)`.

Take `u = 4` and the path `5 - 8`. The three values are `lca(4,5) = 2`, `lca(4,8) = 1` and `lca(5,8) = 1`. The deepest is `2`, which is indeed the first node of the path reached from node 4.

### Change one thing

Ask for the LCA of a whole set of nodes. Predict a method. Fold the two-node LCA over the list: the LCA of a set is `lca(lca(a, b), c)` and so on. With Euler times it is enough to take the nodes with smallest and largest entry time.

### Variants and extensions

- **Distances and values on paths.** They follow in the next two sections ([[TR-03.04]], [[TR-03.05]]).
- **Another root.** The LCA for root `r` is the deepest one of `lca(a, b)`, `lca(a, r)` and `lca(b, r)`.
- **Virtual trees** built from a set of nodes and their LCAs.
- **Binary search** on depth with the ancestor test.

### What to practise next

- Trace `LCA(8, 4)` and `LCA(7, 3)`.
- Implement the version with entry and exit times.
- Continue with distances.

### Quick recap

- Level the depths; if equal, done.
- Jump from big to small while targets differ.
- The parent of the final node is the LCA.
- `O(log n)` per query.
