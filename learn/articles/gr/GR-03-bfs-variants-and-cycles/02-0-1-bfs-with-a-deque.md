---
id: GR-03.02
title: "0-1 BFS with a deque"
level: L4
hard: false
prereqs: [GR-03.01]
cues: ["0-1 BFS", "0-1 BFS with a deque", "zero one BFS", "edges of weight 0 or 1", "free and paid moves", "push front for zero push back for one", "deque shortest path", "shortest path with two kinds of steps", "cost 0 or cost 1 per move", "minimum number of changes", "minimum number of walls to break", "minimum number of turns", "avoid Dijkstra when weights are 0 and 1", "re-queue a node when its distance improves", "double-ended queue", "BFS where some steps are free"]
---

> [!story] Free steps first
> Tamsin keeps a to-do list of places to explore, with the closest at the top. Most paths cost a coin at a turnstile, but a few are free footpaths. When she walks a free footpath she ends up at a place that is exactly as far from home as the one she left, so she writes it at the *top* of the list: it is as urgent as what she is doing now. When she pays a coin she writes the new place at the *bottom*, because it is one coin further away than everything near the top. She always works from the top. Without any sorting, the list stays in order of cost.

Plain BFS gives the shortest path when every step counts as 1. Many problems have a mix: some steps are free and some cost one unit. Going along an arrow on a signpost is free and turning away from it costs one. Walking through open ground is free and breaking a wall costs one. Taking the same bus line is free and changing lines costs one. In each case the cost of a step is 0 or 1, and you want the cheapest total cost.

A priority queue and Dijkstra's algorithm would do the job, with an extra `log` factor. **0-1 BFS** does it with a double-ended queue, a **deque**, in linear time. It is BFS with one change: a free step puts the new node at the front instead of the back.

### The picture: front door and back door

> [!picture] A deque with two doors
> The deque is a corridor with a door at each end. Free arrivals use the front door, paid arrivals use the back door, and the next node to work on always leaves through the front.
>
> | In the corridor | In the program |
> |---|---|
> | the person at the front | the node with the smallest tentative distance |
> | someone who arrives for free | a node reached over a cost-0 edge: `push_front` |
> | someone who arrives after paying | a node reached over a cost-1 edge: `push_back` |
> | a note on each person's back with their cost so far | `dist[node]` |
> | two groups in the corridor, cost `d` at the front and `d + 1` at the back | the invariant: the deque holds distances `d` and `d + 1` only, in order |
> | a person who gets a better note while waiting | a node whose `dist` improved; it is queued again and the old entry becomes harmless |

![A row of four boxes is the deque, front on the left. The nodes three and two have distance zero and the nodes four and five have distance one. An arrow points into the front and one into the back. Below, two boxes explain that a cost-zero edge pushes to the front and a cost-one edge pushes to the back.](img/deque.svg)

The trace runs 0-1 BFS on a graph with five nodes. Follow node 2: it is first reached at cost 1 from node 1, then improved to cost 0 through node 3. The entry that was added first becomes out of date, and it does no harm when it comes out.

{{trace: GR-03/deque.trace.md}}

### The idea in plain words

**Two kinds of steps, two doors.** Take the node `v` from the front. For each edge `v → u` of cost `c`, look at `dist[v] + c`. If it is better than `dist[u]`, set it and queue `u`: at the front if `c = 0`, at the back if `c = 1`.

**Why the front and the back.** `dist[v]` is the smallest cost in the deque, since the nodes are in order. A free edge gives `u` the same cost as `v`, so `u` belongs with the cheapest nodes: the front. A paid edge gives `u` one more, which is at least as large as everything in the deque. Everything in the deque has cost `dist[v]` or `dist[v] + 1`, so the back is where it fits.

**A node may be queued more than once.** A node first reached over a paid edge may later be reached over a free path. Its distance drops, and it is queued again at the front. The first, stale entry is still in the deque. When it comes out, nothing improves and the loop moves on. This is the reason the update uses *strictly less than*: only a real improvement queues a node again.

**No visited array.** Plain BFS marks a node once. Here the only record is `dist`. A node's final distance is known when it is first taken from the front, but it may have been put in the deque earlier with a worse value.

**It is Dijkstra in disguise.** Dijkstra's algorithm always takes the node with the smallest distance. With costs 0 and 1 there are only two different values in play at any time, so a deque replaces the priority queue: the front group has the smaller value and the back group has the larger one.

**Where it applies.** Any graph, grid or implicit state graph whose steps cost 0 or 1, or can be turned into costs 0 or 1: "the number of times something changes", "the number of walls broken", "the number of turns that are not along the arrow".

### A tiny example by hand

A grid of signposts. Moving to a neighbour in the direction of the arrow on the cell you stand on costs 0. Any other move costs 1. Start at the top left, end at the bottom right:

| row | column 1 | column 2 | column 3 |
|:---:|:---:|:---:|:---:|
| 1 | R | D | L |
| 2 | D | L | L |
| 3 | U | U | U |

1. **Cost 0 reaches:** (1,1) is the start. Its arrow is R, so the step to (1,2) is free. The arrow at (1,2) is D, so (2,2) is free. The arrow at (2,2) is L, so (2,1) is free. The arrow at (2,1) is D, so (3,1) is free. The arrow at (3,1) is U, which leads back to (2,1). So at cost 0 the walk can reach (1,1), (1,2), (2,2), (2,1) and (3,1).
2. **Cost 1 adds:** one paid step from a cost-0 cell. From (1,2) to (1,3); from (2,2) to (2,3) or to (3,2); from (3,1) to (3,2). So (1,3), (2,3) and (3,2) have cost 1.
3. **Cost 2 adds:** from (3,2) with arrow U, a step to the right costs 1 more, reaching (3,3) at cost 2. The same cell can be reached from (2,3) by going down.

The answer is 2. Every free step stays on the same level, and every paid step moves one level further. That is exactly what the two doors of the deque do.

### The precise version

For a graph in adjacency lists where each edge holds its cost, this is the whole algorithm:

{{code: GR-03/snippets.cpp region=zero-one-bfs}}

On a grid the node is a cell, and the cost of a step depends on the cell you stand on and the direction you go. The loop is the same:

{{code: GR-03/signs.teach.cpp region=solve}}

The run below compares an ordinary BFS that treats every edge as 1 with the 0-1 version. It also compares the number of times a node is taken from the deque under the 0-1 rule with the number of times when every node is put at the back and queued again on improvement.

{{code: GR-03/weights.run.md}}

Rules to remember:

1. **Free edge,** `push_front`**. Paid edge,** `push_back`.
2. **Update only on strict improvement:** `dist[v] + c < dist[u]`.
3. **Do not use a visited array.** The distance array is the only record.
4. **Use a deque** (`std::deque<int>`), not a queue, because you push at both ends.
5. **Initialise to a large value** (not `-1`) so that the comparison works, and test for it at the end.
6. **Costs other than 0 and 1 need Dijkstra** ([[GR-04]]), or one bucket per cost if the costs are small.

### Why it works

**In one breath.** The deque always holds nodes in nondecreasing order of tentative distance, with at most two different values, so taking from the front is taking the smallest, which is what Dijkstra's algorithm does.

**The full argument.** Call the set of nodes whose true distance is `d` the level `d`. We show that the algorithm finishes with the correct distance for every node by processing the levels in order.

*Level 0.* Start with the source at distance 0. Every node reachable by free edges alone has true distance 0. The loop takes the source, follows free edges (each pushes to the front), and keeps following until no free edge leads to a new node. All these nodes get distance 0, and no node with a larger true distance gets 0, because a value always equals the length of a real walk.

*Level `d + 1` from level `d`.* Suppose all nodes of levels `≤ d` have been processed with their true distances. Any node `u` of level `d + 1` has a shortest path whose last paid edge starts at a node `v` of level `d`, and after it only free edges follow. When `v` was processed, the paid edge gave its neighbour the value `d + 1` and queued it at the back. Because everything before it in the deque has level `≤ d`, those are processed first. When the deque reaches the level-`d + 1` entries, the free edges are followed from the front, which fills in the whole level.

*Order.* A pushed value is either the same as the taken node's value (front) or one more (back). So the values in the deque never differ by more than 1, and they are sorted.

*Stale entries.* An entry whose node now has a smaller distance than the value it was pushed with is harmless: when it comes out, no edge gives a strict improvement, because the earlier, better entry already did the same work.

**Check on the tiny example.** In the signpost grid the levels are exactly the ones found by hand: five cells at cost 0, three more at cost 1, and (3,3) at cost 2. The stress tests compare the 0-1 search with Dijkstra on a thousand random grids and with Bellman–Ford on a thousand random graphs.

### What it costs

Each node enters the deque at most a few times: once for each time its distance improves, and since only two distances are in play, this is rare. The run shows the number of nodes taken at about 1.1 times `V` for random graphs. The total time is `O(V + E)`, and the memory is the distance array and the deque.

Dijkstra's algorithm on the same graph costs `O(E log V)`. For a grid of a million cells that difference is a factor of about twenty.

### Example problem E1: signposts

> **Problem.** A grid has `h` rows and `w` columns. Each cell holds a signpost, one of `U`, `D`, `L`, `R`. A step to a neighbouring cell costs 0 if it goes in the direction of the signpost on the cell you stand on, and 1 otherwise. Print the smallest total cost of a walk from the top left cell to the bottom right cell.
>
> Limits: `1 ≤ h, w ≤ 1000`.
>
> Example: the grid in the tiny example (3 by 3, `RDL`, `DLL`, `UUU`) has answer 2.

**Plan.**
1. **Distance array** of size `h * w`, filled with a large value, with the start at 0.
2. **Deque** holding the start.
3. **Loop:** take the front cell. For each of the four directions compute the cost of the step. If it improves the neighbour, store it and queue it at the front or back.
4. **Print** the distance of the bottom right cell. It is always reachable, because a paid step can go anywhere.

{{code: GR-03/signs.teach.cpp region=solve}}

The cost of a step is a property of the cell you stand on and the direction you choose. It is not a property of the destination, which is why the cost is computed inside the loop over directions.

The program was compared with a plain one that runs Dijkstra with a priority queue on the same grid. The random inputs are grids up to 6 by 6, with signposts chosen uniformly, or mostly `R`, or from `LRUDR`. The hand-made inputs include one cell, a row of `R`, a row of `L`, a column of `D`, grids where every sign points away from the goal, and a grid with a free route all the way to the goal.

**Cost.** `O(h w)`.

**Contest version.**

{{code: GR-03/signs.contest.cpp region=snippet}}

### Example problem E2: free and paid ferries

> **Problem.** There are `n` islands and `m` one-way ferries. Ferry `i` goes from island `a_i` to island `b_i` and costs `c_i` coins, which is 0 or 1. Print the smallest number of coins needed to travel from island 1 to island `n`, or `-1` if the island cannot be reached.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: the graph in the trace (edges `1 2 1`, `1 3 0`, `3 2 0`, `2 4 1`, `3 4 1`, `4 5 0`, `3 5 1`) has distance 1 from island 1 to island 5.

**Plan.**
1. **Adjacency lists** holding the target and the cost.
2. **0-1 BFS** from island 1.
3. **Print the distance** to island `n`, or `-1` if it is still at the large value.

{{code: GR-03/ferries.teach.cpp region=solve}}

Ferries may form loops, and an island may have several ferries to the same place. Neither is a problem: the strict improvement test makes a repeated or cyclic edge harmless. The answer can reach `n - 1`, so `long long` is more than enough, though `int` also fits.

The program was compared with a plain one that runs Bellman–Ford, relaxing every ferry until nothing changes. The random inputs have up to 8 islands, up to 15 ferries, and a mix of free and paid ferries, in three proportions: all free, all paid, or half and half. The hand-made inputs include one island, two islands with no ferry, with a free ferry and with a paid ferry, a ferry in the wrong direction, a triangle of paid ferries, a long free chain beside a paid shortcut, a free cycle, and a loop at island 1.

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-03/ferries.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the two doors stop helping
> The deque explains the algorithm. It leaves out some things that matter in code.
>
> | The corridor says | What to remember |
> |---|---|
> | the new arrival goes to the front or the back | only if the cost is exactly 0 or 1. With costs 0, 1 and 2, there can be three groups, and a plain deque no longer works. You need one list per cost, or Dijkstra |
> | a person is in the corridor once | a node can be in the deque more than once, and that is correct |
> | a free arrival is always urgent | the distance must be strictly better. A free edge to a node that already has the same distance must not queue it again, or a zero-cost cycle would run for ever |
> | a note on each back | `dist` is the only record; a separate "visited" flag would be wrong |
> | the corridor has two ends | the answer does not depend on which end of the deque holds a node of the same distance, only on the order of the two groups |
> | the cost of a step belongs to the destination | in many grids the cost depends on the cell you leave, or on both cells. Compute it in the loop over neighbours |

### Mistakes and misconceptions

> [!watch] Using plain BFS and counting every step as 1
> The run shows it is wrong in most random graphs with free edges. A free step makes a walk shorter than its number of steps.

> [!watch] Pushing a free neighbour to the back
> The result is still correct if the node is queued again on every improvement, but it can take many more pops. The correct rule is the front.

> [!watch] Marking nodes as visited and never updating them
> With free and paid edges, a node can be reached first at a worse cost. A visited flag stops the improvement and gives a wrong answer. Keep `dist` and test for strict improvement.

> [!watch] Using `<=` in the improvement test
> In the example, the arrows of (2,1) and (3,1) point at each other: down and up, both free. The first gives the second the cost 0, and the second gives back 0. With `<=`, that counts as an improvement, and both are queued for ever. Only a **smaller** cost may enter the deque: use `<`.

> [!watch] Forgetting the cost goes with the move, not the cell
> In the signpost grid the cost of the step from cell `A` to cell `B` is decided by the arrow on `A`. Reading the arrow on `B` gives different answers.

> [!watch] Starting with `-1` as the "far" value
> The comparison `dist[v] + c < dist[u]` fails for `-1`, so nothing is ever queued. Use a large number such as `10^9`, or `LLONG_MAX` with care for overflow.

> [!watch] Stopping when the goal is seen for the first time
> The edges are `1 → 2` (cost 1), `1 → 3` (cost 0) and `3 → 2` (cost 0). Node 1 gives node 2 the distance 1, and if you stop there, you print 1. A moment later node 3 improves it to 0. A distance is final only when the node is taken **out** of the deque.

### Check yourself

**1. The two doors.** A cost-0 edge leads from `v` (distance 5) to `u` (distance 9). Where does `u` go, and what is its new distance?

<details class="answer">
<summary>Show answer</summary>

Its distance becomes 5, and it goes to the front of the deque, because it is exactly as urgent as `v`.

</details>

**2. Hand run.** A graph has edges `1 → 2` (cost 1), `1 → 3` (cost 0), `3 → 2` (cost 0). What is the final distance of node 2?

<details class="answer">
<summary>Show answer</summary>

0. Node 2 is first reached at cost 1 from node 1 and queued at the back. Then node 3 (cost 0) is processed, and the free edge `3 → 2` improves node 2 to 0. The old entry is ignored when it comes out.

</details>

**3. Why strict.** Why must the update test be `<` and not `<=`?

<details class="answer">
<summary>Show answer</summary>

With `<=`, an edge of cost 0 between two nodes of equal distance would keep queuing them, and a cycle of free edges would make the loop run for ever. Strict improvement means a node is queued only when something really got better.

</details>

**4. Cost 2.** The costs are 0, 1 and 2. Can you still use one deque?

<details class="answer">
<summary>Show answer</summary>

Not with the same rule. A cost-2 edge gives a node a distance two more than the front, and the deque would then hold three different values. Either split every cost-2 edge into two cost-1 edges, or use a priority queue.

</details>

**5. Compare.** On a grid of a million cells, why is 0-1 BFS preferred to Dijkstra when the costs are 0 and 1?

<details class="answer">
<summary>Show answer</summary>

It runs in `O(V + E)` rather than `O(E log V)`, and the code is shorter: there is no priority queue and no pair of values to keep in order.

</details>

**6. Spot the bug.** A student writes `if (cost == 0) dq.push_back(u); else dq.push_front(u);`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The doors are swapped. Paid nodes are put at the front and are processed before cheaper ones. Because a node is queued again on every improvement, the final distances still come out right, but the guarantee that the front is the smallest value is gone. Nodes are taken out many times, and on large inputs the running time can grow far beyond linear.

</details>

### Variants and extensions

- **Cost 0 on the node, not the edge.** Some problems charge for *entering* a certain kind of cell. Treat the cost as that of the edge into the cell.
- **Small integer costs.** If every cost is at most `C`, use `C + 1` queues (one per distance modulo `C + 1`), the *Dial* variant, or split edges.
- **Multi-source 0-1 BFS.** Put all sources at the front with distance 0 ([[GR-03.01]]).
- **BFS over states with free and paid moves.** Combine this section with [[GR-03.03]]: the state graph can have 0-1 costs as well.
- **Weighted shortest paths.** Anything with other costs goes to [[GR-04]].

### What to practise next

- Go on to [[GR-03.03]] to put extra information into the node.
- Solve the signpost problem with Dijkstra, then with 0-1 BFS, and compare the running times on a 1000 by 1000 grid.
- Think of three situations from daily life that have free and paid steps (changing buses, free and paid roads) and write each as a graph.

### Quick recap

- 0-1 BFS finds the cheapest walk when each step costs 0 or 1.
- Take from the front; a free step pushes to the front and a paid step pushes to the back.
- Queue a node again only on a strict improvement; stale entries are harmless.
- There is no visited flag: `dist` is the only record, started at a large value.
- It runs in `O(V + E)`, and it is Dijkstra's algorithm with a two-valued priority queue.
- Costs other than 0 and 1 need another tool.
