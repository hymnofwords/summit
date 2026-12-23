---
id: GRD-03.10
title: "Minimum-cost arborescence"
level: L8
hard: false
prereqs: [GRD-03.09]
cues: ["minimum arborescence", "Chu-Liu Edmonds", "directed spanning tree", "contract cycle", "reduced cost"]
---

> [!story] The irrigation channels
> Water comes from a spring and must reach every field. Channels can be opened between the fields, each in **one** direction and at a price. What is the cheapest set of channels through which the water reaches every field?
>
> If water could flow both ways, this would be a minimum spanning tree. With directions, the usual rules fail. The farmers try something obvious: each field opens its cheapest incoming channel. Often this works at once. But sometimes the fields A and B are each other's cheapest source. They pass water in a ring, and not a drop comes from the spring.

The fix is surprising: treat the ring as **one** field and start again.

### The picture: shrink the ring

> [!picture] A ring becomes one field
> Inside the ring, water spreads by itself as soon as it enters anywhere. So only the entry is missing.
>
> | On the farm | In the program |
> |---|---|
> | a field | a vertex |
> | the cheapest incoming channel | the minimum incoming edge, `in[v]` |
> | fields that only feed each other | a cycle |
> | one large field | contraction of the cycle |
> | the extra price of entering at field `v` | `cost − in[v]` |

![The two fields in a ring are merged; entering edges cost only the difference](img/arborescence.svg)

### The idea in plain words

An **arborescence** is a tree in which all edges point away from the root. Every field except the root has exactly one incoming edge. So take the cheapest one for each. If no ring appears, that is the best possible. If a ring appears, exactly one of its edges must be replaced by an edge from outside. The price of the replacement is the new edge minus the old one. With these new prices, solve the smaller problem.

### A tiny example by hand

The spring is 0. The edges are 0 → 1 (cost 10), 0 → 2 (cost 10), 1 → 2 (cost 1) and 2 → 1 (cost 1).

{{trace: GRD-03/arborescence.trace.md}}

**Round 1.** The cheapest edge into 1 is 2 → 1, into 2 it is 1 → 2. Together they cost 2, but they form a ring.

> [!pause] Predict first
> What does it cost to let the water in at field 1, if the edge 2 → 1 is given up in return?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `10 − 1 = 9`. The new edge costs 10, and the old edge into 1, which cost 1, is no longer needed.
>
> </details>

**Round 2.** The ring is one field now. Two edges enter it, both with the new price 9. Take one. There is no ring any more. The total is `2 + 9 = 11`: for example 0 → 1 and 1 → 2.

### The precise version

Given a directed graph with edge costs and a root `r`:

1. For each vertex `v ≠ r`, let `in[v]` be the smallest cost of an edge into `v`. If there is none, no solution exists.
2. Add all `in[v]` to the total.
3. Follow the chosen edges backwards from each vertex. If you always reach `r`, stop.
4. Otherwise give all vertices of a cycle one new number. The other vertices get their own numbers.
5. Each edge `u → v` between different new vertices gets the cost `cost − in[v]`. Edges inside a cycle disappear.
6. Repeat with the smaller graph.

{{code: GRD-03/arborescence.teach.cpp region=solve}}

Three places need attention:

- `seen[u] = v` marks the vertices visited **from this start** `v`. If the walk meets a vertex with the mark of the same `v`, it has found a new cycle. If it meets an older mark, or a vertex with a number, it stops without a new cycle.
- `in[root] = 0`, so that the root adds nothing and the reduction leaves edges into the root unchanged. They are never used.
- The costs are reduced by `in[e.to]` with the **old** vertex numbers. Doing it after the renumbering would read the wrong entries.

### Why it works

**In one breath.** Every field needs exactly one incoming edge, so lowering all prices into a field changes every solution by the same amount.

**Step 1: the reduction is harmless.** Each arborescence has exactly one edge into each `v ≠ r`. If we subtract `in[v]` from all edges into `v`, each arborescence becomes cheaper by `Σ in[v]`. So the best one stays the best. After that, no cost is negative, and each vertex has an incoming edge of cost 0.

**Step 2: no ring means finished.** If the chosen edges of cost 0 have no cycle, they form an arborescence of cost 0. Nothing can be cheaper.

**Step 3: a ring may be shrunk.** Let `C` be a cycle of edges with cost 0. We show that there is a best arborescence that enters `C` exactly once. Take a best one, `T`. It enters `C` at least once, since the root lies outside. Choose an entry `u → v` whose path from the root touches no other vertex of `C` before `v`. Now remove from `T` all edges into the other vertices of `C`, and add the cycle's own edges except the one into `v`. Every vertex still has one incoming edge, and all of `C` is reached from `v`. The removed edges cost at least 0, the added ones cost 0. So the result is at least as good.

So for the rest of the graph, `C` behaves like one vertex. A solution of the smaller graph can be unfolded: the entry edge goes to some `v` in `C`, and inside `C` all cycle edges except the one into `v` are used.

**Check on the tiny example.** Enter at 1, use 1 → 2, and leave out 2 → 1: `10 + 1 = 11`. ✓

Kleinberg and Tardos describe the method as a greedy algorithm in several phases [[book:KT:203|(section 4.9)]].

### What it costs

Each round takes `O(n + m)` and makes the graph smaller by at least one vertex. So `O(n·m)` in total. With mergeable heaps that support "subtract from all", `O(m log n)` is possible. For `n = 1,000` and `m = 10^4` the simple version needs at most `10^7` steps.

### Example problem E1: the channels

> **Problem.** A directed graph with costs is given. Print the smallest total cost of a set of edges through which vertex 0 reaches all others, or `−1` if that is impossible.
>
> Limits in the local tests: `n ≤ 6`, `m ≤ 12`.
>
> Example: the four edges above give `11`.

**From first reading to a plan.** "From one place to all", "one direction" and "smallest total" is this problem. Do not confuse it with shortest paths: there each single path should be short, here the **total** of the edges counts.

**Testing.** The comparison tries every way to choose one incoming edge per vertex and keeps those without a cycle. Important cases are vertices that cannot be reached, loops, and several edges between the same pair.

{{code: GRD-03/arborescence.contest.cpp region=snippet}}

### Three things people ask next

**The root is not fixed.** Add a super root with an edge to each vertex. All these edges get the same very large cost `L`, larger than the sum of all real costs. The best solution then uses exactly one of them, since a second one would cost another `L`. Subtract `L` in the end. If the result is still `L` or more, no arborescence exists.

**The edges themselves are wanted.** Store with each edge its original number. In each round, remember for every vertex which original edge was chosen, and which vertices were merged. Then undo the rounds in reverse order: the edge that enters a merged vertex replaces the chosen edge at the vertex it really points to.

**A cheaper case.** If the graph has no directed cycle at all, no ring can appear. Then the cheapest incoming edge for each vertex is already the answer.

> [!pause] Quick check
> Can negative edge costs cause trouble?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. After step 1 all reduced costs are at least 0, whatever the original ones were, because each vertex needs exactly one incoming edge.
>
> </details>

### Why not Prim or Kruskal?

**Prim** grows the tree from the root and always takes the cheapest edge that leaves it. In the example it takes 0 → 1 for 10, then 1 → 2 for 1, which gives 11 and is right. Now change 0 → 2 to 12 and 1 → 2 to 5, and let 2 → 1 stay at 1. Prim takes 0 → 1 (10) and then 1 → 2 (5): 15. The other way, 0 → 2 (12) and 2 → 1 (1), costs 13. In the undirected case, a cheap edge can be used from both sides. Here the direction decides whether it is available later.

**Kruskal** takes the cheapest edges of all. The edge 2 → 1 with cost 1 looks good, but whether it helps depends on how 2 gets its water.

### Where the picture breaks

> [!picture] Where the farm differs
> The method is about total cost and nothing else.
>
> | The picture suggests | What is true |
> |---|---|
> | the ring is dug as a whole | in the end one of its channels stays closed |
> | the new prices are what the farmer pays | they are differences; the total collects the true costs |
> | a field can only pass on limited water | capacities would make it a different, harder problem |
> | the shortest way to each field is used | a field may be reached by a long but cheap detour |

### Mistakes and misconceptions

> [!watch] Overlooking the ring
> The cheapest edge into each vertex costs 2 in all. But vertices 1 and 2 supply each other, and nothing arrives from the source. The 2 is only a lower bound. Merge the ring to one vertex, and choose again.

> [!watch] Entering with the full price
> If round 2 uses 10 instead of `10 − 1`, the total is 12. The edge into field 1 is then paid twice: once in the ring and once as the entry.

> [!watch] Using shortest paths
> Take 0 → 1 (5), 0 → 2 (5) and 1 → 2 (1). The shortest path to 2 is the direct one with length 5, so the shortest-path tree costs 10. The best arborescence uses 1 → 2 and costs 6.

> [!watch] Keeping edges inside the merged vertex
> They become loops from a vertex to itself. With cost 0 they would be chosen as the cheapest incoming edge in the next round, and the program would never end. The code drops them, and also skips loops in the input.

> [!watch] Reading the direction the wrong way
> With `u` and `v` exchanged, the program computes the cheapest set through which every field reaches the spring. For symmetric tests the number is the same, and the mistake shows only in others.

> [!watch] Checking the reachability only at the start
> If some vertex has no incoming edge in a later round, there is no solution either. The code tests it in each round. For example, two fields that feed only each other pass the first round and fail in the second.

> [!watch] Marking visited vertices with true or false only
> Then a walk that meets the trail of an earlier walk looks like a cycle. The marks must say from which start they come.

### Check yourself

**1. Compute by hand.** Edges: 0 → 1 (4), 0 → 2 (3), 2 → 1 (2). What is the answer?

<details class="answer">
<summary>Answer</summary>

5. The cheapest incoming edges are 2 → 1 (2) and 0 → 2 (3), without a ring.

</details>

**2. Predict.** A graph consists of the root and one other vertex with three parallel edges of cost 7, 3 and 5. What does the program return?

<details class="answer">
<summary>Answer</summary>

3, after one round. Only the cheapest of the parallel edges is chosen, and one vertex without a ring needs no merging.

</details>

**3. True or false.** An optimal arborescence contains the cheapest edge of the whole graph.

<details class="answer">
<summary>Answer</summary>

False. The cheapest edge may lead into the root, or be the one edge of a ring that is left out.

</details>

**4. Compute by hand.** The example with 0 → 1 at 10 and 0 → 2 at 20.

<details class="answer">
<summary>Answer</summary>

The entries now cost 9 and 19. The answer is `2 + 9 = 11`.

</details>

**5. Find the bug.** After the renumbering, a program writes `e.cost −= in[id[e.to]]`.

<details class="answer">
<summary>Answer</summary>

`in` belongs to the old numbers. With the new number, the program subtracts the value of some other vertex, and the total is wrong as soon as numbers change.

</details>

**6. What changes if.** all costs are equal?

<details class="answer">
<summary>Answer</summary>

Then each arborescence costs `(n − 1)` times this value. Any search from the root gives one.

</details>

**7. Explain it back.** Why does a best solution use all but one edges of a ring?

<details class="answer">
<summary>Answer</summary>

The ring's edges are the cheapest ways into its vertices. Only one of them must give way, because the water has to enter somewhere. Replacing more of them would only cost more.

</details>

### Change one thing

You need the cheapest set of edges through which **every** field can send water **to** the reservoir. Predict the change.

Turn all edges round and run the same program with the reservoir as the root. A path from the root in the turned graph is a path to the root in the original one.

### Quick recap

- Every vertex except the root needs exactly one incoming edge: take the cheapest.
- No ring: finished. A ring: shrink it and charge only the extra cost of entering.
- Subtracting `in[v]` from all edges into `v` changes no comparison.
- Prim, Kruskal and shortest paths answer other questions.
- At most `n` rounds: `O(n·m)`.
