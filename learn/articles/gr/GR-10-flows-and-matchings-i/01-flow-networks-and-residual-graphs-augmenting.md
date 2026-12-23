---
id: GR-10.01
title: "Flow networks, residual graphs and augmenting paths"
level: L6
hard: false
prereqs: [DS-09]
cues: ["maximum flow in a network", "capacities on directed edges", "how much can travel from source to sink", "can this plan be improved", "residual graph", "augmenting path", "undo an earlier choice"]
---

> [!story] The water plan that could not be fixed
> A town sends water from one reservoir to one tank through a handful of pipes. Each pipe has a limit. A clerk fills the plan greedily: find any route with room, send as much as fits, repeat until no route is left.
>
> The plan stops at 1 unit. A neighbour, looking at the same pipes, gets 2. The clerk did nothing forbidden. One early route used a middle pipe that should have stayed empty, and the method had no way to change its mind.
>
> The repair is a second kind of move: take back some of what you already sent.

A **flow network** is a directed graph in which every edge has a capacity, one vertex is the source and another is the sink. A flow says how much travels along each edge. The job is to send as much as possible from source to sink. This lesson builds the two ideas the rest of the topic rests on: the residual graph and the augmenting path.

### The picture: pipes with taps that run both ways

> [!picture] Room left and room to return
> Beside every pipe, imagine a second, invisible pipe pointing backwards. It holds exactly what is flowing forwards now.
>
> | In the picture | In the algorithm |
> |---|---|
> | pipe limit | capacity c of an edge |
> | water moving now | flow f on the edge |
> | spare room | forward residual edge, c - f |
> | water you may pull back | backward residual edge, f |
> | a route with room all the way | augmenting path |
> | the narrowest point of that route | bottleneck |

![A small flow network](img/residual.svg)

### The idea in plain words

Keep two numbers in mind for every edge: how much more fits, and how much could be taken back. Draw an edge for each positive number. The result is the **residual graph**. Any path from source to sink in it, forwards or backwards along the original pipes, lets the total go up.

A flow is legal when two rules hold. First, no edge carries less than zero or more than its capacity. Second, at every vertex except source and sink, what comes in equals what goes out. Nothing is stored and nothing appears from nowhere. The **value** of a flow is the net amount leaving the source, which equals the net amount arriving at the sink.

Pushing along a residual path keeps both rules. Each middle vertex on the path receives the same extra amount that it passes on. A backward step is read as the vertex sending less where it sent before, and the books still balance.

### A tiny example by hand

Take the diamond with vertices 1 to 4 and edges 1-2, 1-3, 2-3, 2-4, 3-4, each with capacity 1. Suppose the first route chosen is 1, 2, 3, 4.

> [!pause] Before the table: predict
> After that route, is there any path from 1 to 4 that only uses unused capacity? Which edge would you like to take back?

> [!pause] Bottleneck check
> A residual path has rooms 5, 2 and 7 on its three edges. How much can you push, and what happens to the edge with room 2?

<details class="answer">
<summary>Then check</summary>

Push 2, the smallest room. That edge now has room 0 and disappears from the residual graph in that direction, while its reverse gains 2.

</details>

{{trace: GR-10/residual.trace.md}}

The second path walks the middle pipe against its direction. That removes the unit from 2-3, so the final flow is one unit on 1-2-4 and one on 1-3-4.

### The precise version

For a flow f on a network with capacities c, the residual capacity of the pair (u, v) is c(u, v) - f(u, v) if the edge exists, plus f(v, u) if the opposite edge carries flow. The residual graph holds the pairs with positive residual capacity. An augmenting path is a path from s to t in it. The code below takes a proposed flow, checks that it is legal, and reports whether an augmenting path still exists.

{{code: GR-10/residual.teach.cpp region=solve}}

Rules to remember:

1. Check every edge: flow between 0 and capacity.
2. Check every vertex except s and t: net flow zero.
3. Add a forward residual edge when flow is below capacity.
4. Add a backward residual edge when flow is above zero.
5. A path from s to t means the flow can grow; no path means it is maximum.

### Why it works

**In one breath.** An augmenting path lets you add its bottleneck to the value while keeping the flow legal, and when no such path exists a wall of full edges proves nothing bigger is possible.

**In more detail.** Let k be the smallest residual capacity on the path. On a forward step add k to the edge; it had room for k. On a backward step subtract k; it carried at least k. So limits still hold. At a middle vertex the path enters once and leaves once, and the two changes cancel in the balance. The source gains k of net outflow, so the value rises by k.

For the other direction, suppose no augmenting path exists. Let A be the set of vertices reachable from s in the residual graph. The sink is outside A. Every original edge leaving A is full, or its end would be reachable. Every edge entering A is empty, or the backward step would be available. The value equals flow out of A minus flow into A, which is now the total capacity of edges leaving A. No flow can push more than that through this wall.

**Check on the tiny example.** In the diamond, after both units, vertex 1 has no spare room on either edge, so A holds only vertex 1. The two edges leaving it have total capacity 2, which equals the value.

### What it costs

Checking one flow takes time proportional to vertices plus edges: one pass over the edges and one graph search. The expensive part of max flow is how many augmenting paths you need, which the next two lessons address.

### Example problem E1: is the plan finished?

> **Problem.** A network has n vertices and m edges, source 1 and sink n. For each edge you are told its capacity and the amount a proposed plan sends on it. Print INVALID if the plan breaks a rule. Otherwise print IMPROVABLE or MAXIMUM followed by the value of the plan.
>
> Limits: n up to 100000, m up to 200000, capacities up to 10^9.
>
> Example: two vertices, one edge of capacity 5 carrying 5 gives MAXIMUM 5; carrying 6 gives INVALID.

**Plan.** Verify the two rules, then search the residual graph from vertex 1. Use 64-bit sums: a vertex can collect many large flows.

**Testing.** The brute force recomputes the answer by listing every set containing the source and not the sink, and comparing the plan value with the smallest wall. 1,000 random small networks and hand-made edge cases agree.

**Contest version.**

{{code: GR-10/residual.contest.cpp region=snippet}}

#### A worked example of undoing

Take capacities 1-2: 3, 1-3: 2, 2-3: 1, 2-4: 2, 3-4: 3, which is the network drawn above. A careless order sends 1 unit on 1, 2, 3, 4 first. Now 1-2 has room 2, 2-3 has none, 3-4 has room 2. Next send 2 on 1, 2, 4: now 1-2 is full. Then 1, 3, 4 has room min(2, 2) = 2. The total is 5, and no backward step was needed, because capacity 3 on 1-2 left slack. Now set every capacity to 1. After 1, 2, 3, 4 the only room left leaving vertex 1 is on 1-3, which leads to 3, and 3-4 is full. Without the backward step from 3 to 2 the plan stops at 1, although 2 is possible. Whether you need to undo depends on the capacities and on the order, so the method must always offer the move.

#### Several sources, several sinks, limits on vertices

Many statements do not mention a single source or sink. Add a new vertex joined to every real source with an edge whose capacity is that source's supply, and do the same for sinks. A limit on how much may pass through a vertex becomes an edge: split the vertex into an entry and an exit joined by an edge with that limit, as lesson 5 does. An undirected pipe with limit c becomes two directed edges, each of capacity c. These tricks keep every later algorithm unchanged.

#### Flows as sets of paths

Any legal flow with whole-number values can be taken apart into paths from source to sink, plus possibly some loops that carry flow round in circles without adding to the value. Follow positive edges from the source until you reach the sink, subtract the smallest amount seen, and repeat. Each step empties at least one edge, so there are at most m paths. This is how a numeric answer turns back into routes, assignments or pairs.

### Where the picture breaks

> [!picture] Water does not remember
> Real water cannot be pulled back through a pipe. In the algorithm, a backward step is bookkeeping: it lowers a number that was chosen earlier.
>
> | The picture says | What to remember |
> |---|---|
> | water flows backwards | only the planned amount decreases |
> | pipes are physical | a residual edge can exist where no pipe points that way |
> | more routes means more water | the narrowest wall decides, not the number of routes |
> | the plan is one path | the final flow is a mixture and can be split many ways |

### Mistakes and misconceptions

> [!watch] Greedy paths are enough
> In the diamond, the first route may be 1, 2, 3, 4. Now every other route is blocked, and a program without backward edges prints 1. Two units are possible: 1-2-4 and 1-3-4. The backward edge 3-2 takes the bad unit back, so add room to the reverse edge on every push.

> [!watch] Reading "residual" as "unused"
> In the diamond, the first route 1, 2, 3, 4 fills three edges. Looking only at unused room, 3 has no way on, and you stop at a flow of 1. The residual graph also has the edge 3 to 2, which takes the unit back. With it you find 1, 3, 2, 4 and reach 2.

> [!watch] Conservation holds everywhere
> For a flow of 2, the source sends out 2 and receives nothing. A checker that asks for "in = out" at every vertex rejects this right flow. The rule is only for the inner vertices. At the source and the sink, the difference is the value itself.

> [!watch] Value is the sum of all edge flows
> One unit goes along 1-2-4 and one along 1-3-4. All four edges together carry 4, but only 2 units arrive. Each unit is counted once per edge of its path. Add what leaves the source, and subtract what returns to it.

> [!watch] Opposite edges cancel in the input
> Edges u to v and v to u are separate and each has its own capacity. Merge them only if you add capacities, never subtract.

> [!watch] 32-bit totals are fine
> Three edges with capacity `10^9` already carry `3·10^9`, and an `int` shows −1294967296. Each single capacity fits, so the input gives no warning. With 200,000 edges the sum can reach `2·10^14`. Use `long long` for balances and for the value.

> [!watch] A self-loop matters
> An edge from 3 to 3 with capacity 5 looks like extra room. But a unit that uses it stands at 3 again and is no closer to the sink. In the balance of vertex 3 it counts once as incoming and once as outgoing. Skip such edges when reading.

### Check yourself

**1. Trace.** Edge 1-2 has capacity 7 and flow 3. Which residual edges come from it?

<details class="answer">
<summary>Two directions.</summary>

1 to 2 with room `7 - 3 = 4`, and 2 to 1 with room 3, because these 3 units can be taken back.

</details>

**2. Check.** A middle vertex receives 4 and sends 5. Is the flow legal?

<details class="answer">
<summary>Balance.</summary>

No. The vertex sends one unit more than it receives, so it creates flow. Only the source may do that.

</details>

**3. Reason.** Why does pushing the bottleneck keep capacities legal?

<details class="answer">
<summary>Smallest room.</summary>

Every edge on the path has at least that much room in the direction used.

</details>

**4. Predict.** No augmenting path exists and 3 vertices are reachable from s. What is true of edges leaving those 3?

<details class="answer">
<summary>Wall.</summary>

They are all full, otherwise the search would have crossed them. Edges that come back into the set are empty, for the same reason.

</details>

**5. Build.** Two factories supply 10 and 4 units. How do you make one source?

<details class="answer">
<summary>New vertex.</summary>

Add a new vertex with edges of capacity 10 and 4 to the factories. The capacities make sure that no factory gives more than it has.

</details>

**6. Cost.** What does one residual search cost?

<details class="answer">
<summary>Graph search.</summary>

Proportional to vertices plus edges. It is an ordinary search, in which an edge counts if its room is positive.

</details>

**7. Decide.** A flow has value 6 and some set around s has leaving capacity 6. Can the flow grow?

<details class="answer">
<summary>Upper bound.</summary>

No. Everything that leaves the source must cross that border, and only 6 units fit. The flow already uses all of them.

</details>

### Change one thing

Give one edge an infinite capacity. The algorithm is unchanged, but that edge can never be part of a finite wall. Modelling problems use this to express "this combination is forbidden".

### Variants and extensions

- Lower bounds: an edge must carry at least some amount. Shift the forced amount into vertex supplies and demands.
- Costs per unit turn max flow into min-cost flow, a later topic.
- Undirected networks use one pair of residual edges, each starting at full capacity.

### What to practise next

- Do the next lesson: it chooses the augmenting paths well.
- Draw the residual graph by hand for a four-vertex network after two pushes.

### Quick recap

- Legal flow: within capacity and balanced at middle vertices.
- Residual graph: spare room forwards, sent amount backwards.
- Augmenting path: a source to sink path in the residual graph.
- No path means maximum, proved by a wall of full edges.
