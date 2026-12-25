---
id: GR-09.01
title: "When an Euler circuit or path exists (undirected and directed)"
level: L5
hard: false
prereqs: [GR-03]
cues: ["when an Euler circuit or path exists (undirected and directed)"]
---

> [!story]
> A technician must inspect every road in a network exactly once. They may pass through a junction several times, but no road may be repeated. Before trying to construct a route, we need know whether such a route is possible. The answer depends on local degree counts together with connectivity, and the conditions differ for undirected roads and one-way roads.

### The picture

> [!picture]
> Imagine entering and leaving a junction through different unused doors. At every intermediate junction, each arrival must be paired with a departure. A closed inspection route pairs all doors, including those at the starting junction. An open route has one unpaired departure at its start and one unpaired arrival at its end.
>
> | In the situation | In the method |
> |---|---|
> | Door incident to a junction | Edge incidence |
> | Arrival paired with departure | Even undirected degree or equal directed in/out degrees |
> | Unpaired departure | Open trail start |
> | Unpaired arrival | Open trail end |

![The internal vertices of an Euler trail pair arrivals and departures; only open endpoints have an imbalance.](img/01.svg)

### The idea in plain words

An Eulerian trail uses every edge of a graph exactly once. It may visit the same vertex many times. An Eulerian circuit is such a trail whose first and last vertices are equal. The name Eulerian path is common in contest statements, even though the graph-theoretic term trail is more precise.

Consider an undirected graph. Each time a route visits an internal vertex, it enters on one edge and leaves on another. These used incidences form pairs. Therefore internal vertices have even degrees. An open trail may have one unpaired departure at its first vertex and one unpaired arrival at its last vertex, so those two vertices have odd degrees.

In a directed graph the orientation matters. Every arrival must use an incoming edge and every departure must use an outgoing edge. A circuit must use equally many incoming and outgoing edges at every vertex. An open trail may have one more outgoing edge than incoming at the start, and one more incoming edge than outgoing at the end.

In either graph type all edges must be reachable from the same connected region. Isolated vertices with no incident edges do not need to be visited. The trail covers edges, so isolated vertices are irrelevant unless a statement separately requires visiting all vertices.

### A tiny example by hand

Take an undirected triangle on vertices 0,1,2 and attach an edge from 2 to 3. Its edges are 0-1,1-2,2-0 and 2-3.

| Vertex | Degree |
|---:|---:|
| 0 | 2 |
| 1 | 2 |
| 2 | 3 |
| 3 | 1 |

There are exactly two odd-degree vertices, 2 and 3. All edges belong to one connected component. The graph has an Euler trail starting at either odd vertex and ending at the other. For instance, 3-2-0-1-2 uses all four edges exactly once. It cannot have an Euler circuit because its odd degrees cannot be paired in a closed route.

Now add a second parallel edge between 2 and 3. Degrees become 2,2,4,2, all even. An Euler circuit is possible: 2-0-1-2-3-2, using the two different copies of edge 2-3.

For a directed example, use arcs 0->1,1->2,2->0 and 2->3.

| Vertex | Indegree | Outdegree | Out minus in |
|---:|---:|---:|---:|
| 0 | 1 | 1 | 0 |
| 1 | 1 | 1 | 0 |
| 2 | 1 | 2 | 1 |
| 3 | 1 | 0 | -1 |

All non-isolated vertices belong to one connected component when directions are ignored. The directed Euler trail must start at 2 and end at 3. One valid route is 2->0->1->2->3.

> [!pause] What happens if there are two separate triangles in an undirected graph? Every degree is even.

There is no single Euler circuit using all six edges because no route connects the separate components. Degree parity alone is insufficient.

### The precise version

For an undirected graph with at least one edge, an Euler circuit exists exactly when all vertices with nonzero degree lie in a single connected component and every vertex has even degree.

An open Euler trail exists exactly when the same connectivity condition holds and precisely two vertices have odd degree. Its endpoints must be those two vertices. If all degrees are even, an Euler trail exists as a circuit.

For a directed graph, compute indegree and outdegree for each vertex. Ignore orientations to form an underlying undirected graph and check that all non-isolated vertices lie in one connected component.

A directed Euler circuit exists exactly when that weak-connectivity condition holds and indegree equals outdegree at every vertex.

An open directed Euler trail exists exactly when one vertex has outdegree minus indegree equal to one, one vertex has that difference equal to minus one, and every other vertex has difference zero. The first exceptional vertex is the start and the second is the finish.

For a graph of n>=1 vertices with no edges, this topic adopts a zero-edge circuit consisting of vertex zero alone. A statement may specify a different convention or a required start, so follow its output rule when applying the algorithm.

The code selects any permitted undirected start. If two odd vertices exist, it chooses one of them. For directed open trails, only the out-minus-in equal to one vertex is valid. If a circuit has at least one edge, choose a vertex incident to an edge.

### Why these conditions are necessary

Every used undirected edge contributes one arrival or departure incidence at each endpoint of a traversal. A loop contributes two incidences at its vertex, one arriving and one departing.

For an Euler circuit every vertex's arrivals and departures pair, so every degree is even. For an open trail, exactly one extra departure occurs at the first endpoint and one extra arrival occurs at the last endpoint. All other incidences still pair. Therefore the endpoint degrees are odd and all other degrees even.

For a directed circuit, each vertex has as many used incoming edges as used outgoing edges. Because all edges are used, the original indegree equals outdegree at every vertex. For an open trail, the start has one extra used outgoing edge and the finish has one extra used incoming edge. Other vertices remain balanced.

Connectivity is necessary in both cases because a trail moves between vertices along edges. The vertices it visits, and therefore all incident edges it covers, lie in one connected component of the underlying undirected graph.

### Why the conditions are sufficient

For a connected undirected graph of even degrees, begin at any non-isolated vertex and follow unused edges until you cannot continue. You cannot get stuck at a different vertex: arriving there would have used one more incidence than departing, leaving at least one unused incidence because the degree was even. Thus the trail ends back at its starting vertex.

If unused edges remain, connectivity ensures some vertex of the current circuit is incident to an unused edge. Removing the used circuit edges leaves all residual degrees even, because a closed trail uses incidences in pairs. Starting from such a vertex, construct another closed trail using only unused edges and splice it into the first circuit. Repeating eventually uses every edge.

For two odd vertices, add one artificial edge between them. All degrees become even, and connectivity persists. Build a circuit in the augmented graph, rotate it so that the artificial edge comes first, then remove that edge. The result is an open Euler trail of the original graph.

For directed balanced graphs, an analogous unused-edge walk cannot stop away from its start. At a different stopping vertex, arrivals exceed departures by one; equal original indegree and outdegree ensure at least one outgoing edge remains. Remove the closed directed trail, leaving residual indegrees and outdegrees equal. Weak connectivity again ensures there is some vertex of the existing circuit with unused incident edges if any remain. At such a vertex, an unused incoming incidence implies an unused outgoing one by residual balance. Start another directed closed trail and splice it in.

For the directed open case, add one artificial arc from the required finish to the required start. Degrees balance and weak connectivity remains. Construct and rotate a circuit to remove the inserted arc, leaving the desired start-to-finish trail.

This also explains why strong connectivity is unnecessary as an explicit check for the general directed trail criteria. A weakly connected balanced directed graph has an Euler circuit, which in turn shows all its non-isolated vertices are mutually reachable. A directed open-trail graph need not be strongly connected before adding the balancing arc.

### What it costs

Degree counting processes every edge once. Building the underlying undirected adjacency structure uses two adjacency entries per original edge, including loops. A graph traversal from the chosen start visits all vertices connected to it. Comparing the visited flags for non-isolated vertices takes O(n) time.

Together the existence check costs O(n+m) time and O(n+m) memory. The actual construction in the next lesson also runs in O(n+m).

Use integer degrees wide enough for the maximum number of stored incidences. For n,m<=200,000, int is sufficient even when every edge is a loop at the same vertex, because the undirected degree at that vertex is 2m.

Parallel edges are separate road occurrences. Both contribute to degree counts and both must eventually be traversed exactly once. A loop contributes two to undirected degree, or one each to directed indegree and outdegree.

### C++20 code

{{code: GR-09/routes.hpp region=existence}}

The routine accepts original edge endpoint pairs and a Boolean flag indicating direction. It increments out[u] and in[v] for every input pair. For undirected degree checking, their sum gives the number of incidences at the vertex. This also counts a loop twice.

The weak adjacency list includes both directions of every original edge regardless of the directed flag. This structure is used only for connectivity, preserving the directed graph's orientation for trail construction.

The code checks the allowable degree conditions, chooses a candidate start and traverses the weak graph. All nonzero-degree vertices must be seen. Returning a present optional with a start vertex means a trail exists; an empty optional means the conditions fail.

{{code: GR-09/routes.hpp region=hierholzer}}

The construction routine calls this existence helper first. Therefore it begins with a valid start and can use the linear Hierholzer procedure. Its final vertex and edge sequences are explained in detail in the next lesson.

### Example problem E1

A train company has n stations and m one-way services. It wants to operate every service exactly once in a continuous journey. The journey can begin and finish at different stations.

Read each service as a directed edge. Use euler_start with directed=true. If it returns no vertex, the required route does not exist. Otherwise it identifies an allowable starting station. For the four-arc example, the start is forced to station 2 and the finish is station 3.

Now consider a graph containing 0->1 and 2->3. There are two starts with out-minus-in equal to one and two finishes with minus one, so the degree condition fails. Even if we join both pairs into separately balanced circuits, the connectivity check still rejects them because the edges lie in disconnected regions.

For a problem requiring a round trip starting specifically at station zero, adjust the conditions. Require balanced degrees for a circuit. When m>0, station zero must have an incident edge and be connected to every other edge. An arbitrary valid start from euler_start may not equal zero, but with balanced degrees you can construct the circuit from any non-isolated vertex.

This distinction matters for contest tasks expecting a specified first and last label. The existence conditions depend on those endpoint requirements as well as the graph itself.



### Where the picture breaks

The door-pairing picture describes edge incidences. Two roads between the same pair of junctions are separate doors, and a loop supplies both an arrival and a departure. A route may revisit the junction, but cannot reuse an edge occurrence.

### Mistakes and misconceptions

> [!watch] Testing the degrees and nothing else
> Two separate triangles have only even degrees. Still no single walk can use all six edges, because you never get from one to the other. Your program would print "yes". Also check that all edges lie in one connected part. Vertices without edges do not matter.

> [!watch] Rejecting isolated vertices
> A graph has the triangle 1, 2, 3 and a single vertex 4. "Not connected", says the program. But the circuit 1, 2, 3, 1 uses every **edge**, and vertex 4 has none. Test only whether all vertices with a degree above 0 hang together.

> [!watch] Counting a loop only once
> A loop at vertex 2 leaves it and enters it again, so it adds 2 to the degree. If you add 1, an even vertex becomes odd, and a graph with a perfect round trip is rejected. For an edge `u-v`, raise both `deg[u]` and `deg[v]`, also when they are equal.

> [!watch] Checking directed total degrees instead of in/out balance
> A vertex has no incoming arc and two outgoing ones. Its total degree 2 is even, so it looks harmless. But a trail that leaves twice must have come back once, and no arc allows that. For directed graphs, compare out minus in: 0 everywhere, or `+1` once and `−1` once.

> [!watch] Starting at the wrong end in a directed graph
> For the arcs `0→1` and `1→2`, vertex 0 has one more arc out than in. It must be the start. If you begin at 2, there is no arc to leave by, and the trail is empty. Start: out minus in is 1. Finish: it is -1.

> [!watch] Requiring strong connectivity for every directed trail
> A directed path 0->1->2 is a valid Euler trail but not strongly connected.

> [!watch] Confusing edge coverage with vertex coverage
> Two triangles share vertex 1. The circuit 1, 2, 3, 1, 4, 5, 1 visits vertex 1 three times, and it is right. A program that forbids repeated vertices finds nothing. Count the **edges**: each must be used exactly once, vertices as often as you like.

### Check yourself

How many odd-degree vertices may an undirected Euler trail have?

<details class="answer">
<summary>Pair all internal incidences.</summary>

Zero for a circuit, two for an open trail. Only the start and the end may have one edge without a partner.

</details>

What degree difference does a directed start have?

<details class="answer">
<summary>One extra departure.</summary>

One more arc leaves it than enters: out minus in is 1.

</details>

What does the underlying weak graph check?

<details class="answer">
<summary>Ignore edge directions.</summary>

Whether all vertices with edges hang together when you ignore the directions. If not, no single walk can use all edges.

</details>

Does a loop invalidate an Euler circuit?

<details class="answer">
<summary>Count its incidences.</summary>

No. It adds two to the degree, or one incoming and one outgoing arc, so the balance stays as it was.

</details>

Where is the artificial arc inserted for a directed open trail?

<details class="answer">
<summary>Balance endpoints.</summary>

From the finish back to the start. That closes the trail to a circuit, and all vertices are balanced.

</details>

Why is connectivity needed after checking degrees?

<details class="answer">
<summary>A continuous trail cannot jump.</summary>

Good degrees in two separate parts still give two separate trails. One trail cannot jump between them.

</details>

### Change one thing

Remove edge 2-3 from the first undirected triangle-plus-tail example. The remaining triangle has even degrees and vertex 3 becomes isolated. An Euler circuit covering all remaining edges exists, such as 0-1-2-0.

### Variants and extensions

For a required start or endpoint, add that condition to the parity or balance test. Weighted edges do not affect existence of an Euler trail, but their weights matter when repeated edges are allowed and total traversal cost must be minimised.

{{trace: GR-09/01.trace.md}}

### Quick recap

Euler trails cover edges. Undirected graphs need zero or two odd-degree vertices; directed graphs need balanced degrees or exactly one +1 and one -1 endpoint. Both require every non-isolated vertex to be connected in the underlying undirected graph.
