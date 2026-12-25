---
id: GR-12.06
title: "Johnson's reweighting"
level: L6
hard: true
prereqs: [GR-12.05]
cues: ["all pairs shortest paths on a sparse graph with negative edges", "run Dijkstra many times but some weights are negative", "reweight edges with potentials"]
---

> [!story] Rebates on the road
> A courier firm has routes where some legs pay the driver: a return load covers more than the fuel, so the cost of that leg is below zero. The firm wants the cheapest cost between every pair of its depots. Dijkstra breaks on negative legs. Bellman-Ford copes, but running it from every depot is far too slow.
>
> In 1977 Donald Johnson described a neat way out. Change every price using a number attached to each depot, so that no price is negative, while the choice of the best route stays exactly the same. Then run Dijkstra as often as you like.

Reweighting is one of those ideas that looks like a trick once and like a tool for ever after. It reappears in min cost flow, in A star search and in the proof that a set of constraints can be satisfied.

### The picture: edges measured from different heights

> [!picture] Heights on a mountain
> Give each node a height h. A walker pays the road price, plus the height of where they start, minus the height of where they end. Over a whole journey every middle height is added once and subtracted once, so only the two end heights remain. Every route between the same two places is shifted by the same amount, and the best one stays best.
>
> | In the picture | In the algorithm |
> |---|---|
> | Height of a place | Potential h(v) |
> | Adjusted price | w + h(u) - h(v) |
> | Never downhill | All new weights at least 0 |
> | Shift for a whole trip | h(start) - h(end) |

![Adding a potential difference shifts all routes between two points equally, so the winner does not change.](img/johnson.svg)

### The idea in plain words

We need heights that make every adjusted price non negative: h(u) + w - h(v) at least 0, which is the same as h(v) at most h(u) + w. That is exactly the condition that shortest distances satisfy. So take h to be shortest distances from some start.

Which start? It has to reach every node. Add an imaginary node with a free road to every real one and run Bellman-Ford once from it. Its distances exist when the graph has no negative cycle, and they are at most 0. In code the imaginary node is not even built: setting every h to 0 at the beginning is the same as having relaxed its roads already.

Then reweight, run Dijkstra from each node on the new weights, and convert each distance back with d_real = d_new + h(v) - h(s).

If Bellman-Ford keeps improving after n rounds, there is a negative cycle and shortest paths are not defined, so report it and stop.

### A tiny example by hand

Arcs 0 to 1 cost -2, 1 to 2 cost -3, and 0 to 2 cost 1.

> [!pause] Before the table: predict
> What heights does the imaginary source give to nodes 0, 1 and 2?

> [!pause] Predict the recovered distance
> Dijkstra on the new weights gives distance 0 from node 0 to node 2. What is the real distance?

<details class="answer">
<summary>Then check</summary>

0 + h(2) - h(0) = 0 - 5 - 0 = -5, the sum -2 - 3.

</details>

{{trace: GR-12/johnson.trace.md}}

0, -2 and -5. The new weights are 0, 0 and 6. No arc is negative, and the route 0, 1, 2 is still the winner.

### The precise version

Let h be any function on the nodes with h(v) at most h(u) + w for every edge. Define w'(u, v) = w + h(u) - h(v), which is non negative. For any path P from a to b, its new length is the old length plus h(a) - h(b). So P is shortest under w' exactly when it is shortest under w, and every cycle keeps its length.

Such an h exists if and only if the graph has no negative cycle. The distances from a virtual source joined to all nodes by zero edges are one choice.

{{code: GR-12/johnson.teach.cpp region=solve}}

Rules to remember:

1. Potentials from Bellman-Ford, one run only.
2. New weight is w + h(tail) - h(head), in that order.
3. Convert back with + h(target) - h(source).
4. Unreachable stays unreachable: do not shift the infinity.

### Why it works

**In one breath.** Potentials cancel along a path, and shortest distances are exactly the potentials that leave no edge negative.

**In more detail.** Cancellation: the new length of the path v0, v1, ..., vk is the sum of w + h(v_i) - h(v_i+1). The h terms telescope to h(v0) - h(vk), independent of the middle of the path. So the order of paths between two fixed ends is unchanged. For a cycle the ends coincide, so its length is unchanged too: a negative cycle cannot be reweighted away.

Non negativity: h(v) is the shortest distance from the virtual source. Going to u and then along the edge to v is one way to reach v, so h(v) is at most h(u) + w. Rearranged, w + h(u) - h(v) is at least 0.

With both facts, Dijkstra is valid on w' and returns the paths that are shortest under w.

**Check on the tiny example.** In the example the new weights are 0, 0 and 6. The shortest path to node 2 costs 0 in the new graph and -5 in the old, and Floyd-Warshall in the test agrees.

### What it costs

Bellman-Ford costs O(nm) once. Then n Dijkstra runs cost O(n (n + m) log n). Total O(nm log n) for sparse graphs. Floyd-Warshall is O(n^3). With n equal to 2,000 and m equal to 6,000, Johnson does about 200 million simple operations, while Floyd-Warshall does 8 billion. For dense graphs, Floyd-Warshall is shorter and faster.

### Example problem E1: All pairs with rebates

> **Problem.** Given a directed graph with weights that may be negative, print the matrix of shortest distances, x for unreachable pairs, or report a negative cycle.
>
> Limits: n up to 2,000, m up to 6,000, absolute weights up to 10^9.
>
> Example: arcs 0 to 1 cost -5 and 1 to 0 cost 4 form a negative cycle.

**Plan.** One Bellman-Ford from all nodes at once, reweight, then one Dijkstra per source and shift back.

**Testing.** Floyd-Warshall on the same graphs is the oracle. It uses no potentials and no queue. A thousand random graphs with negative arcs, many of them containing negative cycles, agree.

**Contest version.**

{{code: GR-12/johnson.contest.cpp region=snippet}}

**Reusing potentials in min cost flow.** Successive shortest path algorithms add reverse arcs with negative cost. After each Dijkstra, set h to h plus the new distances. Every residual arc stays non negative, so Dijkstra works for every augmentation after a single initial Bellman-Ford.

**A star search.** A heuristic that never overestimates and satisfies h(u) at most w + h(v) is a potential with the sign reversed. A star is Dijkstra on the reweighted graph, and that is why a consistent heuristic never needs to reopen a node.

**One source only.** If you need distances from a single node, Johnson gains nothing: you already paid for Bellman-Ford, which answers the question. The gain appears from the second source onwards.

**Negative edges that are special.** If the graph is a DAG, a single pass in topological order handles negative weights in linear time and beats both methods. Check for that structure first.

**Numeric range.** Potentials can reach n times the largest weight in size, about 2 times 10^12 here, so the whole computation needs 64 bit integers.

### Where the picture breaks

> [!picture] Where the mountain misleads
> Heights sound like physical positions that could be chosen freely.
>
> | The picture says | What to remember |
> |---|---|
> | Any heights work | Only those with no edge left negative |
> | Heights are part of the input | They are computed from the graph |
> | Downhill becomes flat | Lengths of cycles never change, so negative loops remain |
> | All trips get cheaper | Each pair is shifted by its own amount |

### Mistakes and misconceptions

> [!watch] Adding the smallest weight
> A → B → C costs `−2 − 2 = −4`, and the direct road costs −3. Add 3 to every road: the first way costs `1 + 1 = 2`, the direct one 0. Now the wrong route wins, because it has fewer roads and gets the 3 only once. Use differences of potentials, which add the same amount to all routes between two towns.

> [!watch] Turning the signs around
> For the arc 0 to 1 with weight -2 the heights are 0 and -2. The right formula gives `-2 + 0 - (-2) = 0`. With `w - h(u) + h(v)` you get -4, and Dijkstra may not be used. The tail is added, the head subtracted. Test that no new weight is negative.

> [!watch] Printing the shifted distance
> From 0 to 2 Dijkstra finds 0, but the real distance is -5. The numbers look harmless, because all are at least 0. Add `h(target) - h(source)` at the end, here `-5 - 0`.

> [!watch] Shifting infinity
> If a node is unreachable, its value is a marker such as 10^18. Adding `h(v) - h(s)` gives 10^18 - 5, and the test "equals infinity" no longer works. Test for the marker first, and shift only real distances.

> [!watch] Starting from an ordinary node
> From node 2 in the example no arc leads out, so the heights of 0 and 1 stay infinite, and the new weights are nonsense. The imaginary node has a free arc to every node. In code, start with `h = 0` everywhere.

> [!watch] No test for a negative cycle
> With 1 to 2 of cost -3 and 2 to 1 of cost 2, each round makes the heights smaller. A loop "until nothing changes" never ends. Stop after `n` rounds. If something still changes, report the cycle, because shortest distances do not exist.

> [!watch] Too few rounds
> If the arcs of a chain stand in reverse order, each round settles only one more node. After two rounds, a chain of six still has wrong heights, and some new weights are negative. Repeat until a round changes nothing, at most `n + 1` rounds including the test.

### Check yourself

**1. Recall.** What condition must potentials satisfy?

<details class="answer">
<summary>One inequality.</summary>

h(v) at most h(u) + w on every edge.

</details>

**2. Predict.** What happens to a cycle's length after reweighting?

<details class="answer">
<summary>Telescoping.</summary>

Nothing. Each node adds its height once as a tail and subtracts it once as a head.

</details>

**3. Trace.** In the example, what is the new weight of 0 to 2?

<details class="answer">
<summary>1 + 0 - (-5).</summary>

6: `1 + h(0) - h(2) = 1 + 0 + 5`.

</details>

**4. Explain why.** Why can we not add a constant to make all weights positive?

<details class="answer">
<summary>Count edges.</summary>

Paths with more edges receive more of the constant, so the order changes.

</details>

**5. Modify.** Only pairs from 10 sources are needed. What changes?

<details class="answer">
<summary>Loop bound.</summary>

Run Dijkstra only from those 10 after the same potentials.

</details>

**6. Find the bug.** Distances come out all non negative. What was forgotten?

<details class="answer">
<summary>Convert back.</summary>

Shifting back: `h(v) - h(s)` was not added. With negative arcs, some real distance should be negative.

</details>

**7. Apply.** Sparse graph, n = 3000, a few negative arcs, all pairs.

<details class="answer">
<summary>Compare costs.</summary>

Johnson. Floyd–Warshall needs `3000³`, which is 27 billion steps; here it is one Bellman–Ford and 3000 fast Dijkstra runs.

</details>

**A second look at why one extra node.** Heights must satisfy the inequality on every edge, including edges in parts of the graph that the first node cannot reach. A virtual source reaches all of them at once, and costs nothing to simulate: the array of zeros is the state after its arcs have been relaxed. The later rounds are ordinary Bellman-Ford. If a round makes no change, every inequality holds and you may stop early, which on random graphs happens after a handful of rounds.

**Reading the new weights.** A new weight of zero marks an edge that is tight for the heights, meaning it lies on a shortest path from the virtual source. In the example two arcs became zero and the third kept a slack of six. That slack is how much the third arc would have to drop before it mattered for the heights. The same slack, called reduced cost, is the quantity that linear programming methods watch.

**Comparing the choices.** For all pairs, ask three questions in order. Are there negative edges at all? If not, run Dijkstra from each node and skip everything else. Is the graph dense or tiny? Then three nested loops are shorter and fast enough. Only when it is sparse, large and signed does the reweighting earn its extra twenty lines.

### Change one thing

Suppose edge weights change over time but never become negative after reweighting with the old potentials. You can then keep h and only rerun Dijkstra. If a weight drops so far that some new weight is negative, recompute h with Bellman-Ford starting from the old values, which usually converges in few rounds.

### Variants and extensions

- **All pairs.** Johnson needs one Bellman–Ford and `n` runs of Dijkstra. On sparse graphs that beats Floyd–Warshall.
- **Inside min-cost flow.** The same prices keep all reduced costs at 0 or more, so that Dijkstra works in every round ([[GR-13.01]]).
- **Search with a guess.** A consistent guess `h` is also a set of prices: `A*` is Dijkstra on `w + h(v) − h(u)` ([[RARE-17.01]]).
- Negative cycle detection with the same first pass.

### What to practise next

- Implement a min cost flow that keeps potentials.
- The last lesson turns inequalities into exactly the same h.

### Quick recap

- Potentials cancel along paths.
- Bellman-Ford once, Dijkstra many times.
- Never add a constant.
- Shift back at the end.
