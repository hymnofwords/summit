---
id: GR-12.01
title: "Dijkstra on product graphs (node × state)"
level: L6
hard: true
prereqs: [DS-09]
cues: ["shortest path where you may use k coupons, tickets or free edges", "the cost of an edge depends on what you did before", "n is large but k is at most about 10"]
---

> [!story] One voucher, two towns
> Meera is driving to a wedding. Her map shows towns, roads and the toll for each road. A friend has given her one voucher that pays for any single toll. The question sounds small, yet it breaks the usual method at once. When she reaches a town, two facts describe her position: where she is, and whether the voucher is still in her pocket.
>
> Arriving at town B with the voucher unused after paying 4 is not better or worse than arriving at B with the voucher spent and nothing paid. The first costs more now and keeps an option. The second is cheap now and has no option left. Neither one can be thrown away.

Ordinary Dijkstra keeps one best number for each node. This lesson keeps one best number for each pair of a node and a situation, and then runs the same Dijkstra without changing its logic at all. The idea has a long name, the product graph, and a short meaning: draw a copy of the map for every situation you can be in.

### The picture: copies of the map stacked in layers

> [!picture] Stack of transparent maps
> Print the road map on two transparent sheets and lay one above the other. The lower sheet means the voucher is unused. The upper sheet means it has been spent. A paid road stays on its own sheet. Spending the voucher on a road takes you from the lower sheet up to the upper one, at cost zero. Nothing ever takes you back down.
>
> | In the picture | In the problem |
> |---|---|
> | Which sheet you are on | How many free rides are used |
> | A road on the same sheet | Pay the toll |
> | A climb to the sheet above | Ride free, one ticket gone |
> | A town on any sheet | You have arrived |

![The same town appears once per layer, and a free ride is an arc that goes up one layer.](img/product.svg)

### The idea in plain words

The trouble with coupons, fuel, keys and parity is that the best way to stand at a node is no longer a single number. The cure is to make the situation part of the node. A state is a pair, written (node, extra). Every move in the story becomes an arc from one state to another with a fixed non negative weight. Once that is true, there is nothing new to invent: the shortest route in the story is the shortest path in the graph of states, and Dijkstra finds it.

You do not build the bigger graph in memory. You generate the arcs of a state when you take it from the queue. From state (v, used) each road v to u of weight w gives an arc to (u, used) of weight w, and, if used is below k, an arc to (u, used + 1) of weight 0. The distance table gets a second index.

The price is size. With k free rides there are n times (k + 1) states and about m times (2k + 1) arcs. That is why such problems always keep k small: it multiplies everything.

### A tiny example by hand

Two roads: A to B costs 4 and B to C costs 7. You hold one ticket and travel from A to C.

> [!pause] Before the table: predict
> What is the cheapest total: 4, 7 or 11? Decide which road deserves the ticket before reading on.

> [!pause] Predict the stale entry
> State (C, 1) is first given the cost 7, by paying nothing to reach B and then paying 7. Later it improves to 4. What happens to the old queue entry with 7?

<details class="answer">
<summary>Then check</summary>

It stays in the queue. When it surfaces, its key 7 no longer equals the table value 4, so the loop skips it. This is the same lazy deletion as in plain Dijkstra, applied to states.

</details>

{{trace: GR-12/product.trace.md}}

The answer is 4: pay the cheaper road and ride the dearer one free. The table shows the order in which states leave the queue. Notice that B leaves twice, once on each layer, and both visits matter. The visit with the ticket unused is the one that reaches C for 4.

### The precise version

Let G be a directed graph with non negative weights and let k be the number of free edges allowed. The product graph has a vertex (v, j) for every node v and every j from 0 to k. For each edge u to v of weight w it has an edge from (u, j) to (v, j) of weight w, and for j below k an edge from (u, j) to (v, j + 1) of weight 0. The answer is the smallest distance from (s, 0) to any (t, j).

In the code a state is packed into one integer, v times (k + 1) plus j, so that the distance table is a single flat array. Unpacking uses division and remainder by k + 1.

{{code: GR-12/product.teach.cpp region=solve}}

Rules to remember:

1. A state must hold everything that changes what you may do next, and nothing more.
2. Every move must have a non negative cost, or Dijkstra is not allowed.
3. Arriving at the target in any layer counts, because leftover tickets have no value.
4. Count states and arcs before coding: they multiply by the number of situations.

### Why it works

**In one breath.** The states and arcs form an ordinary graph with non negative weights, so Dijkstra on it is correct, and its paths are exactly the legal journeys.

**In more detail.** The claim has two halves. First, every legal journey is a path of the product graph with the same cost: follow the journey and, at each road, take the paying arc or the climbing arc according to whether you used a ticket there. The layer number always equals the number of tickets used, so you never climb above k.

Second, every path of the product graph is a legal journey: each arc corresponds to a real road, and the number of climbing arcs on the path is at most k because each climbs one layer and there are only k climbs available. So the two sets match, cost for cost, and the minimum over one equals the minimum over the other.

Stopping at the first time the target leaves the queue is safe. States leave in order of cost, so the first state with node t has the smallest cost among all of them, whatever its layer.

**Check on the tiny example.** In the two road example the legal journeys cost 11, 7 and 4: no ticket, ticket on the first road, ticket on the second. The product graph has exactly those three paths from (A, 0) to a C state, and Dijkstra returns 4.

### What it costs

There are n(k + 1) states and at most m(2k + 1) arcs. Time is O((n + m) k log(nk)) and memory O(nk) beyond the graph. With n and m at 100,000 and k equal to 10 that is about 1.1 million states and 2.1 million arcs, comfortably inside a second or two. With k near n it is hopeless, and you need a different idea, such as binary searching on a threshold.

### Example problem E1: Free rides

> **Problem.** Given a directed graph with n nodes and m edges with non negative weights and an integer k, find the cheapest route from node 0 to node n - 1 when up to k edges cost nothing. Print -1 if there is no route.
>
> Limits: n up to 100,000, m up to 200,000, k up to 10, weights up to 10^9.
>
> Example: roads 0 to 1 cost 4 and 1 to 2 cost 7 with k = 1 give 4.

**Plan.** Run Dijkstra over pairs of node and tickets used. Each road gives a paying move and possibly a free move. Stop at the first pop of node n - 1.

**Testing.** The brute force repeats Bellman-Ford style relaxation over every layer until nothing can change, with no queue and no early exit. One thousand random graphs with zero weights, parallel edges and k from 0 to 3 agree with it, as do the hand written edge cases.

**Contest version.**

{{code: GR-12/product.contest.cpp region=snippet}}

**Choosing the extra part.** Ask: if I stand at this node twice, what could make the two visits allow different futures? Tickets left, fuel in the tank, the set of keys held, whether the last move was odd or even, the colour of the last road. That answer is the second coordinate. If two visits can differ only in cost, no coordinate is needed.

**Half price instead of free.** If the voucher halves one toll, only one line changes: the climbing arc has weight w divided by 2 instead of 0. Everything else, including the proof, stays as it is. The same is true for a voucher that subtracts a fixed amount and never goes below zero.

**Keys and doors.** With six keys there are 64 possible sets, so a state is (cell, set). Picking up a key moves you to a state with a bigger set, at no cost beyond the step itself. When all steps cost the same, a breadth first search over states replaces Dijkstra.

**Layers that never go back.** In the voucher problem the layer number only rises. That means you could also solve layer 0 fully, then layer 1 using layer 0, and so on: a dynamic program over layers with a Dijkstra inside each. It gives the same numbers. The single queue version is shorter and also works when the layer can go down, as with fuel that refills.

**A dominance shortcut.** With fuel, arriving at a town with less cost and more fuel is strictly better. Some solutions drop dominated states as they go, which can cut the work sharply. It is an optimisation only: write the plain version first, check it on small inputs, and prune afterwards.

### Where the picture breaks

> [!picture] Where the stack of maps misleads
> Sheets suggest that the copies are separate maps you could study one at a time, and that they all look alike.
>
> | The picture says | What to remember |
> |---|---|
> | Each layer is a full copy | Only states you actually reach are ever touched |
> | You only move upward | Fuel or parity states move in circles |
> | Every road exists on every sheet | A door may exist only on sheets holding its key |
> | Two layers, small picture | Layers multiply when two features combine: 11 tickets times 64 key sets is 704 |

### Mistakes and misconceptions

> [!watch] One distance per node
> Two routes lead to V: one costs 4 but has used the ticket, one costs 6 and still holds it. The last road costs 10. If only `dist[v] = 4` is kept, the answer is 14. With the second route the last road is free: 6. Keep one distance for each pair of node and tickets.

> [!watch] Spending greedily
> The route has a road of 50 and then one of 100. If the voucher goes to the first expensive road, you pay 100. If you wait, you pay 50. At the first road nobody knows what follows. Let the search try both: pay and stay in the layer, or ride free and change the layer.

> [!watch] Forcing all tickets to be used
> There is one road to the target, and you hold 3 tickets. The state (target, 3) is never reached, and the program reports "no route", although the ride is free with one ticket. The statement says **at most** k. Take the smallest distance over all layers.

> [!watch] Index collisions
> For `k = 2`, the used tickets are 0, 1 or 2: three layers. With `v * k + j`, state (0, 2) has the number 2, and so has (1, 0). Two different places share one distance, and routes jump between them. Multiply by `k + 1`.

> [!watch] Negative climbing arcs
> A bonus of 5 is written as an arc of weight −5. From A, the road to T costs 3, and the way through B costs `4 − 5 = −1`. Dijkstra closes T with 3 before it looks at B. Its proof needs arcs of at least 0. Change the model, or use Bellman–Ford.

> [!watch] Thirty two bit distances
> Weights up to 10^9 along a long path overflow int. Use a 64 bit type.

> [!watch] Marking visited too early
> S has a road to T of length 10, and a way through A of `1 + 1`. T is pushed first with 10. If it is marked now, the better offer 2 is refused later. A state is final only when it **leaves** the queue. Pushing the same state twice is fine.

### Check yourself

**1. Recall.** What is a state in this method?

<details class="answer">
<summary>Two parts.</summary>

A node together with the extra facts, such as the tickets left. Only facts that change what can happen next belong to it.

</details>

**2. Predict.** With n = 1000 and k = 3, how many states exist?

<details class="answer">
<summary>Multiply.</summary>

4000, because there are k + 1 layers from 0 to 3.

</details>

**3. Trace.** In the tiny example, which state reaches C for cost 4 first?

<details class="answer">
<summary>Which layer is B on?</summary>

(B, 0). It has cost 4, and the free ride adds nothing, so (C, 1) gets 4 as well.

</details>

**4. Explain why.** Why may the search stop at the first pop of node t?

<details class="answer">
<summary>Order of pops.</summary>

Pops come in non decreasing cost, so no later state of t can be cheaper.

</details>

**5. Modify.** The voucher halves a toll. What changes?

<details class="answer">
<summary>One arc weight.</summary>

Only the climbing arc changes: it costs `w / 2` instead of 0. If `w` may be odd, double all weights first, or follow the rounding rule of the statement.

</details>

**6. Find the bug.** A solution keeps one visited flag per node. What goes wrong?

<details class="answer">
<summary>Two layers.</summary>

The first visit blocks the second layer, so a useful dearer arrival is lost.

</details>

**7. Apply.** A grid has doors needing keys, and all steps cost 1. Which search?

<details class="answer">
<summary>Unit costs.</summary>

Breadth first search over states (cell, key set). All steps cost the same, so no priority queue is needed.

</details>

### Change one thing

Suppose the k free rides must be on consecutive roads, as with a day pass. Then the count of used tickets is not enough. You need a state that says whether the pass is unused, active with j rides left, or finished. The method is unchanged, only the list of situations and the arcs between them.

### Variants and extensions

- Free, half price or fixed discount on up to k edges.
- Parity states, for shortest walks of even length.
- **Keys and doors.** The state is (cell, set of keys). With 6 keys that is 64 copies of the grid.
- **Fuel.** The state is (town, litres). Edges are "buy one litre" and "drive".

### What to practise next

- Solve a voucher problem, then add a second kind of voucher.
- Code the next lesson, where the state is how many times a node has been taken.

### Quick recap

- Put the situation into the node.
- Generate arcs on the fly; do not build the big graph.
- Plain Dijkstra, two dimensional table.
- Cost is multiplied by the number of situations.
