---
id: GR-05.02
title: "Prim with a priority queue"
level: L4
hard: false
prereqs: [GR-05.01]
cues: ["Prim with a priority queue", "Prim's algorithm", "grow a tree from one town", "priority queue of candidate roads", "lazy deletion heap", "stale heap entries", "dense graph minimum spanning tree", "O(n^2) Prim", "complete graph on points", "Manhattan distance network", "order in which towns join", "Prim versus Kruskal", "Prim versus Dijkstra", "cheapest edge leaving the tree", "fence of the growing tree", "adjacency matrix MST", "start town"]
---

> [!story] The lighthouse keeper's cables
> A lighthouse keeper has to bring power to every house on an island, starting from the generator shed. She does not sort a global price list. She stands at the shed, looks at the cables that start from where power already is, and lays the cheapest one that reaches a house without power. Then she looks again, because the new house offers new cables. She repeats this until every house is lit. At any moment the powered houses form one connected blob, and her only question is: "what is the cheapest cable that leaves the blob?"

Kruskal ([[GR-05.01]]) keeps many small groups and merges them. **Prim's algorithm** keeps one group and grows it. Both reach a minimum spanning tree. Prim looks like Dijkstra ([[GR-04.01]]), with one change in the number that decides the order.

### The picture: a blob with a fence

> [!picture] The growing blob
> The powered houses form a blob. Every cable with one end inside the blob and one end outside is a **fence road**. The next cable to lay is the cheapest fence road.
>
> | In the island | In the program |
> |---|---|
> | the powered houses | the set `inside` of towns already in the tree |
> | a cable between a powered and an unpowered house | a fence road: one end inside, one outside |
> | the keeper looks at all fence cables | a priority queue (heap) of candidate roads |
> | the cheapest fence cable | the smallest entry of the heap |
> | the new house gets power | the town is marked inside and pushes its own roads |
> | a cable to a house that is already lit | a stale heap entry, skipped when it is popped |

![The six towns of the running example. Towns one, two and three form the growing tree. A dashed fence separates them from towns four, five and six. Three roads cross the fence, with costs seven, five and six. The cheapest, from three to four, is taken next.](img/prim.svg)

{{trace: GR-05/prim.trace.md}}

### The idea in plain words

**One group, always growing.** Start in any town. Look at all roads that leave the group. Take the cheapest. The new town joins the group, and its roads join the pool of candidates. Repeat until every town is in.

**The heap holds candidates.** A candidate is a pair (cost of the road, town on the far side). The smallest candidate is on top. When a town joins, push one candidate for each of its roads that lead outside.

**Stale entries.** A town can be reached by several roads before it joins. Each road leaves its own entry in the heap. When the town joins through the cheapest one, the other entries are useless. They are not removed (a heap cannot delete from the middle). They are skipped later, when they reach the top and the town is already inside. This is called **lazy deletion**, the same trick as in Dijkstra ([[GR-04.01]]).

**Difference from Dijkstra.** Dijkstra orders towns by the distance from the start: `dist[v] + w`. Prim orders them by the cost of one road: `w`. That single change, from "path cost" to "link cost", turns a shortest-path tree into a spanning tree of least total cost. The two trees are usually different.

**Dense graphs.** If almost every pair of towns has a road (`m` close to `n²`), a heap is more work than it is worth. Keep an array `reach[v]` with the cheapest known road from the group to `v`, and scan it each time: `n` rounds, each costing `O(n)`. This version has no heap and no edge list, and it works on a graph that is never written down, such as points on a plane.

**Disconnected graphs.** Prim stops when the heap is empty. If fewer than `n` towns joined, the start town's component was spanned and the others were never reached.

### A tiny example by hand

The same four towns as in [[GR-05.01]]: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5. Start at town 1.

1. Inside `{1}`. Fence roads: `1-2` (4), `1-3` (5), `1-4` (2). Cheapest: `1-4`. Take it. Total 2.
2. Inside `{1,4}`. New fence road from town 4: `3-4` (3). Fence: `1-2` (4), `1-3` (5), `3-4` (3). Cheapest: `3-4`. Take it. Total 5.
3. Inside `{1,3,4}`. New fence road from town 3: `2-3` (1). Fence: `1-2` (4), `2-3` (1). The old road `1-3` is not a fence road any more. Cheapest: `2-3`. Take it. Total 6.
4. Everyone is inside. The tree is `1-4`, `3-4`, `2-3`, total 6, as with Kruskal.

The tree is the same here. In general the two algorithms can pick different trees when costs tie, but the total is always the same.

### The precise version

**Heap version.**
1. Push `(0, start)`.
2. Pop the smallest `(cost, v)`. If `v` is inside, skip it. Otherwise mark `v` inside and add `cost` to the total.
3. For every road `(v, u, w)` with `u` outside, push `(w, u)`.
4. Repeat until the heap is empty. If fewer than `n` towns are inside, the graph is not connected.

{{code: GR-05/snippets.cpp region=prim-heap}}

**Dense version.** Keep `reach[v]`, initially infinite except `reach[start] = 0`. Do `n` rounds: pick the outside town with the smallest `reach`, mark it inside, add its `reach` to the total, and update `reach[u]` for every outside `u` by the cost of the road from the new town. E1 below is exactly this loop.

How much work does the heap version do? The next run counts the pushes and the outdated pops on random graphs, and compares `pushes * log2(pushes)` (the rough heap work) with the `n * n` steps of the dense version:

{{code: GR-05/prim.run.md}}

Rules to remember:

1. **Mark a town inside when it is popped, not when it is pushed.** The first entry pushed for a town is not always the cheapest.
2. **Skip stale entries at the top.** Check `inside[v]` right after the pop.
3. **Push only roads that lead outside.** It keeps the heap small: each road is pushed at most once.
4. **The key is the road cost.** If you add the distance of the current town (as in Dijkstra), you compute something else.
5. **Choose by density.** Heap for sparse graphs (`m` of order `n`), array for complete graphs.
6. **Check how many towns joined.** Prim on a disconnected graph quietly spans only one component.

### Why it works

**In one breath.** At every step the tree and the rest of the towns form a **cut**, and no picked road crosses it. The cheapest road across this cut belongs to some cheapest network that contains everything picked so far.

**The argument.** Let `S` be the set of towns inside, and let `T` be a cheapest spanning tree that contains all picked roads. The next pick is the cheapest road `e = (a, b)` with `a` in `S` and `b` outside. If `e` is in `T`, nothing to prove. If not, add `e` to `T`. This closes a cycle through `e`. The cycle goes from `a` in `S` to `b` outside, so it has to cross the boundary of `S` a second time at a road `f`. Road `f` is in `T` and is a fence road, so it costs at least as much as `e` (the cheapest fence road). Now `T - f + e` is again a spanning tree. It contains all picked roads, because `f` crosses the boundary and no picked road does. It costs no more than `T`. So there is always a cheapest tree that includes every pick.

This is the same exchange as in Kruskal's proof. The cut rule in [[GR-05.04]] states it once for both.

**Check on the tiny example.** In step 2 the fence was `{1-2 (4), 1-3 (5), 3-4 (3)}` and Prim took cost 3. The other two roads cost more, so any tree that contains `1-4` and does not use `3-4` can swap one of them for it and not get cheaper.

### What it costs

**Heap version.** Each road is pushed at most once and popped once, so there are at most `m` pushes. Each push or pop costs `O(log m)`. Total `O(m log m)`, the same as Kruskal. Memory: the adjacency lists and the heap.

**Dense version.** `n` rounds of two `O(n)` scans: `O(n²)` time and `O(n)` extra memory. For `n = 2000` that is 4 million steps, far below a second. For `n = 10^5` points it is 10^10 steps: too slow, and a different technique is needed (for points in the plane, a small set of candidate roads can be built first, which is a geometry topic for later).

The run above shows the crossover. At `n = 1000` and `m = 100,000` the heap work and the dense work are of the same size. At `n = 3000` and `m = 1.5 * 10^6` the heap work is about three times larger than `n²`, so the dense version wins. At `m` of order `n`, the heap version is forty to a hundred times cheaper.

### Example problem E1: pylons on a plane

> **Problem.** `n` pylons stand at integer points `(x_i, y_i)`. A cable between two pylons costs `|x_i - x_j| + |y_i - y_j|`. Print the least total cost of cables that connects all pylons.
>
> Limits: `1 ≤ n ≤ 2000`, `0 ≤ x_i, y_i ≤ 10^6`.
>
> Example: pylons `(0,0)`, `(2,1)`, `(5,0)`, `(3,4)` give `11`. Cable prices are 3 for (0,0)-(2,1), 4 for (2,1)-(5,0), 4 for (2,1)-(3,4), and the cheapest tree uses those three.

**Plan.**
1. **Do not build the** `n(n-1)/2` **roads.** With `n = 2000` that is two million roads, which is fine to store, but the dense Prim needs none of them.
2. **Keep** `reach[v]`, the cheapest cable from the network to pylon `v`, starting at infinity.
3. **Each round** take the outside pylon with the smallest `reach`, add it, and relax `reach` for the others using the Manhattan distance from the new pylon.
4. **Add up** the `reach` values as pylons join.

{{code: GR-05/pylons.teach.cpp region=solve}}

The program was compared with a brute force that writes out the list of all pairs and runs Kruskal. The random inputs have 1 to 8 pylons on a grid of side up to 12 (so repeated points and ties are common). The hand-made inputs include a single pylon, two pylons at distance 7, two pylons on the same point, three pylons on one point, three pylons on a line, the four corners of a unit square, the four corners of a larger square, and five pylons with coordinates up to `10^6`, including the centre of the square.

**Cost.** `O(n²)` time, `O(n)` memory. The answer needs `long long`: `2000 * 2 * 10^6` is about `4 * 10^9`.

**Contest version.**

{{code: GR-05/pylons.contest.cpp region=snippet}}

### Example problem E2: the order of joining

> **Problem.** A network of `n` towns and `m` two-way roads `a b w` is given. Prim's algorithm starts in town 1. When several candidate roads have the same cost, the one that leads to the smaller town number is taken first. Print the towns in the order in which they join the tree. Towns that cannot be reached from town 1 are not printed.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: `n = 5` with roads `1-2` (4), `1-3` (2), `3-4` (2), `2-4` (1), `4-5` (3), `2-5` (3) prints `1 3 4 2 5`. From town 1 the cheapest road is `1-3` (2). Then the candidates are `1-2` (4) and `3-4` (2), so town 4 joins. Town 4 offers `2-4` (1), the cheapest of all, so town 2 joins. Finally `4-5` and `2-5` tie at cost 3, and town 5 joins.

**Plan.**
1. **Heap of pairs** `(cost, town)`. The pair order already breaks ties by the town number.
2. **Pop; skip stale entries.** Record each town when it joins.
3. **Print the list.** Its length is the size of the component of town 1.

{{code: GR-05/order.teach.cpp region=solve}}

The program was compared with a brute force that, at every step, scans all roads for the cheapest one with one end inside and one outside (smaller far town on ties). The random inputs have 1 to 7 towns, 0 to 11 roads and costs between 1 and a random bound of 1 to 4, so that ties are frequent. The hand-made inputs include a single town with no road, a single town with a road to itself, two towns with no road (only `1` is printed), two towns with one road, a triangle with equal costs (the tie rule decides), a star where town 1 has three roads of the same cost and the two nearest leaves are also joined by a cheaper road, a graph with a second component that is never reached, and a graph where a cheap detour beats a dear direct road.

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/order.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the growing blob stops helping
> The blob explains the greedy step. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the keeper starts at the shed | the total does not depend on the start; the order of joining and the chosen roads can |
> | all houses can be reached | on a disconnected graph Prim spans one component only |
> | the next cable is the cheapest fence road | the cost of the path back to the start does not matter. That is the difference from Dijkstra |
> | one growing blob | Kruskal keeps many groups; both give the same total |
> | the fence is a list | the heap is not sorted; only its top is reliable |
> | each cable is laid once | a road may be pushed once but a town may have several stale entries |

### Mistakes and misconceptions

> [!watch] Pushing `dist + w`
> Adding the cost of the way back to the start turns Prim into Dijkstra. The tree it builds is a shortest-path tree, which is usually dearer than the MST.

> [!watch] Marking inside at push time
> If you mark a town as inside when you push its first entry, a cheaper road found later is ignored, and the tree is too expensive.

> [!watch] Forgetting the test for old entries
> Town 3 lies in the heap twice, with 5 and with 1. It is taken in for 1. Later the entry with 5 comes out. Without `if (inside[v]) continue;` its cost is added again: 11 instead of 6.

> [!watch] A matrix for a sparse graph
> An `n x n` matrix for `n = 2 * 10^5` needs 160 gigabytes. Use adjacency lists with the heap.

> [!watch] An `int` for sums
> A dense graph with `n = 2000` and costs near `2 * 10^6` has a total near `4 * 10^9`, which overflows `int`.

> [!watch] Assuming the graph is connected
> Prim from town 1 reaches only town 1's component. Compare the number of joined towns with `n`.

> [!watch] Adding the cost when a road enters the heap
> From town 1 the roads with costs 4, 5 and 2 go into the heap. If you add their costs at this moment, the total is already 11, although the finished network costs 6. A road in the heap is only an offer. Add its cost when you take it out **and** its town is still outside.

### Check yourself

**1. The key.** What is the difference between the heap key in Prim and in Dijkstra?

<details class="answer">
<summary>Show answer</summary>

Prim uses the cost of the single road `w`. Dijkstra uses the length of the whole route, `dist[v] + w`.

</details>

**2. Stale entries.** A town `v` has entries `5:v` and `3:v` in the heap. Which one is used, and what happens to the other?

<details class="answer">
<summary>Show answer</summary>

`3:v` comes out first and brings `v` into the tree. When `5:v` reaches the top later, `v` is already inside, so it is skipped.

</details>

**3. Dense or sparse.** `n = 3000` and `m = 4 * 10^6` roads. Which version of Prim?

<details class="answer">
<summary>Show answer</summary>

The dense, array version: `n² = 9 * 10^6` steps. The heap version would do about `4 * 10^6 * 22` steps.

</details>

**4. The start.** Does the total change if Prim starts at another town?

<details class="answer">
<summary>Show answer</summary>

No. Every start gives a minimum spanning tree, and all have the same total. The order of joining and the exact roads can differ.

</details>

**5. Counting the heap.** A connected graph has `n` towns and `m` roads. What is the largest number of pushes?

<details class="answer">
<summary>Show answer</summary>

At most `m`, plus the first push of the start. A road is pushed only when its inside end joins, and only if the other end is outside; that happens for at most one end of each road.

</details>

**6. Equal costs.** Three roads leave the tree with cost 4, to towns 9, 3 and 6. In what order do they join in E2?

<details class="answer">
<summary>Show answer</summary>

Town 3, then town 6, then town 9, as long as no cheaper road appears in between. The pair `(cost, town)` breaks the tie by the smaller town number.

</details>

### Variants and extensions

- **Prim on a grid or an implicit graph.** Generate the neighbours of a town on the fly; no edge list is needed.
- **Maximum tree.** Use a max-heap (or negate the costs) ([[GR-05.06]]).
- **Order and parents.** Store the road that brought each town in; the parent array is the tree.
- **Dense Prim with extra work per round.** Because each round scans all towns, you can add a rule such as "do not use roads above a limit".
- **Fewer candidates.** For points in the plane, a geometric construction can give only `O(n)` candidate roads, and then Kruskal works.
- **Prim as a building block.** Each prefix of the join order is a connected piece of cheapest-network edges.

### What to practise next

- Implement both versions (heap and dense) and check them against each other on random graphs.
- Print the join order and parent of each town for the running example.
- Continue with [[GR-05.03]]: a way to grow every group at once.

### Quick recap

- Prim grows one tree from a start town, always taking the cheapest road that leaves it.
- A lazy heap of `(cost, town)` pairs holds the candidates; stale entries are skipped when popped.
- The key is the road cost, not the distance from the start.
- Heap version: `O(m log m)`. Dense array version: `O(n²)`, no edge list needed.
- It is correct because the cheapest road across a cut is safe; the proof is the same exchange as for Kruskal.
- The total can exceed 32 bits; Prim on a disconnected graph spans only the start's component.
