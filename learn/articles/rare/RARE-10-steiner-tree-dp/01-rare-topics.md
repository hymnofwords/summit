---
id: RARE-10.01
title: "Joining a few terminals as cheaply as possible"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Steiner tree", "connect the k special vertices", "Dreyfus-Wagner", "dp over subsets of terminals", "cheapest network for a few customers", "Steiner forest", "k at most 10 with a large graph"]
---

> [!story] The three farms
> Three farms need to share one water supply. Pipe can be laid only along existing tracks, and each track has a price per length. The farms themselves are fixed, but there are crossroads in the district that nobody cares about, and the pipe is allowed to branch at any of them.
>
> The first idea is to lay pipe from farm to farm in the cheapest pairs, as one would for a spanning tree. It works, but it wastes money: a branch at a crossroads in the middle of the three farms can serve all of them with less pipe. Nobody asked for the crossroads to be supplied. It is only there because going through it is cheaper.

A **Steiner tree** is the cheapest tree that contains a given set of vertices, called **terminals**. It may use any other vertices as branching points. In general graphs the problem is NP-hard, so no method is fast for every input. But when the number of terminals `k` is small, about ten, a dynamic program over subsets of terminals solves it exactly on graphs with thousands of vertices. That program is usually called **Dreyfus–Wagner**.

### The picture

> [!picture] Delivery routes that join at a depot
> Imagine each terminal sending a courier inward. Couriers who meet at a crossroads continue as one, and the group keeps walking and meeting others until everyone is together.
>
> | At the farms | In the graph |
> |---|---|
> | a farm | a terminal |
> | a crossroads | any other vertex |
> | a track with a price | a weighted edge |
> | pipes that join at a point | two partial trees merged at a vertex |
> | extending a pipe along a track | growing a tree by one edge |
> | all farms supplied | the full terminal set |

![Three terminals and a hub](img/hub.svg)

In the figure the three farms are joined to a hub by tracks of price 4, and to each other by tracks of price 7. Using two direct tracks costs 14. Using the three spokes costs 12. The hub is a **Steiner vertex**: it belongs to the answer without being a terminal.

### The idea in plain words

Define one number for every pair of *a set of terminals* and *a vertex*: the cheapest tree that contains all terminals of the set and also touches that vertex. We write it `dp[S][v]`.

Why add the vertex? Because a tree for a set of terminals can only be extended or combined at a place we know it touches. Without the vertex we would know the price of a partial pipe network but not where new pipe could attach to it.

A tree that contains `S` and `v` can only be of two shapes.

- **It splits at v.** The vertex `v` has two or more branches, so the terminals divide into two non-empty groups `S1` and `S2`, each forming its own tree through `v`. The price is `dp[S1][v] + dp[S2][v]`.
- **It hangs from one edge.** The vertex `v` has only one branch, leading to a neighbour `u`. Remove `v` and the rest is a tree for `S` through `u`. The price is `dp[S][u] + w(u, v)`.

![The two moves](img/moves.svg)

The first move only uses smaller terminal sets, so processing sets from small to large makes it safe. The second move uses the same set at a neighbouring vertex, which looks circular. It is exactly a shortest path problem, though: every vertex starts with its value from the first move, and values then travel along edges. That is Dijkstra's algorithm with many starting points.

### A tiny example by hand

Take the three farms A, B and C and the hub, numbered 0, 1, 2 and 3. Each spoke to the hub costs 4 and each direct track costs 7.

> [!pause] Before the table: predict
> What is the cheapest tree that contains A and B and also touches C? Is it the same as the tree that contains all three?

For a single terminal the value at `v` is just the shortest distance from that terminal to `v`. For two terminals, first try every vertex as the meeting point, then let the result spread.

{{trace: RARE-10/steiner.trace.md}}

Read the row for A and B. Meeting at the hub costs `4 + 4 = 8`. The value at C is 12: the best plan is to meet at the hub and walk one more spoke. And the row for all three terminals shows 12 at the farms and 12 at the hub, the same tree seen from different places.

> [!pause] Predict first
> The row for A and B shows 7 at A. Which tree is that?

<details class="answer">
<summary>Then check</summary>

The direct track from A to B, price 7. It touches A, so it is a valid tree for the pair at vertex A. Going through the hub would cost 8.

</details>

### The precise version

Let the graph have `n` vertices, `m` edges with non-negative weights, and terminals `t_0, …, t_{k-1}`. For a non-empty set `S` of terminal indices and a vertex `v`:

- **Start.** `dp[{i}][t_i] = 0`, everything else infinite.
- **Merge.** For every split of `S` into non-empty `S1` and `S2`: `dp[S][v] = min(dp[S][v], dp[S1][v] + dp[S2][v])`.
- **Grow.** Run Dijkstra on the values `dp[S][·]`: `dp[S][u] = min(dp[S][u], dp[S][v] + w(v, u))`.

The answer is the smallest value in the row of the full set. Any vertex of the optimal tree attains it, so one may also read `dp[full][t_0]`.

Two details of the code matter. Splits are enumerated with the submask loop `sub = (sub - 1) & mask`, and each unordered split is taken once by skipping the half that is numerically smaller than its complement. Infinity is a quarter of the largest 64-bit value, so that adding two infinities does not overflow.

{{code: RARE-10/steiner.teach.cpp region=solve}}

Rules to remember:

1. **Merge before spreading**, set by set in increasing mask order.
2. **Seed Dijkstra with every finite vertex**, not with one source.
3. **Weights must be non-negative.**
4. **Terminals are the small quantity.** The exponential is in `k`, never in `n`.

### Why it works

**In one breath.** Every tree through `v` either branches at `v` or continues along a single edge, and both cases reduce to strictly smaller trees.

**In more detail.** We show two inequalities. First, every value the program writes is the cost of some real subgraph that connects `S` and `v`: the start values are single vertices, a merge takes the union of two such subgraphs, and a growth step adds one edge. The union may repeat an edge, but then its true cost is even lower than the recorded sum, because weights are not negative. So `dp[S][v]` is never below the true optimum.

Second, take an optimal tree `T` for `S` and `v`, and root it at `v`. We use induction on the number of edges of `T`. If `T` has no edges then `S` is a single terminal equal to `v`, which is the start value. If `v` has exactly one child `u` and `v` is not a terminal that must be counted, then `T` without the edge is a smaller optimal tree for `S` at `u`, and the growth step produces its cost plus the edge. If `v` has two or more children, split the subtrees under `v` into two groups. Each group, together with `v`, is a smaller tree whose terminals form a non-empty set, because a subtree with no terminal would be wasted cost. The merge step adds the two values. Finally, if `v` is itself a terminal of `S` and has one child, split `S` into the terminal at `v` alone, which costs zero, and the rest; the rest is again reached by growth from the child.

**Check on the tiny example.** The optimal tree for all three terminals branches at the hub. Splitting the set into `{A}` and `{B, C}` there gives `4 + 8 = 12`.

### A second example by hand

A path `0 – 1 – 2 – 3 – 4` has edge prices 3, 1, 1, 3, and there is one extra edge from 0 to 4 of price 7. The terminals are 0, 2 and 4.

The row for `{0}` is `0, 3, 4, 5, 7`: vertex 4 is reached by the extra edge rather than along the path, which would cost 8. The row for `{4}` is its mirror image, `7, 5, 4, 3, 0`. Merging the two at vertex 2 gives 8, and merging at vertex 0 or 4 gives 7. So the best pair tree is the single extra edge of price 7, and it does not touch vertex 2.

For all three terminals, merge `{0, 4}` with `{2}`. At vertex 0 that is `7 + 4 = 11`. At vertex 2 it is the pair value at 2, which is 8, plus zero. The answer is 8: the path itself. The program finds it without being told that the path is one tree, because at vertex 2 the two halves meet.

This example is worth remembering for a second reason. The cheapest way to connect terminals 0 and 4 alone, the extra edge, was not part of the cheapest way to connect all three. A method that fixes connections one at a time, keeping earlier choices, cannot recover from that. The table keeps a price for every meeting point, so no choice is fixed until the end.

### What it costs

The merge step visits every split of every set: `3^k` pairs of set and subset, each over `n` vertices. The growth step runs one Dijkstra per set. In total the time is `O(3^k · n + 2^k · (n + m) log n)` and the memory is `O(2^k · n)`.

| terminals k | 3^k | with n = 1000 | with n = 100,000 |
|:---|:---|:---|:---|
| 5 | 243 | instant | about 2·10^7 |
| 8 | 6,561 | 7·10^6 | 7·10^8, borderline |
| 10 | 59,049 | 6·10^7 | too slow |
| 14 | 4,782,969 | 5·10^9, too slow | hopeless |

Halving the splits, as the code does, saves a factor of two. The limits in a statement usually make the intent clear: `k ≤ 10` together with `n` in the hundreds or thousands.

Values need 64 bits as soon as weights reach `10^9`, because a tree may contain thousands of edges. Memory is often the tighter limit: `2^10 · 10^5` values of 8 bytes is already 800 megabytes.

### C++20 code

The teaching version is shown above. The compact contest form is the same function with its input reading:

{{code: RARE-10/steiner.contest.cpp region=snippet}}

Notes on the implementation. The table is built once and returned, so a caller can read any set and vertex, which the forest version below needs. Do not write a range loop directly over `steinerTable(...).back()`: the temporary table is destroyed before the loop runs in C++20, and the program prints garbage. Store the table in a variable first.

### Example problem E1: paying for places

> **Problem.** A city has `n` sites joined by streets. Opening a site costs `c_v`; streets are free. A set of open sites must be connected through streets and must include the `k` head offices. Print the cheapest total.
>
> Limits: `n ≤ 9` in the tests, `k ≤ 5`.
>
> Example: three offices of cost 2 each around a hub of cost 5 need all four sites: 11.

**Plan.** Now the vertices carry the price. Keep the same states. A start value is `c_{t_i}`. When two trees meet at `v`, the price of `v` was paid in both, so subtract it once. Growing from `v` to a neighbour `u` adds `c_u`.

{{trace: RARE-10/node.trace.md}}

**Testing.** The brute force tries every set of sites that contains the offices and is connected. Random graphs with up to nine vertices, including disconnected ones and zero costs, agree on a thousand cases.

**Contest version.**

{{code: RARE-10/node.contest.cpp region=snippet}}

The same adjustment handles grids, the most common disguise: choose cells to pave so that all marked cells are connected, with a price per cell. Each cell is a vertex with its own cost, and neighbours in the four directions are the edges.

### Recovering the tree

Store, for every state, how it was obtained: either the submask used in a merge, or the neighbour it grew from. Then walk back from the best final state. For a merge, recurse into both halves at the same vertex. For a growth, record the edge and continue at the neighbour with the same set. The edges collected form a tree; with zero-weight edges a repeated edge can appear, so keep them in a set.

### Example problem E2: separate networks

> **Problem.** There are `p` pairs of villages. Choose roads so that the two villages of every pair are connected. Different pairs need not be connected to each other. Print the cheapest total.
>
> Limits: `p ≤ 3` in the tests, `n ≤ 7`, `m ≤ 12`.
>
> Example: two pairs joined by their own roads of price 10, with side roads of price 1 between them, cost 12 through one shared tree instead of 20.

This is the **Steiner forest** problem. The answer is a collection of trees, and each pair lies entirely inside one of them. So first build the table for all `2p` terminals. Then, for every set of *groups*, the cheapest single tree covering all their terminals is the minimum of the corresponding row. A second, smaller dynamic program splits the groups into blocks: `best[G] = min(tree(G), min over splits of best[G1] + best[G2])`.

![Groups joined or apart](img/forest.svg)

{{trace: RARE-10/forest.trace.md}}

{{code: RARE-10/forest.contest.cpp region=snippet}}

The outer program costs `O(3^p)`, which is tiny beside the table. The brute force for this tries every subset of roads and checks the pairs with union-find.

### Variations that change one line

**Directed version.** Edges have a direction and a root must reach all terminals. Grow backwards along edges, from `v` to every `u` that has an edge `u → v`, and read the answer at the root. Merging is unchanged.

**Unit weights.** Replace Dijkstra by a breadth-first search with buckets, which removes the logarithm.

**Small weights.** A bucket queue serves the same purpose.

**Large graphs, few terminals.** First compress: only shortest paths between important vertices matter when `k = 2` or `3`. For two terminals the answer is the shortest path. For three it is the minimum over `v` of the three distances to `v`, which needs only three Dijkstra runs.

> [!pause] Three terminals
> Why is the answer for three terminals always `min over v of d(v, A) + d(v, B) + d(v, C)`?

<details class="answer">
<summary>Reason it out</summary>

A tree with three terminals as its essential leaves has at most one branching point. That point, possibly one of the terminals itself, is joined to each terminal by a path, and each path may be taken as a shortest one.

</details>

### Where the picture breaks

> [!picture] Couriers are not quite right
> The story of couriers meeting suggests each one walks a shortest path and they merge when they cross. Real optimal trees need not use shortest paths between terminals.
>
> | The picture says | What to remember |
> |---|---|
> | couriers take their own best route | a longer route shared by many can be cheaper |
> | first meeting decides | all meeting points and all splits are compared |
> | more terminals only add walking | the number of states doubles with each |
> | every meeting place helps | a Steiner vertex with two branches is just a point on a path |
> | the method scales with the city | it scales with the city, not with the number of farms |

### The approximation that is not exact

A common shortcut is: compute shortest distances between all pairs of terminals, build a minimum spanning tree on those `k` points, and expand each chosen distance back into a path. On the farm example it returns 14, while the optimum is 12. This method is guaranteed to be within a factor `2 − 2/k` of the optimum, which is useful when `k` is large and an exact answer is impossible, but it is wrong for a problem that asks for the minimum.

Another shortcut that fails is running an ordinary minimum spanning tree on the whole graph and then pruning leaves that are not terminals. The spanning tree was chosen to reach every vertex, so it may use long detours between terminals that the pruning cannot remove.

### When the number of terminals is large instead

If `k` is large but the number of **non-terminals** `n − k` is small, turn the problem around: try every subset of the optional vertices, and for each one compute a minimum spanning tree on the terminals plus that subset. This costs `O(2^{n−k} · m α)`. It is exactly the brute force used to test this article, restricted to the optional vertices. Read the limits to see which of the two quantities is small.

### Mistakes and misconceptions

> [!watch] Spreading from one vertex only
> For the set {A, B}, many vertices already have a value, since trees can meet anywhere. If you put only one of them into the queue, trees that branch elsewhere are missed. Put **all** vertices with a finite value in.

> [!watch] Spreading before all merges are finished
> {A, B, C} arises from {A} + {B, C}, from {B} + {A, C} and from {C} + {A, B}. If you run the search after the first of them, the better value of the third never reaches the neighbours. First all three, then one search.

> [!watch] Adding two infinite values
> Both halves are unreachable: `LLONG_MAX + LLONG_MAX` is −2. That is the smallest value of all and wins. Use a smaller "infinite" such as 10^18, or skip the pair if one part is infinite.

> [!watch] Paying the meeting vertex twice
> Here vertices have prices. Both halves contain the price 5 of the vertex where they meet. The sum counts it twice. Subtract it once when merging. With prices on **edges** nothing needs to be subtracted.

> [!watch] A loop over a temporary table
> `for (auto x : solve(...).back())`: the table is destroyed before the loop begins, and `x` comes from released memory. Often the output still looks right. Store the result first: `auto t = solve(...);`.

> [!watch] Taking the spanning tree of the terminals
> Three terminals, each 1 away from a common middle, and 2 away from each other. The spanning tree of the terminals costs 4, the star over the middle costs 3. Using extra vertices is the whole point of the task. The spanning tree gives only an upper bound.

> [!watch] Negative edges
> An edge with −3 makes every connection cheaper, whether it is needed or not. Dijkstra also finishes vertices too early. Take all negative edges first and merge their ends; the rest then has costs of at least 0.

> [!watch] Terminals that cannot be joined
> If one terminal lies in another part of the graph, the table keeps its "infinite" value, and the program prints something like 1000000000000. Test for it, and print what the statement asks for, for example −1. Add two infinite values nowhere, or they may overflow.

### Check yourself

**1. Predict.** With two terminals, what does the program compute?

<details class="answer">
<summary>Name the classic problem</summary>

The shortest path between them: a cheapest connection of two points has no branch.

</details>

**2. True or false.** With all vertices as terminals the answer is a minimum spanning tree.

<details class="answer">
<summary>Think about the definition</summary>

True. The tree must contain every vertex, and the cheapest such tree is the spanning tree. The subset program would be far slower than Kruskal here.

</details>

**3. Find the bug.** A solution merges `dp[S1][v] + dp[S2][u]` for adjacent `u` and `v` without adding the edge.

<details class="answer">
<summary>Are they connected</summary>

The two trees are only connected if they share a vertex or the edge is added. Merge at the same vertex and let growth handle edges.

</details>

**4. What changes if** the terminals need only be connected to any one of several power stations?

<details class="answer">
<summary>Add one vertex</summary>

Add a new source joined to every station with price zero, and make it a terminal. If several stations may each serve a part, this is exactly right, since they are linked for free.

</details>

**5. Compute by hand.** A star with centre 0 and four leaves, each edge of price 1. All four leaves are terminals.

<details class="answer">
<summary>Count edges</summary>

4. Every leaf edge is needed and the centre is a Steiner vertex.

</details>

**6. Explain it back.** Why is the second move a shortest path problem?

<details class="answer">
<summary>Look at the recurrence</summary>

For a fixed set, the value at `u` is the minimum of its merge value and of a neighbour's value plus the edge. That is the definition of shortest distance from a virtual source with an edge to every vertex, weighted by its merge value.

</details>

**7. Cost.** `n = 200`, `m = 2,000`, `k = 12`.

<details class="answer">
<summary>Compute 3^12</summary>

`3^12` is about 531,000, times 200 gives about 10^8 simple operations, and 4,096 Dijkstra runs of about 2,000 edges each. Fine.

</details>

### Recognising the problem

Statements rarely say "Steiner". They say: connect these few buildings; choose the fewest cells so that the marked ones touch; lay the shortest cable linking the servers, possibly through other rooms. The signature is a **small set that must be connected** inside a **larger structure whose other parts are optional**. A limit such as "at most 8 special cells" on an otherwise large grid is the strongest hint.

Check what the problem does *not* say. If the special vertices must be visited in one walk, it is a travelling salesman variant with a bitmask, not a tree. If every vertex must be connected, it is a spanning tree. If there are exactly two special vertices, it is a shortest path.

### Testing your solution

Write the brute force first: for each subset of vertices containing the terminals, run Kruskal on the edges inside the subset and keep the subsets that come out connected. It is fifteen lines and exact for up to about fifteen vertices. Generate graphs with repeated weights, zero weights, self-loops, parallel edges and sometimes no spanning structure at all, so that the impossible case is exercised.

### Change one thing

The pipe price depends on how many farms it serves: a segment used by `j` farms must be thicker and costs `w · f(j)`. Predict what breaks. The state already records which terminals lie below, so growing from `v` to `u` with set `S` can charge `w · f(|S|)` when the tree is rooted and the final answer is read at a fixed root. Each set now needs its own Dijkstra with its own edge weights, which the program already does.

### Variants and extensions

- **Directed Steiner tree** from a root, same table with reversed growth.
- **Group Steiner tree**, where one terminal from each group suffices: start `dp[{i}][v] = 0` for every `v` in group `i`.
- **Prize collecting**, where missing a terminal costs a penalty: add the penalties of the absent terminals to each row minimum.
- **Fast subset convolution** reduces `3^k` to about `2^k k^2` when weights are small integers.
- **Planar graphs** and terminals on the outer face allow sets to be restricted to contiguous arcs, giving polynomial time.

### What to practise next

- Solve the three tasks in the practice pack, one for each program above.
- Rewrite the grid version from memory, including the subtraction at merges.
- Add tree recovery and verify it by recomputing the cost of the printed edges.

### Quick recap

- State: set of terminals and one vertex the tree touches.
- Two moves: merge two sets at a vertex, or grow along an edge.
- Growth is multi-source Dijkstra.
- Time `O(3^k n + 2^k m log n)`, so `k` must be small.
- Spanning trees of terminals only approximate.
