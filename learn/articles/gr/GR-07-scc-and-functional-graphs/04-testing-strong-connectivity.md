---
id: GR-07.04
title: "Testing strong connectivity"
level: L5
hard: false
prereqs: [GR-07.03]
cues: ["testing strong connectivity"]
---

> [!story]
> An emergency control centre must be able to send a request to every relay station and receive a response from every relay station. The communication channels are directed and may be unreliable in one direction. An engineer wants a quick yes-or-no assessment of the network and, if it fails, two stations between which a directed message is impossible.

### The picture

> [!picture]
> Choose a root s. Explore every original outgoing channel from s to test outward reachability. Explore the transpose from the same s to test whether every station can reach s in the original graph. Combining those two properties gives a route between any ordered pair.
>
> | In the situation | In the method |
> |---|---|
> | Control centre | Root s |
> | Send request | Reachability from s in G |
> | Receive response | Reachability from s in transpose |
> | Missing relay | Unreachable vertex |
> | Proof of failure | Ordered pair with no directed path |

![Two reachability searches centred on one root, one on the original and one on reversed edges.](img/04.svg)

### The idea in plain words

Finding every strongly connected component is useful when we need a partition. Sometimes a problem only asks whether the whole directed graph is strongly connected. We can answer that with two ordinary reachability searches and a simple proof.

Strong connectivity requires that for every ordered pair of vertices u,v, there is a directed path from u to v. Testing every ordered pair individually would be wasteful. Instead pick one arbitrary vertex s. If every vertex is reachable from s and every vertex can reach s, then for any u and v we can go from u to s and then from s to v. The combined route may revisit vertices, but it is a directed walk and implies reachability.

The first condition is checked by DFS or BFS starting at s in the original graph. The second seems to ask for a search from every other vertex to s, but reversing all arcs turns it into one search. A path from u to s in the original graph reverses to a path from s to u in the transpose, and vice versa. Thus two searches suffice.

If either condition fails, the searches give an explicit witness of failure. A vertex v unreachable from s in the original graph yields the ordered pair (s,v). A vertex u unreachable from s in the transpose yields the ordered pair (u,s) in the original graph. In a task that asks for a counterexample, the order of these two IDs is important.

### A tiny example by hand

Take four vertices with arcs 0→1, 1→2, 2→0, 2→3. Start at s=0. In the original graph, a traversal reaches 0,1,2,3: every vertex is reachable. A test using only this traversal would wrongly classify the graph as strongly connected.

Now reverse the arcs to obtain 1→0, 2→1, 0→2 and 3→2. Starting from 0 reaches 2 and then 1. It cannot reach 3 because the only arc incident to 3 in the reversed graph starts at 3.

So vertex 3 cannot reach 0 in the original graph. The correct failure witness is (3,0), not (0,3). Indeed 0→1→2→3 is an explicit original route in the other direction.

| Search | Reached set | Missing vertex |
|---|---|---|
| Original from 0 | {0,1,2,3} | none |
| Transposed from 0 | {0,1,2} | 3 |
| Reported failure in original orientation | (3,0) | |

> [!pause] If we add the arc 3→1 to the original graph, will both tests now succeed?

Yes. The original reachability set stays unchanged. The added arc becomes 1→3 in the reversed graph, allowing 0→2→1→3. Both conditions now hold, so the whole graph is one SCC.

### The precise version

Let n be the number of vertices and assume n≥1. Select s=0. Run a standard graph traversal whose visited array identifies exactly the vertices reachable from the start. The graph is directed, so each traversal follows only its supplied adjacency list.

If some v has visited[v]=false, return failure with the ordered pair (s,v). Otherwise reverse every edge of the original graph and start a fresh traversal from the same s. Use a fresh visited array. If some u is absent, report (u,s). If every vertex is present, return success.

The reference function missing_route returns a pair of integers. A pair {-1,-1} represents success, and otherwise the first endpoint cannot reach the second in the original graph. It treats an empty graph as success, although contest tasks generally require at least one vertex and therefore avoid needing a convention for the empty case.

BFS and DFS are equally suitable here. BFS can be implemented by growing a vector of discovered vertices and advancing an index from its beginning. Mark a vertex as soon as you append it. This ensures every vertex enters the queue at most once. Because the task only needs reachability, distances and parents are optional.

We could also obtain a yes-or-no answer from any correct SCC decomposition by checking whether the component count equals one for a nonempty graph. The two-traversal method avoids the need to manage finish ordering or component assignments and provides a missing route directly.

### Why it works

First prove the necessity of the two conditions. If the graph is strongly connected, then by definition s can reach every vertex and every vertex can reach s. The first traversal will therefore visit all vertices. Reversing a path from any u to s gives a path from s to u in the transpose, so the second traversal also visits all vertices.

For sufficiency, suppose both traversals reach every vertex. The first traversal establishes a path from s to each v in the original graph. The second traversal establishes a path from s to each u in the transpose, which reverses to a path from u to s in the original graph. For an arbitrary ordered pair u,v, concatenate the original paths u’s and s→v. The result is a directed walk from u to v. Every directed walk contains a directed path between its endpoints, because whenever a vertex repeats we can remove the closed segment between the two occurrences. Hence u reaches v, establishing strong connectivity.

If the original traversal misses v, its reachability property proves no original path from s to v. Returning (s,v) is correct. If the reversed traversal misses u, an original path from u to s would reverse to a transpose path from s to u. That contradicts the missed mark, so (u,s) is correct in the original orientation.

This proof covers the single-vertex graph even without a self-loop. Vertex s reaches itself through a length-zero path, satisfying both conditions. It also covers graphs with duplicate arcs or self-loops, which do not change whether a vertex is reachable.

One subtle point concerns a common incorrect variant: first run reachability from s, then choose a different root t for the transpose. Suppose the graph is 0→1. The original search from 0 reaches both vertices, and the transpose search from 1 also reaches both vertices. Yet 1 cannot reach 0 in the original graph. The same root s is what connects the two reachability statements into a route for every ordered pair.

Another incorrect variant treats the graph as undirected and tests connectivity once. Directed reachability is asymmetric. A weakly connected graph may contain many SCCs, as the first hand trace shows. Symmetrising it would convert the missing 3→0 route into a fictitious path.

### What it costs

Building the transpose requires O(n+m) time and memory. Each traversal reaches each vertex at most once and examines each outgoing arc at most once. The visited arrays and the queue require O(n) memory. Overall time is O(n+m), while extra storage including the transpose is O(n+m).

If the first traversal misses a vertex, we can return immediately without constructing the reversed graph. The reference checks the original first and builds the transpose only if that check succeeds. In the success case both searches are necessary.

If your graph representation already stores both incoming and outgoing adjacency lists, there is no need to build a separate reversed copy. Follow the outgoing list for the first traversal and the incoming list for the second. This still takes linear time and the extra space beyond the supplied adjacency lists is O(n).

### C++20 code

The reference uses a local reachability routine that returns the first missed vertex in the graph supplied to it. This routine captures the number of vertices and always starts at zero. Reusing it for both directions keeps the search logic identical while the witness orientation is determined outside the helper.

{{code: GR-07/components.hpp region=connectivity}}

The reverse graph helper is defined in the earlier Kosaraju region.

{{code: GR-07/components.hpp region=kosaraju}}

In the second return case, pay careful attention to the endpoint order. The search is asking whether zero reaches v in the transpose. If it fails, the original graph has no route from v to zero. Printing zero first would make the witness assertion false on many graphs.

The helper's use of {-1,-1} as a success signal is valid because the graph uses zero-based vertex IDs. When translating to one-based contest output, add one to both valid endpoints only after checking for success. Do not add one to the sentinel and accidentally print zero as a vertex.

### Example problem E1

**Flight connections.** A country has n airports and m scheduled one-way flight connections. Check whether every airport can reach every other by taking zero or more flights. If the answer is no, print two airports a and b such that b cannot be reached from a.

Build directed adjacency lists. Starting at airport zero, search the original graph. If airport v is not reached, print NO followed by airports zero and v, converted to the required numbering. Otherwise search the reversed graph from zero. If airport u is not reached, print NO followed by u and zero. If both searches visit all n airports, print YES.

A correct witness is sufficient for a negative answer even if many other ordered pairs are unreachable. The output checker should check the ordered pair by a graph traversal from the reported first airport, and reject the witness if it can reach the second. Notice that the checker does not need to require the same missed vertex as a reference program. Different traversal orders may expose different valid witnesses.

For a small graph, Boolean transitive closure provides an independent oracle. Initialise reach[i][i] and all direct arcs, and propagate reachability through every intermediate vertex. If all entries in the n by n matrix are true, the graph is strongly connected. If any entry is false, its row and column identify a counterexample.

Useful boundary cases include a single vertex with no flights, a directed cycle, a chain, two disjoint directed cycles, and a cycle with a one-way outgoing branch. The chain and outgoing-branch examples test the orientation of the negative witness. Two disjoint cycles test whether the first search really detects disconnected regions. A long cycle checks linear performance and iterative traversal without recursive call-stack risk.

A related question asks whether a particular airport can serve as a universal origin, reaching every other airport. That objective needs only one direction of reachability from the specified airport. A source vertex in the condensation may have that property without the graph being strongly connected. Likewise a universal destination can be tested by one traversal from that destination in the transpose. Strong connectivity is exactly the conjunction of both properties at the same vertex.

### Where the picture breaks

A real communication network may demand simultaneous capacity, fault tolerance or bounded latency. Strong connectivity only says that a directed route exists. The two searches do not establish a bound on route length beyond the existence of a simple path, and they do not certify resilience to removing a station or channel.

### Mistakes and misconceptions

> [!watch] Testing only "can the start reach everyone?"
> In the chain `0→1→2`, the search from 0 reaches all three vertices, and the program says "strongly connected". But 2 has no way back to 0. You need the second search on the reversed graph, which stops at 0 and reveals the gap.

> [!watch] Using two different start vertices
> Take `0→1→2`. Forward from 0 reaches everyone, and backward from 2 also reaches everyone, because all can reach 2. Both tests pass, yet the graph is not strongly connected. The proof glues the paths `u→s` and `s→v` together, so it needs **one** vertex `s` for both searches.

> [!watch] Keeping the marks of the first search
> In `0→1` the first search marks 0 and 1. The second one starts with these marks, counts everything as reached, and answers "yes". The right answer is "no". Clear the array, or use a second one, before searching the reversed graph.

> [!watch] Writing the failing pair the wrong way round
> In `0→1→2→0`, `2→3`, the reversed search from 0 misses vertex 3. That means: 3 cannot reach 0 in the original. The witness is the pair (3, 0). Printing (0, 3) is wrong, because `0→1→2→3` exists. Missing in the forward search gives (s, u), missing in the reversed one gives (u, s).

> [!watch] Storing each arc in both directions
> Then `0→1→2` looks like a two-way street, both searches reach all, and the answer is always "yes" for a connected drawing. You have tested **weak** connectivity. Keep two separate lists: one with the arcs, one with the reversed arcs.

> [!watch] Rejecting a single vertex
> For `n = 1` without arcs, a special case "no arcs, so not connected" prints NO. The definition asks for a path between all ordered pairs, and the only pair is (0, 0), joined by the path of length 0. The answer is YES, and both searches say so without a special case.

> [!watch] Comparing the witness with one fixed pair
> For `0→1→2`, the pairs (1, 0), (2, 0) and (2, 1) are all correct witnesses. A checker that accepts only (2, 0) rejects good programs. Test the claim itself: search from the first vertex and confirm that the second is not reached.

### Check yourself

Why is one root sufficient?

<details class="answer">
<summary>Combine two paths.</summary>

If everybody reaches `s` and `s` reaches everybody, then from `u` to `v` you go over `s`. So two searches are enough, one of them on the reversed edges.

</details>

What does reachability from s in the transpose mean?

<details class="answer">
<summary>Reverse the path.</summary>

The reached vertices can reach s in the original graph.

</details>

Is 0→1 strongly connected?

<details class="answer">
<summary>Check 1→0.</summary>

No. The pair (1,0) is unreachable.

</details>

If the original search misses 5 from root 0, which witness is valid?

<details class="answer">
<summary>Use original orientation.</summary>

(0, 5). The forward search shows what 0 can reach, and 5 is not among it.

</details>

If the transpose search misses 5 from root 0, which witness is valid?

<details class="answer">
<summary>Reverse the absent path.</summary>

(5, 0). A search on reversed arcs finds the vertices that can reach 0 in the original. Vertex 5 is missing, so it cannot reach 0.

</details>

What is the time cost for adjacency lists?

<details class="answer">
<summary>Count vertices and arcs in both searches.</summary>

`O(n + m)`. There are two searches, and each looks at every vertex and every arc once.

</details>

### Change one thing

Suppose the input already provides outgoing and incoming adjacency lists. Use the incoming adjacency list directly for the second search. Because the roots and edge orientations are unchanged, the proof and witness format stay exactly the same.

### Variants and extensions

Counting all SCCs also decides strong connectivity by testing count==1 in a nonempty graph. The two-search test is especially convenient when the desired output is an unreachable ordered pair. To identify all vertices reachable from a specified origin or capable of reaching a specified destination, one corresponding traversal is enough. For many queries between different arbitrary vertices, an SCC condensation may provide a better preprocessing strategy.

{{trace: GR-07/04.trace.md}}

### Quick recap

Choose one root. Visit the original graph from it and visit the transpose from it with fresh marks. If both searches reach all vertices, every u can travel through the root to every v. On failure, report the missed ordered pair in the correct original orientation.
