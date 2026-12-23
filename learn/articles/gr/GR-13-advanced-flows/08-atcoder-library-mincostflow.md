---
id: GR-13.08
title: "The AtCoder Library's mincostflow, and the cost curve"
level: L7
hard: false
prereqs: [GR-13.07]
cues: ["AtCoder mincostflow", "slope function", "Dijkstra with potentials", "reduced cost", "convex cost curve"]
---

> [!story] The freight desk
> A freight desk gets many questions: "What does it cost to ship 5 crates? 50? 500?" Running a new calculation for each amount would take all day.
>
> But the method from [[GR-13.01]] already passes through all the amounts on its way. After the first route is full, it knows the cheapest cost for that amount. After the second route, for the next. The desk only has to write down these points. Between two points, the price rises evenly.

### The picture: a price curve that only gets steeper

> [!picture] The cheapest routes fill first
> Draw the total cost above the number of crates. The curve consists of straight pieces.
>
> | At the freight desk | In the program |
> |---|---|
> | one route | one shortest path, one straight piece |
> | the price per crate on this route | the slope of the piece |
> | a route is full | a corner of the curve |
> | later routes are dearer | each piece is at least as steep as the one before |
> | the complete price list | the list returned by `slope(s, t)` |

![Reduced costs stay non-negative, so Dijkstra finds each next piece](img/slope.svg)

### The idea in plain words

Each round of the algorithm finds the cheapest price for one more unit. This price never falls from round to round. So the total cost, as a function of the amount, has the shape of a bowl: it is **convex**. It is enough to store the corners. Every amount in between can be read off a straight line.

### A tiny example by hand

Two routes lead from the depot to the shop. The first carries 2 crates at 2 each, the second carries 1 crate at 5.

{{trace: GR-13/slope.trace.md}}

The corners are `(0, 0)`, `(2, 4)` and `(3, 9)`. The first piece has slope 2, the second slope 5.

> [!pause] Predict first
> What does it cost to ship one crate, and where do you read it?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 2. It lies on the first piece: `0 + 2·1`. The list has no entry for 1, since 1 is not a corner.
>
> </details>

The network from [[GR-13.01]] gives the corners `(0, 0)`, `(1, 3)` and `(2, 13)`: slopes 3 and 10.

### The library's interface

With the AtCoder Library, include `<atcoder/mincostflow>`:

- `atcoder::mcf_graph<Cap, Cost> g(n);` creates a graph with `n` vertices.
- `g.add_edge(u, v, cap, cost)` adds an arc and returns its number. The cost must be **at least 0**.
- `g.flow(s, t)` returns a pair: the size of the maximum flow and its smallest cost.
- `g.flow(s, t, limit)` sends at most `limit` units.
- `g.slope(s, t)` returns the corners as a list of pairs, starting with `(0, 0)`.
- `g.get_edge(i)` and `g.edges()` return the arcs with their flow.

You may call `flow` or `slope` only once per graph. For a second question, build it again. Consecutive pieces with the same slope are joined, so the slopes in the list strictly increase.

Without the library, use the class of this lesson. It has the same shape.

### The precise version

{{code: GR-13/slope.teach.cpp region=solve}}

It is the algorithm of [[GR-13.01]] with Dijkstra in place of SPFA. The array `h` holds the potentials. Let us go through the parts that are easy to get wrong.

1. **The changed cost.** `nd = du + cost + h[u] − h[v]`. All free arcs have `cost + h[u] − h[v] ≥ 0`, so Dijkstra is allowed.
2. **Old entries.** `if (du > d[u]) continue;` skips entries of the heap that were replaced by better ones.
3. **The update.** After the search, `h[v] += d[v]` for every vertex that was reached. Now `h[v] − h[s]` is the **true** shortest distance.
4. **The true price of the path** is `h[t] − h[s]`, not `d[t]`. The value `d[t]` only says how much more this round costs per unit than the one before.
5. **The new corner.** The amount grows by `push` and the cost by `push · (h[t] − h[s])`.

### Following the potentials

For the network from [[GR-13.01]] (arcs 0→1 cost 1, 0→2 cost 5, 1→2 cost 1, 1→3 cost 6, 2→3 cost 1):

- **Round 1.** All `h` are 0. The distances are `0, 1, 2, 3`, so `h = [0, 1, 2, 3]`, and the price is 3.
- **Round 2.** The changed cost of 0→2 is `5 + 0 − 2 = 3`. The reverse arc 2→1 has `−1 + 2 − 1 = 0`. The arc 1→3 has `6 + 1 − 3 = 4`. The search finds `d = [0, 3, 3, 7]`. So `h[3] = 3 + 7 = 10`: the price of the second crate.

The reverse arc with the negative cost −1 has become an arc of cost 0. That is what the potentials are for.

> [!pause] Quick check
> Which arcs have a changed cost of exactly 0 after a round?
>
> <details class="answer">
> <summary>Answer</summary>
>
> All arcs on shortest paths. For such an arc, the distance of its end is the distance of its start plus the cost.
>
> </details>

### Why it works

**In one breath.** Potentials that equal shortest distances make all free arcs non-negative, and the prices of the paths can only go up.

**Dijkstra stays allowed.** Before a round, all changed costs `r` are at least 0. After the search, `d[v] ≤ d[u] + r` for every free arc between reached vertices. With the new potentials, the changed cost is `r + d[u] − d[v] ≥ 0`. Arcs of the path have the value 0, so their reverse arcs, which become free, also have 0.

**Vertices that are not reached.** Their `h` stays as it is. This is safe here: once a vertex cannot be reached from `s`, it can never be reached later. New free arcs only appear between vertices of the path, and those were all reached.

**The curve is convex.** In terms of the changed cost, the distance `d[t]` of each round is at least 0. So `h[t] − h[s]` never goes down. The slopes do not decrease, and that is what convex means.

**All amounts are optimal, not only the corners.** On a piece, the units travel along the same shortest path. After sending only part of them, the flow is still the cheapest for its amount, by Fact 2 of [[GR-13.01]].

**Check on the tiny example.** Slopes 2 and 5 increase. ✓

### What it costs

One Dijkstra per round: `O(E log V)`. The number of rounds is at most the size of the flow, and at most the number of augmenting paths. The list of corners is no longer than the number of rounds plus one. For the library, the documented bound is `O(F·(n + m)·log(n + m))` for a flow of size `F`.

### Example problem E1: the price list

> **Problem.** A network with capacities and non-negative costs is given. For each amount from 1 to the maximum, print the smallest cost.
>
> Limits in the local tests: small networks.
>
> Example: the two routes above give the lines `1 2`, `2 4` and `3 9`.

**From first reading to a plan.** One answer per amount is asked for. Separate runs would repeat the same rounds. One call of `slope` gives all corners, and a loop fills in the amounts between them.

**Reading between corners.** For the corners `(f1, c1)` and `(f2, c2)`, the price per unit is `(c2 − c1)/(f2 − f1)`. The division has no remainder, since the units on a piece all cost the same whole number.

**Testing.** The brute force goes through all whole-number flows and records the smallest cost for each amount.

{{code: GR-13/slope.contest.cpp region=snippet}}

### What the curve can answer

- **The best amount when each unit earns `p`.** Continue as long as the slope is below `p`. The profit `p·f − cost(f)` is largest there, because the slopes increase.
- **The largest amount with a budget `B`.** Walk along the corners until the cost would exceed `B`, then divide the rest by the slope.
- **Exactly `k` units.** Read the value at `k`. If `k` is larger than the last corner, it is impossible.

Because the curve is convex, a binary search over the price per unit also works. That is the idea behind the Lagrangian trick in [[DP-10]].

### Negative costs

The library rejects negative costs. Two ways around it:

- **Shift.** If every path from `s` to `t` uses exactly `L` arcs, add a constant `D` to every cost and subtract `L·D` per unit at the end. In a matching, each worker uses exactly one arc between workers and jobs. So add `D` only to these arcs, and subtract `D` per matched pair.
- **First potentials by Bellman–Ford.** Compute the distances from `s` once with negative costs allowed, and use them as the first `h`. Your own class can do this; the library cannot.

A shift is **wrong** if paths have different numbers of arcs: longer paths would be charged more.

### Where the picture breaks

> [!picture] Where the freight desk differs
> The curve describes the best totals, not individual crates.
>
> | The picture suggests | What is true |
> |---|---|
> | the first crates keep their route | a later round may reroute them; only the total is optimal |
> | each piece is a separate contract | the plan for 3 crates may look quite different from that for 2 |
> | the curve goes on for ever | it ends at the maximum flow |
> | large orders get a discount | here the price per extra crate only rises |

### Mistakes and misconceptions

> [!watch] Using `d[t]` as the price of the path
> In round 2 of the example `d[3]` is 7, but the crate costs 10. The total would be `3 + 7 = 10` instead of 13. Use `h[t] − h[s]` after the update.

> [!watch] Adding infinity to the potentials
> For vertices that were not reached, `d[v]` is `LLONG_MAX`. Adding it overflows. The code tests `d[v] < LLONG_MAX` first.

> [!watch] Passing a negative cost to the library
> `add_edge` checks `0 <= cost` with an assertion, and the program stops. In your own class without a check, Dijkstra would silently return wrong distances.

> [!watch] Assuming one entry per amount
> The list for the example has three entries for the four amounts 0 to 3. Reading `points[1]` as "cost for one crate" gives 4 instead of 2.

> [!watch] Calling `slope` twice on the same graph
> The library's documentation forbids a second call. In your own class, the second call starts with full arcs and returns only what is left. Build a new graph for each question.

> [!watch] Shifting costs on paths of different length
> Add 10 to each arc. A path with one arc and cost 5 becomes 15. A path with two arcs and cost `1 + 1` becomes 22. The order has changed, and the wrong route is chosen.

> [!watch] Overflow in the total
> With `Cap` and `Cost` as `int`, the total is an `int` too. 10^5 units with a price of 10^5 give `10^10`. Use `long long` for the cost type.

### Check yourself

**1. Compute by hand.** The corners are `(0, 0)`, `(4, 8)` and `(6, 18)`. What do 5 units cost?

<details class="answer">
<summary>Answer</summary>

13. The second piece has slope `(18 − 8)/2 = 5`, so `8 + 5 = 13`.

</details>

**2. Predict.** Each delivered crate earns 4. How many crates should be sent with these corners?

<details class="answer">
<summary>Answer</summary>

4. The first piece costs 2 per crate, less than 4. The second costs 5, more than 4. The profit is `16 − 8 = 8`.

</details>

**3. True or false.** If the cost of flow 10 is 100, the cost of flow 5 is at most 50.

<details class="answer">
<summary>Answer</summary>

True. The curve is convex and starts at `(0, 0)`, so at half the amount it lies at or below half the cost.

</details>

**4. Find the bug.** A learner writes `h[v] = d[v]` in place of `h[v] += d[v]`.

<details class="answer">
<summary>Answer</summary>

The new distances are measured in changed costs. They are an addition to the old potentials. With `=`, changed costs can become negative in the next round, and Dijkstra is no longer valid.

</details>

**5. What changes if.** you need the flow on each arc for exactly 5 units?

<details class="answer">
<summary>Answer</summary>

The corner list has only costs. Call `flow(s, t, 5)` on a new graph and read the arcs with `edges()`.

</details>

**6. Explain it back.** Why can the price per unit never fall?

<details class="answer">
<summary>Answer</summary>

Each round takes the cheapest route that exists. If a cheaper one appeared later, it would have to use new reverse arcs. Those have changed cost 0, so they offer no gain compared with the last round.

</details>

### Change one thing

You want to assign `k` workers for **each** `k` from 1 to `n`, always with the smallest total. Predict how many runs you need.

One. Build the matching network with capacities 1 and call `slope`. Each round matches one more worker, so the list contains, or lets you read, the best cost for every `k`. The Hungarian method of [[GR-13.02]] adds one **fixed** worker per round instead, so it does not answer this question directly.

### Quick recap

- The smallest cost as a function of the amount is convex, with straight pieces.
- `slope` returns the corners; read the amounts in between from the lines.
- Potentials turn reverse arcs into arcs of cost 0 or more.
- The price of a round is `h[t] − h[s]` after the update.
- The library wants non-negative costs and a new graph for each call.
