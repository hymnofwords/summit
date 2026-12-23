---
id: GR-04.05
title: "The k shortest walks, and shortest paths in a DAG"
level: L4
hard: false
prereqs: [GR-04.04]
cues: ["k shortest walks", "second shortest path", "second best price", "second best distance", "two distances per node", "k best distances per node", "pop each node at most k times", "distinct prices", "walk versus simple path", "shortest path in a DAG", "DAG shortest path", "topological order then relax", "process nodes in topological order", "Kahn's algorithm", "negative edges in a DAG", "longest path in a DAG by negating", "one pass relaxation", "O(n + m)", "no cycles so no Dijkstra needed", "downstream trip"]
---

> [!story] The lock keeper's two best times
> Tomas keeps a lock on a canal system. A skipper arrives and asks: "What is the quickest I could reach the harbour from here?" Tomas knows. Then the skipper asks: "And if the quickest route is closed, what is the next-best time?" To answer both questions Tomas writes **two** numbers on his board for every town: the best time and the next-best *different* time. Later, he sees that boats on a certain canal only flow downstream, with no loops at all. For that canal he does not need a clever order of work: he writes the towns from upstream to downstream, and one pass along the list gives every answer.

[[GR-04.01]] to [[GR-04.04]] each took a graph and one question and gave the cheapest route. This section changes the question in two ways. First, ask for the **second-best** answer, or the `k` best, instead of only the best. Second, look at the special graphs that have no cycles, where the cheapest route needs no heap and no repeated rounds, even when some costs are negative.

### The picture: towns written in order, one pass

> [!picture] A canal with locks that only open downstream
> When the graph has no cycles, the towns can be written in a line so that every road points to the right. Then one left-to-right pass is enough.
>
> | In the canal | In the program |
> |---|---|
> | the towns written from upstream to downstream | a topological order |
> | every lock opens downstream only | every road goes from an earlier to a later town in the order |
> | the lock keeper reads a town's board once | each town is processed once, when all roads into it are done |
> | a rebate on a lock | a road of negative cost: harmless in this graph |
> | the keeper's board with a best and a next-best time | `first[v]` and `second[v]`, the two smallest distinct prices to town `v` |

![Five towns written in topological order one, three, two, four, five from left to right with arrows between neighbours labelled two, minus three, two and minus one. Under each town its final distance is written: zero, two, minus one, one and zero.](img/dag.svg)

The trace for the DAG shows the order, the roads relaxed at each step, and the distances as they fall. Town 2 first gets distance 4 from town 1 and then −1 from town 3, before town 2 itself is processed.

{{trace: GR-04/dag.trace.md}}

The second trace is for the second-best price. Each line shows the two smallest distinct prices of every town, best first.

{{trace: GR-04/second.trace.md}}

### The idea in plain words

**The second-best price.** A trip from `1` to `n` may reuse roads and towns, and its price is the sum of the road lengths. The *second-best* price is the smallest price **strictly larger** than the best. Two trips of the same price count once. For a graph with one road of length 4 between towns 1 and 2, the best price is 4, and the second-best is 12: go there, back, and there again.

**Two labels per town.** Keep `first[v]` and `second[v]`: the two smallest distinct prices of a walk to `v`. The heap holds `(price, town)` entries as before. When a road `v → u` of length `w` gives a new price `p = d + w` to `u`:

- If `p < first[u]`: the old best becomes the second, and `p` is the new best.
- Else if `first[u] < p < second[u]`: `p` is the new second.
- Otherwise nothing changes.

In both cases, push `(p, u)`.

**What is stale.** A slip `(d, v)` is useful only if `d` is still `first[v]` or `second[v]`. Any other value has been pushed out of the top two, so skip it.

**Why two labels are enough.** The second-best price at `u` comes through some last road `v → u` and some walk to `v` of price `q`. If `q` were not among the two best prices at `v`, there would be two different prices at `v` below `q`. Adding the road gives two different prices at `u` below the second-best one, which is impossible. So only the two best at each town ever matter.

**Why it is not enough to run Dijkstra twice.** Removing the roads of the best route does not give the second-best, because the second-best may share most of its roads with the best, or may reuse a road back and forth.

**The** `k` **best.** The same idea with `k` labels per town gives the `k` smallest distinct prices. The cost grows to about `k` times that of one run. If equal prices should count separately, take an entry out at most `k` times per town and do not remove duplicates.

**Shortest paths in a DAG.** A graph without cycles has a **topological order**: a list of the towns in which every road goes from an earlier to a later town ([[GR-06]] covers this in depth). Process the towns in that order. When you reach town `v`, every road into `v` comes from a town that is earlier in the list, so every road into `v` has been relaxed already, and `dist[v]` is final. Relax the roads out of `v`. One pass, no heap, no repeated rounds.

**Negative costs are fine.** The correctness argument does not use the sign of a cost. A DAG can have rebates, and the pass still works. This is the one case where negative costs are as easy as positive ones.

**Getting the order.** If the towns are numbered so that roads go from a smaller to a larger number, `1, 2, ..., n` is the order already. Otherwise compute it with Kahn's method: repeatedly take a town with no unread incoming road, as the code of this section does.

**Longest path.** In a DAG the *longest* route is also easy: negate the costs and take the shortest, or replace `min` by `max`. It is not easy in a graph with cycles.

**If the order is not given.** Count for every town the number of roads coming in. Put the towns with zero into a queue. Take a town out, add it to the order, and reduce the count of each town it points to; when a count reaches zero, queue that town. If the order has fewer than `n` towns, the graph has a cycle.

### A tiny example by hand

**Second-best price.** Roads 1-2 (2), 2-3 (2), 1-3 (5), 3-4 (1), all two-way. Target: town 4.

1. **Town 1:** best 0.
2. **Town 2:** from town 1, price 2. **Town 3:** from town 1, price 5.
3. **Town 3 again:** from town 2, price 4, which is below 5. So town 3 has best 4 and second 5.
4. **Town 4:** from town 3 with price 4: 5 (best). From town 3 with price 5: 6 (second).
5. **Answer:** the best price is 5 (route 1-2-3-4) and the second-best price is 6 (route 1-3-4).

**The second-best of a triangle.** Roads 1-2 (1), 2-3 (1), 1-3 (2). The best price from 1 to 3 is 2, reached by two different routes of the same price: they count once. The second-best is 4, for example 1-2-1-3 or 1-3-1-3.

**A DAG.** Roads 1→2 (4), 1→3 (2), 3→2 (−3), 2→4 (2), 3→4 (6), 4→5 (−1), 3→5 (5). The order 1, 3, 2, 4, 5 works. Process 1: town 2 gets 4, town 3 gets 2. Process 3: town 2 improves to −1, town 4 gets 8, town 5 gets 7. Process 2: town 4 improves to 1. Process 4: town 5 improves to 0. Process 5: nothing. The cheapest cost to town 5 is 0.

### The precise version

The DAG shortest path first finds an order with Kahn's method, then relaxes once in that order:

{{code: GR-04/snippets.cpp region=dag-order}}

The second-best price is Dijkstra with two arrays:

{{code: GR-04/second.teach.cpp region=solve}}

Rules to remember:

1. **For the second-best, decide whether equal prices count once or twice,** and keep strict or non-strict comparisons to match.
2. **A slip is stale unless its price is one of the two kept** for that town.
3. **Push a new slip every time a price enters the top two.**
4. **In a DAG, process in topological order and relax once.** No heap is needed.
5. **A DAG may have negative costs;** Dijkstra could fail on it, the order never does.
6. **If Kahn's method gives fewer than** `n` **towns, there is a cycle,** and the one-pass method does not apply.

### Why it works

**In one breath.** Both methods rest on an order in which a town's value is final: the order of prices for the two-label search, the topological order for the DAG.

**Second-best price.** Each time a slip `(p, v)` comes out of the heap and is not stale, `p` is one of the two smallest distinct prices to `v`. The proof is Dijkstra's with two labels. Slips come out in increasing order of price, because every new slip has a price at least as large as the one being processed (road lengths are at least 1). Suppose the smallest price to `v` that has not yet been recorded as `first` or `second` is `p`. It comes via a last road `u → v` from a walk of price `q < p` to `u`, and `q` is among the two best of `u` by the argument above. So the slip `(q, u)` was pushed, and when it came out the road was relaxed, giving `p` to `v`. All the walks that matter are found, and in order.

**DAG.** Induction along the order. The first town in the order is the source (or has no roads in, and is unreachable, with distance infinity). Suppose the towns before `v` are final. Every road into `v` starts at an earlier town. Each such town was processed, and it relaxed its road to `v`. So `dist[v]` is the minimum over all roads into `v` of `dist[earlier] + cost`, which is the cheapest cost of a route to `v` (a cheapest route ends with some road into `v`). Cost signs never entered the argument.

**Check on the tiny examples.** In the second-best example, town 4 ends with 5 and 6, the values from the table. The triangle gives 4, not 2, because equal prices count once. In the DAG example, town 2 is processed after town 3, so it has the value −1 by the time its own roads are read, and the answer 0 is right. The stress tests compare the second-best search with a table of all reachable prices up to a bound, and the DAG search with Bellman–Ford, on a thousand random inputs each.

### What it costs

Second-best: each town can enter the heap about twice per road into it, so there are `O(m)` pushes and the cost is `O((n + m) log n)`. For `k` labels it is `O(k (n + m) log (k n))`.

DAG: Kahn's method costs `O(n + m)`, and so does the pass. When the order is given by the numbering, there is no sorting at all. A DAG with `2 * 10^5` towns and roads is processed in a few milliseconds.

### Example problem E1: the second-best price

> **Problem.** There are `n` towns and `m` two-way roads with lengths. A trip from town 1 to town `n` may use roads and towns more than once, and its price is the sum of the lengths of the roads it uses. Print the second-smallest price strictly larger than the smallest, or `-1` if there is none.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: roads 1-2 (2), 2-3 (2), 1-3 (5), 3-4 (1) have answer 6. The best price is 5 (1-2-3-4), and 1-3-4 costs 6. For roads 1-2 (1), 2-3 (1), 1-3 (2) and target 3, the answer is 4.

**Plan.**
1. **Arrays** `first` and `second`, both infinity, with `first[1] = 0`.
2. **Dijkstra** on slips `(price, town)`. Skip a slip whose price is neither `first` nor `second` of its town.
3. **For each road** compute the new price. Update the top two as in the rules.
4. **Print** `second[n]`, or `-1` if it is infinity.

{{code: GR-04/second.teach.cpp region=solve}}

When the new price beats `first`, the old `first` becomes `second` before `first` is overwritten, which is why the two lines come in that order. The branch for the second label uses `nd > first[r.to]` to keep the two prices distinct. A tie with `first` is ignored, and so is a tie with `second`, since `nd < second[r.to]` is strict.

The program was compared with a plain one that marks, for every price up to 400, the towns at which a walk of exactly that price ends, and takes the second price at which town `n` appears. The random inputs have up to 6 towns, up to 10 roads, and lengths up to 3 or 6. The hand-made inputs include one town with no road (answer −1) and with a loop road (answer 6), two towns with no road, one road (answer 12), two parallel roads of lengths 4 and 5, a triangle with two equal routes, a path with a shortcut of the same total price, and a repeated road.

**Cost.** `O((n + m) log n)`.

**Contest version.**

{{code: GR-04/second.contest.cpp region=snippet}}

### Example problem E2: the downstream trip

> **Problem.** A river has `n` towns numbered from upstream to downstream, and `m` one-way channels `a b c` with `a < b`. A channel's cost `c` may be negative (a rebate). Print the least cost from town 1 to town `n`, or `-1` if town `n` cannot be reached. The tests never have a reachable town `n` whose cheapest cost is exactly −1.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `-10^9 ≤ c ≤ 10^9`.
>
> Example: channels 1→2 (5), 2→3 (−7), 1→3 (0) have answer `-2`, by way of town 2: `5 - 7`.

**Plan.**
1. **Order:** because every channel goes from a smaller to a larger number, the numbers are already a topological order.
2. **Pass:** for `v = 1, 2, ..., n`, if `dist[v]` is finite, relax every channel out of `v`.
3. **Print** `dist[n]`, or `-1` if infinity.

{{code: GR-04/dagrebate.teach.cpp region=solve}}

Because the passage reads `dist[v]` only when `v` comes up in the loop, and every channel into `v` comes from a smaller number, `dist[v]` is final at that moment. The loop skips towns at infinity so that a rebate is never added to infinity. Values can reach `-2 * 10^5 * 10^9`, so `long long` is needed. The statement promises that a real answer is never exactly −1, so the marker for "unreachable" cannot be mistaken for a cost.

The program was compared with a plain one that runs Bellman–Ford on the channel list. The random inputs have up to 7 towns, up to 12 channels, and costs from −7 to 7, or near ±`10^9`. The hand-made inputs include one town, two towns with no channel, one channel with cost −`10^9`, a triangle with a cheaper detour, a gap with no channel into town 4, a chain of four channels each of −`10^9`, and a direct channel against a two-step route.

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-04/dagrebate.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the canal stops helping
> The canal and the lock keeper explain both ideas. They leave out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the graph flows one way | only if it has no cycle. One cycle, even of zero cost, breaks the one-pass method, and the order does not exist |
> | towns are numbered downstream | in many problems they are not. Compute the order with Kahn's method first, and check that it has `n` towns |
> | one pass is enough | enough for the shortest *or* the longest route in a DAG. It is not enough with a cycle, where you need Dijkstra or Bellman–Ford |
> | two best times are enough | enough for the second-best. For the third-best you need three, and so on: the cost grows with `k` |
> | the second-best is a different route | it may be the best route with a detour: go a road and back. Walks are allowed to repeat roads |
> | equal times count twice | only if the statement says so. In this section equal prices count once |

### Mistakes and misconceptions

> [!watch] Counting equal prices as the second-best
> Two routes of the same price are one price. If the second label is set on `nd >= first`, it can equal the first. The test must be `nd > first[u]`.

> [!watch] Overwriting `first` before saving it
> The new best must push the old best into `second`. Doing the two assignments in the wrong order loses the old value, and the second label is then wrong.

> [!watch] Skipping a slip because its price is not the best
> A slip is stale only when its price is neither the best nor the second-best of its town. A slip with the second price must still be processed.

> [!watch] Treating a DAG as sorted when it is not
> A graph whose roads go from a smaller to a larger number is in order. Otherwise, a plain loop over `1..n` reads some towns before their roads are in. Compute the order, or check the numbering.

> [!watch] Using the one-pass method on a graph with a cycle
> The order does not exist. Kahn's method produces fewer than `n` towns; check the count and switch to another method.

> [!watch] Adding a rebate to infinity in the DAG pass
> With `INF = 4e18` and a cost of −`10^9`, `INF - 10^9` is less than `INF`, and an unreachable town looks reachable. Skip towns at infinity.

> [!watch] Asking for the second-best route and getting one with the same towns
> "Second route" can mean "strictly longer", "a different list of roads", or "no town twice". For lengths 5, 5, 7 the answers are 7 and 5. The method with two values per town may also use a road back and forth. Look into the sample before you choose.

### Check yourself

**1. Distinct.** A graph has two routes of price 5 and one of price 7 to the target, and no others. What are the best and the second-best prices?

<details class="answer">
<summary>Show answer</summary>

The best is 5. The second-best is 7, not 5, because the second price must be strictly larger than the best and the two routes of price 5 are one price.

</details>

**2. One road.** A graph has one road of length 3 between towns 1 and 2. What is the second-best price from 1 to 2?

<details class="answer">
<summary>Show answer</summary>

9. The best price is 3. The next walk goes 1→2→1→2 with price `3 + 3 + 3 = 9`.

</details>

**3. Stale.** In the second-best search, a slip `(8, v)` comes out, and `first[v] = 4`, `second[v] = 6`. What do you do?

<details class="answer">
<summary>Show answer</summary>

Skip it. The price 8 is neither of the two prices kept for `v`, so it was pushed out of the top two after it was added, and it cannot lead to a better price for any other town.

</details>

**4. Order.** Roads 3→1, 3→2, 2→1. Give a topological order.

<details class="answer">
<summary>Show answer</summary>

3, 2, 1. Every road goes from a town earlier in the list to one later. The order 1, 2, 3 would be wrong, because 3→1 goes backwards.

</details>

**5. Negative.** Why does Dijkstra fail on a DAG with a negative road, while the topological pass does not?

<details class="answer">
<summary>Show answer</summary>

Dijkstra trusts that a settled town cannot improve, which fails for negative costs. The topological pass only processes a town when every road into it has been relaxed, whatever the signs.

</details>

**6. Spot the bug.** A student checks for a cycle in the DAG pass by counting the towns that Kahn's method returns, and compares the count with `m`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

The count of towns in the order must be compared with `n`, the number of towns, not with `m`. If the order has fewer than `n` towns, some towns were never freed, and a cycle blocks them.

</details>

### Variants and extensions

- `k` **best prices.** Keep `k` labels per town, and update them with a small sorted array.
- **Counting the walks of the best prices.** Equal prices counted separately are a different problem, and the structure of [[GR-04.02]] (counts of ties) applies there.
- **Longest path in a DAG.** Negate the costs, or swap `min` for `max`. Use it for project scheduling, where the longest path is the shortest possible total time.
- **Shortest path in a DAG with a limited number of roads.** Use a table `dist[v][j]` indexed by the number of roads, and fill it in topological order.
- **Dynamic programming.** Every DP over a DAG of states is a shortest or longest path problem in that DAG; the order of the loops is the topological order ([[DP-01]]).
- **Ordering when there is no given order.** A full treatment of topological sorting, with a DFS version, is in [[GR-06]].

### What to practise next

- Go on to [[GR-04.06]] for a table that tells which algorithm to use, and for two variants of Dijkstra.
- Write the second-best search for the case where equal prices count separately, and compare the answers on the triangle.
- Take a recipe or a project with 6 steps and some "needs" rules, write the order by hand, and compute the longest path.

### Quick recap

- The second-best price needs two labels per town: `first` and `second`, the two smallest *distinct* prices.
- A slip is stale unless its price is one of the two kept; push whenever a price enters the top two.
- Walks may repeat roads, so the second-best may go a road and back.
- In a DAG, process the towns in topological order and relax once; negative costs are no problem.
- Kahn's method gives the order and detects cycles: fewer than `n` towns means a cycle.
- Costs: `O((n + m) log n)` for the second-best, `O(n + m)` for the DAG pass.
