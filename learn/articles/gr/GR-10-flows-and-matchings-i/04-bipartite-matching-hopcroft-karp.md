---
id: GR-10.04
title: "Bipartite matching and Hopcroft–Karp"
level: L6
hard: false
prereqs: [GR-10.03]
cues: ["assign each worker at most one job", "pair up two groups", "largest number of pairs", "bipartite matching", "Kuhn augmenting path", "Hopcroft Karp", "grid domino tiling"]
---

> [!story] The last shift swap
> Three volunteers, three tasks. Each volunteer can do only some of them. The organiser hands out tasks first come, first served, and ends with one volunteer idle and one task undone, even though that volunteer could not do that task.
>
> The fix is a chain of swaps: one person moves to another task, freeing theirs for someone else, and so on until the chain ends at a task nobody holds.
>
> One successful chain adds exactly one pair.

A graph is **bipartite** when its vertices split into a left group and a right group with edges only between groups. A **matching** is a set of edges that share no endpoint. This lesson finds the largest one, first with Kuhn's single-path method and then with **Hopcroft–Karp**, which handles many paths at once.

### The picture: a chain of swaps

> [!picture] Musical chairs with a free chair at the end
> A free person asks for a chair. If it is taken, the sitter looks for another one, and the request travels on until it reaches an empty chair.
>
> | In the picture | In the algorithm |
> |---|---|
> | a person | left vertex |
> | a chair | right vertex |
> | a possible seat | edge |
> | currently sitting | matched edge |
> | the chain of requests | augmenting path |
> | ends at an empty chair | path ends at a free right vertex |

![A matching of size three](img/matching.svg)

### The idea in plain words

An **alternating path** starts at a free left vertex and switches between edges outside the matching and edges inside it. If it ends at a free right vertex it is **augmenting**: flip every edge on it, and the matching grows by one. A matching is maximum exactly when no augmenting path exists.

This is max flow in disguise. Add a source joined to every left vertex and a sink joined from every right vertex, all capacities 1. Flipping the path is pushing one unit along a residual path, and the backward residual edges are the matched pairs being undone.

Kuhn searches once from each left vertex with depth first search. Hopcroft–Karp first runs one breadth first search from all free left vertices together, then collects as many shortest augmenting paths as it can before searching again.

### A tiny example by hand

Left a, b, c and right x, y, z. a likes x; b likes x and y; c likes y and z. Suppose b is served first and takes x.

> [!pause] Before the table: predict
> When a then asks for x, what has to happen?

> [!pause] Why one is enough
> After Kuhn fails from a free vertex u, can a later augmentation create a path from u?

<details class="answer">
<summary>Then check</summary>

No. It can be shown that a vertex with no augmenting path stays that way, so Kuhn tries every left vertex exactly once.

</details>

{{trace: GR-10/matching.trace.md}}

The path a, x, b, y has three edges: unused, used, unused. Flipping it gives a two pairs where there was one. Then c takes z directly.

### The precise version

Store adjacency only for the left side, and for every vertex its partner or -1. The breadth first search labels left vertices by the number of matched steps from a free one. The depth first search may move from u to the partner w of a neighbour only when w is one label deeper, and it marks u dead when all neighbours fail.

{{code: GR-10/matching.teach.cpp region=solve}}

Rules to remember:

1. Edges go from left to right only.
2. BFS starts from every free left vertex at once.
3. A free right vertex means an augmenting path exists.
4. DFS follows labels that increase by one.
5. Mark a failed vertex so it is not retried in this phase.

### Why it works

**In one breath.** Flipping an augmenting path adds one pair, a matching with no augmenting path is maximum, and taking shortest paths in batches limits the phases to about the square root of the vertex count.

**In more detail.** Flipping turns the path's unused edges into used ones. A path with k used edges has k + 1 unused ones, and its ends were free, so the result is still a matching and has one more edge.

Conversely, take a matching M and a larger one N. Look at the edges in exactly one of them. Each vertex meets at most one of each, so these edges form paths and cycles that alternate. Cycles and even paths hold equally many of each. Since N is larger, some path has more N edges than M edges: it starts and ends with N edges at vertices free in M. That is an augmenting path for M.

For Hopcroft–Karp, after all shortest paths of length L are blocked, the next shortest is longer. After about the square root of V phases, paths are at least that long, and since the remaining disjoint augmenting paths cannot all be long, only about the square root of V of them remain.

**Check on the tiny example.** In the tiny example the matching went from 1 to 2 by one path of length 3, then to 3 by a path of length 1.

### What it costs

Kuhn is O(V E): one O(E) search per left vertex. Hopcroft–Karp is O(E V^(1/2)). With 500 vertices a side Kuhn is fine; with 100000 use Hopcroft–Karp.

### Example problem E1: as many pairs as possible

> **Problem.** l applicants and r positions; m pairs say which applicant qualifies for which position. Each applicant takes at most one position and each position at most one applicant. Print the most positions that can be filled.
>
> Limits: l and r up to 100000, m up to 200000.
>
> Example: applicants 1..3, positions 1..3, qualifications 1-1, 2-1, 2-2, 3-2 give 2.

**Plan.** Build the adjacency lists and run Hopcroft–Karp.

**Testing.** The brute force tries all ways with a set of used positions, for up to 7 a side. 1,000 random cases and edge cases, including repeated pairs, agree.

**Contest version.**

{{code: GR-10/matching.contest.cpp region=snippet}}

#### Kuhn in a few lines

For small limits, write this instead: for each left vertex, clear a visited array on the right side, then call a function that walks the neighbours; skip visited ones; if a neighbour is free, or its partner can find another seat by the same function, take it and return true. The answer is the number of true returns. A greedy first pass, matching any free neighbour, removes most of the searching in practice. Shuffling the adjacency lists protects against inputs built to make it slow.

The visited array must be cleared per starting vertex, not per neighbour. Not clearing it at all gives wrong answers; clearing it too often gives exponential time.

#### A grid example

A floor has some cells blocked. How many dominoes can be placed without overlapping? Colour the cells like a chessboard. Every domino covers one black and one white cell, so black cells are the left side, white cells the right side, and neighbouring free cells are edges. The answer is the maximum matching, and the floor can be tiled completely when the matching is half the number of free cells. The colouring is the step to notice: it turns a geometric question into two groups.

#### When the graph is not bipartite

If some odd cycle exists, the two groups do not exist and alternating search can fail: an odd cycle lets a search arrive at a vertex in the wrong parity. Matching in general graphs needs the blossom algorithm, a different and longer program. Check bipartiteness first with a two-colouring.

#### Weighted pairs

If each pair has a value and you want the largest total, this method does not apply. That is the assignment problem, solved by the Hungarian algorithm or min-cost flow.

#### A full trace of Hopcroft–Karp

Suppose left vertices 1, 2, 3, 4 and right vertices p, q, r, s, with 1 liking p and q, 2 liking p, 3 liking q and r, 4 liking r and s. In the first phase every left vertex is free and every path has one edge. Scanning in order, 1 takes p, 2 cannot, 3 takes q, 4 takes r. The second search starts from 2 alone. It looks at p, held by 1, so 1 gets label 1. From 1 it looks at q, held by 3, so 3 gets label 2. From 3 it looks at r, held by 4, so 4 gets label 3. From 4 it sees s, which is free. The depth search follows the labels: 2 to p, 1 to q, 3 to r, 4 to s. All four flip, and the matching is complete. One long path was enough, and the breadth search had found its length before the depth search started.

#### Testing a matching program

Check three things on small inputs: the size never exceeds either side, repeated pairs change nothing, and the answer equals a brute force over used sets. A common silent bug is returning the number of left vertices that have neighbours, which is right on many random inputs and wrong as soon as two people want one chair.

### Where the picture breaks

> [!picture] People do not mind being moved
> The chain moves people who were already settled. The algorithm only cares how many pairs exist at the end, not who was first.
>
> | The picture says | What to remember |
> |---|---|
> | first come keeps the seat | earlier choices are provisional |
> | a fair allocation | any maximum matching may be returned |
> | everyone gets a seat | only if Hall condition holds, lesson 6 |
> | two groups | without bipartiteness the picture fails |

### Mistakes and misconceptions

> [!watch] Serving everyone in order without moving anyone
> a likes x, b likes x and y. If b comes first and takes x, a gets nothing, and the result is 1. The best is 2: b moves to y. Greedy reaches at least half of the maximum, but no more than that is guaranteed.

> [!watch] Never clearing the visited marks
> b takes x and marks it. Then a asks for x, finds "already visited", and gives up. The result is 1 instead of 2. The marks belong to **one** search. Clear them before each new left vertex, or store the number of the search instead of true.

> [!watch] Adding edges from right to left as well
> The search runs over left vertices and looks at their right neighbours. With both directions in one list, a right vertex is treated as a left one, and `mate` is filled with nonsense. Store only left to right. The way back is `mateR[v]`, a single partner.

> [!watch] Using the same numbers for both sides
> Worker 3 and job 3 are different things. With one array `mate[]` for both, matching worker 3 overwrites the entry of job 3. Use two arrays, or number the jobs from `l` on: job `j` becomes `l + j`.

> [!watch] Applying it to a graph that has no two sides
> In a triangle of three friends, one pair can be formed. A search that treats every person as both left and right may count matches twice, or miss a path around the odd cycle. Check with two colours first. General graphs need the blossom algorithm.

> [!watch] Not marking dead ends in Hopcroft–Karp
> If a left vertex has failed in this phase, it will fail again. Without `dist[u] = -1`, each new start walks through the same dead region once more, and a phase costs `V · E` instead of `E`. The answer stays right, but the time limit does not hold.

> [!watch] Mixing up "maximal" and "maximum"
> On the path a-x-b-y, the single edge b-x is **maximal**: no other edge can be added to it. The **maximum** is 2, with a-x and b-y. If a statement asks for the largest matching, "nothing more fits" is no proof.

### Check yourself

**1. Trace.** Path u, v1, w1, v2 with v2 free. How many matched edges before and after?

<details class="answer">
<summary>Flip.</summary>

One before, two after. Of the three edges on the path, the middle one was matched; now the two outer ones are.

</details>

**2. Reason.** Why is every augmenting path of odd length?

<details class="answer">
<summary>Ends.</summary>

It starts on the left and ends on the right. Each edge changes the side, so their number is odd.

</details>

**3. Predict.** Matching size at most?

<details class="answer">
<summary>Sides.</summary>

The size of the smaller side, because each matched edge uses one vertex from there.

</details>

**4. Build.** Each worker may take up to 3 jobs.

<details class="answer">
<summary>Capacity.</summary>

Give the edge from the source to the worker the capacity 3. In a program for matchings, make three copies of the worker, so that each copy takes one job.

</details>

**5. Debug.** The answer exceeds r.

<details class="answer">
<summary>Partner.</summary>

Some right vertex is used twice. Most likely `mateR[v]` is not checked before `v` is taken, or not updated afterwards.

</details>

**6. Decide.** l = r = 300.

<details class="answer">
<summary>Kuhn.</summary>

Kuhn is enough: at most 300 searches over at most 90,000 edges, 27 million steps.

</details>

**7. Cost.** Hopcroft–Karp?

<details class="answer">
<summary>Root.</summary>

`O(E · √V)`: about `√V` phases, each with one breadth first search and one round of depth first searches.

</details>

### Change one thing

Ask for which edges appear in every maximum matching. Compute one matching, then test each matched edge by removing it and looking for a new augmenting path.

### Variants and extensions

- **Kuhn with a quick start.** Match greedily first. At least half of the best matching is then done, and few searches remain.
- Dinic on the unit network reaches the same bound.
- **Graphs that are not bipartite.** Odd cycles must be shrunk ([[RARE-01.01]]).

### What to practise next

- Lesson 5 uses matching to cover a DAG with paths.
- Solve the domino question on a 4 by 4 floor by hand.

### Quick recap

- Matching: edges with no shared endpoint.
- Augmenting path: alternating, both ends free.
- No augmenting path means maximum.
- Kuhn O(VE), Hopcroft–Karp O(E root V).
