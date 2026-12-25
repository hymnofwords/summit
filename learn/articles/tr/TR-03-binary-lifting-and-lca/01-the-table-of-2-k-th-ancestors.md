---
id: TR-03.01
title: "The table of 2^k-th ancestors"
level: L5
hard: false
prereqs: [TR-01]
cues: ["binary lifting table", "2^k-th ancestor", "jump pointers", "up[v][j]", "preprocess ancestors", "many queries on a rooted tree", "doubling technique"]
---

> [!story] The family tree archivist
> An archivist keeps a family tree of 200,000 people. Visitors keep asking questions such as "who is my ancestor 100,000 generations up?" Following parent links one at a time takes 100,000 steps for each question, and there are thousands of visitors.
>
> The archivist adds a few cards per person: the parent, the grandparent, the great-great-grandparent, and so on, doubling each time. Eighteen cards per person are enough. Any question is now answered in at most eighteen hops.

A rooted tree gives every node a parent. Climbing upward one edge at a time is simple and slow. **Binary lifting** stores, for every node, where jumps of length `1, 2, 4, 8, ...` lead. Every other distance is a sum of those powers.

### The picture: express lifts in a tall building

> [!picture] Lifts that only go up by powers of two
> A building has lifts that rise exactly 1, 2, 4, 8 or 16 floors. To rise 13 floors, take 8, then 4, then 1. Each person only needs to know where each lift lands.
>
> | In the building | In the tree |
> |---|---|
> | your floor | the node `v` |
> | a lift of `2^j` floors | the `2^j`-th ancestor |
> | where it lands | `up[v][j]` |
> | two 4-floor rides | one 8-floor ride |
> | no floor above the roof | the marker `0` |

![A tree of eight nodes; from node 8, jumps of one, two and four steps reach nodes 7, 6 and 1.](img/jumps.svg)

### The idea in plain words

**A long jump is two half jumps.** The 8th ancestor of `v` is the 4th ancestor of the 4th ancestor of `v`. So if all jumps of length `2^(j-1)` are known, every jump of length `2^j` takes two lookups. Fill the table level by level, starting from parents.

Nodes that run out of ancestors are marked `0`, a node that does not exist. The rule "the ancestor of nothing is nothing" lets the recurrence run without special cases.

### A tiny example by hand

The tree has edges `1-2, 1-3, 2-4, 2-5, 3-6, 6-7, 7-8` and root `1`.

> [!pause] Before the table: predict
> What is in the "2 steps" column for node 8? What about "4 steps" for node 7?

{{trace: TR-03/table.trace.md}}

Node 8 is at depth 4. Two steps up is node 6, four steps up is the root. Node 7 is at depth 3, so a 4-step jump leaves the tree and the cell is `0`.

### The precise version

**Definition.** `up[v][0]` is the parent of `v`, or `0` for the root. For `j >= 1`:
`up[v][j] = up[ up[v][j-1] ][ j-1 ]`, with `up[0][j] = 0`.

**Order of filling.** Either fill all `j = 0` first, then all `j = 1`, and so on; or visit nodes from the root downward, so that every ancestor's row is complete before its descendants.

{{code: TR-03/table.teach.cpp region=solve}}

Rules to remember:

1. **The sentinel** `0` **must map to** `0` at every level. Zero-initialised arrays do this for free.
2. `LOG` **must satisfy** `2^LOG > n`**.** Seventeen covers `n` up to 131,071; use 18 or 20 for larger trees.
3. **Do not recurse 200,000 deep.** Walk the tree with a queue or an explicit stack.
4. **The first loop order is over** `j`**,** the second over nodes, when you fill level by level.

### Why it works

**In one breath.** A jump of `2^j` is exactly two jumps of `2^(j-1)` placed end to end.

**Proof by induction on** `j`**.** For `j = 0` the table holds parents by definition. Suppose it is correct for `j - 1`. Climbing `2^j` edges means climbing `2^(j-1)` edges to some node `w`, then `2^(j-1)` more. The first part is `up[v][j-1] = w`, the second `up[w][j-1]`. If the tree ends during either part, the result is `0`, because the sentinel row is all zeros.

**Why top-down order works.** In BFS order every ancestor of `v` was processed earlier, so `up[up[v][j-1]][j-1]` reads a finished row.

**Check on the tiny example.** `up[8][2] = up[up[8][1]][1] = up[6][1] = 1`. ✓

### What it costs

Time and memory are `O(n log n)`. For `n = 2 * 10^5` and 18 levels that is 3.6 million integers, about 14 MB. Building takes a few milliseconds.

| `n` | levels | integers |
|:---|:---:|:---:|
| 1,000 | 10 | 10,000 |
| 100,000 | 17 | 1.7 million |
| 1,000,000 | 20 | 20 million |

### Example problem E1: the archivist's card

> **Problem.** For a tree rooted at 1, answer `q` questions: which node is the `2^j`-th ancestor of `v`? Print `-1` if it does not exist.
>
> Limits: `1 ≤ n, q ≤ 10^5`, `0 ≤ j ≤ 16`.
>
> Example: on the chain `1-2-3-4-5`, the question `v = 5, j = 1` gives `3`.

**Plan.** Read the edges, order the nodes from the root, fill the table, answer by one lookup.

**Testing.** The program was compared with a brute force that climbs parents one at a time, on random chains, random trees and near-chains with shuffled labels.

**Contest version,** filling level by level:

{{code: TR-03/table.contest.cpp region=snippet}}

**Level-first versus node-first.** The contest version swaps the two loops: the outer loop is over `j`. That keeps memory access in one row of the table at a time, which is friendlier to the cache.

### Two ways to lay out the table

`up[j][v]` (level first) and `up[v][j]` (node first) store the same numbers. Level first is faster to build. Node first is faster when one query reads many levels of the same node. For `10^5` nodes the difference is small; pick one and keep the index order straight.

A third option uses only one parent array plus one "jump" pointer per node, built so that jump lengths follow a skew pattern. It saves memory and answers in `O(log n)`, at the price of harder code. It is worth knowing that it exists.

### What else can ride on the jumps

The table stores positions. The same recurrence can carry anything that combines: the sum of weights on the jump, the largest edge, the smallest value, or a matrix. `best[v][j] = combine(best[v][j-1], best[up[v][j-1]][j-1])`. Section [[TR-03.05]] uses this with the maximum.

The idea is not special to trees. It works for any "next" function, which is section [[TR-03.06]], and it is the same doubling as in the sparse table.

### Two pointers per node instead of eighteen

If memory is tight, there is a table with only **one** extra pointer per node. Let `jump` of the root be the root. For a new node `v` with parent `p`, compare two jumps that follow one another: from `p` to `jump[p]`, and from there to `jump[jump[p]]`. If both are equally long, `jump[v]` goes to the end of the second one. Otherwise `jump[v] = p`.

On a chain with depths 0, 1, 2, … the jumps from depth 1 to 7 lead to `0, 1, 0, 3, 4, 3, 0`. To climb, take the jump if it does not go too far, and the parent otherwise. That still takes only `O(log n)` steps. The code is short, and nodes can be added at any time.

### Where the picture breaks

> [!picture] Where the lifts stop helping
> The lifts assume the building does not change.
>
> | The picture says | What to remember |
> |---|---|
> | lifts are built once | if parents change, the table must be rebuilt, or a different structure used |
> | there is one way up | on a general graph there are many paths; the method needs a single successor |
> | only upward | going down needs a different idea, such as an Euler tour |
> | each card is cheap | with a million nodes the table is large; consider heavy-light decomposition, [[TR-07]] |

### Mistakes and misconceptions

> [!watch] Filling node by node in input order
> In the chain 1, 3, 2, node 2 hangs below node 3. If you fill all levels of node 2 first, `up[3][0]` is still 0, and `up[2][1]` becomes 0 instead of 1. Fill level by level, or visit parents before children, as a breadth-first walk does.

> [!watch] Using -1 as the missing marker
> `up[-1][j]` reads outside the array. Use node `0` with a zero row.

> [!watch] LOG too small
> With `n = 2 * 10^5` and `LOG = 17`, jumps of up to 131,071 exist, and a chain of length 200,000 needs more. Choose `2^LOG > n`.

> [!watch] Recursing along a chain
> In a tree that is one line of 200,000 nodes, the walk calls itself 200,000 times. The call stack may end before the walk does, and the program stops without a message. Use a queue: it visits parents before children, which is the order the table needs.

> [!watch] Confusing the index order
> `up[j][v]` and `up[v][j]` compile alike and mean different things. An out-of-range index may still return a plausible number.

> [!watch] Forgetting that the input tree is undirected
> The line `5 2` does not say that 5 is the parent. If you write `parent[2] = 5`, but the root is on the side of 2, the jumps lead down the tree. Store the edge in both lists. The walk from the root decides who is the parent.

> [!watch] Making the root its own parent
> It looks tidy, since no jump ever leaves the tree. But then "8 steps up from node 8" gives node 1, although node 8 has only four ancestors, and you cannot see that the jump was too long. Let the root point to 0, and let 0 point to 0.

### Check yourself

**1. Predict.** On a chain `1-...-9`, what is `up[9][3]`?

<details class="answer">
<summary>Climb eight</summary>

Node `1`. A jump of `2^3 = 8` steps leads from 9 to the top of the chain.

</details>

**2. True or false.** The table for the root is all zeros.

<details class="answer">
<summary>Who is above the root?</summary>

True: it has no parent, and nothing's ancestors are nothing.

</details>

**3. Find the bug.** `up[v][j] = up[v][j-1] + up[v][j-1]`.

<details class="answer">
<summary>Ancestors are not distances</summary>

The second jump must start from the node reached: `up[up[v][j-1]][j-1]`.

</details>

**4. What changes if...** the root is node 7?

<details class="answer">
<summary>Orientation</summary>

Start the walk at 7. All parents on the way from 7 to the old root turn round, so depths and jumps must be computed again.

</details>

**5. Compute by hand.** Levels needed for `n = 10^6`.

<details class="answer">
<summary>Powers of two</summary>

`2^19 = 524,288` is too small; `2^20` exceeds `10^6`, so 20 levels.

</details>

**6. Explain it back.** Why is `0` a safe sentinel?

<details class="answer">
<summary>Fixed point</summary>

Every jump from `0` returns `0`, so once lost, a climb stays lost.

</details>

### Worked example: building the rows by hand

Take the chain part of the tiny tree: `1 - 3 - 6 - 7 - 8`. Level 0 holds parents: `8 -> 7`, `7 -> 6`, `6 -> 3`, `3 -> 1`, `1 -> 0`.

Level 1 is "parent of parent". For node 8, look up node 7's parent in level 0: node 6. For node 7 it is node 3. For node 6 it is node 1. For node 3, the parent is 1 and 1's parent is 0, so the cell is 0.

Level 2 jumps twice through level 1. For node 8, level 1 says node 6, and level 1 of node 6 says node 1. For node 7: level 1 says node 3, and level 1 of node 3 says 0.

Notice that each level is computed **only** from the level below. No parent links are followed one by one. That is where the speed comes from: a level of `n` cells costs `n` operations, whatever the jump length.

### How many levels do you need?

You need every power of two up to the largest depth, which is at most `n - 1`. A safe rule is to pick the smallest `LOG` with `2^LOG >= n`. In code, people often write a constant such as `LOG = 18` or `LOG = 20`. A generous constant costs a little memory and removes a class of bugs.

If depths are known to be small, such as a balanced tree of depth 17, five levels would do. But the worst case is a chain, and test data loves chains.

### Choosing lifting or something else

| you need | good choice |
|:---|:---|
| only LCA, many queries | Euler tour and sparse table |
| k-th ancestor | lifting |
| max or sum on paths, no updates | lifting with aggregates |
| updates on paths | heavy-light decomposition |
| all queries known early, tight memory | offline union-find |

Lifting is the usual first choice because one table serves several jobs.

### Change one thing

Store jumps of length `3^j` instead of `2^j`. Predict the query cost. A distance `k` is written in base 3 with digits up to 2, so up to two jumps per level, fewer levels but more jumps each. Powers of two give the simplest code.

### Variants and extensions

- **More than the ancestor.** Store the smallest or largest edge of each jump, too ([[TR-03.05]]).
- **Offline alternative:** keep the DFS stack and index into it.
- **Ladder and long-path methods** give `O(1)` queries with more work.
- **Functional graphs** use the same table without a root.

### What to practise next

- Fill the table for a chain of 10 by hand.
- Write the level-first build from memory.
- Continue with k-th ancestor queries.

### Quick recap

- `up[v][j] = up[up[v][j-1]][j-1]`.
- Missing ancestors are `0`.
- `O(n log n)` space, built once.
- Fill in BFS order or level by level.
