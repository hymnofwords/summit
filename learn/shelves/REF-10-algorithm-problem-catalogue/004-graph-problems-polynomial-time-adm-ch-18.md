---
id: REF-10.004
title: "Graph problems with fast solutions: twelve questions to recognise"
level: L5
book: ADM
pages: [550, 592]
---

All of these are solvable quickly. The art lies in recognising them behind a story.

> [!picture] A city map with many overlays
> The streets stay the same; the question changes.
>
> | Overlay | Problem |
> |---|---|
> | Which places can I reach? | Components, reachability |
> | What is the shortest way? | Shortest paths |
> | Which network costs least? | Spanning tree |
> | How much traffic fits through? | Flow |

**Connected components.** Undirected: DFS, BFS or union–find. Directed: strong components. *See* [[GR-02.02]], [[GR-07.01]].

**Topological sorting.** An order that respects all "before" rules. *See* [[GR-06.01]].

**Minimum spanning tree.** Kruskal for lists of edges, Prim for dense graphs. *See* [[GR-05.01]], [[GR-05.02]].

**Shortest path.** The decision depends on the weights: none (BFS), 0 or 1 (deque), not negative (Dijkstra), negative (Bellman–Ford), all pairs (Floyd–Warshall). *See* [[GR-04.06]].

**Transitive closure and reduction.** Closure: which vertices reach which? Bit rows in `O(n·m/64)`. Reduction: the fewest edges with the same reachability. In a graph without cycles an edge `u → v` is superfluous exactly when a longer way from `u` to `v` exists. *See* [[DS-16.03]].

**Matching.** Pairs without overlap. Bipartite: Hopcroft–Karp. General graphs: Edmonds' blossom method. *See* [[GR-10.04]], [[RARE-01]].

**Euler tour and Chinese postman.** Use each street once, or all streets with the least repetition. *See* [[GR-09.02]], [[GR-09.06]].

**Connectivity.** How many edges or vertices must fail before the graph falls apart? One: bridges and cut vertices. More: minimum cuts. *See* [[GR-08.03]], [[GR-10.03]].

**Network flow.** *See* [[GR-10.07]], and with costs [[GR-13.01]].

**Drawing graphs nicely.** There is no single best picture. Useful rules: few crossings, edges of similar length, much symmetry. A popular method lets vertices push each other away while edges pull like springs, and repeats small steps until little moves.

**Drawing trees.** Put depth on the `y` axis. The `x` position of a leaf is its number in DFS order, and a parent stands in the middle above its children. No edges cross, and one DFS is enough. For debugging, printing with indentation by depth is even faster to write.

**Planarity.** Can the graph be drawn without crossings? For `n ≥ 3` a planar graph has at most `3n − 6` edges. A quick "no" is often enough: `K₅` has 10 edges, but `3·5 − 6 = 9`. *See* [[GR-01.01]].

### Example: which overlay?

"A lorry of width `w` wants from A to B. Each road has a greatest width. What is the widest lorry that gets through?" No sum of lengths occurs, but a **smallest value along the way**. That is not a shortest path but a widest path: the path in a maximum spanning tree ([[GR-05.06]]). Three roads: A–B width 2, A–C width 5, C–B width 4. The direct road allows 2, the detour `min(5, 4) = 4`.

> [!watch] Seeing a map and typing Dijkstra
> Ask first what is combined along a path: a sum, a maximum, a product, a count? And what changes on the way: fuel, time, keys? The state may be larger than the place ([[GR-12.01]]).
