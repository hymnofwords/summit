---
id: GR-07.02
title: "Tarjan (low-link)"
level: L5
hard: false
prereqs: [GR-07.01]
cues: ["Tarjan (low-link)"]
---

> [!story]
> A DFS explores a one-way railway network. Stations discovered during the tour wait in an ordered holding list until the search can determine which stations form a round-trip group. Some stations can be released as a complete group before the original search has finished elsewhere. Other stations must stay in the list because they have routes back to earlier waiting stations.

### The picture

> [!picture]
> Each discovered vertex enters a stack of vertices not yet assigned an SCC. Its discovery number is fixed. Its low-link value records how far back the search has found a connection within the unresolved part. The DFS frame stack and the SCC stack have different responsibilities.
>
> | In the situation | In the method |
> |---|---|
> | Order of first visit | Discovery number |
> | Earliest relevant active visit | Low-link value |
> | Waiting stations | Active SCC stack |
> | Current exploration calls | DFS frame stack |
> | Root whose low equals discovery | Completed SCC boundary |

![Tarjan active stack and low-link update across DFS tree and back edges.](img/02.svg)

### The idea in plain words

Kosaraju identifies components using two searches and a transpose. Tarjan's strongly connected components algorithm finds them during a single DFS of the original graph. It keeps track of which discovered vertices still have unresolved component membership.

Suppose DFS reaches 0, then 1, then 2, and finds an edge from 2 back to 0. All three vertices can reach each other via the tree path and the return edge. We should keep them together. If instead 2 has no outgoing edges, then it cannot reach any other active vertex. Its SCC is just itself, and we can finish it immediately.

The difficulty is that a search may see an edge to a previously discovered vertex that has already been assigned to an SCC. Such a vertex cannot join a newly discovered group. Discovering that an edge exists to it tells us nothing about a route back. Tarjan separates discovered vertices into active and completed vertices. This distinction is crucial.

Every vertex has a discovery number disc[u], set by increasing a counter when we first enter it. It also has a low-link value low[u], initially equal to its own discovery number. During DFS we lower low when there is evidence of a connection within the still-unresolved graph.

The algorithm uses two stacks. The DFS frame stack simulates recursive calls and holds where each current call will resume. The active stack holds every discovered vertex not yet assigned a component. A vertex can finish its DFS call and still remain active, because the boundary of its SCC may be an ancestor's call further up the tree.

### A tiny example by hand

Use vertices 0,1,2,3,4 with arcs 0→1, 1→2, 2→0, 2→3, 3→4, 4→3. The SCCs are {0,1,2} and {3,4}, with an arc from the first to the second.

DFS starts at 0 and discovers the vertices in numerical order. At 2 we see the edge to 0, which is still active. Set low[2]=0. The search then follows 2→3→4. Vertex 4 sees 3 on the active stack and lowers low[4] from 4 to 3. When DFS returns from 4, vertex 3 obtains low[3]=3.

Because low[3] equals disc[3], the algorithm has found the root of a completed SCC. Pop 4 and then 3 from the active stack, labelling both with one component. Neither will be active for the remaining DFS.

When returning to 2, its low remains 0. Returning to 1 similarly lowers low[1] to 0. Returning to 0 gives low[0]=disc[0]=0. Pop 2, 1 and 0 together. The raw component discovery order is thus sink-first: first {3,4}, then {0,1,2}.

| Event | Active stack after event | Relevant low-link |
|---|---|---|
| Enter 0, 1, 2 | 0,1,2 | low[2]=2 |
| Inspect 2→0 | 0,1,2 | low[2]=0 |
| Enter 3, 4 | 0,1,2,3,4 | low[4]=4 |
| Inspect 4→3 | 0,1,2,3,4 | low[4]=3 |
| Finish 3 | 0,1,2 | low[3]=3 |
| Finish 0 | empty | low[0]=0 |

> [!pause] At the moment DFS finishes vertex 4, do we pop it from the active stack?

No. Its low-link is 3, below its own discovery number 4. Its DFS frame is complete, but the vertex stays active until the root at vertex 3 is finished. The two stacks cannot be substituted for each other.

### The precise version

On first entering u, assign disc[u]=low[u]=the next discovery counter, increment the counter, push u onto active and set on[u]=true. Examine each outgoing arc u→v.

If v is undiscovered, recursively explore it. After that exploration returns, lower low[u] using low[v]. This is a DFS tree edge. The child may have found a connection to an earlier active vertex, and its parent can take the tree edge into that path.

If v is discovered and remains on the active stack, lower low[u] using disc[v]. Here the edge directly connects u to an active destination. The standard Tarjan recurrence uses the destination's discovery number for this non-tree case.

If v is already assigned to a component, ignore the edge for low-link purposes. That component has been separated and cannot supply a connection back into the unresolved part of the search.

When u's outgoing edges have all been processed, compare low[u] and disc[u]. If they are equal, u is the earliest discovered member of an SCC being completed now. Pop vertices from the active stack until u has been popped, mark their on flags false, and assign them the next SCC ID. Every popped vertex belongs to that component.

If low[u] is smaller than disc[u], keep u active when its DFS frame returns. The connecting information will be incorporated by its parent.

The implementation returns IDs in source-first topological order by reversing the raw sink-first labels after DFS completes. This matches the numbering contract of the Kosaraju implementation in the previous lesson.

### Why it works

The low-link recurrence needs a specific interpretation. For a still-active vertex, it records the smallest discovery number witnessed by a path consisting of zero or more downward DFS-tree edges and at most one edge to a currently active discovered vertex. Tree edges propagate the child's information upward. Non-tree edges provide the discovery number of their destination. Edges into completed groups are excluded. The value is an algorithmic witness within the unresolved DFS, not the minimum discovery number reachable by an arbitrary path in the entire input graph.

Consider an SCC S whose earliest discovered vertex is r. DFS from r reaches all vertices of S before finishing r. A path connecting two members of S cannot leave S and later re-enter it through a different component: every intermediate vertex on such a path would have both a route from a member of S and a route back, placing it inside S.

While r is active, any other member of S cannot be completely separated into an SCC. One way to establish this is to consider the first supposed premature pop of a member u of S. There is a path from u back to r within S. Follow that path until it first leaves the DFS subtree of u. If u is being finished, all vertices reachable along tree descendants have been discovered. The edge leaving this subtree reaches an earlier discovered member of S that is still active, since we assumed there has been no earlier pop from S. Some vertex in the subtree thus has a low-link witness below disc[u]. Propagating the discovery through tree edges to u prevents u from having low[u]=disc[u]. The premature pop is impossible.

At the time r finishes, all vertices of S remain active, and no earlier discovered active vertex outside S can be reached through r's unresolved search. Why? Such a connection would give a route from r's component toward an earlier unresolved component. In the DFS structure, active earlier vertices have a route back toward the live DFS chain. This follows from the active-stack invariant: a finished vertex is kept on the stack only when its low-link witnesses a connection to an earlier active vertex; following these links eventually reaches a vertex on the unfinished DFS chain. The live DFS chain reaches r. A connection back from r would therefore make that earlier vertex mutually reachable with r, contradicting that r was earliest in S.

Consequently low[r]=disc[r]. The active vertices stacked above r belong to S. Every later discovered vertex reachable from r that belongs to another SCC must have been completed and popped first, because it has no route back to r's component. The suffix ending at the top of the active stack can now be removed as exactly S.

This reasoning also explains the sink-first pop order. An arc from one SCC to a different SCC points toward a group that finishes first. If the target were still unresolved when the source group is popped, the source would have a connection to a live component and its low-link witness would prevent that separation, or the target would have been reachable through a subtree and completed before it. Thus raw pop IDs decrease along original intercomponent arcs. Reversing the labels makes them increase.

### What it costs

Each vertex is entered once, pushed onto the active stack once and eventually popped once. Each outgoing adjacency entry is processed once. Every low-link update and root comparison takes constant time. Reversing the component labels takes O(n).

Total running time is O(n+m). Extra memory is O(n) for discovery values, low-link values, on flags, labels, and two stacks. The original graph already occupies O(n+m). Tarjan avoids building the transpose, which may matter for dense adjacency representations.

The explicit DFS frame stack also prevents the depth of a long chain from overflowing the process call stack. Recursive versions are shorter, but on inputs where n may reach hundreds of thousands their safe use depends on the available stack space.

### C++20 code

{{code: GR-07/components.hpp region=tarjan}}

In the explicit-stack version, the case in which a child returns is handled after popping its DFS frame. If a parent frame remains, update low[parent] with low[child]. If child has just been popped as an SCC root, its low equals its own discovery number, which is larger than the parent's. That update cannot incorrectly lower the parent.

Do not clear on[u] at ordinary DFS return. It is cleared only when a vertex is popped from the active SCC stack. That is why this flag differs from the familiar DFS grey colour, which only identifies the live recursive frames.

For independent verification, use the two-pass implementation.

{{code: GR-07/components.hpp region=kosaraju}}

Both functions return the same type and have topological IDs. The IDs themselves may differ for incomparable components. Compare equality relations between vertex pairs rather than demanding identical vectors. On every intercomponent arc, both numbering schemes must increase.

### Example problem E1

**One-way conveyor cells.** A warehouse has n cells and directed transitions. We need to know how many cells are in each group of mutually reachable cells. The graph is already stored in one large adjacency list and the available memory is tight.

Tarjan's single-pass algorithm needs no transpose. Run its DFS over every unseen cell. After the algorithm returns, allocate an integer array of size count, initially zero. Scan the vertices and increment the count of each cell's component ID. The group sizes are obtained in linear additional time.

For the five-vertex hand trace, the first raw SCC contains 3 and 4, with size two. The second contains 0,1,2, with size three. After reversing the IDs, the component size vector is [3,2]. If labels need to be printed in vertices' original order, output the component size at id[u] for each u.

A useful debugging example has edges 0→1 and 2→1, with no other arcs. DFS from 0 discovers and completes 1 as a singleton and then completes 0. When the outer loop starts at 2, it sees the edge to already assigned vertex 1. That edge must not lower low[2]. If a program uses only disc[v]!=-1 for all non-tree low-link updates, it can incorrectly prevent 2 from being popped as a root. The active flag avoids that error.

Another important example contains a component where DFS has returned from a child which remains on the active stack. Suppose the arcs are 0→1, 1→0, 0→2 and 2→1. DFS explores 1 first, finds the return to 0, and finishes its call while leaving 1 active. Later 2 sees active vertex 1. This edge should lower low[2], even though vertex 1 is no longer in the live DFS frame stack. All three belong to one SCC. The example distinguishes the active-component condition from ordinary DFS recursion status.

### Where the picture breaks

The waiting list image describes unresolved membership, but the low-link values are determined by the exact directed DFS recurrence. An edge to an earlier numbered station that has already been released cannot keep the current station waiting. A vertex finishing its exploration may stay on the SCC stack long after its DFS frame disappears.

### Mistakes and misconceptions

> [!watch] Treating the active stack as the call stack
> In `0→1`, `1→0`, `0→2`, `2→0`, the call for 1 has returned when 2 is visited. Vertex 1 is no longer in a running call, yet its component is not closed, so it must stay on the active stack. Pop it together with 0. Popping at every return would make {1} its own group.

> [!watch] Using `low[v]` for every edge
> For an edge back to `v`, which is still on the stack, its **entry time** counts. With `low[v]` the components often still come out right, but the value no longer means what the proof says, and for bridges and cut vertices it is wrong. Tree child: `low`, others: `disc`.

> [!watch] Asking "visited?" instead of "still active?"
> Take `0→2`, `0→1`, `1→2` and visit 2 first. Vertex 2 is closed as its own component. Later 1 sees 2 with a smaller number and lowers `low[1]` to 1, so 1 never becomes a root and ends up in the group of 0. Lower `low` only through vertices that are on the active stack.

> [!watch] Popping at every return
> In the cycle `0→1→2→0`, vertex 2 returns first with `low[2] = 0` and `disc[2] = 2`. Popping it there gives {2}, {1}, {0} instead of one group. The test `low[u] == disc[u]` is true only at 0, the first discovered vertex of the group. Pop down to `u` at that moment.

> [!watch] Launching a single search
> With the arcs `1→0` and `1→2`, a search from 0 sees only 0. Vertices 1 and 2 keep component number -1, and a later array access with -1 crashes. Loop over all vertices and start at each one with `disc == -1`.

> [!watch] Expecting the sources first
> For `0 → 1` the component of 1 is finished first and gets the number 0. If you use the numbers as "from front to back", every order is reversed. In this method the sinks come first: read the numbers from high to low.

> [!watch] Skipping the arc back to the parent
> For bridges in undirected graphs you ignore the edge to the parent. Here `0→1` and `1→0` are two separate arcs. Skip `1→0` and `low[1]` stays 1, so you report two components instead of {0, 1}. In a directed graph, look at every arc.

### Check yourself

What is disc[u]?

<details class="answer">
<summary>Think of first entry.</summary>

The time at which `u` was found: 0 for the first vertex, 1 for the next one. It never changes. Smaller means found earlier.

</details>

When does a vertex become active?

<details class="answer">
<summary>Inspect the enter operation.</summary>

From the moment it is found until its component is taken off the stack. Only active vertices may change a `low` value; finished components no longer count.

</details>

Can a finished DFS vertex still be active?

<details class="answer">
<summary>Consider 0→1.</summary>

Yes. Its call is over, but its component is not yet complete. In the example vertex 1 returns, while the root 0 of the component still has work to do.

</details>

Which value is used for an already discovered active neighbour?

<details class="answer">
<summary>Tree or non-tree?</summary>

`disc[v]`. The vertex is active, so `u` can reach it by this arc. Taking `low[v]` would still find the groups, but then `low` no longer has the meaning used in the proof.

</details>

What happens to an edge into a completed component?

<details class="answer">
<summary>Can it reconnect the unresolved stack?</summary>

It is ignored. The finished group cannot lead back to an active vertex, otherwise it would not have been closed. So the arc gives no way back to an older vertex.

</details>

When does Tarjan pop a new component?

<details class="answer">
<summary>Compare the two numbers.</summary>

When `u` is finished and `low[u] == disc[u]`. Then nothing below reaches a vertex before `u`. Everything on the stack down to and including `u` is the component.

</details>

### Change one thing

If a later algorithm needs sink-first component IDs, omit the final reversal. The labels still describe the same SCCs. Any condensation traversal using numeric IDs must then process them in the appropriate reversed direction.

### Variants and extensions

The same broad low-link vocabulary appears in undirected bridge and articulation algorithms, but those methods use different invariants and parent-edge cases. The SCC active stack is specific to unresolved directed mutual reachability. Use Kosaraju when the transpose is readily available and simplicity is paramount; use Tarjan when a single DFS or lower adjacency memory is desirable.

{{trace: GR-07/02.trace.md}}

### Quick recap

Tarjan tracks discovery, low-link and active SCC membership in a single DFS. Tree children propagate low-link; edges to active discovered vertices contribute discovery numbers; completed vertices are ignored. When low equals discovery, pop the active suffix through that root. Reverse raw sink-first IDs if a source-first condensation order is needed.
