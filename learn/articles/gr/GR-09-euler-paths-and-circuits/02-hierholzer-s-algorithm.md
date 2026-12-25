---
id: GR-09.02
title: "Hierholzer's algorithm"
level: L5
hard: false
prereqs: [GR-09.01]
cues: ["Hierholzer's algorithm"]
---

> [!story]
> A graph satisfies the degree and connectivity tests for an Euler circuit. You start walking along unused edges and eventually return to the starting vertex, but several roads are untouched. Stopping there would be wrong. Hierholzer's algorithm solves this by treating the current circuit as a route that can be expanded through additional closed trails at vertices where unfinished roads remain.

### The picture

> [!picture]
> Imagine sewing loops of ribbon through a ring. Begin with one closed ribbon loop. At a point on it where an unused loop can attach, splice that loop into the existing route. Repeat until all loops have been joined. A stack implements the same splicing process without physically reconstructing the ribbon after every insertion.
>
> | In the situation | In the method |
> |---|---|
> | Closed ribbon loop | Closed trail of unused edges |
> | Attachment point | Vertex with an unused incident edge |
> | Splice | Insert a new closed trail at that vertex |
> | Stack and reverse output | Implicit splicing in linear time |

![Two cycles sharing a vertex are spliced into one Euler circuit using stack unwinding.](img/02.svg)

### The idea in plain words

If an undirected graph has even degrees and all its edges are connected, following unused edges from a start cannot get stuck at another vertex before returning. The same property holds in directed balanced graphs.

A first closed trail might not use every edge. But the remaining graph still has balanced degrees, and at least one vertex on the current trail has an unused incident edge. Start another closed trail at such a vertex. Insert it into the first trail at that vertex. Repeat until all edges are covered.

This is Hierholzer's construction. A naive implementation that repeatedly searches the old trail for an expansion location and inserts a list into its middle can be expensive. The stack version performs the splicing implicitly.

Start a stack with the permitted start vertex. While the current top has an unused incident outgoing edge, mark that edge used and push its destination. When the top has no remaining eligible edge, pop it into a reverse answer list. Continue until the stack is empty. Reverse that completed list to obtain the trail.

### A tiny example by hand

Use six undirected edges with IDs as follows.

| ID | Endpoints |
|---:|---|
| 0 | 0-1 |
| 1 | 1-2 |
| 2 | 2-0 |
| 3 | 1-3 |
| 4 | 3-4 |
| 5 | 4-1 |

The graph has two triangles sharing vertex 1. All degrees are even. Start at 0 and process adjacency entries in the given order.

First follow edge 0 to vertex 1, edge 1 to 2, then edge 2 back to 0. Now vertex 0 has no unused incident edge. Pop it into the reverse answer. The stack still contains 0,1,2. Vertex 2 also has no unused edges, so pop it. The top is now vertex 1, which has two unused branch edges.

Follow edge 3 to 3, edge 4 to 4 and edge 5 back to 1. This has created the second closed triangle attached at 1. Finish popping the stack.

| Event | Stack vertices | Reverse answer |
|---|---|---|
| Start | 0 | empty |
| Follow 0,1,2 | 0,1,2,0 | empty |
| Pop exhausted vertices | 0,1 | 0,2 |
| Follow 3,4,5 | 0,1,3,4,1 | 0,2 |
| Finish popping | empty | 0,2,1,4,3,1,0 |

Reverse the output to get 0,1,3,4,1,2,0. Its edge IDs are 0,3,4,5,1,2. Each original edge appears once, and the walk returns to 0.

> [!pause] Why did we not put a vertex in the final forward answer as soon as we first entered it?

Vertex 1 later needed the second triangle inserted before leaving along edge 1. The stack records tentative visits; a vertex occurrence is final only when its available edges are exhausted. The final order is recovered by reversing the completion list.

### The precise version

Assign each original edge a unique integer ID from zero through m-1. An undirected edge has two adjacency entries, at its two endpoints, both sharing the same ID. A directed arc has one outgoing adjacency entry.

For every vertex u, keep next[u], the index of the next adjacency entry to inspect. Maintain used[id] for each edge. A stack frame holds the current vertex and the ID of the edge by which that occurrence was entered. The start frame has incoming ID -1.

While the stack is nonempty, examine its top u. Advance next[u] past adjacency entries whose IDs are already used.

If an unused entry remains, consume it: increment next[u], mark its ID used and push the destination with the consumed edge ID.

If none remains, pop the frame. Append its vertex and, unless the incoming ID is -1, append its incoming edge ID to reverse answer vectors.

After the stack empties, reverse both answer vectors. A correct trail contains m+1 vertex occurrences and m edge IDs. The edge at index i connects the vertex occurrence at i to the one at i+1, with orientation respected for a directed graph.

Our function first validates the existence conditions and chooses a permitted starting vertex. The final used-edge count is an additional safeguard. Merely obtaining m+1 vertices from a graph failing the degree conditions would not establish Euler feasibility.

### Why the stack construction is correct

Start with a graph satisfying the Euler conditions and a valid start. First consider a circuit. Following unused edges from the stack top is equivalent to extending a tentative trail. Because of balanced degree, the first maximal extension returns to the starting vertex. Once there are no unused edges at its end, we can finalise that occurrence.

As the stack unwinds, it reaches previous occurrences. If an occurrence still has unused edges, the remaining unused graph is balanced: the closed routes already explored have consumed equal arrivals and departures at every vertex (or pairs of incidences for undirected edges). A new maximal excursion starting there therefore returns to the same vertex. It represents another closed trail to splice into the route.

The explicit stack keeps the older occurrence beneath the new excursion. The new excursion's vertices are finalised before the older stack prefix. When the reverse completion list is reversed, the excursion appears at exactly the place where the older trail passes through its start vertex.

Repeat this reasoning for each excursion. Every encountered unused edge is marked as soon as it is taken, so it is never taken again. If edges remained unused after all stack frames were popped, connectivity would provide a first unused incident edge at some vertex already visited by the constructed trail. That vertex could not have been popped while such an eligible edge remained. This contradicts the pop rule. Hence all edges are used.

For an open trail, the first maximal extension from the required start ends at the required finish under the degree conditions. The residual graph is balanced because the open trail consumes exactly the two original endpoint imbalances. Subsequent excursions are closed and splice into this open route by the same argument.

There is also an equivalent way to reason about the open case using an artificial balancing edge and then deleting it from the circuit. The direct implementation avoids adding an explicit edge by starting at a permitted endpoint.

### Why record edge IDs

Suppose two undirected vertices have three parallel edges. Their adjacency entries have the same endpoint labels, but correspond to distinct edges. A check of visited endpoint pairs would consume all parallel edges after the first traversal, incorrectly treating them as duplicates.

Edge IDs distinguish these occurrences. In an undirected adjacency list, the two entries for one edge share one ID. Marking it used prevents taking its reverse entry later. A loop also has two entries at the same vertex, sharing its single original ID, so it is consumed once.

A proof or witness verifier can check both path vertices and edge IDs. For every step, check the edge ID is valid and not previously seen. Its endpoints must match consecutive trail vertices, in the correct direction when necessary. This avoids ambiguity about repeated vertices and parallel edges.

### What it costs

Building adjacency lists takes O(n+m) space and time. Each adjacency entry is inspected at most once through the monotonically increasing cursor next[u]. In an undirected graph, this gives at most 2m adjacency inspections, while a directed graph has m.

Each consumed edge pushes one new stack frame, and every frame is popped once. There are m+1 frames in total. Reversing the answer vectors takes O(m) time.

The complete algorithm, including the existence check, takes O(n+m) time and O(n+m) memory. The stack may contain O(m) frames on a long circuit, which is why using an explicit vector rather than recursive DFS can be important for large inputs.

An alternative is Fleury's algorithm, which chooses a non-bridge edge whenever a choice exists in the remaining graph. Recomputing bridges repeatedly can cost O(m(n+m)), typically quadratic for connected graphs. Hierholzer's method does not need to test bridges; it permits excursions and handles their splicing through the stack.

### C++20 code

{{code: GR-09/routes.hpp region=hierholzer}}

The function first obtains a valid start from euler_start. It constructs adjacency entries containing destination and edge ID. Undirected edges add both directions, while directed edges add only the original arc.

At every loop iteration, copy the top pair into local u and id. The cursor skips already used entries. When an unused edge is chosen, mark it before pushing a new frame. This ensures that another occurrence at the same vertex cannot consume it twice.

When popping, record the vertex and its incoming edge ID. The final reverse operation puts the start frame first. Its ID was -1 and was omitted, so the edge vector has exactly one fewer entry than the vertex vector.

{{code: GR-09/routes.hpp region=trail_verify}}

This separate verifier checks a returned trail against the actual input edge list. It validates counts, edge ID ranges, absence of repetitions and matching consecutive endpoints. For directed edges, the orientation must match exactly.

The verifier is useful during stress testing because Eulerian routes are often nonunique. A brute-force solver may produce a different valid route. Instead of comparing the entire vertex order, compare existence and verify the witness itself.

### Example problem E1

A mail service has a network of numbered one-way connections, including parallel services between the same stops. The route must use every service once. If possible, output the sequence of vertices and the service IDs used.

Build the edge vector in input order, then call euler_trail with directed=true. If the optional result is empty, print NO. Otherwise output its vertex and edge arrays using the label conventions required by the problem.

Consider arcs 0->1, 1->0, 0->1 and 1->2. Vertex 0 has two outgoing and one incoming edge, vertex 1 has two outgoing and two incoming edges, and vertex 2 has one incoming and no outgoing. The required start is 0 and finish is 2. A valid edge-ID sequence is [0,1,2,3], corresponding to 0->1->0->1->2.

If your program prints only the vertex sequence, it must still consume the two different 0->1 edge occurrences separately. Recording IDs internally prevents accidental reuse.

A graph with no edges has one vertex occurrence in its result. A one-vertex graph with three loops has a four-vertex sequence [0,0,0,0] and three distinct edge IDs. Both are valid tests of the length rule.



### Where the picture breaks

Splicing ribbons suggests inserting explicit lists into existing trails. The efficient stack implementation avoids those potentially linear-time insertions. Its reverse completion order represents the same splicing logically, and edge IDs ensure parallel edges stay distinct.

### Mistakes and misconceptions

> [!watch] Forgetting to reverse the result
> A vertex is written down when no edge is left there, so the **end** of the trail comes first. For the arcs `0→1` and `1→2` you get 2, 1, 0, and these steps go against the arrows. In an undirected graph the mistake hides. Reverse the list of vertices, and that of the edges too.

> [!watch] Marking a vertex visited instead of an edge
> Two triangles share vertex 1. After the first triangle, 1 is marked, and the walk may not enter it again. Three edges are left over. A trail may come back to a vertex, only edges are used up. Keep a mark for each edge ID.

> [!watch] Assigning separate IDs to the two undirected incidences
> There is only one edge, 1–2. If its two list entries have different IDs, the walk goes from 1 to 2 and back again: the answer is 1, 2, 1 with two edges. The road was used twice. Give both entries the **same** ID, so that using one blocks the other.

> [!watch] Starting at an even vertex when two odd vertices exist
> In the path 1–2–3, the ends are odd. Start at 2: the walk goes to 1 and is stuck, then to 3 and is stuck. The output is 2, 3, 1 or its reverse, and there is no edge 3–1. If two odd vertices exist, start at one of them.

> [!watch] Writing a vertex down too early
> In the example the walk returns to 0 and is stuck there. Vertex 1 still has two unused edges to the second triangle. If you pop it at once, these three edges are never used. Before popping, test whether the cursor of the vertex has reached the end of its list.

> [!watch] Scanning adjacency from zero on every visit
> A hub has 100,000 edges, and the walk returns to it 50,000 times. Each time the loop first runs over all used edges at the front of the list. That is billions of steps, although each edge is used only once. Save for each vertex how far its list has been read.

> [!watch] Accepting a partial trail in a disconnected graph
> Two separate triangles have only even degrees, so the parity test says yes. The walk from vertex 1 returns 4 vertices, but 6 edges need 7. Always compare the length of the answer with `m + 1`. This one test replaces the search for connected parts.

### Check yourself

How many vertex occurrences does an m-edge Euler trail contain?

<details class="answer">
<summary>Include the initial vertex.</summary>

`m + 1`: every edge leads to one more vertex, and the start is counted as well.

</details>

Why share undirected edge IDs across both adjacency directions?

<details class="answer">
<summary>They are the same physical edge.</summary>

The road is one object. When it has been used in one direction, the entry for the way back must be blocked too.

</details>

What happens when the stack top is exhausted?

<details class="answer">
<summary>Its current occurrence is ready to finalise.</summary>

It is popped and added to the answer. The answer is reversed at the end, because the last vertex of the walk is finished first.

</details>

What should happen before pushing a destination?

<details class="answer">
<summary>Prevent taking the same edge again.</summary>

The edge id is marked as used, and the cursor moves on. Otherwise the same edge could be taken again.

</details>

Why can a residual excursion close?

<details class="answer">
<summary>A previous closed trail preserves balance.</summary>

Every arrival has an available matching departure until returning to its start.

</details>

Why does the cursor make time linear?

<details class="answer">
<summary>It only advances.</summary>

Each adjacency entry is inspected or skipped at most once.

</details>

### Change one thing

Remove edge ID 2 (2-0) from the two-triangle example. Vertices 0 and 2 now have odd degree, while the other vertices remain even. A valid trail begins at one odd vertex and ends at the other, for example 0-1-3-4-1-2.

### Variants and extensions

A direct open-trail construction starts at a required endpoint. An artificial-edge version builds a circuit and removes a specially identified added edge after rotating the circuit. Both are valid, but edge IDs are especially important in the second approach because original parallel edges may connect the same endpoints.

{{trace: GR-09/02.trace.md}}

### Quick recap

Consume unused edges using a stack and one monotonically increasing adjacency cursor per vertex. Finalise exhausted occurrences in reverse order and reverse the result. Unique edge IDs ensure every occurrence is used once.
