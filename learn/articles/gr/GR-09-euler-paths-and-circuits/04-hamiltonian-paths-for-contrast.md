---
id: GR-09.04
title: "Hamiltonian paths for contrast"
level: L5
hard: false
prereqs: [GR-09.03]
cues: ["Hamiltonian paths for contrast"]
---

> [!story]
> A delivery planner has a different requirement: visit each junction exactly once, regardless of how many roads are left unused. This turns the route into a Hamiltonian path problem. The degree parity rules that helped us cover all roads do not decide whether such a vertex-once route exists. For small graphs, bitmask dynamic programming lets us share work among partial routes.

### The picture

> [!picture]
> Imagine a traveller holding a punch card with one space per town. Each visit punches that town's space, and a punched space cannot be used again. To understand which journeys can still continue, keep track of the punched set and the traveller's current town. Earlier route order can be forgotten once those two things agree.
>
> | In the situation | In the method |
> |---|---|
> | Punch-card slots | Graph vertices |
> | Punched set | Visited mask |
> | Current town | End vertex |
> | Valid next move | Edge to an unvisited vertex |

![Hamiltonian path dynamic programming records visited vertex sets and their possible last vertices.](img/04.svg)

### The idea in plain words

A Hamiltonian path visits every vertex exactly once. A Hamiltonian cycle visits every vertex once before returning to its starting vertex along an edge. The final repeated start closes the cycle.

Eulerian routes cover edges exactly once and can revisit vertices. Hamiltonian routes cover vertices exactly once and may ignore many edges.

This change in required coverage changes the problem's complexity. Testing whether a general graph has a Hamiltonian path is NP-complete as a decision problem, and no general polynomial-time algorithm is known. We can check a proposed route efficiently, but finding one may require exponential work.

For a small graph, one exact algorithm tries every possible vertex order. Dynamic programming improves on that by grouping partial routes according to their visited vertex set and last vertex. If two valid partial routes visit exactly the same set and finish at the same vertex, they offer the same unused vertices and possible next steps.

### A tiny example by hand

Consider an undirected graph with vertices 0,1,2,3 and edges 0-1,1-2,2-3,0-2. One Hamiltonian path is 0-1-2-3. Some partial routes are shown below.

| Visited set | Possible final vertices |
|---|---|
| {0} | 0 |
| {0,1} | 0,1 |
| {0,2} | 0,2 |
| {0,1,2} | 0,1,2 |
| {0,1,2,3} | 0,1,3 |

The full set can end at vertex 3 by following 0-1-2-3. It can end at 0 by following 3-2-1-0, and at 1 by following 3-2-0-1. It cannot end at 2, because vertex 3 has degree one and must be an endpoint of any Hamiltonian path. If 2 were the other endpoint, there would be no way to include both 0 and 1 without returning through 2.

Now consider a star with centre 0 and leaves 1,2,3. A path between any two leaves must pass through the centre. To visit three leaves you would need to pass through the centre more than once. Thus the star has no Hamiltonian path.

An Euler trail also fails in that star, but for a different reason: the centre has degree three and the three leaves each have degree one, giving four odd-degree vertices. There are graphs with Euler circuits but no Hamiltonian paths, and graphs with Hamiltonian paths but no Euler trails.

> [!pause] A complete graph on four vertices has degree three at every vertex. Does it have a Hamiltonian path?

Yes, any ordering of its four vertices gives a Hamiltonian path. Its four odd degrees prevent an Euler trail, showing that the Euler conditions do not decide the Hamiltonian question.

### The precise version

Let n<=20 and label vertices 0 through n-1. A bitmask of n bits represents a visited set. Define dp[mask] as an n-bit set of vertices that can be the final vertex of some path visiting every vertex in mask exactly once.

Initialise dp[1<<u] with bit u set for every possible start vertex u. Each singleton is a valid path.

Process masks in increasing numerical order. For every endpoint u whose bit is set in dp[mask], inspect outgoing neighbours v that are not included in mask. Set bit v in dp[mask OR (1<<v)].

At the full mask of all vertices, a nonempty endpoint set means a Hamiltonian path exists. Choose any endpoint and reconstruct backwards. If the current endpoint is u, remove u from the mask. Among the endpoints recorded in dp[smallerMask], choose one adjacent to u in the correct incoming direction. Such an endpoint must exist by the transition that created dp[mask]'s bit u.

Repeat until the mask is empty, then reverse the sequence of chosen endpoints. This reconstruction uses stored possibilities without needing one parent integer per state and endpoint.

### Why the DP works

Prove by induction on the number of vertices in a visited set. For a singleton {u}, the path consisting only of u is valid and ends at u. The initial states are therefore exact.

Suppose the states for smaller masks are exact. If the algorithm adds endpoint v to dp[newMask], it found a valid old path ending at u and an edge u->v with v not yet visited. Appending v preserves the property that every vertex in the new set is visited exactly once. Thus every recorded endpoint corresponds to a valid path.

Conversely, consider any valid path covering a set of at least two vertices and ending at v. Let u be its penultimate vertex. Removing v leaves a valid path covering the smaller mask and ending at u. By induction u is recorded in the appropriate old state, and the edge u->v is legal. The transition therefore records v for the full set of that path.

So the DP represents every possible endpoint and only valid endpoints. Processing numerical masks increasingly works because adding a previously absent bit always increases the integer value of the mask.

Reconstruction reverses these same transitions. Every selected predecessor is an endpoint of a valid smaller-mask path and has the required incoming edge to the current vertex. Removing the endpoint at each step reduces the number of set bits by one. The recovered sequence therefore contains each requested vertex exactly once and consecutive vertices are adjacent.

### What it costs

There are 2^n masks and at most n possible endpoints per mask. Each endpoint can inspect up to n neighbours, giving a conservative O(2^n n^2) time bound.

An ordinary Boolean table with one entry per pair (mask,u) uses O(2^n n) cells. The implementation compresses the n endpoint flags into one uint32_t per mask when n<=20. This yields O(2^n) 32-bit words, about four million bytes for n=20, plus adjacency masks. The transition count remains exponential.

A backtracking implementation trying vertex permutations can require factorial time in the worst case. It may be faster on easy instances, especially with pruning, but has no guarantee of the same exponential DP bound.

The bitmask approach also handles directed graphs, using outgoing masks for transitions and incoming masks for reconstruction. Self-loops cannot add an unvisited vertex. Parallel edges between the same endpoints collapse into one adjacency bit because only vertex existence matters.

### C++20 code

{{code: GR-09/routes.hpp region=hamilton}}

The function creates outgoing and incoming bitmasks for each vertex. For an undirected input edge, it sets both orientations. The DP vector stores one bitmask of possible endpoints per visited mask.

Inside the transition loop, iterate through the currently possible endpoints by reading the position of the lowest set bit using std::countr_zero. Clear that bit with ends &= ends-1. Compute available neighbours as out[u] & ~mask. Because out[u] contains only valid vertex bits, the complement does not introduce out-of-range vertices.

Every available vertex extends the visited set and sets its endpoint bit. The full-mask endpoint check determines feasibility.

{{code: GR-09/routes.hpp region=trail_verify}}

For an Euler trail, this verifier checks every edge ID and covers all edges. A Hamiltonian witness verifier uses a different condition: its sequence has length n, every vertex label lies in range, no label repeats and each consecutive pair has a legal edge. Distinguishing the two checks catches a mistaken problem interpretation.

### Example problem E1

A researcher needs a route visiting every robot station exactly once in an undirected graph of at most twenty stations. The start and finish are unrestricted.

Build the adjacency masks, call hamilton and output NO if the optional result is empty. If it exists, output the recovered vertex order.

Try the chain 0-1-2-3. The path 0,1,2,3 is valid. Reversing it is equally valid. Adding edge 0-3 creates a Hamiltonian cycle as well. Removing edge 1-2 from the original chain disconnects it, so a full Hamiltonian path cannot exist.

For a required starting vertex s, initialise only dp[1<<s] with bit s. The rest of the recurrence stays the same. For a required finish t, require that bit t belongs to dp[fullMask], and reconstruct starting from t at the end.

For Hamiltonian cycle in a simple graph with n>=3, fix a starting vertex s, use the same fixed-start DP, and at the full mask choose an endpoint adjacent back to s. Reconstruct the path then append s to close it. Checking all possible starting labels is unnecessary for cycle existence because a cycle contains every vertex.

### Sufficient conditions for dense graphs

For simple undirected graphs with n>=3, Dirac's theorem states that degree at least n/2 at every vertex guarantees a Hamiltonian cycle. Ore's theorem states that if every nonadjacent pair u,v has degree sum at least n, the graph has a Hamiltonian cycle. Dirac's condition implies Ore's condition. These are sufficient conditions, not necessary tests: a large simple cycle has a Hamiltonian cycle despite having degree two at each vertex.

Here is the idea of the stronger Ore guarantee. Choose a longest simple path v1,...,vk. Every neighbour of either endpoint lies on this path, or it could be extended. If the endpoints are adjacent, the path closes into a cycle containing its k vertices.

Otherwise, consider the k-1 positions between successive path vertices. For each neighbour v(i+1) of v1, mark position i in one set. For each neighbour vi of vk, mark position i in another set. Their total number of marks equals degree(v1)+degree(vk), at least n>=k, which exceeds k-1. The two sets overlap at some i.

The corresponding edges v1-v(i+1) and vi-vk allow a cycle traversing v1 through vi along the path, jumping to vk and following the original path backwards to v(i+1), then closing at v1. This cycle contains all k vertices.

The Ore condition also ensures the graph is connected: vertices in different components would be nonadjacent with degree sum at most n-2, violating it. If the cycle covers fewer than n vertices, some outside vertex has an edge to a cycle vertex (take the first connecting edge from outside). Break the cycle at that point to form a path containing the additional outside vertex, contradicting maximality. Therefore k=n and the cycle is Hamiltonian.

This proof does not turn the general decision problem into a simple degree test. If the sufficient condition fails, a Hamiltonian cycle may still exist.



### Where the picture breaks

The punch-card model treats vertex visits as the required coverage. In other problems the state may need to remember additional information, such as fuel budget or a restriction on the ordering of previously visited vertices. Then the visited set and endpoint alone may not capture every legal continuation.

### Mistakes and misconceptions

> [!watch] Using Euler degree parity to decide Hamiltonian existence
> In the complete graph on four vertices, every degree is 3. Four odd vertices mean that there is no Euler trail. But 1, 2, 3, 4 is a Hamiltonian path. The two questions sound alike, but one is about edges and one about vertices. There is no simple degree test for "every vertex once" that always decides.

> [!watch] Forgetting the endpoint in the DP
> A triangle 0, 1, 2 has a tail from 2 to 3. The paths 0, 1, 2 and 0, 2, 1 cover the same set, but only the first one can go on to 3. If the table says only "this set is possible", it may allow the step from 1 to 3. Store the last vertex too.

> [!watch] Allowing a move to a set bit
> The mask does not change when you go back to a vertex that is already in it. In the star 0–1, 0–2, 0–3, the walk 1, 0, 2, 0, 3 covers all four vertices, but it visits 0 twice. No Hamiltonian path exists here. Allow only neighbours whose bit is 0.

> [!watch] Initialising only one arbitrary start for unrestricted paths
> The edges are 0–1 and 0–2. The path 1, 0, 2 covers everything, but a program that starts only at 0 answers "none", because from 0 you can visit only one side. If the statement fixes no start, set `dp` for each single vertex.

> [!watch] Looking only at "all vertices visited"
> In the example the full set can end at 0, 1 or 3. If the statement demands the end 2, the answer is no, although the full mask is not empty. Test the bit of the required end in `dp[full]`.

> [!watch] Taking a path for a cycle
> 0-1-2-3 visits all four vertices, but there is no edge from 3 to 0. So the graph has a Hamiltonian path and no cycle: vertex 3 has only one neighbour. For a cycle, fix the start and test the edge from the last vertex back to it.

> [!watch] Reading a sufficient condition backwards
> Dirac's theorem says: if every degree is at least `n/2`, there is a cycle. A ring of 10 vertices has degree 2 everywhere, far below 5, and is itself a Hamiltonian cycle. If the condition fails, you know **nothing**. Do not print "no".

### Check yourself

What does dp[mask] store in this implementation?

<details class="answer">
<summary>Remember the current endpoint.</summary>

A bitset of the possible last vertices of paths that cover exactly `mask`. One bit for each vertex replaces a whole row of the table.

</details>

Why process masks increasingly?

<details class="answer">
<summary>Adding a new bit increases the integer.</summary>

Each step adds a bit, so the new mask is a larger number. Going upwards, all sources are finished.

</details>

What is the time bound?

<details class="answer">
<summary>Count masks, endpoints and neighbours.</summary>

`O(2^n · n²)`, because each of the `2^n · n` states tries `n` next vertices. With a bit mask of neighbours, one factor `n` disappears.

</details>

How can a required start be enforced?

<details class="answer">
<summary>Change the singleton initialisation.</summary>

Set only the entry of this single vertex at the beginning. All other starts stay empty.

</details>

Does a five-leaf star have a Hamiltonian path?

<details class="answer">
<summary>A path can have only two endpoints and the centre cannot repeat.</summary>

No. Between two leaves you must pass the centre, and it may be visited only once. That is enough for two leaves.

</details>

What is the extra requirement for a Hamiltonian cycle?

<details class="answer">
<summary>Close the route.</summary>

The last vertex must also have an edge back to the start. So fix one start, and test this edge at the end.

</details>

### Change one thing

Change the four-vertex example by deleting the edge 2-3. Vertex 3 becomes isolated, so a Hamiltonian path visiting all four is impossible. An Euler circuit still exists on the triangle of the remaining non-isolated vertices.

### Variants and extensions

For a weighted minimum-cost Hamiltonian path or travelling-salesperson problem, store a best cost for each mask-and-last pair instead of only feasibility. This generally requires O(n2^n) stored costs. For specialised graph classes, structural theorems or direct constructions can avoid exponential DP.

{{trace: GR-09/04.trace.md}}

### Quick recap

Hamiltonian paths visit vertices once, while Euler trails cover edges once. The general Hamiltonian problem is hard, but bitmask DP records possible endpoints of each visited set and reconstructs an exact path for small n.
