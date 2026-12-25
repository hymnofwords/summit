---
id: GR-12.03
title: "The shortest-path DAG"
level: L6
hard: true
prereqs: [GR-12.02]
cues: ["count the number of shortest paths", "which edges can belong to some shortest route", "after finding distances, do a DP along shortest paths"]
---

> [!story] How many best commutes
> Ravi walks to work and has noticed that several routes take the same shortest time. He wants to know how many there are, so that he can pick a different one each day for as long as possible. Listing them one by one is hopeless in a city grid, where the number grows faster than anyone can walk.
>
> But he does not need the list. Once he knows the shortest time to every corner, each street either fits into some best route or it does not. Throwing away the streets that do not fit leaves a map on which you can never walk in a circle, and counting on such a map is easy.

Dijkstra gives distances. The distances also tell you which edges are useful: an edge u to v of weight w is tight when the distance to u plus w equals the distance to v. Keeping only tight edges leaves the shortest path DAG, a picture of every shortest path at once.

### The picture: water flowing only downhill

> [!picture] Water on a terraced hill
> Put the source at the top of a hill and set each node at a depth equal to its distance. A tight edge is a channel whose length matches the drop in height exactly. Water pours from the source and runs only along those channels. It never flows back up, so it cannot circle, and every channel from top to a given pool is a shortest route there.
>
> | In the picture | In the graph |
> |---|---|
> | Depth of a pool | Distance from the source |
> | A channel that fits | A tight edge |
> | A slack pipe | An edge used by no shortest path |
> | Water volume | Number of shortest paths |

![Tight edges go strictly deeper, so they form a graph without cycles.](img/dag.svg)

### The idea in plain words

Run Dijkstra once from the source. Then test every edge with a single comparison. An edge that passes is part of at least one shortest path to its head: take any shortest path to the tail and add the edge. An edge that fails is in no shortest path, because going through it arrives later than the best known time.

Because weights are positive, a tight edge always goes from a smaller distance to a larger one. So sorting the nodes by distance puts them in an order where every tight edge points forward, which is a topological order. Any dynamic program over a DAG now applies: count paths, find the path with the most edges, the fewest edges, the largest sum of rewards, or the number of paths through each edge.

For counting, start with one way at the source. Visit nodes in distance order and push the count of a node along each tight edge to its head. The count at the target is the answer, usually asked modulo a prime because it can be enormous.

### A tiny example by hand

A diamond: S to A, S to B, A to T and B to T all cost 1. There is also an arc A to B of cost 1.

> [!pause] Before the table: predict
> How many shortest paths go from S to T, and does the arc A to B take part in any of them?

> [!pause] Predict the order
> A and B are at the same distance. Does it matter which is processed first?

<details class="answer">
<summary>Then check</summary>

No. A tight edge cannot join two nodes at equal distance when all weights are positive, so neither depends on the other.

</details>

{{trace: GR-12/dag.trace.md}}

Two paths, through A and through B. The arc A to B is not tight: the distance to A is 1, adding 1 gives 2, but the distance to B is 1. It disappears from the DAG.

### The precise version

Let d(v) be the distance from s. The shortest path DAG contains the edge u to v of weight w exactly when d(u) is finite and d(u) + w = d(v). Every path in this DAG starting at s is a shortest path to its end, and every shortest path from s is a path in this DAG.

This needs positive weights. With zero weight edges two nodes can share a distance and point at each other, so the tight edges may contain a cycle and the count of paths is either infinite or needs the strongly connected components to be handled first.

{{code: GR-12/dag.teach.cpp region=solve}}

Rules to remember:

1. Tight means d(u) + w equals d(v), with d(u) finite.
2. Process nodes in increasing distance, or in the order Dijkstra popped them.
3. Parallel tight edges are separate paths when paths are lists of edges.
4. Take counts modulo the required prime at every addition.

### Why it works

**In one breath.** A path is shortest exactly when each of its edges is tight, and positive weights make the tight edges point strictly forward.

**In more detail.** Take a shortest path to v. Each prefix of it is a shortest path to its own end, or else we could swap in a shorter prefix and improve the whole. So for each edge on it, the distance to the tail plus the weight equals the distance to the head: every edge is tight.

Conversely, take a path from s made only of tight edges. Its length is the sum of the weights, and each weight equals the difference of two distances, d(head) minus d(tail). The sum telescopes to d(end) minus d(s), which is d(end). So it is a shortest path.

The two directions together say that paths of the DAG and shortest paths are the same objects, so counting one counts the other. The telescoping sum is worth remembering: it returns in lesson 6.

**Check on the tiny example.** In the diamond, the tight edges are S-A, S-B, A-T and B-T. The DAG has two paths to T, and the direct check of all simple paths gives the same two.

### What it costs

One Dijkstra at O((n + m) log n), one sort at O(n log n) and one pass over the edges at O(m). Memory is O(n + m). Counting adds nothing measurable. Do not list the paths: a chain of 50 diamonds has 2 to the power 50 of them and only 151 nodes.

### Example problem E1: Count the best routes

> **Problem.** Given a directed graph with positive weights, count the shortest paths from node 0 to node n - 1 modulo 1,000,000,007. Parallel edges give different paths.
>
> Limits: n up to 100,000, m up to 200,000, weights up to 10^9.
>
> Example: two parallel edges of cost 3 from 0 to 1 give 2.

**Plan.** Dijkstra, sort by distance, then push counts along tight edges. Stop when the distance is infinite.

**Testing.** The brute force enumerates every simple path by depth first search on small graphs, keeps the shortest ones and counts them. With positive weights a shortest walk is always simple, so the two must agree, and they do over a thousand graphs.

**Contest version.**

{{code: GR-12/dag.contest.cpp region=snippet}}

**Order for free.** You do not need the sort if you record nodes in the order Dijkstra first pops them with a matching key. That order is already non decreasing in distance. You can even do the counting inside the Dijkstra loop: when an edge improves a distance, copy the count; when it ties, add. The separate pass is longer to read and harder to get wrong.

**Other programs on the same DAG.** Fewest edges among shortest paths: replace the sum by a minimum of count plus one. Most edges: a maximum. Largest total of rewards on nodes, such as the number of rescue teams picked up: a maximum of reward sums, alongside the path count.

**Both directions.** To count the shortest paths through an edge u to v, multiply the number of ways from s to u by the number of ways from v to t. The second number comes from the same program run backwards over the DAG.

**Which DAG.** The DAG from the source holds shortest paths to every node. To keep only paths ending at one target t, also require that the head can reach t in the DAG, or use the two sided test of the next lesson.

**Modulo pitfall.** A count that is 0 modulo the prime does not mean that no path exists. Use the distance to decide existence, and the count only for counting.

### Where the picture breaks

> [!picture] Where the water picture misleads
> Water spreads out by splitting, and level ground does not exist.
>
> | The picture says | What to remember |
> |---|---|
> | Water splits into smaller amounts | Counts are copied to each branch, not divided |
> | Water cannot sit level | Zero weight edges join equal depths and can form cycles |
> | Every channel reaches the sea | Many tight edges lead to nodes that never reach the target |
> | A pipe is wet or dry | An edge is tight for one source; change the source and it changes |

### Mistakes and misconceptions

> [!watch] Testing unreachable tails
> Two nodes that were never reached both have the distance `10^18`, and an edge of weight 0 joins them. `10^18 + 0 == 10^18` is true, so the edge seems to lie on a shortest path. With `LLONG_MAX` and a positive weight, the sum overflows as well. Skip each tail that was not reached.

> [!watch] Processing in index order
> The arcs are 1 → 3, 3 → 2 and 2 → 4. In index order, node 2 passes on its count before node 3 has given it anything. Node 4 gets 0 instead of 1. Node numbers say nothing about distance. Process the nodes by growing distance.

> [!watch] Edges of weight zero
> Let S to A cost 1, A to B cost 0 and B to T cost 1. A and B have the same distance. If B is processed first, it passes on a count of 0, and T ends with 0 paths instead of 1. In both directions such edges even form a cycle. The simple order by distance needs positive weights.

> [!watch] Forgetting the modulus
> Each diamond doubles the number of paths. After 64 diamonds, fewer than 200 nodes, the count is 2^64 and wraps to 0. Reduce after every addition, and never use "count is 0" as a sign for "unreachable".

> [!watch] Distances with decimals
> `0.1 + 0.2 == 0.3` is false for `double`. The tight edge fails its test, and a shortest path disappears. Multiply prices such as 0.10 by 100 and work with whole numbers.

> [!watch] Counting neighbours instead of edges
> Two different roads of the same length join A and T. A table "is there an edge?" sees one, so you count one path instead of two. Go through the edge list. If the statement calls routes equal when they visit the same towns, merge such roads first.

> [!watch] Undirected graphs
> A road of length 3 joins S (distance 0) and A (distance 3). From S to A, `0 + 3 = 3` is tight. Back, `3 + 3` is not 0. If you add both directions, the graph has a cycle and no order exists. Test each direction separately, and keep only the tight one.

### Check yourself

**1. Recall.** When is an edge tight?

<details class="answer">
<summary>One equation.</summary>

When d(u) + w equals d(v) and u is reachable.

</details>

**2. Predict.** How many shortest paths does a chain of 10 diamonds have?

<details class="answer">
<summary>Each diamond doubles.</summary>

1024: each diamond offers two ways, and `2^10 = 1024`.

</details>

**3. Trace.** In the example, what is the count at T and why?

<details class="answer">
<summary>Add the parents.</summary>

2. One path arrives from A and one from B. The arc A to B is not tight, so it adds nothing.

</details>

**4. Explain why.** Why is there no cycle among tight edges?

<details class="answer">
<summary>Distances.</summary>

Each tight edge strictly increases the distance when weights are positive.

</details>

**5. Modify.** You want the fewest edges among shortest paths. What changes?

<details class="answer">
<summary>The combine step.</summary>

Take the smallest parent value plus one instead of the sum. The order of the nodes and the tight edges stay the same.

</details>

**6. Find the bug.** Counts are pushed in node index order and some answers are too small. Why?

<details class="answer">
<summary>Order.</summary>

Some node passes on its count before all its parents have added theirs. Process the nodes by growing distance.

</details>

**7. Apply.** You must know how many shortest paths use a given road.

<details class="answer">
<summary>Two sides.</summary>

Multiply the ways from the source to its tail by the ways from its head to the target. Each front part goes with each back part.

</details>

**Walking back to get one route.** To print a single shortest path, store for each node the tail of the edge that last improved it, then follow these pointers from the target. That gives one branch of the DAG. To get the lexicographically smallest path by node numbers, compute distances to the target on the reversed graph, start at the source and repeatedly take the smallest neighbour u reached by an edge with w plus the remaining distance of u equal to the remaining distance of the current node. The greedy choice is safe because every such edge is known to finish on time.

**Checking a proposed route.** Given a list of edges, it is a shortest path exactly when each is tight and the chain is connected from the source. The check takes time proportional to the length of the route and needs no new search, which helps when a problem hands you thousands of routes to judge.

### Change one thing

Ask for the number of second shortest paths instead. The DAG no longer holds them, since they are longer by at least one unit. Make the state (node, excess), where excess is 0 or 1 and weights are integers, and count over that product graph in order of distance. It joins lesson 1 to this one.

### Variants and extensions

- **Counting.** Add the ways along the DAG, modulo a prime ([[GR-04.02]]).
- Longest or shortest number of edges among them.
- **Most reward on a shortest path.** A longest-path DP on the DAG, in order of distance ([[GR-06.03]]).
- **Paths through an edge.** Multiply the ways from `s` to its start by the ways from its end to `t`.

### What to practise next

- Add node rewards to the counting code.
- Next lesson asks which nodes and edges no shortest path can avoid.

### Quick recap

- Tight edges form the DAG of all shortest paths.
- Positive weights guarantee no cycle.
- Sort by distance, then run a DAG program.
- Telescoping proves both directions.
