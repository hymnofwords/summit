---
id: GR-14.01
title: "Shortest paths with extra state"
level: L8
hard: false
prereqs: [ALG-04]
cues: ["state-space Dijkstra", "layered graph", "one free edge", "shortest path with constraints", "BFS with parity"]
---

> [!story] The free ticket
> A traveller wants to get from one end of the country to the other as cheaply as possible. In their pocket is a voucher: **one** train ride of their choice is free. Which route is best, and on which ride should they use it?
>
> The cheapest route without the voucher may be the wrong one. A route with one very expensive ride may beat it, because exactly this ride becomes free. Trying the voucher on every ride and running a search each time works, but for 100,000 rides that is 100,000 searches.

The way out: a town is not one place. It is **two** places: "here, with the voucher" and "here, without it".

### The picture: two maps on top of each other

> [!picture] Upstairs and downstairs
> Draw the map twice, one copy above the other. Rides within one copy cost their price. Using the voucher is a free ride that leads downstairs, and there is no way back up.
>
> | On the journey | In the program |
> |---|---|
> | a town, together with the voucher in the pocket | the state `(v, 0)` |
> | a town after the voucher has been used | the state `(v, 1)` |
> | paying for a ride | an edge inside a layer |
> | using the voucher | an edge of cost 0 to the other layer |
> | the cheapest journey | the shortest path to `(n−1, 0)` or `(n−1, 1)` |

![The search runs on a larger graph and does not notice it](img/state.svg)

### The idea in plain words

A shortest-path algorithm needs one thing: what happens next may depend only on the current vertex. If it also depends on something else, such as a voucher, fuel or the time of day, put that thing **into the vertex**. The graph becomes larger, but the algorithm stays the same.

### A tiny example by hand

A road from 0 to 1 costs 5, one from 1 to 2 costs 7.

{{trace: GR-14/state.trace.md}}

The traveller pays 5 and rides the second part for free.

> [!pause] Predict first
> Now there is also a direct ride from 0 to 2 for 30. What is the best price?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 0. The voucher makes the direct ride free. Without the voucher it would be the worst choice.
>
> </details>

### The precise version

Let `S` be the set of possible extra states. The new graph has the vertices `(v, s)` and an edge `(v, s) → (w, s')` for each edge `v → w` and each allowed change of the state. A walk in the new graph is a walk in the old one, together with its history of states, and costs the same.

For the voucher `S = {0, 1}`:

- `(v, u) → (w, u)` with cost `c`,
- `(v, 0) → (w, 1)` with cost 0.

{{code: GR-14/state.teach.cpp region=solve}}

There is no need to build the large graph in memory. The two lines inside the loop create its edges when they are needed.

### Why it works

**In one breath.** Dijkstra finds shortest paths in **any** graph without negative edges, and the layered graph is such a graph.

**In more detail.** Each allowed journey corresponds to exactly one path in the layered graph with the same cost: begin at `(0, 0)`, stay in layer 0 until the voucher is used, then in layer 1. Conversely, each path in the layered graph can be read as a journey that uses the voucher at most once, because no edge leads from layer 1 back. So the smallest cost is the same in both graphs.

**When is a state good?** It must contain everything on which the future depends, and nothing more. If it contains too little, the program treats different situations as equal and finds impossible journeys. If it contains too much, the graph becomes needlessly large.

**Check on the tiny example.** `(2, 0)` costs 12, `(2, 1)` costs `min(5, 0 + 7) = 5`. ✓

### What it costs

With `|S|` states: `n·|S|` vertices and about `m·|S|` edges, so `O(|S|·(n + m)·log(n·|S|))`. For the voucher that is just twice the normal work. Always calculate this product first. With 10^5 towns and 100 states, there are 10^7 vertices, and memory becomes the problem.

### Example problem E1: the voucher

> **Problem.** A graph with ride prices is given. One ride may be free. Print the cheapest price from 0 to `n − 1`, or −1 if the goal cannot be reached.
>
> Limits in the local tests: `n ≤ 7`.
>
> Example: rides 0–1 for 5 and 1–2 for 7 give 5.

**From first reading to a plan.** The voucher can be used once, so there is one bit of history. Does anything else matter? Not where it was used, and not how much was saved. So two layers are enough.

**Testing.** The comparison makes each edge free in turn and runs Bellman–Ford. Important cases: start = goal, no path, and parallel edges.

{{code: GR-14/state.contest.cpp region=snippet}}

### A catalogue of states

| Story | State besides the vertex | Number of states |
|---|---|---|
| `k` free or half-price rides | how many are used | `k + 1` |
| every third road is free | number of roads modulo 3 | 3 |
| keys and doors | set of keys, as a bitmask | `2^keys` |
| fuel tank with capacity `C` | litres in the tank | `C + 1` |
| bus lines with a change fee | the line you sit in | number of lines at this stop |
| traffic lights | time modulo the period | the period |
| turning costs time | direction of arrival | 4 in a grid |

**Bus lines** show a trick: do not store every line at every stop. Make each pair (stop, line) a vertex and add the stop itself as a vertex. Getting on costs the fare, getting off costs 0. The number of edges is then proportional to the total length of all lines.

**States that name a guess.** The price of a route is "sum minus the most expensive ride plus the cheapest ride". You cannot know the most expensive ride in advance. But you may **guess**: allow one ride to be free and one to count double, each exactly once. Among all guesses, the smallest total is the one that frees the most expensive ride and doubles the cheapest. So four layers solve it, without ever storing a maximum. This works because a wrong guess only makes the result larger.

> [!pause] Quick check
> You may halve the price of at most 2 rides. How many layers, and which edges lead from layer 1 to layer 2?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Three layers, 0, 1 and 2. For each road `v → w` with price `c`, an edge from `(v, 1)` to `(w, 2)` with price `c/2`.
>
> </details>

**Rules about the sequence of rides.** Suppose every ride has a colour, and a journey must follow a pattern: "never two red rides in a row", or "a blue ride before the first red one". Write the pattern as a small machine with a few states and an arrow for each colour. The machine's state is the extra state. For "never two red in a row" there are two: "the last ride was red" and "it was not". From the first one, red edges are forbidden. Any pattern that a finite machine can check costs only a factor equal to its number of states.

### When is a smaller state enough?

**Dominance.** If one state is better than another in every respect, the worse one can be dropped. Having the voucher is never worse than not having it. So if `d(v, 0) ≤ d(v, 1)`, the state `(v, 1)` need not be continued.

**The order of the search.** Sometimes the extra value itself is what is to be minimised. "The fewest coins such that you arrive within time `T`" can be read as: for each number of coins, the earliest time. Which of the two becomes the state and which the distance depends on which range is **smaller**.

**A search backwards.** If many starting points ask for the same goal, turn all edges round and start at the goal. The changes of state must then be turned round as well.

**Zero and one.** If all edges cost 0 or 1, a double-ended queue replaces the heap. Changes of layer that cost nothing go to the front.

### Where the picture breaks

> [!picture] Where the two maps mislead
> The layers are only a way of thinking. Sometimes there are infinitely many.
>
> | The picture suggests | What is true |
> |---|---|
> | one copy per possibility is always affordable | for "visit all 50 towns" there are `2^50` copies |
> | the layers form a staircase | with traffic lights they form a ring, and you come back to layer 0 |
> | a town is visited at most once | in the layered graph yes, on the real map perhaps once per layer |
> | a longer route is never useful | it can be, to collect a key or to wait for a light |

### Mistakes and misconceptions

> [!watch] One distance for both layers
> With only `d[v]`, the arrival with a used voucher at price 0 overwrites the arrival with the voucher at price 5. In the tiny example, town 1 then has the price 0 "with voucher", and the program returns 0 instead of 5.

> [!watch] Reading only one goal state
> If the shortest route has no rides at all (`n = 1`), only `(0, 0)` is reached. Take the minimum over all layers of the goal.

> [!watch] Using the voucher on the most expensive ride of the normal shortest path
> Rides: 0–1 for 5, 1–2 for 5, and 0–2 for 30. The normal route costs 10, and the voucher makes it 5. The direct ride with the voucher costs 0.

> [!watch] Reducing the state too far
> For "every third road is free", the number of roads modulo 3 is enough. "Is the next one free, yes or no" is not: from "no" you cannot tell whether one or two roads are still missing.

> [!watch] Adding to an infinite value
> `LLONG_MAX + w` overflows. Here it does not happen, because only states that have been reached are taken from the heap. In Bellman–Ford you need the test.

> [!watch] Dijkstra with a state that refunds money
> If selling something on the way gives a negative edge, Dijkstra is wrong. Use Bellman–Ford, or a potential as in [[GR-12.06]].

> [!watch] Visiting each vertex once in a breadth-first search with keys
> A `visited[v]` without the set of keys forbids going back with a new key. Mark `visited[v][keys]`.

### Check yourself

**1. Compute by hand.** Rides 0–1 for 4, 1–2 for 6, 2–3 for 5. One is free. What is the price from 0 to 3?

<details class="answer">
<summary>Answer</summary>

`15 − 6 = 9`.

</details>

**2. Predict.** How does the result change if the traveller has as many vouchers as there are towns?

<details class="answer">
<summary>Answer</summary>

It is 0 for every goal that can be reached, since a shortest path has at most `n − 1` rides.

</details>

**3. True or false.** In the layered graph every shortest path uses the voucher.

<details class="answer">
<summary>Answer</summary>

False. If all rides on the best route already cost 0, it does not matter. For `n = 1` there is nothing to use it on.

</details>

**4. Find the bug.** For "exactly `k` vouchers must be used" the program takes the minimum over all layers.

<details class="answer">
<summary>Answer</summary>

It must read only layer `k`. With "at most", the minimum over all layers is right.

</details>

**5. What changes if.** the voucher makes a ride cost **half**?

<details class="answer">
<summary>Answer</summary>

Only the edge between the layers: cost `c/2`. If the halves are not whole, double all prices first.

</details>

**6. Compute by hand.** A grid of 1,000 × 1,000 cells, 4 directions and at most 3 broken walls. How many states?

<details class="answer">
<summary>Answer</summary>

`10^6·4·4 = 1.6·10^7`. With one byte each that is possible; with a 64-bit distance each, 128 MB.

</details>

**7. Explain it back.** How do you decide what belongs in the state?

<details class="answer">
<summary>Answer</summary>

Imagine two arrivals at the same vertex. If they can have different futures, the difference belongs in the state.

</details>

### Change one thing

The voucher expires: it can be used only among the first 5 rides. Predict the state.

While the voucher is unused, the number of rides so far matters, from 0 to 5. After that, or after its use, nothing matters. So there are 6 states "unused with `i` rides" and one common state "gone". Seven layers.

### Quick recap

- What decides the future belongs into the vertex.
- The larger graph is created on the fly, and the algorithm stays the same.
- Calculate vertices times states before you begin.
- Quantities such as "the largest" can be guessed if a wrong guess never helps.
- At the end read all goal states that are allowed.
