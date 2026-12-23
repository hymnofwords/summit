---
id: GR-13.06
title: "Path covers"
level: L7
hard: false
prereqs: [GR-13.05]
cues: ["minimum path cover DAG", "split vertices", "bipartite matching paths", "Dilworth", "chain decomposition"]
---

> [!story] The bus company
> A bus company has a list of trips for tomorrow. After trip A, a bus can do trip B if it can get to the start in time. Each trip must be done exactly once. How few buses are enough?
>
> At worst, each trip gets its own bus. Each time one bus continues from one trip to another, one bus is saved. So the question is: how many such connections can be made at once? A trip can have only one next trip and only one previous trip. That is a matching.

### The picture: linking trips into chains

> [!picture] Each link saves one bus
> Write each trip twice, on a left list "ends" and on a right list "starts". Draw links from the left to the right.
>
> | At the bus company | In the graph |
> |---|---|
> | a trip | a vertex of a graph without directed cycles |
> | "B is possible after A" | an edge from A to B |
> | the day of one bus | a path |
> | a connection that is used | a matching edge between "end of A" and "start of B" |
> | number of buses | number of trips − number of connections |

![At most one successor and one predecessor for each trip](img/pathcover.svg)

### The idea in plain words

A **path cover** is a set of paths that together visit every vertex exactly once. A single vertex counts as a path. Begin with `n` paths, one per vertex. Using an edge from A to B joins the path that ends at A with the path that starts at B. The number of paths drops by one. We may use an edge only if A has no successor yet and B has no predecessor yet. The largest number of allowed edges is a largest matching between "ends" and "starts".

### A tiny example by hand

Five trips, with the edges 0 → 2, 1 → 2, 2 → 3 and 2 → 4.

> [!pause] Predict first
> How many connections can be used at once?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two. Trip 2 can have only one predecessor (0 or 1) and one successor (3 or 4). So `5 − 2 = 3` buses are needed.
>
> </details>

{{trace: GR-13/pathcover.trace.md}}

One plan is: 0, 2, 3, then 1 alone, then 4 alone.

If a bus could pass **through** trip 2 without doing it again, two buses would do: 0, 2, 3 and 1, 2, 4. That is a different problem, with a different answer. We come back to it below.

### The precise version

Let `G` be a directed graph with `n` vertices and no directed cycle.

1. Make a bipartite graph with a left copy `out(v)` and a right copy `in(v)` of each vertex.
2. For each edge `u → v` of `G`, connect `out(u)` with `in(v)`.
3. Compute a largest matching of size `M`.
4. The smallest number of vertex-disjoint paths is `n − M`.

{{code: GR-13/pathcover.teach.cpp region=solve}}

There is no need to build the two copies as separate vertices. The index `u` in the loop means `out(u)`, and the position in `owner` means `in(v)`. `owner[v] = u` says "v comes directly after u".

To print the paths, build `next[owner[v]] = v` for each matched `v`. Then start at every vertex with `owner[v] = −1` and follow `next`.

### Why it works

**In one breath.** Choosing links with one successor and one predecessor per vertex is the same as choosing paths, and each link removes one path.

**From paths to a matching.** Take a cover with `k` paths. Each path with `t` vertices uses `t − 1` edges. Together, `n − k` edges are used. No two of them leave the same vertex or enter the same vertex, so they form a matching of size `n − k`. So `n − k ≤ M`, which means `k ≥ n − M`.

**From a matching to paths.** Take the `M` matching edges. Each vertex has at most one outgoing and at most one incoming chosen edge. Such a set of edges consists of paths and cycles. Cycles are impossible, because `G` has none. A graph on `n` vertices made of paths with `M` edges in total has `n − M` paths.

**Where the missing cycles are needed.** With the cycle 0 → 1 → 2 → 0, the matching has size 3 and the formula gives 0 paths, which is nonsense. A cycle has as many edges as vertices.

**Check on the tiny example.** `M = 2`, and the 3 paths have `2 + 0 + 0` edges. ✓

### What it costs

One bipartite matching with `n` vertices on each side and `m` edges: `O(n·m)` with the simple method, `O(m·√n)` with Hopcroft–Karp.

For trips, the number of edges is often the problem: 10^4 trips can have `5·10^7` possible connections. If the trips are intervals and any bus can take any later trip, no graph is needed at all. The answer is the largest number of trips at the same time, found by sorting ([[SRT-02]]).

### Example problem E1: the fewest buses

> **Problem.** A directed graph without cycles is given. Print the smallest number of paths that visit each vertex exactly once.
>
> Limits in the local tests: `n ≤ 7`.
>
> Example: the five trips above give `3`.

**From first reading to a plan.** "Each exactly once", "chains" and "as few as possible" point to a path cover. Check that the direction makes sense: time goes forward, so there is no cycle.

**Testing.** The brute force tries every set of edges, keeps those in which each vertex has at most one successor and one predecessor, and takes the largest. Edge cases: one vertex, answer 1; no edges, answer `n`; a single long path, answer 1.

{{code: GR-13/pathcover.contest.cpp region=snippet}}

### When paths may share vertices

Suppose inspectors walk through a one-way park and each place must be visited **at least** once. Now two inspectors may pass the same place.

The trick is to add shortcuts. If you can get from `u` to `w` in any number of steps, add an edge `u → w`. An inspector who passes a place that is already covered uses the shortcut and "does not count" it. Then solve the disjoint version on the graph with all shortcuts, the **transitive closure**.

For the five trips the closure adds 0 → 3, 0 → 4, 1 → 3 and 1 → 4. The matching grows to 3: for example 0 → 2, 2 → 3 and 1 → 4. The answer is `5 − 3 = 2`. ✓ A run of the code on the closure confirms it.

The closure costs `O(n³/64)` with bitsets, from [[BITS-03]], so `n` up to a few thousand is possible.

> [!pause] Quick check
> For a graph that is one star, a centre with edges to 5 leaves: how many disjoint paths, and how many with sharing?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Disjoint: 5. The centre can continue to one leaf, and the four other leaves are alone, so `6 − 1 = 5`. With sharing: also 5. Each leaf ends its own walk, and one walk cannot visit two leaves.
>
> </details>

### Chains and antichains: Dilworth's theorem

Call two vertices **comparable** if one can be reached from the other. A **chain** is a set in which all are comparable, for example the places visited by one inspector. An **antichain** is a set in which no two are comparable.

Two members of an antichain can never share a chain. So the number of chains is at least the size of the largest antichain. **Dilworth's theorem** says that equality always holds:

largest antichain = fewest chains that cover everything.

So the same code answers a question that sounds quite different: "What is the largest number of trips of which no bus could do two?" Compute the closure and then `n − M`. For the five trips it is 2, for example 3 and 4.

### Where the picture breaks

> [!picture] Where the buses differ
> The picture works for "exactly once" and time that only goes forward.
>
> | The picture suggests | What is true |
> |---|---|
> | a bus may wait anywhere at no cost | costs need min-cost flow on the same graph |
> | a bus could go through a finished trip | not in the disjoint version; add shortcuts first |
> | all graphs can be covered this way | directed cycles break the counting |
> | joining the nearest trips is best | a greedy link can block two better ones |

### Mistakes and misconceptions

> [!watch] Linking greedily
> Take the edges 0 → 2, 0 → 3 and 1 → 2. If trip 0 takes trip 2 first, trip 1 finds nothing, and 3 buses are needed for 4 trips. With 0 → 3 and 1 → 2, two are enough. The matching finds this by rerouting.

> [!watch] Forgetting the closure when sharing is allowed
> For the five trips, the program prints 3 where 2 is right. Read whether each vertex is visited "exactly once" or "at least once".

> [!watch] Using the closure when sharing is **not** allowed
> Then the program prints 2 where 3 is right. A shortcut 1 → 4 hides that the bus would do trip 2 a second time.

> [!watch] Applying the formula to a graph with cycles
> For the cycle 0 → 1 → 2 → 0 it prints 0. For general directed graphs, asking for a cover with one path is the Hamiltonian path problem, for which no fast method is known.

> [!watch] Matching vertices directly instead of their copies
> In the path 0 → 1 → 2, vertex 1 has a predecessor **and** a successor. An ordinary matching in the undirected graph would allow only one edge at vertex 1, and the answer would be 2 instead of 1.

> [!watch] Counting edges as buses
> The matching size is the number of **saved** buses. With `M = 2` and `n = 5`, the answer is 3.

> [!watch] Forgetting vertices without edges
> Isolated trips need their own bus. The formula with the full `n` includes them; a program that reads `n` from the largest edge index does not.

### Check yourself

**1. Compute by hand.** The edges are 0 → 1, 1 → 2 and 2 → 3. How many paths?

<details class="answer">
<summary>Answer</summary>

1. All three edges can be used, and `4 − 3 = 1`.

</details>

**2. Predict.** An edge is added to the graph. Can the number of paths go up?

<details class="answer">
<summary>Answer</summary>

No. The matching can only stay the same or grow by one, so the answer stays or drops by one.

</details>

**3. True or false.** The fewest paths equal the number of vertices without incoming edges.

<details class="answer">
<summary>Answer</summary>

False. In the example two vertices, 0 and 1, have no incoming edge, but 3 paths are needed. That number is only a lower limit.

</details>

**4. Find the bug.** A program links `out(v)` with `in(u)` for each edge `u → v`.

<details class="answer">
<summary>Answer</summary>

The number is right, since all links are reversed together. But `owner` now means "comes directly **before**", so the printed paths run backwards.

</details>

**5. What changes if.** the vertices are boxes, and a box fits into another if it is smaller in all dimensions?

<details class="answer">
<summary>Answer</summary>

"Fits into" is transitive, so the graph is already its own closure. The fewest stacks are `n − M`. By Dilworth this is also the largest number of boxes of which none fits into another.

</details>

**6. Explain it back.** Why does each matching edge reduce the number of paths by exactly one?

<details class="answer">
<summary>Answer</summary>

It joins the end of one path with the start of another. Two paths become one. It can never join a path to itself, because there are no cycles.

</details>

### Change one thing

Every empty drive from the end of A to the start of B costs money, and each bus costs 1,000. Predict the model.

Take the same two copies and use min-cost flow. A link A → B gets the cost of the empty drive minus 1,000, because it saves a bus. Stop as soon as the cheapest path no longer lowers the total. See [[GR-13.01]].

### Quick recap

- Fewest disjoint paths in a graph without cycles: `n − largest matching`.
- The left copy means "has a successor", the right copy "has a predecessor".
- If vertices may be shared, take the transitive closure first.
- The same number is the largest set of pairwise incomparable vertices (Dilworth).
- For intervals, sorting is simpler than a graph.
