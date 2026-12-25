---
id: GR-12.04
title: "Nodes and edges on every shortest path"
level: L6
hard: true
prereqs: [GR-12.03]
cues: ["which roads or cities are on every shortest route", "closing this road makes the trip longer: find all such roads", "compulsory edges of shortest paths"]
---

> [!story] The bridge nobody can skip
> A city engineer plans repairs. Closing a street is harmless if drivers from the station to the hospital can switch to another route of the same length. It is a problem if every best route uses that street, because then the ambulance time goes up the moment the barrier is in place.
>
> The engineer has a map with thousands of streets. Trying each closure and measuring the new time would take one shortest path run per street, far too slow. There is a way to read all the compulsory streets from two runs and one sweep.

The previous lesson collected all shortest paths into one DAG. Now we ask which parts of that DAG are unavoidable. The trick is to stop looking at the graph as a tangle and to lay every edge on a ruler that measures distance from the source.

### The picture: arcs drawn as intervals on a distance ruler

> [!picture] Stepping stones across a river
> Draw a line from 0 to the total length of the trip. Each useful road covers the stretch from the distance of its tail to the distance of its head. Every shortest route walks the whole line from left to right, one road after another, with no gaps and no overlaps. Where only one road covers a stretch, everyone must use it. Where two or more cover it, travellers have a choice.
>
> | In the picture | In the graph |
> |---|---|
> | Position on the ruler | Distance from the source |
> | A road's stretch | From d(u) to d(v) |
> | A stretch covered once | A compulsory edge |
> | A lonely stone no road leaps over | A compulsory node |

![An edge is compulsory exactly when no other useful edge overlaps its stretch.](img/essential.svg)

### The idea in plain words

Run Dijkstra from the source and again from the target on the reversed graph. An edge u to v of weight w is useful when d_from(u) + w + d_to(v) equals the total. A node is useful when d_from(v) + d_to(v) equals the total.

Now picture each useful edge as an interval on the distance axis. A single shortest path covers the whole axis with its edges, end to end, so it crosses every point exactly once. If some stretch is covered by only one useful edge, then every path must cross that stretch on that edge. If a stretch is covered by two, each edge belongs to some shortest path that avoids the other, so neither is compulsory.

For nodes: a node at distance x is compulsory when no other useful node sits at distance x and no useful edge starts before x and ends after x. Otherwise a path can pass x without visiting it.

Both tests are counting problems on a line. Compress the distances of useful nodes to positions 0, 1, 2 and so on, add one to every gap an edge covers with a difference array, and read the totals in one sweep.

### A tiny example by hand

Arcs S to X cost 1, X to Y cost 2, X to Z cost 1, Z to Y cost 1, and Y to T cost 1. The total from S to T is 4.

> [!pause] Before the table: predict
> Which arcs does every shortest route use? Is Y compulsory, and is Z?

> [!pause] Predict a change
> Make the direct arc X to Y cost 3 instead of 2. What becomes compulsory?

<details class="answer">
<summary>Then check</summary>

The direct arc is no longer useful, because using it gives a total of 5. Then X to Z, Z to Y and the node Z all become compulsory.

</details>

{{trace: GR-12/essential.trace.md}}

The arcs S to X and Y to T are compulsory. The two ways from X to Y both take time 2. The node Y is compulsory and Z is not, since the direct arc X to Y leaps over the position of Z.

### The precise version

Let D be the shortest distance from s to t. Restrict to useful edges and nodes. Let the distinct distances of useful nodes be p0 < p1 < ... < pk. Gap i is the stretch from p(i) to p(i+1). An edge from p(a) to p(b) covers gaps a to b - 1.

An edge is on every shortest path if and only if each gap it covers is covered by it alone. A node at p(j) is on every shortest path if and only if it is the only useful node at p(j) and no useful edge covers both gap j - 1 and gap j. The code records the second condition as a jump count over the points strictly inside each edge.

Positive weights are needed, as in the last lesson.

{{code: GR-12/essential.teach.cpp region=solve}}

Rules to remember:

1. Need both directions: distances from the source and to the target.
2. Only useful edges and nodes take part in the counting.
3. Compress distances; never make an array as long as the distance itself.
4. Parallel useful edges cover the same gap twice, so neither is compulsory.

### Why it works

**In one breath.** Every shortest path crosses each point of the distance axis exactly once, so a point offering only one way across forces everyone through it.

**In more detail.** Every shortest path from s to t consists of useful edges, and its intervals are d(u) to d(v), placed end to end from 0 to D. So it covers each gap with exactly one edge.

Suppose gap g is covered only by edge e. The path must cover g with something, and e is the only candidate, so the path uses e. Then e is compulsory. In particular any one lonely gap is enough.

Now suppose e covers gap g together with another useful edge f. Because f is useful, some shortest path uses f, and it covers g with f, so it cannot also use e, which would cover g twice. So e is avoided by that path and is not compulsory.

Hence e is compulsory when at least one gap is its own, and not compulsory when it shares a gap. A consequence is that the two conditions can never disagree: an edge either owns all of its gaps or none, and testing that no gap is shared gives the right answer. The argument for nodes is the same with points in place of gaps: a path passes position p(j) either at a node there or in the middle of an edge.

**Check on the tiny example.** In the tiny example the gaps are 0 to 1, 1 to 2, 2 to 3 and 3 to 4. The middle two are each covered by two edges, so only S to X and Y to T are compulsory, exactly what the brute force over all paths finds.

### What it costs

Two Dijkstra runs at O((n + m) log n), one sort of at most n distances, and linear sweeps with a binary search per edge. The total is O((n + m) log n) time and O(n + m) memory. The naive method, one Dijkstra per removed edge, is O(m (n + m) log n), about ten billion for the large limits.

### Example problem E1: Compulsory parts

> **Problem.** Given a directed graph with positive weights, list the nodes and the edge indices that lie on every shortest path from node 0 to node n - 1. Print empty lists if there is no path.
>
> Limits: n up to 100,000, m up to 200,000, weights up to 10^9.
>
> Example: a diamond with two equal routes gives nodes 0 and 3 and no edge.

**Plan.** Distances from both ends, mark useful edges, add each to a difference array over compressed positions, then test each node and edge.

**Testing.** The brute force enumerates all simple paths, keeps the shortest, and checks for each node and edge whether it appears in all of them. That is the definition itself, so agreement over a thousand random graphs is strong evidence.

**Contest version.**

{{code: GR-12/essential.contest.cpp region=snippet}}

**Why not count paths.** Another method: an edge is compulsory when the number of shortest paths through it equals the total number. The numbers are huge, so they are taken modulo a prime, and a coincidence can fool the test. The interval method is exact. Use counting only if you also need the counts.

**Undirected graphs.** A useful undirected edge is useful in one direction only, since weights are positive. Orient it from the smaller distance to the larger, then apply the same sweep. You may also see these edges described as bridges of the shortest path DAG viewed without directions, and computing bridges with a depth first search gives the same edge set when the source and target are included.

**The next question.** Problems often continue: for each road that is not compulsory, can it become compulsory by lowering its cost? For a road not on any shortest path, the needed reduction is d_from(u) + w + d_to(v) - D, plus one to beat ties. The new weight must stay positive.

**What closing a road costs.** This method says whether the time rises, not by how much. The exact replacement time for every edge is the replacement paths problem, which needs a segment tree over the edges of one shortest path. It builds on the same two distance arrays.

**Checking by hand.** Sort useful nodes by distance and draw the ruler. Errors in compulsory set problems are easy to see on the drawing and very hard to see on the adjacency list.

### Where the picture breaks

> [!picture] Where the ruler misleads
> Intervals on a line suggest that roads which overlap are interchangeable, and that position is all that matters.
>
> | The picture says | What to remember |
> |---|---|
> | Overlapping roads can be swapped | They belong to different paths, which may differ far away too |
> | A lonely stretch is one road long | A long road is compulsory even if only part of it is examined |
> | Points are nodes | Several nodes can share one point |
> | The line is the route | Unused roads are not drawn at all, but they still existed in the runs |

### Mistakes and misconceptions

> [!watch] Using one distance array
> S has a road to A of length 1, and A is a dead end. The road is tight seen from the source, so it seems to lie on a shortest route. But nobody who enters A reaches T. A road counts only if `ds[u] + w + dt[v]` equals the total, and this needs both arrays.

> [!watch] An array indexed by distance
> Distances can reach 10^14, and no array has that many cells. Collect the distances of the useful nodes, sort them, and use their ranks as positions. There are at most `n` of them.

> [!watch] Checking only that a node is alone at its distance
> In the example Z is the only node at distance 2. Still the road X to Y passes over that distance without touching Z. So a route can avoid it. A node is compulsory only if no useful edge **jumps over** its position.

> [!watch] Off by one in gaps
> An edge leads from position 2 to position 5. It jumps over the gaps 2, 3 and 4. If you also mark gap 5, the next edge seems to have a rival, and a compulsory road is reported as optional. In the difference array, write `+1` at `a` and `−1` at `b`.

> [!watch] Not testing whether the target can be reached
> If T is unreachable, the total is infinite, and `infinite + w + infinite` may equal it after an overflow or a cap. Then edges are reported that lie on no path at all. Print the special answer and stop before the test.

> [!watch] Parallel edges
> Two roads from X to Y both cost 2. Closing one changes nothing, so neither is compulsory, but X and Y may be. If you store edges by their pair of nodes, the second overwrites the first, and one road looks unique. Keep an id per edge.

> [!watch] Comparing path counts modulo a prime
> The test "paths through this edge equal all paths" is right for the true counts. Modulo a known prime, two different counts can agree, and test data may be built for that. Use the intervals, which are exact, or at least two unusual moduli.

### Check yourself

**1. Recall.** Which two distance arrays are needed?

<details class="answer">
<summary>Two sources.</summary>

From the source, and to the target on the reversed graph. An edge is on a shortest route only if both parts and its weight add up to the total.

</details>

**2. Predict.** Two disjoint routes of equal length: which nodes are compulsory?

<details class="answer">
<summary>Only shared ones.</summary>

Only the source and the target. Every other node lies on one of the two routes and is missed by the other.

</details>

**3. Trace.** In the example, how many edges cover the gap from 1 to 2?

<details class="answer">
<summary>Count them.</summary>

Two: X to Y, which spans the distances 1 to 3, and X to Z.

</details>

**4. Explain why.** Why can an edge not share some gaps and own others?

<details class="answer">
<summary>Think of a path using the other edge.</summary>

If it owns one gap it is on every path, so no other useful edge can overlap it anywhere.

</details>

**5. Modify.** The graph is undirected. What changes?

<details class="answer">
<summary>Orientation.</summary>

Orient each useful edge from the smaller to the larger distance. After that, everything is the same.

</details>

**6. Find the bug.** A node is reported compulsory although a long edge passes over it. What is missing?

<details class="answer">
<summary>Jumps.</summary>

The check that no useful edge covers both gaps next to the node, that is, jumps over it.

</details>

**7. Apply.** Which roads delay an ambulance if closed?

<details class="answer">
<summary>Exactly this lesson.</summary>

The edges that are alone in their gap. Every shortest route needs them, so closing one makes the ride longer.

</details>

### Change one thing

Allow weights of zero. Distances no longer order the tight edges, and two nodes can share a position with an edge between them. Contract the strongly connected groups of zero weight tight edges, then treat compulsory edges as bridges in the remaining structure. It is a good exercise, but check it against brute force before trusting it.

### Variants and extensions

- **Only edges, or only vertices.** The bridges of the shortest-path DAG are the edges on every shortest path. Its cut vertices are the vertices on every one. Keep only the part of the DAG that leads from `s` to `t`.
- How much to shorten a road so that it joins a shortest path.
- **Critical roads.** An edge is critical if its removal makes the way longer. That means exactly: it lies on every shortest path.
- **Lengths after a failure.** For each edge of one shortest path, find the best detour. In undirected graphs, the distances from both ends and one pass over the other edges are enough.

### What to practise next

- Extend the code to report the needed discount for each unused road.
- Next, put harder constraints into the state.

### Quick recap

- Two Dijkstra runs.
- Each useful edge is an interval.
- Lonely stretch means compulsory.
- Node needs a point alone and unjumped.
