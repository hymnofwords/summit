---
id: GR-07.05
title: "Functional graphs (cycles and tails)"
level: L5
hard: false
prereqs: [GR-07.04]
cues: ["functional graphs (cycles and tails)"]
---

> [!story]
> A board game prints one compulsory next square on every square. Once you begin, there is no choice about the following route. Some squares lie on endless loops, while others eventually feed into a loop. Two starting squares may merge into the same future sequence, or they may lead to entirely different loops.

### The picture

> [!picture]
> Each square has exactly one outgoing arrow. A directed cycle forms the core of each weakly connected component, with directed branches feeding into it. Remove vertices of indegree zero repeatedly to expose only the cycle vertices.
>
> | In the situation | In the method |
> |---|---|
> | Compulsory next square | Successor function |
> | Endless loop | Directed cycle |
> | Approach before the loop | Tail |
> | First square on the loop | Cycle entry |
> | Removing squares no one enters | Indegree-zero peeling |

![Functional graph with a cycle and directed tails, showing the removal order.](img/05.svg)

### The idea in plain words

A functional graph is a directed graph in which every vertex has exactly one outgoing edge. Equivalently, it is an array next of length n, where next[u] is the unique successor of u. It is useful whenever a state has a deterministic transition: a game square, a repeated numerical function, or a system whose next state depends entirely on its present state.

Starting at any vertex u, the sequence u,next[u],next[next[u]],... continues indefinitely. Because the graph has only n vertices, some vertex must repeat within the first n+1 visits. Once a vertex repeats, all subsequent states repeat in exactly the same order because the successor is deterministic. Every starting vertex therefore reaches a cycle.

The part before the first cycle vertex is the tail. Its length is the number of jumps needed to reach the cycle. The cycle length is the number of distinct vertices in the repeating part. Different starting states may have different tail lengths and cycle entry points even when they eventually join the same cycle.

Each weakly connected component, obtained by ignoring arrow directions, has exactly one directed cycle. The remaining vertices form directed trees feeding into that cycle. Unlike an arbitrary directed graph, the components have this restricted structure because a vertex cannot choose between two successors.

We often want to identify this structure for every vertex at once. Repeating a walk separately from every vertex can take O(n²). Instead we can peel the acyclic parts away and process the resulting cycles, then restore the peeled information in reverse order.

### A tiny example by hand

Let next=[1,2,3,1,2,4,6]. This means 0→1→2→3→1, 5→4→2, and 6→6. The first weak component has cycle 1→2→3→1 of length three. Vertex 0 is one step from it and enters at 1. Vertex 4 is one step from it and enters at 2. Vertex 5 is two steps from it and enters at 2. Vertex 6 is a separate self-loop, with cycle length one.

Calculate indegree by scanning the next array. Vertex 0 has indegree zero. Vertex 5 likewise has indegree zero. Vertex 4 has indegree one from 5. The cycle vertices all have at least one incoming cycle edge, and vertex 6 has its own incoming edge.

Initially queue the vertices of indegree zero, 0 and 5. Removing 0 reduces indegree[1] but leaves it positive because 3→1 remains. Removing 5 reduces indegree[4] to zero, so enqueue 4. Removing 4 reduces indegree[2] but leaves it positive because of 1→2. Now the queue is exhausted. The remaining vertices are 1,2,3 and 6, exactly the cycles.

| Vertex | Cycle length | Depth to cycle | Entry |
|---|---:|---:|---:|
| 0 | 3 | 1 | 1 |
| 1 | 3 | 0 | 1 |
| 2 | 3 | 0 | 2 |
| 3 | 3 | 0 | 3 |
| 4 | 3 | 1 | 2 |
| 5 | 3 | 2 | 2 |
| 6 | 1 | 0 | 6 |

> [!pause] The removal order is [0,5,4]. Which order should we use when computing the depth of the removed vertices?

Use [4,5,0]. Vertex 4 inherits entry and cycle length from 2 and gets depth one. Vertex 5 can then inherit from 4 and get depth two. Vertex 0 inherits from 1. If we processed 5 before 4, the successor information of 4 would not yet be available.

### The precise version

Given next[u] in 0 through n-1 for every u, initialise indeg[u]=0 and increment indeg[next[u]] for every vertex. The sum of indegrees is exactly n, because the graph has one outgoing edge per vertex.

Create a queue containing every vertex whose current indegree is zero. Process the queue from front to back. When u is processed, remove u and its single outgoing edge conceptually by decrementing indeg[next[u]]. If that value becomes zero, append next[u] to the queue. We keep the original next array intact; only the counts and order change.

At termination, indeg[u]>0 exactly for vertices on cycles. Iterate over the surviving vertices. If a surviving vertex u has not been assigned a component, follow next until returning to u. Label all vertices along the cycle with the same component ID. Their depth is zero; their entry is themselves. Record position 0,1,...,L-1 in the forward cycle order, and give every vertex cycle length L.

We then scan the removal queue backwards. For removed vertex u, let v=next[u]. Inherit the component ID, cycle length and cycle entry of v. Set depth[u]=depth[v]+1. The position value is only meaningful for actual cycle vertices; keep it at -1 for tail vertices.

At the end each vertex has five pieces of useful information: the cycle component ID, cycle length, number of jumps to enter the cycle, entry vertex and its own position if it is a cycle vertex. These arrays will support the distance queries in the next lesson.

### Why it works

Every orbit eventually repeats. Let x_i be the state after i jumps from the chosen start x_0. If x_i=x_j with i<j, then x_(i+t)=x_(j+t) for every nonnegative t by induction, because applying next to equal states gives equal results. Taking the first repeat identifies a tail and a directed cycle.

If two vertices are adjacent after ignoring directions, then one is the successor of the other. Their future orbits eventually visit the same cycle, because the orbit of the predecessor is just one extra step before the successor's orbit. Propagating this observation along any undirected path proves that every vertex in a weakly connected component reaches the same cycle. Since every vertex reaches some cycle, each weak component has exactly one directed cycle.

Next prove that peeling removes exactly the noncycle vertices. No cycle vertex can be the first cycle vertex removed: immediately before such a removal, its predecessor on the same cycle would still remain, giving the vertex indegree at least one. Thus cycles survive the process.

When the queue is exhausted, each remaining vertex has remaining indegree at least one. Each also has exactly one remaining outgoing edge. To see this, if a surviving vertex u pointed to a vertex already removed, that successor could not have had indegree zero at its removal time because the edge from surviving u was still present. Therefore all surviving successors also survive.

If there are R remaining vertices, their remaining indegrees sum to R. Since each is at least one, all must be exactly one. Each vertex in the remaining graph therefore has exactly one outgoing and one incoming edge. Such a finite directed graph is a union of disjoint directed cycles: follow successors from any vertex and the first repeated state cannot have a separate earlier predecessor because then its indegree would be at least two. This proves that no noncycle vertices survive.

Finally consider a removed vertex u. Its successor v could not have been removed earlier than u, because until u was removed the edge u→v still contributes to v's indegree. Thus v either survives on a cycle or appears later in the removal order. When we process u in reverse removal order, v already has correct data. The unique route from u is one step to v followed by v's orbit, so they reach the same cycle, have the same entry, and depth[u]=depth[v]+1. Induction on reverse removal order establishes every assigned tail value.

The component ID from this procedure means the weak component associated with a cycle. It differs from SCC ID for tail vertices: each noncycle vertex is an SCC by itself. The weak-component ID is deliberately useful for determining whether two starting states eventually reach the same cycle.

### What it costs

Computing indegrees takes O(n) time. Each removed vertex enters the queue once and causes one decrement, and no cycle vertex enters the queue. Walking the surviving cycles visits each surviving vertex once. The reverse queue processing visits each removed vertex once. Therefore the entire decomposition runs in O(n) time.

All arrays and the removal queue occupy O(n) extra space. No explicit adjacency lists or transpose are necessary because every vertex's outgoing neighbour is already stored in next. An incoming adjacency list could be built to propagate depth outward from cycles, but reversing the peeling order achieves the same information without storing incoming edges.

For a graph with 200,000 states, this approach needs only linear arrays of integers and runs efficiently even when the tail length is almost n. Repeating individual orbit traces from every state could instead perform around n?/2 jumps on a long chain terminating at a self-loop.

### C++20 code

The following helper performs peeling and fills the five arrays discussed above. The user of the helper must supply a valid successor for every input vertex. It intentionally preserves the successor array and uses a separate indegree vector.

{{code: GR-07/components.hpp region=functional}}

The queue is represented by a vector and an increasing index. After processing, that same vector contains the removal order. There is no need to maintain a separate topological array of the tail vertices.

The next lesson uses the metadata together with binary lifting to answer queries about how many jumps are needed to get between two states.

{{code: GR-07/components.hpp region=jumps}}

A tail vertex's position is -1 because it does not lie on the cycle. Its entry, however, is an actual cycle vertex and has a valid position. That is important when computing wraparound distances later. A self-loop forms a cycle of length one, has position zero and depth zero at its sole vertex.

### Example problem E1

**Endless instructions.** Each of n instructions specifies exactly one next instruction. For each starting instruction, determine how many different instructions execute before the first repeated instruction.

If a start has depth d and eventual cycle length L, the route visits d different tail states, then the L distinct cycle states, and then repeats the first cycle state. The answer is therefore d+L. The first repeated instruction itself does not increase the number of distinct states.

Use the decomposition helper to compute depth and length for every vertex, then output their sums. In the sample graph, the values are 4,3,3,3,4,5,1. From vertex 5, for example, the sequence is 5,4,2,3,1,2,..., so five different states appear before repetition. The final 2 is the first repeated state.

For a single query and very small n, direct simulation with a visited array is enough. Initialise every state as unseen, follow the successor array, and stop on the first repeat. That gives a simple oracle for the d+L formula. To test the decomposition for all states, perform this direct simulation independently from each start of a small random functional graph. Record the first visit index of each state. If the first repeated state was first seen at index d and the repetition occurs after t jumps, the tail length is d and the cycle length is t-d.

This independent calculation can also verify the cycle entry and component information: the first repeated state is the cycle entry for that starting vertex. Two vertices have the same weak component ID exactly when their eventual cycles are the same set of vertices. The exact numeric component ID is arbitrary and need not match the oracle.

Useful boundary networks include all self-loops, one cycle through every vertex, a long chain terminating in a self-loop and several branches merging before they reach a cycle. Use the last configuration to ensure that the reverse traversal of removed vertices correctly shares successor data.

### Where the picture breaks

The compulsory instruction model relies on every state having one successor. If a state has two possible transitions, choosing one could change which cycle is reached, and the one-cycle-per-weak-component theorem need not hold. If a state has no successor, its orbit can terminate instead of entering a cycle. Those are different graph models.

### Mistakes and misconceptions

> [!watch] Peeling by the number of outgoing arcs
> In a functional graph every vertex has exactly one outgoing arc, so a queue of "out-degree 0" stays empty and all vertices look like cycle vertices. Peel by **in-degree**: a vertex to which nobody points cannot lie on a cycle. For `next = [1, 2, 1]` that removes 0 and leaves the cycle {1, 2}.

> [!watch] Fearing that peeling eats the cycle
> You may expect that removing the tail `0→1` also removes 1 from the cycle `1→2→1`. The in-degree of 1 drops from 2 to 1, not to 0, because 2 still points to it. On a cycle each vertex keeps its predecessor. If your code does remove 1, it puts vertices into the queue at the wrong count.

> [!watch] Computing depths in the order of removal
> In `5→4→2` with 2 on the cycle, vertex 5 is removed first. Its depth is `depth[4] + 1`, and `depth[4]` is not known yet, so you read 0 and store 1 instead of 2. Go through the removal list **backwards**: 4 first, then 5.

> [!watch] Assuming one entrance per cycle
> With `next = [1, 2, 3, 1, 2, …]`, vertex 0 enters the cycle at 1 and vertex 4 enters at 2. Storing the entrance once per component gives a wrong result for one of them, and later distances are off by one. Store `entry` for each vertex and copy it from the successor.

> [!watch] Calling the whole piece strongly connected
> In `0→1→2→1` all three vertices hang together, but from 1 you never return to 0. The strongly connected groups are {1, 2} and {0}. Only the cycle is a group with more than one vertex. Each tail vertex is a group of its own.

> [!watch] Giving vertices on a cycle a depth
> "How many jumps until I am on a cycle?" For a vertex on the cycle the answer is 0. If you count from the vertex where you started, others on the ring get 1, 2, 3. Mark the whole ring with 0 first, then count outwards.

> [!watch] Dropping self-loops
> For `next[6] = 6`, code that looks for "two different vertices pointing at each other" finds no cycle in this piece, and vertex 6 gets no entry. A self-loop is a cycle of length 1. Peeling handles it without extra code: its in-degree never falls to 0.

### Check yourself

Why must an orbit repeat?

<details class="answer">
<summary>Count states.</summary>

There are n states and infinitely many visits, so a state repeats.

</details>

What follows after a repeated state?

<details class="answer">
<summary>Apply the deterministic successor.</summary>

The same sequence again. The next vertex depends only on the current one, so after the first repetition everything runs in a circle.

</details>

Can one weak component have two different cycles?

<details class="answer">
<summary>Consider each undirected edge.</summary>

No. The two endpoints of a successor edge eventually reach the same cycle, and this propagates along an undirected path.

</details>

What survives indegree-zero peeling?

<details class="answer">
<summary>Count remaining incoming and outgoing arcs.</summary>

Exactly the vertices on cycles. Each of them keeps its predecessor on the cycle, so its in-degree never falls to 0.

</details>

How do we propagate the depth for a tail u?

<details class="answer">
<summary>Look at next[u].</summary>

`depth[u] = depth[next[u]] + 1`. One jump leads to `next[u]`, and from there the depth is known. Vertices on the cycle have 0.

</details>

What is the number of distinct states before repeating from u?

<details class="answer">
<summary>Separate the tail and cycle.</summary>

`depth[u] + length[u]`: first the tail vertices, then every cycle vertex once. The next step repeats the entrance.

</details>

### Change one thing

Allow several starting-state queries asking whether two states eventually visit the same cycle. Precompute the component array and answer by comparing component[u] and component[v]. This does not mean the walkers will occupy the same square at the same time; their phase and tail lengths may differ.

### Variants and extensions

Another decomposition method runs DFS with three visit states, following the edges until discovering a previously active vertex, which identifies a cycle. It then unwinds the predecessor chain. For all-vertex metadata, indegree peeling provides a particularly simple iterative method. When only one orbit is of interest and storing all visited states is impractical, Floyd's and Brent's cycle finding give constant auxiliary memory.

{{trace: GR-07/05.trace.md}}

### Quick recap

Every functional graph component has one directed cycle and tails feeding into it. Peel indegree-zero vertices, identify the remaining cycles, and restore peeled vertices in reverse order. The successor's component, length and entry are inherited while depth increases by one. This gives all metadata in linear time.
