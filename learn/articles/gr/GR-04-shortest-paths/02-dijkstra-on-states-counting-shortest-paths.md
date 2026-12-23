---
id: GR-04.02
title: "Dijkstra on states, and counting shortest paths"
level: L4
hard: false
prereqs: [GR-04.01]
cues: ["Dijkstra on states", "Dijkstra over states", "state graph with costs", "position plus extra information", "fuel and prices", "gas station problem", "state index town times capacity plus fuel", "zero cost edges", "counting shortest paths", "number of cheapest routes", "count paths modulo", "ways array", "tie in Dijkstra", "equal distance adds ways", "which roads lie on a cheapest route", "Dijkstra from both ends", "d1 plus w plus d2 equals the best", "edge on a shortest path", "shortest path DAG", "reverse graph for directed distances to the target"]
---

> [!story] The taxi with a tank
> Marit drives a taxi from town 1 to town n. Petrol is cheap in some towns and dear in others, and the tank holds at most `C` litres. A map of towns is not enough to plan the trip: arriving at a town with a full tank and arriving with an empty one are two different situations. Marit so draws a bigger map. Every town appears once for each possible number of litres in the tank. Driving a road moves her to another town with fewer litres. Buying a litre moves her up one level in the same town and costs the local price. The cheapest trip is now a cheapest route on this bigger map.

[[GR-04.01]] ran Dijkstra on a map of towns. The algorithm never looked at what a node *is*. It only needs nodes, roads out of a node, and costs that are zero or more. So it works on any graph you can describe, including a graph of **states** ([[GR-03.03]]): a town plus a number of litres, a cell plus a count, a position plus a direction.

This section does two things with the same algorithm. First, it runs Dijkstra over states when the cost of a move depends on more than the town. Second, it counts how many cheapest routes there are, and uses two runs to find which roads lie on a cheapest route.

### The picture: one column per town

> [!picture] A column of fuel levels for every town
> The bigger map has one node for each pair (town, litres in the tank).
>
> | In the taxi | In the program |
> |---|---|
> | town and litres in the tank | a state, packed as `town * (C + 1) + litres` |
> | buying one litre | an edge up the column, cost = price of the town |
> | driving a road of length `len` | an edge from `(town, litres)` to `(other, litres - len)`, cost 0, allowed only if `litres ≥ len` |
> | the empty tank at town 1 | the source state `(1, 0)` |
> | being in town `n` with any amount of fuel | any of the goal states: stop at the first one that comes out |
> | the number of columns times levels | `n (C + 1)` nodes, the size of the search |

![Two columns of four nodes each, labelled town A with price five and town B with price one, with fuel levels zero to three. Arrows point up each column for buying a litre. A green arrow leads from fuel two in town A to fuel zero in town B for driving a road of length two at no cost.](img/states.svg)

The picture shows two towns and four fuel levels. Buying costs the price of the town where you stand, and driving costs nothing because the money is spent on petrol, not on the road. Dijkstra then picks the state with the smallest money spent so far, one after another.

### The idea in plain words

**Dijkstra does not care what a node is.** The heap holds `(cost so far, node)`. For a state graph the node is the state number. Moves are generated when a state comes out of the heap, as in a BFS over states.

**Define the state, the moves and the cost.** Ask what the future depends on ([[GR-03.03]]). Write each move as a rule with its cost. For the taxi: *buy*: `(t, f) → (t, f + 1)` at cost `price[t]`, if `f < C`; *drive*: `(t, f) → (u, f - len)` at cost 0, if `f ≥ len`.

**Zero-cost edges are allowed.** The proof in [[GR-04.01]] only needs costs of zero or more. A state may be reached by a free move, and it is settled at the same distance as the state it came from.

**Count the states.** There are `n (C + 1)` states, and each has `1 + deg(t)` moves. With `n = 1000`, `C = 100` and `m = 3000` roads that is `10^5` states and about `7 * 10^5` moves, which is fast.

**Stop at the first goal state.** The goal is the town `n` with any fuel. The first state of town `n` that comes out of the heap has the smallest cost among all of them.

**Counting cheapest routes.** Keep a second array `ways[v]`, the number of cheapest routes from the source to `v`. The source has 1. When a road `v → u` gives a *strictly better* distance to `u`, all earlier routes to `u` are worse, so `ways[u] = ways[v]`. When it gives an *equal* distance, the routes through `v` are new cheapest routes, so `ways[u] += ways[v]`. When it gives a worse distance, do nothing.

**Counting needs positive lengths.** With a road of length 0, two towns can have the same distance, and the order in which they are settled is arbitrary. A town might pass its count on to its neighbours before the count is complete. With every length at least 1, a town's predecessors on cheapest routes are strictly nearer and have all been settled first.

**Modulo.** The number of cheapest routes can be astronomical. Problems ask for it modulo a prime, usually `10^9 + 7`. Take the remainder after every addition.

**Which roads are on a cheapest route?** Counting is one way. A simpler way uses two runs: `d1[v]`, the distance from the source, and `dn[v]`, the distance to the target. A road `u → v` of length `w` lies on a cheapest route exactly when `d1[u] + w + dn[v]` equals the cheapest total `D`. For two-way roads, test both directions. For one-way roads, compute `dn` by running Dijkstra on the *reversed* roads from the target.

### A tiny example by hand

**Counting.** Roads 1-2 (1), 1-3 (1), 2-4 (1), 3-4 (1), 4-5 (2), 2-5 (4), 3-5 (5), source 1.

1. **Settle town 1** (distance 0, ways 1). Road 1-2 gives town 2 distance 1 with ways 1. Road 1-3 gives town 3 distance 1 with ways 1.
2. **Settle town 2** (distance 1). Road 2-4 gives town 4 distance 2 with ways 1. Road 2-5 gives town 5 distance 5 with ways 1.
3. **Settle town 3** (distance 1). Road 3-4 gives town 4 distance 2 again: a tie, so ways of town 4 becomes 1 + 1 = 2. Road 3-5 gives 6, worse, and nothing changes.
4. **Settle town 4** (distance 2, ways 2). Road 4-5 gives 4, better than 5. Town 5 gets distance 4 and `ways = ways[4] = 2`, which replaces the old count of 1.
5. **Settle town 5** (distance 4, ways 2).

There are two cheapest routes to town 5, both of cost 4: 1-2-4-5 and 1-3-4-5.

**Roads on a cheapest route.** The same graph has `D = 4` from town 1 to town 5. Run Dijkstra from town 5 to get `dn`: town 4 is 2, towns 2 and 3 are 3, town 1 is 4. Test the road 1-2 (1): `d1[1] + 1 + dn[2] = 0 + 1 + 3 = 4 = D`, so it counts. The road 2-5 (4): `d1[2] + 4 + dn[5] = 1 + 4 + 0 = 5`, not 4, so it does not. The roads on cheapest routes are 1-2, 1-3, 2-4, 3-4 and 4-5.

### The precise version

The loop for counting is Dijkstra with three branches in the relaxation step: better, equal, worse.

{{code: GR-04/snippets.cpp region=count-paths}}

The trace shows the counts as the towns are settled. Look at the line for town 3, where the tie raises the count of town 4, and at the line for town 4, where a strictly better road replaces the count of town 5.

{{trace: GR-04/counts.trace.md}}

For the taxi, the state is one number, and the same loop works with other moves:

{{code: GR-04/charge.teach.cpp region=solve}}

Rules to remember:

1. **A state is everything that decides the moves and the cost.** Write it down before coding, and count the states.
2. **Pack the state into one integer** with `town * (C + 1) + litres`, and unpack it with `/` and `%`.
3. **Zero-cost moves are fine** for plain Dijkstra, and not fine for counting routes.
4. **Counting: better replaces the count, equal adds to it, worse does nothing,** and every addition is taken modulo the prime.
5. **A road is on a cheapest route** when `d1[u] + w + dn[v] == D`. For one-way roads, `dn` comes from the reversed graph.
6. **Stop at the first goal state** that comes out of the heap, not the first that goes in.

### Why it works

**In one breath.** The state graph is an ordinary graph with costs of zero or more, so Dijkstra's proof applies; and in a graph with positive lengths, every cheapest route to a town is a cheapest route to its last-but-one town plus one road.

**Dijkstra on states.** Let `G` be the graph whose nodes are states and whose edges are the legal moves, each with its cost. A plan for the taxi is a walk in `G` from `(1, 0)`, its price is the sum of the costs, and any walk in `G` is a legal plan. So the cheapest plan to a goal state is the cheapest walk, which is what Dijkstra finds, since every cost is zero or more.

**Counting.** Suppose every length is at least 1. Let `D(v)` be the distance to `v`. A cheapest route to `u` ends with a road `v → u` where `D(v) + w = D(u)`, and its first part is a cheapest route to `v`. Different last roads, or different cheapest routes to the same `v`, give different routes to `u`. So `ways[u] = Σ ways[v]` over the roads with `D(v) + w = D(u)`. Each such `v` is nearer than `u`, because `w ≥ 1`, so it has been settled before `u`, and its count was final when it passed it on. The code adds `ways[v]` exactly once for each such road, at the time `v` is settled. When a strictly better distance to `u` appears later, the old routes are not cheapest any more, and `ways[u] = ways[v]` throws them away.

**Roads on cheapest routes.** If a cheapest route from 1 to `n` uses the road `u → v`, then its first part is a route from 1 to `u`, of cost at least `d1[u]`. Its last part is a route from `v` to `n`, of cost at least `dn[v]`. The whole costs `D`, so `D ≥ d1[u] + w + dn[v]`. The other direction is always true: joining a cheapest route to `u`, the road and a cheapest route from `v` gives a route of cost `d1[u] + w + dn[v]`, which cannot be less than `D`. So the two sides are equal.

**Check on the tiny examples.** In the counting example, town 4 ends with 2 ways and town 5 with 2 ways, and the five roads listed are the only ones where the sum equals 4. The stress tests compare the fuel search with a plain program that relaxes every move from every state until nothing changes, and the road test with Floyd–Warshall, each on a thousand random inputs.

### What it costs

State Dijkstra costs `O((S + M) log S)`, where `S` is the number of states and `M` the number of moves. For the taxi `S = n (C + 1)` and `M ≤ S (1 + deg)`, so the cost is `O(n C log(n C) + m C log(n C))`. Memory is one distance entry per state.

Counting adds one addition per relaxation and no extra log factor. The roads test costs two Dijkstra runs and one pass over the roads: `O((n + m) log n)`.

### Example problem E1: fuel stops

> **Problem.** There are `n` towns and `m` two-way roads, each with a length in litres. The price of one litre in town `i` is `p_i`. The tank holds at most `C` litres and starts empty in town 1. You may buy any number of whole litres in a town, up to the capacity. Print the least money needed to reach town `n`, or `-1` if it cannot be done.
>
> Limits: `1 ≤ n ≤ 1000`, `0 ≤ m ≤ 3000`, `1 ≤ C ≤ 100`, `1 ≤ p_i ≤ 10^9`, lengths from 1 to 100.
>
> Example: `n = 3`, `C = 4`, prices 5, 1 and 9, roads 1-2 (2), 2-3 (2), 1-3 (5) have answer 12. The direct road needs 5 litres and the tank holds 4. The best trip buys 2 litres in town 1 (10), drives to town 2, buys 2 litres there (2), and drives on.

**Plan.**
1. **State** `(town, litres)`, packed as `town * (C + 1) + litres`.
2. **Moves:** buy one litre if the tank is not full; or drive along a road if the tank holds at least the length.
3. **Dijkstra** from `(1, 0)` with money as the distance.
4. **Stop** at the first state whose town is `n`.

{{code: GR-04/charge.teach.cpp region=solve}}

Buying one litre at a time keeps the moves simple. A trip that buys three litres is three buy moves in a row, and the search finds the cheapest mix by itself. Prices of up to `10^9` and up to `100` litres per town make the total as large as about `10^9 * 100 * 1000`, so the distances are `long long`.

The program was compared with a plain one that relaxes every buy and every drive from every state until nothing changes. The random inputs have up to 5 towns, up to 7 roads, a tank of 1 to 6 litres, prices from 1 to 5 and lengths from 1 to 5. The hand-made inputs include one town (answer 0), two towns with no road, a road longer than the tank (answer -1), a cheap town in the middle, a cheap town behind a long road, a loop road on the first town, and a road exactly as long as the tank.

**Cost.** `O(n C log(n C) + m C log(n C))`.

**Contest version.**

{{code: GR-04/charge.contest.cpp region=snippet}}

### Example problem E2: roads on a cheapest route

> **Problem.** A map has `n` towns and `m` two-way roads with lengths. Print how many roads lie on at least one cheapest route from town 1 to town `n`. Print 0 if town `n` cannot be reached.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: roads 1-2, 1-3, 2-4, 3-4, 2-3 all of length 1. The cheapest trip from 1 to 4 costs 2 and goes through town 2 or town 3, so the answer is 4: the road 2-3 is on no cheapest route.

**Plan.**
1. **Two Dijkstra runs:** `d1` from town 1 and `dn` from town `n`. The roads are two-way, so `dn` is also the distance *to* `n`.
2. **The cheapest total** `D = d1[n]`. If it is infinite, print 0.
3. **For each road** `(u, v, w)`, count it when `d1[u] + w + dn[v] == D` or `d1[v] + w + dn[u] == D`.

{{code: GR-04/roadsused.teach.cpp region=solve}}

The test is written out for both directions of the road, since the route may use it either way. Both sides are tested for being finite before the addition, so that the sum of two infinities is never computed. The answer counts roads, not routes, so no modulo is needed.

The program was compared with a plain one that runs Floyd–Warshall and tests every road against the cheapest total. The random inputs have up to 7 towns, up to 12 roads, and lengths from 1 to 3 or from 1 to 9. The hand-made inputs include one town, two towns with no road (0), one road, two parallel roads of the same length, a triangle with a direct road and a detour of equal length, a diamond with a cross road that is on no cheapest route, a long chain with a dear shortcut, and loop roads on towns 1 and 2.

**Cost.** `O((n + m) log n)`.

**Contest version.**

{{code: GR-04/roadsused.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the columns of fuel stop helping
> The tall map explains the state search. It leaves out some difficulties.
>
> | The picture says | What to remember |
> |---|---|
> | one column per town, all of the same height | the number of levels is part of the cost. With `C = 10^9` you cannot draw it, and you need another method, such as only buying what you need at the cheapest town ahead |
> | buying one litre at a time | fine for small `C`; for larger `C` the buy move jumps straight to the amount needed for the next stop |
> | each state is one node | the index must be unique. `town * C + litres` collides, because litres run from 0 to `C`. Use `C + 1` |
> | the counts add up as roads are relaxed | only for positive lengths. A zero-length road settles two towns at the same distance in an arbitrary order and the counts come out wrong |
> | the count is the answer | in a problem that wants the number of routes, take the modulo at every addition and not only at the end |
> | the roads test needs counts | it does not. Two distances and a comparison are enough, and there is no overflow from counts |

### Mistakes and misconceptions

> [!watch] Using only the town in `dist`
> If `dist` is indexed by town, a visit with a full tank and one with an empty tank share a slot. The cheaper one blocks the other, and the answer is wrong or `-1`. Index by the whole state.

> [!watch] Using `C` and not `C + 1` as the base
> The litres run from 0 to `C`, which is `C + 1` values. With the base `C`, the state `(town, C)` collides with `(town + 1, 0)`.

> [!watch] Counting routes with zero-length roads
> Two towns at the same distance can be settled in either order. A count passed on before it is complete gives a wrong total. Either make every length at least 1, or use a method that processes the shortest-path graph in a topological order.

> [!watch] Replacing the count on a tie
> On an equal distance the count must be added, not assigned. Assigning keeps only the last route found. On a strictly better distance it must be assigned, not added.

> [!watch] Overflowing the sum of two distances
> `d1[u] + w + dn[v]` is a sum of three numbers. With an infinity of `LLONG_MAX` it overflows. Test that both distances are finite, or use an infinity of `4e18` and compare after the sum.

> [!watch] Forgetting the other direction of a two-way road
> A road may be used from `v` to `u` on a cheapest route even if the sum is wrong in the direction `u` to `v`. Test both orders for a two-way road, and one order for a one-way road.

> [!watch] Taking the arrival with the shortest distance only
> At town B you arrive after 5 hours with an empty tank, or after 7 hours with a full one. If only the 5 is kept, the way on may be impossible. A state is better only if it is at least as good in **both** respects. Keep one value for each amount of fuel.

### Check yourself

**1. State.** A robot moves on a grid and carries a battery that loses one unit per step. At some cells it can recharge at a price. What is the state for "cheapest way to the exit"?

<details class="answer">
<summary>Show answer</summary>

`(row, column, battery left)`. Money is the distance. A step costs 0 and uses a unit of battery, and recharging costs the price and raises the battery by one. Two visits to the same cell with different batteries have different futures.

</details>

**2. Counting.** A graph has two routes from 1 to 4 of cost 5 and one route of cost 6. How many cheapest routes are there, and what does the code do with the route of cost 6?

<details class="answer">
<summary>Show answer</summary>

Two. The route of cost 6 gives a worse distance at the last road, so the code does nothing for it and its count never enters `ways[4]`.

</details>

**3. Zero length.** Why does the counting loop fail on a road of length 0?

<details class="answer">
<summary>Show answer</summary>

Both ends of the road have the same distance, and they may be settled in either order. If the end that is settled first has already passed its count to its neighbours when the other end adds routes to it, those routes are never passed on, and the totals are too small.

</details>

**4. Hand test.** Distances from town 1 are `d1 = [0, 3, 5, 7]` for towns 1 to 4, and distances to town 4 are `dn = [7, 4, 2, 0]`. Is a road 2-3 of length 2 on a cheapest route?

<details class="answer">
<summary>Show answer</summary>

Yes. `D = d1[4] = 7`. Test `d1[2] + 2 + dn[3] = 3 + 2 + 2 = 7`, which equals `D`, so the road is on a cheapest route in the direction 2 to 3.

</details>

**5. Size.** The tank holds 100 litres, there are 1000 towns and 3000 roads. About how many states and moves are there?

<details class="answer">
<summary>Show answer</summary>

`1000 * 101 = 101 000` states. Each state has one buy move and, on average, 6 drive moves, so about 700 000 moves. That is small enough for a heap search.

</details>

**6. Spot the bug.** A program indexes the state as `town * C + litres`, where `litres` may be `C`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

`litres = C` and `litres = 0` of the next town give the same index, so two different states share a slot. The base must be `C + 1`.

</details>

### Variants and extensions

- **Costs that depend on the time.** The state may include the time of day, as in a timetable ([[GR-04.06]]).
- **Several resources.** Fuel and a number of rest stops give a state of three parts; count the states first.
- **Fewest roads among the cheapest routes.** Use the pair `(cost, roads)` as the distance and compare pairs, smaller first ([[GR-04.03]]).
- **Nodes on every cheapest route.** A town lies on *all* cheapest routes when it is the only town at its distance level among those with `d1 + dn = D`.
- **Counting with the roads test.** The number of cheapest routes through a road is `ways1[u] * ways2[v]`, which needs the modulo or a second modulus to be safe.
- **Reversed graph.** For one-way roads, distances *to* the target are distances *from* it on the graph with every arrow turned round.

### What to practise next

- Go on to [[GR-04.03]] for graphs where a length can be negative.
- Turn a puzzle from [[GR-03.06]] into a cost problem by giving each move a price, and solve it with a heap.
- For the example of the taxi, write down the states and moves for a version where the tank cannot hold more than the amount needed for the next town.

### Quick recap

- Dijkstra runs on any graph with costs of zero or more, including a graph of states.
- A state holds everything that changes the moves or the cost; pack it into one integer and count the states first.
- Count cheapest routes with `ways`: better replaces, equal adds, worse is ignored; use positive lengths and a modulo.
- A road is on a cheapest route when `d1[u] + w + dn[v] == D`; reverse the graph for `dn` when roads are one-way.
- The cost is `O((S + M) log S)` for `S` states and `M` moves.
