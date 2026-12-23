---
id: GR-13.01
title: "Min-cost max-flow: SPFA, then Dijkstra with potentials"
level: L7
hard: false
prereqs: [DP-08]
cues: ["min cost max flow", "successive shortest paths", "SPFA", "Bellman-Ford on residual", "negative reverse edges"]
---

> [!story] The delivery firm
> A firm sends crates from a depot to a shop. Each road has a limited number of lorries, and each lorry on it costs a fixed toll per crate. The firm wants to deliver as many crates as possible. Among all ways to do that, it wants the cheapest.
>
> Always taking the cheapest free route sounds right. But the first route may use a road that a later crate needs badly. So the firm keeps the right to change its mind: a crate can be taken off a road again, and then its toll is refunded. With that one extra rule, "always the cheapest route" becomes exactly right.

### The picture: routes with tolls and refunds

> [!picture] Cheapest route first, with refunds
> Every augmentation is a trip along the cheapest route that is still open. A route may run backwards along a used road and get the toll back.
>
> | At the firm | In the program |
> |---|---|
> | a road with 3 lorries and toll 4 | an arc with capacity 3 and cost 4 |
> | crates already on the road | flow on the arc |
> | taking a crate off again | the reverse arc, with cost −4 |
> | the cheapest open route | a shortest path **by cost** in the residual graph |
> | the crates that fit on it | the smallest residual capacity on the path |

![Reverse arcs let later rounds undo earlier choices](img/mcmf.svg)

### The idea in plain words

Ordinary maximum flow, from [[GR-10]], repeats "find any path with free capacity and push along it". Here we choose the path with the smallest total cost. Everything else stays the same. The reverse arcs carry the negative cost, because undoing a unit of flow gives its cost back.

### A tiny example by hand

Four places: the depot 0, two hubs 1 and 2, the shop 3. All capacities are 1.

| arc | cost |
|:---:|:---:|
| 0 to 1 | 1 |
| 0 to 2 | 5 |
| 1 to 2 | 1 |
| 1 to 3 | 6 |
| 2 to 3 | 1 |

**Round 1.** The cheapest route is 0, 1, 2, 3 with cost `1 + 1 + 1 = 3`. Send one crate.

> [!pause] Predict first
> All arcs into the shop from hub 2 are now full. How can a second crate get through, and what does it cost?
>
> <details class="answer">
> <summary>Answer</summary>
>
> It goes 0 to 2 for 5. From hub 2 it cannot reach the shop, but it can **replace** the first crate on the arc 1 to 2: go back from 2 to 1 for −1. Then it takes 1 to 3 for 6. The total is `5 − 1 + 6 = 10`.
>
> </details>

**Round 2.** Send it. The total cost is `3 + 10 = 13`. What really happened is that the first crate now goes 0, 1, 3 and the second goes 0, 2, 3. Their tolls are `1 + 6 = 7` and `5 + 1 = 6`, together 13. ✓

Without the reverse arc, the firm would be stuck after one crate.

This is the trace of another small network, where the two routes do not disturb each other:

{{trace: GR-13/mcmf.trace.md}}

The first route costs 2 per crate and carries two crates. The second costs 5 and carries one. The total is `2·2 + 5 = 9`.

### The precise version

Each arc `(u, v)` has a capacity and a cost per unit. The reverse arc starts with capacity 0 and has the opposite cost.

1. Find a path from `s` to `t` in the residual graph with the smallest sum of costs.
2. If there is none, stop. The flow is maximal.
3. Let `push` be the smallest residual capacity on the path. Send `push` units: lower the capacity of each arc on the path and raise that of its reverse arc.
4. Add `push · (cost of the path)` to the total. Repeat.

Reverse arcs have negative costs, so plain Dijkstra does not work. The first version uses SPFA, the queue form of Bellman–Ford from [[GR-04]].

{{code: GR-13/mcmf.teach.cpp region=solve}}

Three details to notice:

- Arc `i` and its reverse are stored as `i` and `i ^ 1`. The first pair is 0 and 1, the next 2 and 3, and so on. Flipping the last bit moves between partners.
- `from[v]` stores the **arc** by which `v` was reached, not the vertex. There may be several arcs between the same two vertices with different costs.
- `from[v] ^ 1` leads back: its `to` is the vertex we came from.

### Why it works

**In one breath.** If a flow is not the cheapest for its amount, some cycle in the residual graph has negative cost; always taking shortest paths never creates one.

**Fact 1: cheapest means no negative cycle.** Take a flow `f` and a cheaper flow `g` of the same amount. The difference `g − f` has as much coming in as going out at every vertex, so it splits into cycles. Each cycle uses arcs that are free in the residual graph of `f`. The costs of the cycles add up to `cost(g) − cost(f) < 0`. So at least one cycle is negative. In the other direction, a negative cycle can be used at once to make the flow cheaper.

**Fact 2: shortest paths keep it that way.** Let `d[v]` be the smallest cost from `s` to `v` before the push. For every free arc, `d[v] ≤ d[u] + cost`. So `cost + d[u] − d[v] ≥ 0`. On the arcs of the shortest path this is exactly 0. After the push, the only new free arcs are the reverses of path arcs, and their value is `−0 = 0`. So every free arc still has a non-negative value. Around any cycle the `d` terms cancel, so the cost of the cycle is the sum of these values. It is not negative.

At the start there is no flow, and by assumption there is no negative cycle. After each round the flow is the cheapest **for its amount**. At the end the amount is the maximum. That is the claim.

**Check on the tiny example.** After round 1, the only cycles run through a used arc and back. The cycle 0, 2, 1, 0 costs `5 − 1 − 1 = 3`, which is not negative. ✓

### Dijkstra with potentials

Fact 2 contains a gift. If we use `cost + h[u] − h[v]` in place of `cost`, with `h` equal to the distances found so far, no free arc has a negative value. Then Dijkstra works.

The changed value of a whole path from `s` to `t` is its true cost plus `h[s] − h[t]`. That amount is the same for every path. So the cheapest path stays the cheapest.

The numbers `h` are called **potentials**. After each round, add the new distances to them: `h[v] += d[v]`. If the input already contains negative costs, compute the first `h` with Bellman–Ford. If all costs are non-negative, start with zeros. The code is in [[GR-13.08]].

### What it costs

Each round needs one shortest-path search. With integer capacities each round sends at least one unit, so there are at most `F` rounds for a flow of size `F`:

- with SPFA: `O(F·V·E)` in the worst case, usually much less;
- with Dijkstra and a heap: `O(F·E log V)`.

Measured on a matching problem with 300 workers, 300 jobs and 90,000 arcs: 0.23 s with SPFA and 0.21 s with Dijkstra. On random data the two are close. SPFA has bad cases, so prefer Dijkstra when `F` is large.

Costs add up: `F` units times a path cost. With `F = 10^5`, costs up to `10^9` and long paths, the total can pass `10^14`, so use 64 bits for it.

### Example problem E1: the shipment

> **Problem.** A directed network has capacities and costs. Print the size of a maximum flow from `s` to `t` and the smallest cost of such a flow.
>
> Limits in the local tests: up to 5 vertices and 7 arcs.
>
> Example: the network above gives `2 13`.

**From first reading to a plan.** "As much as possible, and then as cheaply as possible" is this problem by name. All costs are non-negative, so there are no negative cycles at the start.

**Testing.** The brute force tries every whole-number flow on every arc and keeps the best that satisfies the balance rule. The cases without any path must print `0 0`.

{{code: GR-13/mcmf.contest.cpp region=snippet}}

### How to spot it, and how to model it

You need three ingredients: something that moves in whole units, limits on how much may pass, and a price that grows in proportion to the amount.

- **Exactly `k` units.** Add a new source with one arc of capacity `k` to the old one.
- **The most profitable flow, of any size.** Use negative costs for profits and stop as soon as the cheapest path has cost 0 or more. The path costs never go down from round to round, so stopping early is right.
- **Rising prices.** If the first crate costs 1, the second 3 and the third 5, draw three parallel arcs of capacity 1. The flow will use the cheap ones first. This works only if the prices rise. With falling prices the flow would take the third crate's price first.

> [!pause] Quick check
> The three prices are 5, 3 and 1, so each extra crate is cheaper. What goes wrong with three parallel arcs?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A single crate would travel on the arc that costs 1, but the real price of the first crate is 5. The model reports a cost that is too low.
>
> </details>

### Where the picture breaks

> [!picture] Where the firm differs
> Refunds and routes are bookkeeping, not real lorries.
>
> | The picture suggests | What is true |
> |---|---|
> | a crate has an identity | units are interchangeable; only amounts per arc matter |
> | a lorry really drives back | the reverse arc cancels a decision that was never carried out |
> | a fixed fee for opening a road | cost is per unit; a one-time fee makes the problem hard |
> | the cheapest plan is the biggest | maximum size comes first, cost second |

### Mistakes and misconceptions

> [!watch] Giving the reverse arc the same cost
> In the example, round 2 would cost `5 + 1 + 6 = 12`, and the total would be 15 instead of 13. Undoing must refund: the reverse cost is the negative.

> [!watch] Running plain Dijkstra on the residual graph
> Dijkstra finishes vertex 1 with distance 1 and never looks at it again, even if a route through 2 with a refund would be cheaper. It can return a path that is not the cheapest. Use potentials, or SPFA.

> [!watch] Choosing the path with the fewest arcs
> Fewest arcs is right for speed in Edmonds–Karp, but it ignores cost. In the example it would send the first crate along 0, 1, 3 for 7. For one crate that is not the cheapest.

> [!watch] Storing the previous vertex instead of the arc
> With two arcs from 1 to 2, one costing 1 and one costing 9, the program knows it came from 1 but not on which arc. It may then lower the capacity of the wrong one.

> [!watch] Starting with a negative cycle
> If the input has a cycle with negative cost and free capacity, SPFA never ends, because every tour around it is cheaper. Remove such cycles first by filling them, or show that the model has none. A graph without directed cycles is safe.

> [!watch] Taking the smallest capacity over all arcs
> `push` is the minimum over the arcs **of the path**. A full arc elsewhere would give 0 and an endless loop.

> [!watch] Stopping at the first path whose cost goes up
> Later paths cost more, and that is expected. For a **maximum** flow, continue until no path exists. Stop early only if the task is the cheapest flow of any size.

### Check yourself

**1. Predict.** In the example, what does the cheapest flow of size 1 cost, and of size 2?

<details class="answer">
<summary>Answer</summary>

3 and 13. The second crate adds 10, more than the first. The extra cost per unit never goes down.

</details>

**2. Compute by hand.** An arc has capacity 4, cost 7 and flow 3. Which two residual arcs does it give?

<details class="answer">
<summary>Answer</summary>

Forward: capacity 1, cost 7. Backward: capacity 3, cost −7.

</details>

**3. True or false.** If all costs are 0, the algorithm still finds a maximum flow.

<details class="answer">
<summary>Answer</summary>

True. Any path is then a cheapest path, and it becomes the plain method of Ford and Fulkerson.

</details>

**4. Find the bug.** `total += d[t];` is written instead of `total += push * d[t];`.

<details class="answer">
<summary>Answer</summary>

The distance is the cost for **one** unit. In the traced network the total would be `2 + 5 = 7` instead of 9.

</details>

**5. What changes if.** you want the most **expensive** maximum flow?

<details class="answer">
<summary>Answer</summary>

Negate all costs and the final answer. Check that no negative cycle appears; in a graph without directed cycles none can.

</details>

**6. Explain it back.** Why do potentials not change which path is the cheapest?

<details class="answer">
<summary>Answer</summary>

Along a path the terms `h[u] − h[v]` cancel in pairs, and only `h[s] − h[t]` is left. Every path from `s` to `t` is shifted by that same amount.

</details>

**7. Estimate the cost.** 200 units of flow, 1,000 vertices, 20,000 arcs, Dijkstra. Is one second enough?

<details class="answer">
<summary>Answer</summary>

At most 200 searches, each about `40,000 · 10` steps with the heap, gives `8·10^7` steps. Yes.

</details>

### Change one thing

Each hub may handle at most 10 crates, whatever roads they come from. Predict how to draw that.

Split the hub into two vertices, "in" and "out", with an arc of capacity 10 and cost 0 between them. All incoming roads end at "in" and all outgoing ones start at "out". A handling fee per crate becomes the cost of this arc.

### Quick recap

- Push along the cheapest path of the residual graph until there is none.
- Reverse arcs have negative cost, so use SPFA, or Dijkstra with potentials.
- After every round the flow is the cheapest of its size.
- The cost per extra unit never goes down.
- No negative cycle may exist at the start.

Laaksonen introduces the method and its improvement with potentials [[book:GCP:232|(section 12.5)]].
