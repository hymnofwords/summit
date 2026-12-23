---
id: GR-14.04
title: "SCC plus DP"
level: L8
hard: false
prereqs: [GR-14.03]
cues: ["strongly connected components", "condensation DAG", "longest path on DAG", "Tarjan", "collect coins directed graph"]
---

> [!story] The one-way museum
> A museum has only one-way doors. In every room lies a pile of coins. You may start in any room and walk as long as you like, and through a room as often as you like. But a pile can be taken only once. How much can you collect at most?
>
> A room may be visited many times, so a "longest path" makes no sense here. The walk can go round in circles. But precisely the circles make it easy: in a group of rooms where you can walk from each to each, you take **everything**. Nothing keeps you from it.

So the museum shrinks to groups of rooms. Between the groups there is no way back.

### The picture: from rooms to halls

> [!picture] Merge everything that is connected both ways
> A group of rooms with ways there and back becomes one hall. Between the halls the doors lead only forwards.
>
> | In the museum | In the program |
> |---|---|
> | a hall | a strongly connected component |
> | all coins of a hall | `total[c]` |
> | doors between halls | the condensed graph, without cycles |
> | the best walk from a hall onwards | `dp[c]` |
> | "no way back" | a topological order exists |

![After merging, no cycle is left](img/sccdp.svg)

### The idea in plain words

DP over a graph needs an order: first the vertices on which the others depend. Cycles destroy each order. Merging the strongly connected components removes all cycles. Then you ask two separate questions. What can be gained **inside** a component? And how do the components follow each other?

### A tiny example by hand

Two rooms with 3 and 4 coins and doors in both directions:

{{trace: GR-14/sccdp.trace.md}}

They form one hall with 7 coins.

> [!pause] Predict first
> Now a door leads from room 0 to room 2 with 5 coins, and one from room 1 to room 3 with 6 coins. Neither has a way back. What is the best total?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `7 + 6 = 13`. Only one of the two rooms can be visited afterwards, since neither leads back.
>
> </details>

### The precise version

1. Find the components with Tarjan's algorithm ([[GR-07]]).
2. `total[c]` is the sum of the coins of component `c`.
3. `dp[c] = total[c] + max(0, dp[d])` over all components `d` that can be reached by one door from `c`.
4. The answer is the largest `dp[c]`.

{{code: GR-14/sccdp.teach.cpp region=solve}}

**No topological sort is needed.** Tarjan's algorithm finishes a component only after all components that can be reached from it. So the numbers are already in reverse topological order: when `c` is processed, all its successors are finished.

### Why it works

**In one breath.** Whoever enters a hall can take everything in it and still leave through any door.

**In more detail.** Let a walk visit the components `c_1, c_2, …, c_k`. Two different components cannot be visited alternately, since otherwise there would be ways in both directions and they would be one. So the walk visits each component during one connected period, along a path in the condensed graph. It collects at most `total` of each. And this is reached: in a strongly connected component, there is a walk through all rooms that ends at any wanted door. The coins are not negative, so taking everything is right.

The DP over the condensed graph then finds the path with the largest sum. As there are no cycles, each `dp` value depends only on finished ones.

**Check on the tiny example.** One component, `7 + 0`. ✓

### What it costs

`O(n + m)`: each door is looked at once by Tarjan and once by the DP. The sum can need 64 bits.

### Example problem E1: the museum

> **Problem.** Given a directed graph with coins in the vertices, print the largest amount that one walk can collect. The start is free.
>
> Limits in the local tests: `n ≤ 7`.
>
> Example: two rooms with 3 and 4 coins, doors both ways: 7.

**From first reading to a plan.** "Directed", "as often as you like", "counted once". Repetition is allowed and useless inside a group: merge.

**Testing.** The comparison explores all pairs (room, set of visited rooms). Loops and parallel doors must not disturb anything.

{{code: GR-14/sccdp.contest.cpp region=snippet}}

### Which questions fit this pattern?

| Question | Inside a component | Between components |
|---|---|---|
| most coins | sum | maximum |
| cheapest vertex that can be reached | minimum | minimum |
| can `u` reach `v`? | yes | bitsets, `O(n·m/64)` |
| number of vertices that can be reached | — | bitsets; a sum would count some twice |
| longest path without repetition | very hard | easy only if all components are single vertices |
| number of ways to choose one leader in each group | product | product |

**Careful with counting.** "How many rooms can be reached?" is not `size + Σ over successors`. If two branches lead to the same hall, it is counted twice. For exact numbers you need sets.

**A fixed start.** If the walk begins in room `s`, read `dp[comp[s]]`. For a fixed **goal** as well, set `dp` to −∞ for all components from which the goal cannot be reached.

### Sources and sinks

Many problems need only the degrees in the condensed graph.

**How many rooms must get a key so that everyone can reach everything?** One in each component without an incoming door (a **source**). Each source needs one, since nobody comes in from outside. And that is enough, because each component is reached from some source.

**How many doors must be added so that the whole graph becomes strongly connected?** Let `p` be the number of sources and `q` the number of sinks. If there is only one component: 0. Otherwise `max(p, q)`. At least that many are needed, because each source needs an incoming and each sink an outgoing door. The construction leads from sinks to sources in a ring.

> [!pause] Quick check
> Rooms 1 to 5, doors 1 → 2, 3 → 2, 2 → 4 and 2 → 5. How many doors must be added at least?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Sources: 1 and 3. Sinks: 4 and 5. `max(2, 2) = 2`: for example 4 → 1 and 5 → 3.
>
> </details>

### Gains that become smaller

A harder variant: each door has a value `w`. On the first passage you get `w`, then `w − 1`, then `w − 1 − 2`, and so on, as long as it is positive. Within a component, each door can be used until nothing is left, so its total value is a fixed sum. Between components each door is used once. The pattern stays the same; only the value inside a component has a new formula. The rule: **first solve the component alone**, then forget how it looks inside.

### Printing the walk

The DP gives a number. For the walk itself, store for each component which successor gave the best value and **through which door** `v → to` it was reached. Then follow the components from the best start. Within a component, you enter at some room `x` and must leave at the room `v`. Visit all its rooms on the way:

1. Run a search from `x` inside the component, and go to each room that is new.
2. To get from the current room to the next one, take any path inside the component.
3. At the end, go to `v` and through the door.

For a component with `s` rooms this can need about `s²` steps. So a statement that asks for the walk usually limits its length, and that limit is a hint about the intended method. If only the **set** of visited rooms is asked for, print all members of the chosen components.

### Expectations and probabilities

If the walk is random, a component cannot be reduced to one number so easily. The unknown expected values within a component depend on each other: they form a system of linear equations. Solve the components in reverse topological order, each with its own Gaussian elimination. That costs the sum of the cubes of their sizes, often far less than `n³` ([[PRB-04.03]]).

### Where the picture breaks

> [!picture] Where the museum differs
> Merging is right only if a visit inside a component is free.
>
> | The picture suggests | What is true |
> |---|---|
> | within a hall all doors are free | if each door costs something, the way inside matters, and the problem becomes hard |
> | every hall is a big room | most components in random graphs are single vertices |
> | negative piles do no harm | they do: then you may want to pass by, and "take everything" fails |
> | undirected museums are similar | there, components are trivial; bridges take their place, [[GR-14.05]] |

### Mistakes and misconceptions

> [!watch] DP on the original graph with memory
> A recursive `best(v) = coin[v] + max best(w)` runs in circles for the tiny example. With a mark "in progress = 0" it ends, but the values depend on the starting vertex and are wrong.

> [!watch] Adding up all successors
> From a hall with 7 coins, doors lead to rooms with 5 and 6, both without a way back. You can enter only one of them: `7 + 6 = 13`. With the sum you get 18, as if you could split. Take the maximum of the successors.

> [!watch] Processing the components in the wrong direction
> With Tarjan, component 0 is a sink. A loop from `count − 1` down to 0 reads `dp` values that are still 0. With Kosaraju's algorithm the order is the opposite. Check on a graph with two rooms and one door.

> [!watch] Counting doors inside a component
> An edge with `comp[v] == comp[to]` is no edge of the condensed graph. In the DP it would add the old value of the component itself.

> [!watch] Counting sources without the special case
> A graph that is already strongly connected has one component, which is source and sink. `max(1, 1) = 1` would be wrong: no door is needed.

> [!watch] Double doors between two halls
> Two doors lead from hall A to hall B. For "the best sum" or "how many starting halls" that changes nothing. For "how many ways" it does: one or two? Decide it from the statement, and remove repeats only if they do not count.

> [!watch] Recursion that is too deep
> A path of 200,000 rooms gives a recursion of this depth. Write Tarjan with an explicit stack, or increase the stack size on your machine, if the judge allows it.

### Check yourself

**1. Compute by hand.** Coins 1, 2, 3, 4 in the rooms 0 to 3. Doors 0 → 1, 1 → 0, 1 → 2, 0 → 3. What is the best total?

<details class="answer">
<summary>Answer</summary>

The hall {0, 1} has 3. Then room 2 (3) or room 3 (4). `3 + 4 = 7`.

</details>

**2. Predict.** The graph has no cycle. What does the program compute then?

<details class="answer">
<summary>Answer</summary>

Every vertex is a component of its own, so shrinking changes nothing. What remains is a normal DP on a DAG: the path with the largest sum of values.

</details>

**3. True or false.** The number of components never increases when a door is added.

<details class="answer">
<summary>Answer</summary>

True. A new door can only merge components.

</details>

**4. Find the bug.** To count the pairs `(u, v)` such that `u` reaches `v`, a program multiplies the sizes of the components that are connected by a door.

<details class="answer">
<summary>Answer</summary>

It counts only pairs in directly connected halls. If A leads to B and B to C, the pairs from A to C are missing. Compute for each component the set of all reachable ones, with bitsets.

</details>

**5. What changes if.** every room must be visited by some walk, and you want the fewest walks?

<details class="answer">
<summary>Answer</summary>

Merge first. Then it is the fewest paths that cover a DAG with repetition allowed: transitive closure and matching, [[GR-14.03]].

</details>

**6. What changes if.** you may walk through **one** door in the wrong direction, once?

<details class="answer">
<summary>Answer</summary>

Compute the best walk that ends in `c` and the best one that begins in `c`. For each door `u → v`, combine "best up to `v`", then backwards to `u`, "best from `u`". A component that occurs in both parts would be counted twice, so this case needs care: it occurs if the walk comes back to a hall it has already visited.

</details>

**7. Explain it back.** Why can no cycle remain after merging?

<details class="answer">
<summary>Answer</summary>

If there were a cycle of components, you could get from each to each other. Then they would be one component.

</details>

### Change one thing

You want not only the largest amount, but the number of different sets of halls that reach it. Predict the DP.

Store a pair `(best, count)` for each component. When comparing successors: a larger value replaces the pair, an equal one adds the count. Remove parallel doors between the same two halls first, otherwise the same set is counted several times.

### Quick recap

- Cycles block the DP: merge strongly connected components.
- Solve the inside of a component, reduce it to one value, and run the DP over the DAG.
- Tarjan's numbers are in reverse topological order.
- Sources and sinks answer questions about keys and additional doors.
- Taking everything needs values that are not negative.
