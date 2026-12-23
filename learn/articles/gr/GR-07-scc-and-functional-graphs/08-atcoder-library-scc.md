---
id: GR-07.08
title: "AtCoder Library scc"
level: L5
hard: false
prereqs: [GR-07.07]
cues: ["AtCoder Library scc"]
---

> [!story]
> A contest problem requires strongly connected components as part of a larger algorithm. You understand the decomposition and can implement Kosaraju or Tarjan yourself, but in an environment supporting the AtCoder Library you can use its SCC interface. The important work becomes choosing the right graph abstraction and understanding exactly what ordering the library returns.

### The picture

> [!picture]
> Construct the library graph from directed edges, call its SCC function, and convert the returned groups into a vertex-to-component map. The returned group order is topological, so every condensation edge points from an earlier group to a later one.
>
> | In the situation | In the method |
> |---|---|
> | Number of vertices | scc_graph constructor |
> | Directed edge | add_edge(from,to) |
> | Grouped vertices | scc() result |
> | Group index | Topological component ID |
> | Original edges retained by caller | Condensation construction |

![ACL graph construction, returned component lists and source-to-sink component IDs.](img/08.svg)

### The idea in plain words

The AtCoder Library, often abbreviated ACL, contains implementations of common algorithms used in competitive programming. Its strongly connected component interface provides the same SCC partition that we computed with Kosaraju and Tarjan. When ACL is available in the judge environment, it lets us use a thoroughly maintained implementation and focus our contest time on the reduction that needs SCCs.

Understanding the algorithm remains valuable. The library returns groups of mutually reachable vertices. It cannot decide whether the application should use their sizes, sum rewards in each group, construct a condensation graph, or check that there is one group. These decisions require the concepts from the earlier lessons.

ACL's public SCC interface has three main operations. Include the header atcoder/scc. Construct an atcoder::scc_graph with the number of vertices n. Add each directed edge with add_edge(from,to). Call scc() after building the graph to get a vector of vectors of vertex IDs.

The outer vector lists the components in topological order. In particular, when a vertex in component A can reach a vertex in a different component B, A appears earlier than B. The ordering of the individual vertices within each group is unspecified. The outer order among unrelated groups can also vary. These distinctions are important when creating outputs or applying dynamic programming.

### A tiny example by hand

Take five vertices with arcs 0→1, 1→0, 1→2, 2→3, 3→2, 3→4. We can see that the groups are {0,1}, {2,3}, {4}, and that the condensation is a chain from the first group to the last.

After inserting those six arcs, call scc(). A valid returned result has an outer vector containing these three groups in that topological order. The first group could contain vertices [0,1] or [1,0], and either is allowed. The second could list 2 and 3 in either order. The last singleton must contain 4.

To obtain a component ID for every vertex, loop over the outer vector by index c. For every vertex u in groups[c], assign id[u]=c. With this example, id=[0,0,1,1,2]. Now every original edge either stays inside one ID or points from a smaller ID to a larger one.

| Operation | Result |
|---|---|
| Create graph with n=5 | Five isolated vertices |
| Add 0→1 and 1→0 | One potential cycle plus singletons |
| Add all remaining arcs | Original directed graph |
| Call scc() | Three topologically ordered groups |
| Map vertices to group indices | 0,0,1,1,2 |

> [!pause]
> If a component contains a vertex with ID 100 and an earlier component contains vertex 400, is the return order wrong?

No. Topological ordering concerns reachability between components, not the numerical values of original vertex IDs. A vertex numbered 400 may belong to an upstream group and a vertex numbered 100 to a downstream group.

### The precise version

Use zero-based original vertex IDs, from 0 through n-1. The constructor creates n vertices and an empty graph. Each add_edge call inserts one directed arc. For an undirected input, add both directions if the requested interpretation truly treats them as mutually traversable, although ordinary connected components would often be simpler.

The documented constructor constraint is 0≤n≤10^8. That is an interface bound; it does not guarantee a particular memory limit can accommodate a graph of that size. Both arguments to add_edge must be in the interval from zero inclusive to n exclusive. An SCC with just one vertex is returned even when that vertex has no edges. An empty graph returns an empty vector.

A call to scc() produces the group list. Each vertex appears in exactly one inner vector. Every inner vector is the set of vertices of one SCC. The library documents that the outer result is in a topological order of the condensation. It does not promise to preserve the order of vertices in the input or to sort each inner vector by ID.

The constructor cost is documented as O(n), and individual edge additions have amortised O(1) cost. The full decomposition costs O(n+m), with m the number of inserted arcs. Building a vertex-to-component array after the call takes O(n), because the total sizes of all returned groups sum to n.

When the next algorithm needs original edges, save those edges in your own representation while reading input. The public SCC interface returns groups rather than the condensation adjacency list. After converting groups to IDs, scan each saved edge u→v. If the IDs differ, add the corresponding arc to the condensation. For a maximum-reward DP, parallel component arcs may remain. If the problem wants distinct arcs, deduplicate them.

### Why it works

The library's result describes an equivalence relation, mutual reachability. This is the same partition for which the previous lessons proved correctness independently of any library. To use it safely, we rely on its documented contracts, while our application logic can still be proved directly.

Mapping each vertex to the index of its group is well defined because every vertex appears in exactly one inner vector. If two original vertices have the same mapped index, they are in the same SCC. Conversely, different IDs correspond to different SCCs. This provides constant-time group equality tests after the O(n) mapping step.

For any original cross-component edge u→v, a directed path from u to v exists: the edge itself. The documented topological ordering therefore implies id[u]<id[v]. Thus we can construct the component graph and safely iterate IDs forward for propagation toward successors, or backward for recurrence values that depend on successors. We need no extra topological sorting step.

Consider maximum once-collected reward with nonnegative vertex weights and unrestricted walks. Mutual reachability lets any visited SCC collect all its weights before choosing an outgoing edge. Components never repeat along a projected walk, since the condensation is a DAG. Therefore the reward objective reduces to maximum sum along a path in the condensation. For each component c, start dp[c] at its own weight and consider weight[c]+dp[d] for each outgoing edge c→d. Processing indices from last to first ensures all successor DP values are already known. The result follows directly from the same induction proved in lesson 3.

This proof illustrates the division of responsibility when using an algorithm library. The group partition and topological order are supplied by the SCC API. The reward aggregation, condensation arcs and recurrence are our own algorithm. It is still necessary to establish their correctness under the original task assumptions.

Do not assume stronger ordering properties than the public contract. If there is no path between two groups, their relative order may be whichever topological order the implementation produces. If a task requires groups sorted by their smallest vertex, sort a separate output copy rather than destroying the IDs used by a topological DP.

### What it costs

The total cost of building the graph and calling scc() is O(n+m). The result contains n original vertex IDs plus the group vector overhead. The mapping step needs O(n) time and an array of n integers.

When we save every original arc, that adds O(m) memory. The condensation can have at most m arcs when multiplicities are retained. Computing component weights and the reverse-order maximum reward recurrence takes O(n+m) additional time. The complete solution remains linear.

A library implementation's formal complexity does not specify every constant factor or guarantee the same behaviour on every build environment. The caller still needs a compatible C++ compiler and available ACL headers. The AtCoder environment commonly provides ACL; for another contest or local compiler, check its permitted libraries and include configuration. The self-contained Kosaraju and Tarjan implementations in the earlier lessons provide alternatives when ACL is unavailable.

### C++20 code

The first example reads n and m followed by the directed edges. It calls ACL once, creates a component ID mapping and prints the number of components followed by one ID per vertex.

{{code: GR-07/acl_example.cpp region=acl}}

This output is for an exercise asking for IDs; a task asking for groups as lists instead may require printing the size of each inner vector and the member IDs. Read the exact output contract. The stored edges in this example also show where to preserve the input if later building the condensation. The simple ID-mapping task alone does not need to store them after adding them to the SCC graph.

The next implementation solves the reward problem with ACL rather than the self-contained decomposition. It reads rewards first, then the directed edges. The library's topological group order permits decreasing-index DP.

{{code: GR-07/acl_reward.cpp region=acl_dp}}

The code uses signed 64-bit reward sums as in lesson 3. It intentionally retains parallel component arcs because a maximum recurrence is unaffected by duplicate choices. The algorithm assumes all rewards are nonnegative and that walking through a vertex more than once is allowed.

If you compile locally, include the ACL distribution root in the compiler's include search path. The header atcoder/scc resolves relative to that root. The practice code is independently tested with the upstream public header and its dependencies, and the algorithmic reference code in the topic can run without the external library.

### Example problem E1

**Print the SCC groups in topological order.** Given a directed graph, output the number of SCCs. On each subsequent line, print the size of one SCC followed by its members. Every original vertex appears exactly once. For any directed route between distinct groups, the source group must be listed before the destination group.

This matches the ordering of ACL's result. Construct the graph, insert each arc exactly as given, call scc() and print the outer vector in its returned order. The vertices inside each group can be printed in their given order unless the statement explicitly requests a particular sorting.

For the five-vertex sample, one output is three lines of groups beginning with their sizes: 2 0 1, 2 2 3 and 1 4. The component count three appears before them. Swapping the two members of the first group is allowed, but moving the singleton group 4 to the beginning would violate the required order because it is reachable from the other two groups.

A robust checker can independently calculate mutual reachability for small graphs, as in lesson 1. Verify that every vertex appears exactly once, each pair sharing a group is mutually reachable, and no pair in distinct groups is mutually reachable. Then scan every original cross-group edge and confirm that its group index increases. This edge check is sufficient for the path-order requirement because any path through several distinct groups is a sequence of increasing cross-group edges.

For the reward application, compare ACL-based output with the self-contained Kosaraju reward solution on random graphs. To check the reduction itself, compare both with an independent small visited-mask oracle. Two implementations of SCC could agree while both application solutions share a flawed reward recurrence, so independent checking of the objective is useful.

A good final exercise is to write an SCC adapter that returns your own Components structure from an ACL group list. Then the same condensation and DP code can operate with either the library or your tested self-contained implementation. This separates the graph partition interface from the rest of the problem without assuming that component IDs are canonical.

### Where the picture breaks

A library interface abstracts the SCC algorithm, but does not automatically solve the whole graph problem. It returns sets of vertices in a topological ordering, not shortest paths, cycle lengths, original edges or component reward aggregates. The ordering guarantees also do not imply numerical sorting of the original vertex IDs.

### Mistakes and misconceptions

> [!watch] Adding the opposite arc as well
> For the arc `0→1`, a habit from undirected graphs adds `1→0` too. ACL then reports one group {0, 1} instead of two. Each input arc is exactly one call of `add_edge(u, v)`.

> [!watch] Passing vertex numbers from 1
> With `scc_graph g(3)` the valid vertices are 0, 1 and 2. The input arc `2 3` passed unchanged stops the program with a failed assertion, or reads outside the array in a build without assertions. Subtract 1 from both ends when you read, and add 1 when you print.

> [!watch] Expecting sorted members
> The group {0, 1} may come back as `[1, 0]`. If the statement wants the vertices in increasing order, a program that prints them directly fails on some inputs only, which is hard to spot. Sort each group before printing.

> [!watch] Sorting the list of groups
> Sorting the outer vector, for example by smallest vertex, destroys its topological order. For the single arc `2→0` ACL returns {2} before {0}; sorted, {0} comes first and a DP along the list reads values that are not ready. Sort inside the groups only.

> [!watch] Throwing the arcs away after the call
> `scc()` returns the members of the groups, not the arcs between them. For "how many groups have no incoming arc?" you must go through all arcs again and compare `id[u]` with `id[v]`. Keep them in your own vector.

> [!watch] Reading `groups[v]` as "the group of vertex v"
> `groups[2]` is the third **group**, not the group of vertex 2. In the example it is {4}, while vertex 2 lies in group 1. Fill `id[v] = c` with a double loop over the groups, then use `id[2]`.

> [!watch] Relying on a header that the judge does not have
> Your program compiles at home and gets a compile error on a judge without ACL: "atcoder/scc: No such file". Check the judge's page first. Otherwise expand the header into your source file, or paste your own Kosaraju.

### Check yourself

What header exposes the public SCC graph?

<details class="answer">
<summary>Use the ACL include path.</summary>

`atcoder/scc`, used as `#include <atcoder/scc>`. The class is called `atcoder::scc_graph`.

</details>

What does add_edge(u,v) insert?

<details class="answer">
<summary>Is it directed?</summary>

One arc from u to v, and nothing in the other direction. For a two-way road you call it twice.

</details>

What does scc() return?

<details class="answer">
<summary>Consider outer and inner vectors.</summary>

A list of components in topological order: edges lead only from earlier to later ones. Each component is a list of its vertices.

</details>

Is the order of members inside a group guaranteed?

<details class="answer">
<summary>Check the API contract.</summary>

No. The documentation fixes only the order of the components. If the output needs sorted members, sort each list yourself.

</details>

For a cross-component edge u→v, which ID is smaller?

<details class="answer">
<summary>Use the returned group index.</summary>

`id[u] < id[v]`, because the returned list is topological: an arc between two groups always leads to a later one.

</details>

Why retain the original edges for a reward DP?

<details class="answer">
<summary>What does scc() omit?</summary>

The SCC result gives groups but not condensation arcs, so we reconstruct cross-group edges from the saved input.

</details>

### Change one thing

Suppose the task wants to output groups sorted by their smallest original vertex while also running a topological DP. Keep the original groups and ID mapping for the DP. Make a separate list of groups for the output and sort that list by each group's smallest member. The output order and the DP order then satisfy their different contracts.

### Variants and extensions

ACL's SCC interface is also a useful building block for application-specific dependency and reachability algorithms. Its separate two_sat interface handles Boolean implication constraints directly and belongs to the 2-SAT topic. When you need low-link internals or explicit control over iterative stack behaviour, use your self-contained reference algorithm.

{{trace: GR-07/08.trace.md}}

### Quick recap

Create an atcoder::scc_graph, insert directed edges and call scc(). The result contains every vertex in one SCC and lists groups in topological order. Map vertices to group IDs, retain edges when building a condensation, and use the documented ordering for reverse-topological DP. Individual member order is unspecified.
