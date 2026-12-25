---
id: GR-10.02
title: "Ford–Fulkerson and Edmonds–Karp"
level: L6
hard: false
prereqs: [GR-10.01]
cues: ["augmenting path method", "Ford Fulkerson", "shortest augmenting path", "breadth first search for a path with room", "small network maximum flow", "integer capacities give integer flow", "exponential worst case"]
---

> [!story] Two thousand trips across one narrow bridge
> Picture a diamond whose outer pipes hold a thousand units each, with one thin pipe of capacity 1 across the middle. A search that happens to cross the thin pipe every time sends one unit, then takes it back on the next trip, then sends it again.
>
> Two thousand searches later it has the answer that two searches would have found: a thousand through the top and a thousand through the bottom.
>
> The method was correct all along. Its choice of path was terrible.

**Ford–Fulkerson** is the plain loop: while an augmenting path exists, push the bottleneck along it. **Edmonds–Karp** is the same loop with one rule added: always take a path with the fewest edges, found by breadth first search. That single rule turns a running time that depends on the capacities into one that depends on the size of the graph alone.

### The picture: always the shortest errand

> [!picture] Fewest turns first
> Each round, a runner explores the residual graph ring by ring and reports the first route that reaches the sink.
>
> | In the picture | In the algorithm |
> |---|---|
> | rings around the source | BFS layers |
> | the route back to the start | parent pointers |
> | the narrowest step | bottleneck |
> | opening a way back | increasing the reverse residual |
> | no route found | the flow is maximum |

![The first shortest path](img/edmondskarp.svg)

### The idea in plain words

Hold the remaining room between every pair of vertices. Each round: breadth first search from the source over pairs with positive room, stop when the sink is found, walk the parent pointers back to find the bottleneck, then walk them again to subtract it forwards and add it backwards. When the search fails, the total pushed is the maximum.

With whole-number capacities every bottleneck is a whole number, so every round adds at least 1 and the loop must end. It also means a maximum flow with whole numbers on every edge always exists. Later lessons lean on that: a flow of whole units is a set of yes or no decisions.

### A tiny example by hand

Use the network with capacities 1-2: 3, 1-3: 2, 2-3: 1, 2-4: 2, 3-4: 3.

> [!pause] Before the table: predict
> Which path does the first search find, and how much does it push?

> [!pause] Count the rounds
> In the thin-bridge diamond, how many rounds does the shortest-path rule need?

<details class="answer">
<summary>Then check</summary>

Two. The paths through the top and through the bottom have two edges each, while any path using the middle has three.

</details>

{{trace: GR-10/edmondskarp.trace.md}}

Three rounds succeed and the fourth finds nothing. The total is 5, equal to the capacity leaving vertex 1, so it cannot be larger.

### The precise version

The table version below stores a square array of remaining room. Parallel edges add up, and opposite edges share the array safely because pushing one way adds room the other way. It suits a few hundred vertices. For larger sparse graphs, store edge lists with a partner index, as the next lesson does.

{{code: GR-10/edmondskarp.teach.cpp region=solve}}

Rules to remember:

1. Add parallel capacities; ignore self-loops.
2. Search by breadth first so the path has the fewest edges.
3. Stop as soon as the sink receives a parent.
4. Bottleneck first, then update both directions.
5. When the search fails, return the total.

### Why it works

**In one breath.** Shortest paths never get shorter, each edge can be the bottleneck only about V/2 times, so there are O(VE) rounds of O(E) each.

**In more detail.** Let d(v) be the number of residual edges on a shortest path from s to v. A push along a shortest path only creates backward edges, each going from layer i+1 to layer i. Such an edge can never give a shortcut, so no d(v) ever decreases.

Each round saturates at least one edge, say u to v, with d(v) = d(u) + 1. For that edge to be used again, flow must first return along v to u, on a shortest path where d(u) = d(v) + 1 at that later time. Since d(v) has not dropped, d(u) has grown by at least 2. Distances are below V, so each pair is a bottleneck at most about V/2 times. With O(E) pairs there are O(VE) rounds. The bound never mentions the capacities.

**Check on the tiny example.** In the tiny example the path lengths were 2, 2, then 3. They only went up.

### What it costs

O(V E^2) with edge lists. The square-array version costs O(V^2) per search, fine for V around 500 with modest flow. Plain Ford–Fulkerson with depth first search costs O(E F) where F is the answer, which is acceptable when F is small, for example at most the number of vertices.

### Example problem E1: most that can be delivered

> **Problem.** n depots are joined by m one-way roads, each able to carry a number of crates per day. Find the most crates per day that can travel from depot 1 to depot n.
>
> Limits: n up to 500, m up to 10000, capacities up to 10^9.
>
> Example: four depots, roads 1-3 (10), 1-4 (10), 3-4 (1), 3-2 (10), 4-2 (10); here n is 4, so the answer counts crates reaching depot 4: 11.

**Plan.** Build the room table and repeat shortest augmentation. Store room as 64-bit.

**Testing.** The brute force takes the minimum over every wall separating 1 from n, for up to 7 vertices. 1,000 random networks and edge cases, including no roads and roads pointing the wrong way, agree.

**Contest version.**

{{code: GR-10/edmondskarp.contest.cpp region=snippet}}

#### A worked example with a take-back

Set unit capacities on 1-2, 1-3, 2-4, 3-4, 2-3 and suppose the search tries neighbours in an order that would favour 1, 2, 3, 4. Breadth first search cannot choose it first, because 1, 2, 4 has two edges and is found before anything of length three. That is the whole protection. Now remove edge 2-4 and add 3-5 and 2-6 with 6-5 as a longer exit: the early short path may then block, and a later, longer search walks an edge backwards to free it. Shortest does not mean never undoing. It means undoing happens in paths of strictly greater or equal length, never in a way that cycles.

#### Choosing wide paths instead

Another good rule is to take paths with large bottlenecks. **Capacity scaling** sets a threshold at the largest power of two not above the biggest capacity, searches only edges with at least that much room, and halves the threshold when the search fails. Each phase needs at most E augmentations, giving O(E^2 log C), where C is the largest capacity. It is a two-line change to any path search and is useful when capacities are huge and the graph is small.

#### When the simple loop is the right tool

If the answer is bounded by something small, a depth first search per unit is the shortest program. Matching n items to n slots needs at most n augmentations, each costing O(E). Counting up to three disjoint routes needs at most three. Do not reach for heavier machinery before reading the bound on the answer.

#### Reading the flow back

After the loop, the flow on an original edge u to v can be recovered from the table only if you kept the original capacity: subtract the remaining room. With opposite edges present, the difference can be negative on one side, meaning the net flow goes the other way. Edge lists avoid the ambiguity, which is one more reason to prefer them when the problem asks for the actual assignment.

#### A second worked trace, with numbers

Run the method on six vertices with edges 1-2: 10, 1-3: 10, 2-4: 4, 2-5: 8, 3-5: 9, 4-6: 10, 5-4: 6, 5-6: 10, and 2-3: 2. The first search reaches 6 in three edges, along 1, 2, 4, 6, with bottleneck 4. The second finds 1, 2, 5, 6 and pushes min(6, 8, 10) = 6, which fills 1-2. The third takes 1, 3, 5, 6: edge 5-6 has 4 left, so 4 units go. The fourth must use 1, 3, 5, 4, 6, four edges long, with room 5 on 3-5, 6 on 5-4 and 6 on 4-6, so it pushes 5. The fifth search stops: 1-3 has 1 unit of room, leading to 3, and 3-5 is full. The total is 4 + 6 + 4 + 5 = 19, and the wall around vertices 1 and 3 is 1-2 at 10 plus 3-5 at 9, which is 19. Notice the lengths: 3, 3, 3, 4. They never fall.

#### How to test your own version

Three small inputs catch most errors. A graph with no edges must print 0. Two parallel edges from source to sink must add their capacities. The diamond with unit capacities and the middle edge must print 2 whatever order the edges are given in. Then compare with a brute force that tries every wall, which is short to write for eight vertices and is the check used for this lesson.

### Where the picture breaks

> [!picture] The runner is not clever
> Ring by ring search says nothing about which path is wide. It only promises a bound on the number of rounds.
>
> | The picture says | What to remember |
> |---|---|
> | shortest is best | shortest limits rounds; a single round may push very little |
> | the table is free | it needs V squared memory |
> | each road once | a road can be the bottleneck many times |
> | the answer is a path | the answer is the sum of many paths |

### Mistakes and misconceptions

> [!watch] Taking any path you find
> In the diamond with outer capacities of 10^9 and a middle edge of 1, depth first search may go through the middle each time. Each round then adds 1, and you need 2·10^9 rounds. Breadth first search takes the two short routes and ends after two rounds.

> [!watch] Not adding room backwards
> If the first route in the diamond is 1, 2, 3, 4 and you only subtract, no second route exists: flow 1 instead of 2. The reverse room lets a later route cancel the use of 2-3. After pushing `x`, always do `room[u][v] -= x` **and** `room[v][u] += x`.

> [!watch] Overwriting parallel edges
> Two pipes lead from 1 to 2, with 3 and 4. `cap[u][v] = c` keeps only the 4, and the flow is 4 instead of 7. Write `cap[u][v] += c`. With edge lists the problem does not arise, because each pipe is an entry of its own.

> [!watch] Stop the search late
> The sink may be labelled in the first round, while 100,000 other vertices still wait in the queue. If you stop only when the sink is **popped**, you visit all of them for nothing. The result is right in both cases. Stop as soon as the sink gets its label, because the path is already a shortest one.

> [!watch] Irrational capacities are harmless
> "Each round adds something, so it must end" is true for integers, where each round adds at least 1. With a capacity such as `(√5 − 1)/2`, the gains can shrink for ever, and plain Ford–Fulkerson never finishes. Edmonds–Karp ends in any case. Contest inputs are integers.

> [!watch] Infinity can be the largest 64-bit value
> An edge has the room 9223372036854775807, and 5 units are taken back into it. The sum becomes −9223372036854775804, and the edge seems to be closed. Choose a value that is larger than every possible flow but leaves space, such as `10^18`.

> [!watch] Trusting Edmonds–Karp at every size
> The bound is `V · E²`. For 5,000 vertices and 30,000 edges that is 4.5·10^12. Real inputs need far fewer rounds, but each round still reads all edges. If the statement allows such sizes, use Dinic from the start.

### Check yourself

**1. Trace.** Paths have bottlenecks 4, 1, 3. What is the flow?

<details class="answer">
<summary>Sum.</summary>

8. Each route adds its bottleneck to the total: `4 + 1 + 3`.

</details>

**2. Reason.** Why does the loop end with integer capacities?

<details class="answer">
<summary>Progress.</summary>

Each round adds at least 1 and the value is bounded by the capacity leaving s.

</details>

**3. Predict.** Can the next shortest path be shorter than the last?

<details class="answer">
<summary>Distances.</summary>

No. Pushing along shortest paths only adds edges that lead one level back. They can make other paths longer, never shorter.

</details>

**4. Cost.** The answer is at most 50 and there are 10^5 edges. Which loop?

<details class="answer">
<summary>E F.</summary>

Plain augmentation. At most 50 rounds with 10^5 edges each are about 5 million edge visits.

</details>

**5. Debug.** The program prints less than expected on a graph with two-way roads.

<details class="answer">
<summary>Array.</summary>

Look at the line that changes the opposite cell. It must **add** the push, since that cell also holds the capacity of the other direction. Replacing it loses this room.

</details>

**6. Build.** How do you report which vertices are on the source side?

<details class="answer">
<summary>Last search.</summary>

They are the vertices that the last, failing search has reached. All others are on the sink side.

</details>

**7. Decide.** Capacities up to 10^18 and V = 20. Is a path per unit possible?

<details class="answer">
<summary>No.</summary>

No, that could take `10^18` rounds. Use shortest paths, whose number of rounds does not depend on the capacities, or capacity scaling.

</details>

### Change one thing

Ask for only whether at least k units can travel. Stop the loop once the total reaches k, and cap each bottleneck so it does not overshoot.

### Variants and extensions

- Ford–Fulkerson with depth first search for small answers.
- **Large steps first.** Use only edges with at least `Δ` left, start with a large power of two and halve it. That needs about `m log C` rounds.
- Dinic groups all shortest paths of one length into one phase.

### What to practise next

- Read Dinic next.
- Run the thin-bridge diamond by hand with both rules.

### Quick recap

- Ford–Fulkerson: push while a path exists.
- Edmonds–Karp: fewest edges first.
- Distances never decrease, so O(V E^2).
- Whole capacities give a whole maximum flow.
