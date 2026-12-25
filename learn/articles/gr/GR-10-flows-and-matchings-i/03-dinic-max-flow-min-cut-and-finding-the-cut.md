---
id: GR-10.03
title: "Dinic's algorithm, max-flow = min-cut and finding the cut"
level: L6
hard: false
prereqs: [GR-10.02]
cues: ["large maximum flow", "minimum cut", "cheapest set of edges to remove", "separate the source from the sink", "find the cut edges", "layered graph", "blocking flow"]
---

> [!story] The roadblock order
> A city wants no vehicle to get from the depot to the harbour. Closing a road costs crew hours, different for each road. Which roads, at the smallest total cost?
>
> It sounds like a search over sets of roads, and there are far too many. Yet the same program that measures how much traffic can flow also names the cheapest roads to close.
>
> The narrowest wall and the largest flow are the same number.

A **cut** splits the vertices into a side S holding the source and a side T holding the sink. Its capacity is the total capacity of edges from S to T. The **max-flow min-cut theorem** says the largest flow equals the smallest cut. **Dinic** computes the flow quickly, and one extra search then hands you the cut.

### The picture: contour lines and a fence

> [!picture] Layers, then a wall
> Number every vertex by its distance from the source. Water may only step one layer down. When the sink can no longer be numbered, the numbered region is fenced in by full pipes.
>
> | In the picture | In the algorithm |
> |---|---|
> | contour lines | BFS level of each vertex |
> | only downhill | use edges from level i to i + 1 |
> | a tried dead end | the current-arc pointer moves past it |
> | layer map exhausted | blocking flow found |
> | the fence | minimum cut |

![A minimum cut](img/dinic.svg)

### The idea in plain words

Dinic works in phases. A phase first runs a breadth first search to give every vertex its level. It then finds paths that climb one level per step, by depth first search, until no such path remains. That is a **blocking flow**: every level-respecting path has at least one full edge. Then the levels are recomputed. They only grow, so there are fewer than V phases.

The trick that makes a phase fast is a pointer per vertex. Once an outgoing edge has been found useless in this phase, never look at it again. Edges that are full or lead to dead ends stay useless until the levels change.

### A tiny example by hand

Same network: 1-2: 3, 1-3: 2, 2-3: 1, 2-4: 2, 3-4: 3.

> [!pause] Before the table: predict
> Which vertices are at level 1 in the first phase, and can the edge 2-3 be used then?

> [!pause] Read the cut
> After the flow of 5, both edges leaving vertex 1 are full. Which side does a residual search from 1 give?

<details class="answer">
<summary>Then check</summary>

Only vertex 1. Its cut has capacity 3 + 2 = 5. The set 1, 2, 3 drawn in the figure also has capacity 5: minimum cuts need not be unique.

</details>

{{trace: GR-10/dinic.trace.md}}

Edge 2-3 joins two vertices of the same level, so it waits for phase 2, when vertex 3 has moved to level 2.

### The precise version

Each edge is stored with the index of its partner in the opposite list, so updating both directions is constant time. The partner starts empty for a directed edge. After the flow, a search over edges with remaining capacity marks the source side; the cut edges are the original edges from a marked vertex to an unmarked one.

{{code: GR-10/dinic.teach.cpp region=solve}}

Rules to remember:

1. BFS levels over edges with capacity left.
2. Stop when the sink gets no level.
3. DFS only from level i to level i + 1.
4. Keep a current-edge index per vertex and reset it each phase.
5. For the cut, search the final residual graph from s.

### Why it works

**In one breath.** No flow exceeds any cut, and when no augmenting path remains the reachable set is a cut exactly as large as the flow.

**In more detail.** Every unit from s to t must cross from S to T at least once, so the value of any flow is at most the capacity of any cut. At the end of the algorithm let S be the vertices reachable from s. Each edge leaving S is full and each edge entering S is empty, so the net flow across equals the capacity of the cut. A flow and a cut of equal size certify each other: the flow is maximum and the cut is minimum.

For speed: after a blocking flow, every residual source to sink path must use a new backward edge, which goes down a level, so the path is strictly longer. There are at most V - 1 phases. In one phase each path search advances a pointer whenever it fails, giving O(VE) per phase and O(V^2 E) overall.

**Check on the tiny example.** Value 5 equals the capacity 3 + 2 of the wall around vertex 1.

### What it costs

O(V^2 E) in general, and much faster in practice. On networks where every capacity is 1 the number of phases is O(min(E^(1/2), V^(2/3))), and on bipartite matching networks it is O(V^(1/2)), giving O(E V^(1/2)).

### Example problem E1: flow and the source side

> **Problem.** Given a directed network with source 1 and sink n, print the maximum flow, then on the next line the vertices of the smallest source side of a minimum cut, in increasing order.
>
> Limits: n up to 500, m up to 10000, capacities up to 10^9.
>
> Example: two vertices and one edge of capacity 5 give 5 and then 1.

**Plan.** Run Dinic, then one search over remaining capacity.

**Testing.** The brute force finds the minimum over every wall and intersects all walls that reach it, which is the smallest source side. 1,000 random networks and the edge cases agree on both lines.

**Contest version.**

{{code: GR-10/dinic.contest.cpp region=snippet}}

#### Smallest, largest and uniqueness

The set reachable from s is contained in the source side of every minimum cut. The set of vertices that can still reach t in the residual graph is contained in the sink side of every minimum cut. If these two sets together cover all vertices, the minimum cut is unique. Otherwise there is a choice for the vertices in between, as in our example where 2 and 3 may go either way.

#### Listing the edges to remove

For the roadblock problem, record the original edges. After the flow, print each original edge whose tail is reachable and whose head is not. Their capacities add to the flow value. For an undirected graph, add each road as one pair of entries that both start at the full capacity, and print a road when exactly one of its ends is reachable. Do not print edges merely because they are full: a full edge can sit behind the wall or beyond it.

#### A worked cut

Four sites, undirected links 1-2 cost 4, 1-3 cost 1, 2-3 cost 2, 2-4 cost 1, 3-4 cost 5. To disconnect site 1 from site 4, the flow is 1 unit via 1, 2, 4, then 1 unit via 1, 3, 4, then 2 via 1, 2, 3, 4: total 4. After that, 1-2 has 1 unit of room, so 2 is reachable; 2-3 is full and 2-4 is full; 1-3 is full. The source side is 1 and 2. The crossing links are 1-3 (1), 2-3 (2) and 2-4 (1), total 4.

#### What the cut lets you say

A cut is a certificate. If a judge asks whether k units can travel and the answer is no, the cut is a short proof of why. Many later problems are solved by writing the thing you want to minimise as the capacity of a cut: each vertex makes one of two choices, side S or side T, and an edge charges a price when two choices disagree.

#### Recursion depth

The depth first search goes as deep as the longest level path. With a few thousand vertices this is safe. With hundreds of thousands in a chain, write the search with an explicit stack or check the stack limit of the judge.

#### Why levels make the work small

Think about what a phase refuses to do. It never walks sideways inside a layer and never goes back a layer, so a path in one phase has exactly as many edges as the level of the sink. Because of this, the search cannot wander. Each step either advances one layer or permanently discards an edge. A path therefore costs at most V steps, plus the discarded edges, and at most E paths can saturate an edge. That is the O(VE) for one phase.

On unit capacities something stronger happens: every edge on a found path becomes full at once, so each edge is touched a constant number of times in a phase, and the whole phase is O(E). This is why matching runs so quickly.

#### Binary search around a flow

Questions of the form "what is the smallest time by which everything can be delivered" do not ask for a flow value. Guess the time T, build the network in which every capacity reflects what can happen within T, and check whether the flow reaches the demand. Because more time never hurts, the answer can be found by binary search, at the price of about thirty flows. Rebuild the network for each guess, or keep the flow and add capacity when the guess grows, which the incremental nature of the algorithm allows. A decreasing guess needs a fresh start, since flow already sent may exceed the smaller capacities.

### Where the picture breaks

> [!picture] A fence has two sides
> Only edges from S to T count. An edge from T back to S costs nothing to leave open, because it cannot carry anything towards the sink.
>
> | The picture says | What to remember |
> |---|---|
> | every pipe crossing the fence counts | only those pointing from source side to sink side |
> | one fence | several minimum cuts can exist |
> | full pipes form the fence | some full pipes are not on any minimum cut |
> | layers are fixed | they are recomputed every phase |

### Mistakes and misconceptions

> [!watch] Printing every full edge as the cut
> On the line 1-2-3 with two pipes of capacity 1, both are full after the flow of 1. Printing both gives a cut of size 2, but one is enough. Search from the source in the residual graph, and print the edges from a reached to an unreached vertex.

> [!watch] Counting edges that come back
> Let 4 and 6 be the capacities from S to T, and 9 one from T to S. The cut is 10, not 19. A cut limits what gets **out** of S. An edge back into S cannot carry anything towards the sink.

> [!watch] Leaving out the pointer to the current edge
> Without it, each new path tries the same dead ends again. On a chain of layers the number of tries can double from layer to layer. Keep an index per vertex: an edge that led nowhere in this phase is never tried again. Pass it by reference, `int& i = it[v]`.

> [!watch] Resetting the pointers for every path
> If the indices return to 0 inside the loop that looks for paths, all dead ends are explored anew, and the gain of the last box is lost. The result stays right, only the time explodes. Reset them once per phase, directly after the new levels are computed.

> [!watch] Working on a copy of the edge
> `auto e = g[v][i];` copies the edge, and `e.cap -= x` changes only the copy. The room never shrinks, the same path is found for ever, and the total grows without end. Write `auto& e`.

> [!watch] Confusing "cheapest" with "fewest"
> One bridge with capacity 5 and three small ones with capacity 1 are two possible cuts. The minimum cut takes the three, cost 3. The fewest edges would be the single bridge. For "fewest edges", run the flow with all capacities set to 1.

> [!watch] Giving a two-way road only one direction
> If the road between 2 and 3 is stored from 2 to 3 only, a route that needs 3 to 2 is not found, and the flow is too small. Give both directions the capacity `c`. One pair of entries is enough, since each is the reverse of the other.

### Check yourself

**1. Trace.** A cut has edges of capacity 4 and 6 from S to T and one of 9 back. Capacity?

<details class="answer">
<summary>One direction.</summary>

10. Only edges from S to T count, `4 + 6`. The one of 9 leads back.

</details>

**2. Reason.** Why is a flow never above a cut?

<details class="answer">
<summary>Crossing.</summary>

Every unit must cross from S to T somewhere. All crossings together have only the capacity of the cut.

</details>

**3. Predict.** How many phases at most?

<details class="answer">
<summary>Distances.</summary>

`V - 1`. The distance from source to sink grows in each phase, and it can only have values from 1 to `V - 1`.

</details>

**4. Build.** You want the fewest roads whose removal separates s and t.

<details class="answer">
<summary>Capacity.</summary>

Capacity 1 on each road, both ways; answer is the max flow.

</details>

**5. Debug.** The program loops forever.

<details class="answer">
<summary>Reference.</summary>

Probably the search changes a copy of the edge, so the room never shrinks. Look for a missing `&`.

</details>

**6. Decide.** Is the minimum cut unique if both edges at s and both at t are full?

<details class="answer">
<summary>Two cuts.</summary>

Not necessarily: in between there may be room or not. Search from s forwards and from t backwards. The cut is unique only if the two sets together contain every vertex.

</details>

**7. Cost.** Dinic on a bipartite matching network?

<details class="answer">
<summary>Root.</summary>

`O(E · √V)`. With unit capacities, about `√V` phases are enough, and each reads every edge a constant number of times.

</details>

### Change one thing

Ask whether raising one edge capacity would raise the answer. It would only if its tail is reachable from s and its head can reach t in the final residual graph.

### Variants and extensions

- Global minimum cut, with no fixed source and sink, has its own algorithm (Stoer–Wagner).
- Gomory–Hu trees answer all pairs of minimum cuts.
- **Push–relabel.** It lets water overflow at single vertices and pushes it downhill, instead of searching whole paths ([[GR-13.07]]).

### What to practise next

- Matching is the first large use: read the next lesson.
- Print the cut edges of the four-site example by hand.

### Quick recap

- Dinic: levels, then a blocking flow, repeat.
- A current-edge pointer keeps each phase fast.
- Max flow equals min cut.
- Residual reachability from s gives the cut.
