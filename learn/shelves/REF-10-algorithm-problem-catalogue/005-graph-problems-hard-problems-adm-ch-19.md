---
id: REF-10.005
title: "Graph problems without a fast solution: what to do anyway"
level: L6
book: ADM
pages: [593, 628]
---

For the eleven problems here no algorithm is known that is fast on every graph. Most are NP-hard ([[CPX-03.01]]). When one turns up in a contest, the statement must contain a way out. Look for it.

> [!picture] A locked door
> You will not break this lock, but there may be a window.
>
> | House | Hard problem |
> |---|---|
> | Small house: try all keys | `n ≤ 20`: bitmask or backtracking |
> | A window stands open | Special graph: tree, bipartite, interval |
> | You need only something from the hall | Approximate answer is accepted |
> | You pick the wrong house | It was a different, easy problem |

**Clique.** A largest set in which all are joined. `n ≤ 40`: Bron–Kerbosch or meet in the middle. *See* [[SRC-09.01]], [[CPX-03.02]].

**Independent set.** A largest set in which none are joined. It is a clique in the reversed graph. Easy on trees and in bipartite graphs. *See* [[TR-02.03]], [[GR-13.05]].

**Vertex cover.** Fewest vertices that touch every edge. It is the rest left by an independent set. *A result within twice the best:* take an edge, add **both** ends, delete everything they touch, repeat. The best cover needs at least one end of each edge taken.

**Travelling salesman.** Shortest round trip. Exact for `n ≤ 20` in `O(2ⁿ·n²)` ([[DP-04.02]]).

**Hamiltonian cycle.** Visits each vertex once. Do not mix it up with the Euler tour, which visits each edge once and is easy. *See* [[DP-04.05]], [[GR-09.04]].

**Graph partition.** Cut into two parts of equal size with few edges between them. Without "equal size" it is a minimum cut and easy.

**Vertex colouring.** Neighbours get different colours. Two colours: BFS. Three: hard. Greedy never needs more than (largest degree + 1). *See* [[GR-02.06]], [[RARE-01]].

**Edge colouring.** Edges with a common end get different colours. By Vizing's theorem you need `Δ` or `Δ + 1` colours, with `Δ` the largest degree. Bipartite graphs always manage with `Δ`.

**Graph isomorphism.** Are two graphs equal up to the names? For trees it is easy with hashing. In general neither a fast method nor a proof of hardness is known. Compare quick signs first: degrees, triangles, distances. *See* [[TR-09.04]].

**Steiner tree.** Join `k` given vertices as cheaply as possible; others may help. For `k ≤ 10` or so: `O(3ᵏ·n + 2ᵏ·m log n)` with a table over subsets. *See* [[DP-04.06]].

**Feedback sets.** Remove as little as possible so that no cycle is left. In an undirected graph removing **edges** is easy: keep a spanning forest, so `m − n + c` edges must go, with `c` components. Removing **vertices** is hard, and so are directed edges. For the directed case a rule of thumb: choose an order of the vertices and delete all edges that point backwards; either these or the forward ones are at most half.

### Christofides' round trip, step by step

If distances obey the triangle inequality, a trip at most 1.5 times the best can be built:

1. Minimum spanning tree. It costs less than the best trip, since a trip without one edge is a spanning tree.
2. Pair up the vertices of odd degree as cheaply as possible. That costs at most half of the best trip.
3. Tree and pairs together have even degrees, so an Euler tour exists.
4. Walk along it and skip what you have already seen.

Example: corners of a `4 × 3` rectangle. The tree takes 3, 3 and 4: together 10. It is a path whose two ends have odd degree. They are neighbours on the other long side, distance 4. The trip has length 14, the outline of the rectangle, and that is the best.

> [!watch] Handing in a rule of thumb where an exact answer is asked
> "Always go to the nearest city" passes the samples. Then a test comes in which the last way back crosses the whole map. In a contest a hard problem means: find the restriction in the statement.
