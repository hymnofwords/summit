---
id: TR-09.07
title: "Tree answers that follow changes: dynamic DP and moving diameters"
level: L8
hard: false
prereqs: [TR-09.02, TR-05.05, ALG-01.04]
cues: ["dynamic DP", "tree DP with point updates", "maximum independent set with changing weights", "diameter of a changing set of vertices", "farthest pair of active vertices", "matrix on heavy paths"]
---

> [!story] The guards' payroll
> In a castle the halls form a tree. A guard may stand in any hall, but never in two neighbouring halls. Each hall has a value, and the captain wants the largest total. This is the take-or-skip DP ([[TR-02.03]]) and it costs one pass.
>
> Now the values change, one hall at a time, 100,000 times. After each change the captain asks again. A change in a deep hall can alter the DP of all halls above it, up to `n` of them. In a long corridor each change would cost a full pass.

### The picture

> [!picture] A chain of command with reports
> Cut the tree into heavy paths ([[TR-07.01]]). Each path is a chain of command and sends one report to the hall above its top. When a value changes, only one entry in its own chain changes. A segment tree rebuilds the chain's report quickly. The report goes one chain up, changes one entry there, and so on. At most `log n` chains are affected.
>
> | In the castle | In the program |
> |---|---|
> | a hall with its side corridors already settled | a card, `single(skip, take)` |
> | a stretch of a chain, seen from outside | a 2 by 2 card |
> | joining two stretches | `join(up, down)` |
> | the report of a chain | the card of the whole path |
> | the old report is replaced by the new one | `now - old` is added at `parent[top]` |

![A change climbs from chain to chain; within a chain the segment tree joins cards](img/moving.svg)

### The idea in plain words

A normal tree DP computes the result of a vertex from its children. The trouble is the length of the way up. **Dynamic DP** splits the children into one heavy child and the light ones. The light children are summed up in two numbers and stored at the vertex. What remains is a DP along the heavy path, from bottom to top. Such a DP on a line is a product of small matrices in the world of "maximum and plus" ([[ALG-01.04]]), and products can be stored in a segment tree.

### A tiny example by hand

Halls 0 to 4 with the values 3, 5, 4, 2, 6. The edges: 0-1, 0-2, 1-3, 1-4.

Without changes: take 0, 3 and 4 for `3 + 2 + 6 = 11`, or 2, 3 and 4 for `4 + 2 + 6 = 12`, or 1 and 2 for 9. The best is 12.

Now set the value of hall 1 to 20. Then 1 and 2 give 24. What did the program have to look at?

The heavy path from the root is `0 - 1 - 3` (or 4). The light children are 2 below 0 and 4 below 1. Hall 1 stores for its light child 4: `skip = 6`, the best of 4 in any state, and `take = 0`, the best of 4 if 4 is not used. The change replaces a single card on the root's path. Halls 2, 3 and 4 are never visited.

> [!pause] What does hall 0 store for its light child 2?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `skip = 4`: if 0 is not used, hall 2 may do what is best for it. `take = 0`: if 0 is used, hall 2 must stay empty.
>
> </details>

### The precise version

For each vertex `v`, over its light children `c` only:

- `skip[v]` = sum of the best values of `c` in any state,
- `take[v]` = sum of the best values of `c` with `c` unused.

A **card** describes a stretch of a heavy path. `best[a][b]` is the best total if the top vertex may be used only when `a = 1` and the bottom vertex only when `b = 1`. For one vertex:

- `a = b = 1`: the larger of `skip[v]` and `take[v] + weight[v]`,
- otherwise: `skip[v]`.

Joining an upper and a lower stretch: the bottom of the upper one and the top of the lower one touch. At most one of the two may be allowed.

{{code: TR-09/moving.main.cpp region=card}}

A change at `v` rewrites its card, computes the new card of the whole path, and passes the difference to the parent of the top:

{{code: TR-09/moving.main.cpp region=climb}}

### Why it works

**The join is right.** An optimal choice on the long stretch does not use both touching vertices. If the bottom of the upper part is unused, it is counted in the case (0, 1); if the top of the lower part is unused, in (1, 0). Every allowed choice is in at least one case, and no case allows a forbidden choice. So the maximum of the two is exact.

**The join can be grouped freely.** The card of a stretch depends only on the stretch. So it does not matter in which order neighbouring parts are joined. That is what a segment tree needs. The order from top to bottom must be kept, however, because the join is not symmetric.

**The climb is short.** From any vertex to the root there are at most `log2 n` light edges ([[TR-07.02]]).

**In one breath.** Light children become numbers, heavy children become a line, and a line fits into a segment tree.

### What it costs

Each change visits `O(log n)` paths with one segment tree walk each: `O(log² n)` joins with 8 additions. For `n = q = 10^5`, a random tree needs far less than the bound. The program above keeps one segment tree for all paths. A separate one per path halves the work. A globally balanced tree reaches `O(log n)`, but contests hardly ever need it.

### Example problem E1: castle guards

> **Problem.** A tree with `n ≤ 10^5` weighted vertices and `q ≤ 10^5` operations "the weight of `v` becomes `x`". After each one, print the largest weight of a set without neighbours. Weights may be negative, and the empty set counts as 0.

**From first reading to a plan.** The DP for one tree is known. There are updates to single vertices and a question about the root. That is the pattern of dynamic DP. Write the static DP first as "vertex plus heavy child", with the light children folded into constants. Then read the matrix off it.

**Testing.** Compare with the full DP after every change on small trees. Test the path, the star and a broom.

### The recipe for any tree DP

1. Write the transition of `v` as a function of the heavy child's states only. All light children must be summed up in a few numbers.
2. Check that a light child's part can be **replaced**. For sums, subtract the old one and add the new one. For maximums, a multiset per vertex is needed, since a maximum cannot be undone.
3. Write the transition as a matrix of size `s` for `s` states. For take-or-skip `s = 2`, for "vertex cover, dominated, waiting" `s = 3`.
4. Heavy paths, a segment tree of matrices, and the climb.

For counting problems use plus and times in place of maximum and plus. A light child that contributes a **factor** can be 0, and then you cannot divide. Store the number of zero factors next to the product of the others.

### Moving diameters

The second tool answers a different question: some vertices are lit, lamps are switched on and off, and after each switch you want the largest distance between two lit vertices.

The key fact is about two sets of vertices. Let `(a, b)` be a farthest pair of the first set and `(c, d)` one of the second. Then the union has a farthest pair among the four vertices `a, b, c, d`. So a set can be summed up in **two vertices**, and two summaries are merged with six distances ([[TR-09.06]] has the facts about diameters behind this).

{{code: TR-09/moving.main.cpp region=lamps}}

The segment tree is built over the vertex **numbers**. The order does not matter at all, since the merge works for any two sets. A switch changes one leaf and `log n` merges, each with four new distances. With LCA in `O(1)` ([[TR-03.07]]) a switch costs `O(log n)`.

> [!pause] What does the program do for the empty set and for a single lamp?
>
> <details class="answer">
> <summary>Answer</summary>
>
> An empty node has the marker -1, and the merge returns the other side. A single lamp is the pair `(v, v)` with the distance 0.
>
> </details>

The same summary works for many tasks. **Range of vertices:** the diameter of the vertices `l` to `r` is a range query. **Subtree or everything outside it:** use the order of a tour ([[TR-04.02]]); the outside is a prefix plus a suffix. **Changing edge weights:** store four values per stretch of the tour, as a maximum of `depth[a] - 2·depth[l] + depth[b]`. **Farthest lit vertex from `v`:** it is one of the two ends of the diameter.

All of this needs non-negative edge lengths. With negative lengths the fact about the four vertices is false.

### A second example by hand: switching lamps

In the castle tree, switch on 3, then 2, then 4.

| lit | farthest pair | distance |
|---|:---:|:---:|
| 3 | 3, 3 | 0 |
| 3, 2 | 2, 3 | 3 |
| 3, 2, 4 | 2, 3 or 2, 4 | 3 |

3 and 4 are only two apart, both below 1. The way from 2 to 3 is 2-0-1-3 with three edges ✓.

### Where the picture breaks

> [!picture] Where the chain of command misleads
>
> | The picture suggests | What is true |
> |---|---|
> | a report is one number | it is a whole card: the hall above needs to know both cases |
> | the root's card is the root of the segment tree | the segment tree covers all paths; the answer is the query over the root's path |
> | every change is local | a change of the tree's **shape** moves the heavy paths; for that you need link-cut trees ([[DS-18.02]]) |

### Mistakes and misconceptions

> [!watch] Joining in the wrong order
> The upper part must be the left operand. In an iterative segment tree the right-hand parts are collected from the outside in, so each one is joined on the left of what was collected.

> [!watch] Forgetting the old report
> `skip` and `take` are sums. Adding the new report without removing the old one counts the chain twice. Read the old card **before** you change the leaf.

> [!watch] Reading the root of the whole segment tree
> Behind the last vertex of one path, the first vertex of another path stands in the array. In the tree they are not neighbours. A summary over both joins things that do not belong together. Ask only for the range of **one** path.

> [!watch] Bottom ends with a missing child
> The last vertex of a path has no child below. The entry `best[1][1]` allows it to be used freely, so no dummy card is needed. In other formulations a neutral card is needed there.

> [!watch] Comparing only the lengths of two diameters
> Set A has the ends 1 and 2 at distance 3, set B the ends 8 and 9 at distance 4. In the union 1 and 9 may be 12 apart. Compare six distances: the two old ones and the four mixed pairs.

> [!watch] Computing LCA slowly
> Each merge needs four distances. With `O(log n)` per LCA, 10^5 switches cost about 10^5 · 17 · 4 · 17 steps. That is still fine; an extra factor is not.

> [!watch] Choosing this tool too early
> If all changes are known in advance, or if only few vertices matter per question, a virtual tree is easier ([[TR-09.01]]).

### Check yourself

**1. Compute by hand.** What is the card of a single hall with the value 7 and no light children?

<details class="answer">
<summary>Answer</summary>

`best[1][1] = 7`, the other three entries are 0.

</details>

**2. Compute by hand.** Join two such halls with the values 7 and 5. What is `best[1][1]`?

<details class="answer">
<summary>Answer</summary>

The larger of `up[1][0] + down[1][1] = 0 + 5` and `up[1][1] + down[0][1] = 7 + 0`. So 7.

</details>

**3. True or false.** After a change, all ancestors get new DP values stored.

<details class="answer">
<summary>Answer</summary>

False. Only the parents of path tops on the way up are changed, at most `log n` of them. The values of the other ancestors exist only implicitly, inside the cards.

</details>

**4. Find the bug.** For a star with the centre as root, each change of a leaf takes linear time.

<details class="answer">
<summary>Answer</summary>

The light children are summed again from scratch at the centre. Add the difference between the new and the old report instead.

</details>

**5. Explain it back.** Why may the segment tree of lamps use an arbitrary order of the vertices?

<details class="answer">
<summary>Answer</summary>

The merge fact holds for any two sets. Nothing in it uses that the vertices are neighbours or lie in one subtree.

</details>

**6. What changes if.** you also want the DP value of an arbitrary vertex `v`, not only of the root?

<details class="answer">
<summary>Answer</summary>

Query the stretch from `v` to the bottom of its heavy path. The result is the DP of `v`'s subtree.

</details>

**7. Estimate.** `n = q = 10^5`. How many joins does one change need at most, roughly?

<details class="answer">
<summary>Answer</summary>

About 17 paths with 17 joins for the update and up to twice 34 for the two queries: below 1,500. In real trees there are only a few paths, so it is closer to a hundred.

</details>

### Change one thing

Guards may now stand in neighbouring halls, but not in three halls in a row along a path. Predict what changes in the card.

The end of a stretch must tell how many used halls in a row lie at the border: 0, 1 or 2. The card becomes 3 by 3, and light children must report the same three cases. The climb stays the same.

### Quick recap

- Dynamic DP: light children become constants, the heavy path becomes a product of small matrices.
- A change climbs over at most `log n` light edges, with one segment tree update per path.
- Replace old reports by new ones; for maximums keep a multiset.
- The farthest pair of a union lies among the four ends of the two farthest pairs.
- So diameters can be stored in a segment tree over any order of the vertices.
