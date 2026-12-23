---
id: TR-08.04
title: "Nearest-marked-node queries"
level: L6
hard: true
prereqs: [TR-08.03]
cues: ["nearest-marked-node queries"]
---

> [!story]
> A tree-shaped road network has rescue stations that can be activated and deactivated. After every change, a query asks for the distance from a specified vertex to the nearest active station. Running a new search for every query could visit all vertices, and precomputing all n squared distances is impractical. A centroid tree gives each vertex only logarithmically many checkpoints through which to maintain useful distance summaries.

### The picture

> [!picture]
> Imagine rescue offices maintaining lists of active stations in their delegated districts. A caller can consult every office on the chain of offices responsible for its location. For each one, estimate the route through that office by adding the caller's distance to the office and the closest station's distance from the office. At least one consulted office lies on the caller's true shortest route to a nearest station.
>
> | In the situation | In the method |
> |---|---|
> | Delegated office | Centroid ancestor c |
> | Caller-to-office distance | dist(u,c) in original tree |
> | Office's nearest active station | Smallest stored distance at c |
> | Best consultation result | Minimum over centroid ancestors |

![A marked vertex contributes to every centroid ancestor, and a query checks the same ancestor chain.](img/04.svg)

### The idea in plain words

For every vertex u, the decomposition stores the list of centroids whose active component contained u. This list has logarithmic length and includes u itself. Each record includes the real original-tree distance from u to that centroid.

When a station x becomes marked, update information at every centroid in x's list. A centroid c then knows the smallest distance to any marked vertex whose list contains c. For insertion-only marking, one minimum value per centroid suffices.

To query a vertex u, inspect every centroid in u's list. At each c, combine the distance from u to c with c's smallest stored distance. Choose the smallest candidate.

Why is this enough? For any pair of vertices u and x, a centroid chosen during their common decomposition branch eventually separates them or equals one endpoint. That centroid lies on their unique original path. Both vertices' ancestor lists include it. At that centroid the route through c has exactly their true distance.

Queries through other centroids may overestimate the distance, but cannot underestimate it by the triangle inequality. Taking the minimum therefore finds the exact nearest distance.

### A tiny example by hand

Use the original seven-vertex tree with edges 0-1,1-2,2-3,2-4,4-5,4-6. The centroid root is 2. Centroid parents are [2,0,-1,2,2,4,4].

Start with no marked vertices. Query 6 returns -1 because none of its centroid ancestors has a marked station entry.

Mark vertex 0. Its ancestor records are (2,2) and (0,0), because its original distance to 2 is two. Store distance two at centroid 2 and distance zero at centroid 0.

Query vertex 6. Its ancestor records are (2,2), (4,1), (6,0). The only nonempty summary among them is at centroid 2. Candidate total is 2+2=4, which is the length of original path 6-4-2-1-0.

Now mark vertex 5. Its records are (2,2), (4,1), (5,0). At centroid 2 the least distance stays two. At centroid 4 it becomes one. At centroid 5 it becomes zero.

| Query at 6 via centroid | Distance from 6 | Minimum marked distance | Candidate |
|---|---:|---:|---:|
| 2 | 2 | 2 | 4 |
| 4 | 1 | 1 | 2 |
| 6 | 0 | absent | none |

The nearest marked vertex is now 5 at distance two. If vertex 6 itself becomes marked, its own centroid record gives candidate zero.

> [!pause]
> If you deactivate vertex 5 while 0 remains marked, can you keep using the stored minimum one at centroid 4?

No. The value one refers to a station that is no longer active. Deactivation requires a structure that can remove contributions and reveal the next minimum.

### The precise insertion-only method

For every centroid c, initialise best[c] to an infinity sentinel. Each vertex u has precomputed anc[u], a list of pairs (c,d) where c is a centroid ancestor and d is the original distance.

To mark x, loop over anc[x] and replace best[c] by min(best[c],d).

To query u, initialise ans to infinity. For each (c,d) in anc[u], if best[c] is finite, set ans=min(ans,d+best[c]). Return -1 if ans remains infinity and ans otherwise.

Marking an already marked vertex causes no change under this minimum update, so repeated insert commands are harmless.

The method assumes marked vertices remain marked forever. If the task includes unmarking or toggling, use the multiset version below.

### Why the nearest distance is correct

Let S be the set of marked vertices. At every centroid c, best[c] equals the minimum dist(c,x) over marked x whose ancestor list contains c. This holds initially because S is empty, and marking x updates exactly the entries to which it contributes.

Consider a finite candidate produced at c for query u. There exists some marked vertex x represented in best[c], with candidate dist(u,c)+dist(c,x). The unique route u-to-x has length at most that sum. Therefore candidate >= dist(u,x), which is at least the distance from u to its nearest marked vertex. No candidate can be smaller than the true optimum.

Now suppose S is nonempty and choose a nearest marked vertex x*. Consider the first centroid c that separates u and x* in their common live component or equals one of them. Both ancestor lists contain c, and the original path between u and x* passes through c. Thus dist(u,c)+dist(c,x*)=dist(u,x*).

Since x* contributes to best[c], best[c]<=dist(c,x*). The query at c produces a candidate at most dist(u,c)+dist(c,x*), which equals the true optimum. Combined with the previous lower bound, that candidate is exactly the optimum, and the minimum over all candidates is also exact.

If u=x*, then the centroid selected when u itself becomes a centroid appears in both lists with distance zero. This gives the same argument.

> [!picture]
> A route passing through an office can take a detour, which is why arbitrary office estimates may be too large. The first centroid that separates the caller and its nearest marked station lies directly on their original road route.
>
> | Office type | Distance relationship |
> |---|---|
> | Any common centroid | Candidate is at least the direct path length |
> | First separating centroid | Candidate can attain the direct path length |

> [!pause] Why is it safe to take the minimum even when some candidates correspond to a detour?

Every candidate is at least the true nearest distance, and at least one candidate achieves that exact distance. The minimum therefore cannot be too small or too large.

### Supporting toggles

For each centroid c, maintain a multiset of original distances from c to every currently marked vertex whose ancestor list contains c. Also store marked[u], a Boolean recording whether u is currently marked.

When toggling a previously unmarked vertex x, insert its distance into each corresponding multiset. When toggling a marked vertex, find one copy of each distance and erase that iterator. Flip marked[x] afterwards.

A multiset is needed because different marked vertices can be the same distance from c. Suppose two leaves both lie one edge from centroid c. The multiset includes two copies of one. Deactivating one leaf must remove only one copy. Erasing by key would remove every matching distance, accidentally losing the other leaf's contribution.

The query is the same minimum over ancestor records. Instead of best[c], read the smallest element of bag[c] if it is nonempty. The proof remains identical, because the smallest multiset element is exactly the minimum over currently marked vertices.

### What it costs

The ancestor lists are built in O(n log n) time and memory. There are O(log n) records per vertex. For insertion-only marks, each update compares two integers per record and each query scans the records once. Both operations cost O(log n).

For toggles, each record requires insertion or removal in a multiset, taking O(log n) worst-case time. Thus toggling costs O(log^2 n). Querying the smallest multiset element via begin is constant time, so querying still costs O(log n).

At worst every vertex is marked and contributes O(log n) distances, giving O(n log n) stored multiset entries. The individually allocated tree nodes have noticeable memory overhead, which can matter at n=200,000. If only insertion is required, the minimum array is much smaller.

Original distances are at most n-1, so their pairwise candidate sums are at most 2(n-1). The INF sentinel in the code is much greater than that for these constraints. The code checks for a finite entry before adding it to avoid unnecessary sentinel arithmetic.

### C++20 code

{{code: TR-08/centroid.hpp region=insert_only}}

The object stores one integer best value per centroid. Each mark visits the precomputed records and keeps the smaller distance. The nearest function scans u's records, ignores absent best values and returns -1 if no candidate was finite.

{{code: TR-08/centroid.hpp region=marks}}

The toggling object uses one multiset per centroid and a marked Boolean per original vertex. When removing, the currently active status guarantees that one matching entry exists in every relevant multiset, because the matching insertion happened when the mark was activated.

Reading *bag[c].begin() gives the smallest stored distance to a currently active station. No traversal of the multiset is required.

### Example problem E1

A national park has a fixed tree of trails. Every checkpoint is initially unmarked. A command toggles whether a checkpoint has an active rescue point, and another command returns the closest active rescue point's distance or -1 if none exists.

Build CentroidTree, instantiate Marks, and process commands. The query receives an original label. The cached ancestor records already use that label, so no LCA calculation is needed per operation.

Test a star with centre 0 and leaves 1,2,3. Activate leaves 1 and 2. The centre's closest marked distance is one. Deactivate leaf 1. The centre must still report one because leaf 2 remains active. Query leaf 3 returns two. Deactivate leaf 2 and query leaf 3 again, returning -1.

This is a targeted test for multiset erase behaviour when equal distances occur. Also test toggling the same vertex twice and a nearest query from a currently marked vertex, which must return zero.

For a chain of 200,000 vertices, activate its two endpoints. A query at index u returns min(u,n-1-u). Deactivate one endpoint and all queries must now return distance to the remaining endpoint. This provides an independent large-case oracle.

If the problem begins with one premarked vertex, make the corresponding mark or toggle once immediately after constructing the object. The implementation here initially has no active vertices.



### Where the picture breaks

Some routes through consulted offices can be longer than the direct route. The nearest-query proof relies on the existence of a first separating centroid on the direct path. It does not assume every centroid ancestor lies on every path involving its vertex.

### Mistakes and misconceptions

> [!watch] Updating only the marked vertex itself
> You mark 0 and write "distance 0" into its own entry. A query from 6 looks at its centroids 6, 4 and 2, and none of them knows about 0. The meeting point is 2. Write the distance into **every** centroid above the marked vertex.

> [!watch] Measuring along the centroid tree
> Vertex 1 hangs below 0 there, and 0 below 2, so it looks two steps away from 2. In the original tree 1 and 2 are neighbours. The edges of the centroid tree are not roads. Store the real distances while building.

> [!watch] Taking the largest candidate
> Each centroid above offers a way: up to it and down to its nearest marked vertex. Some of these ways are detours. The right one passes the centroid where the two paths meet, and it is the **shortest** of all. Take the minimum.

> [!watch] Leaving stale minima after unmarking
> In the example tree, 0 and 5 are marked, and centroid 4 has stored the minimum 1 from vertex 5. Now 5 is unmarked, but the 1 remains. The query at 6 answers `1 + 1 = 2`, and the right answer is 4, to vertex 0. A single minimum cannot be undone. Keep a multiset at each centroid.

> [!watch] Erasing by value from a multiset
> Two marked vertices have distance 2 from the same centroid. `s.erase(2)` removes **both**, and the second one is forgotten. Write `s.erase(s.find(2))`, which removes a single entry.

> [!watch] No marked vertex at all
> Then every candidate is infinite. Adding a distance to it may overflow, and the program prints a huge or negative number. Test at the end whether a finite value was found, and print -1 otherwise.

> [!watch] Failing to record distance zero to self
> Mark vertex 6 in the example tree and ask at 6. The answer must be 0. If the list of centroids for 6 leaves out 6 itself, the best offer is the detour through centroid 4: `1 + 1 = 2`. Every vertex is a centroid at some level. Its own record `(6, 0)` belongs to the list.

### Check yourself

How many ancestor records does one vertex have?

<details class="answer">
<summary>Components halve at each split.</summary>

`O(log n)`: one for each level of the centroid tree in which it was alive.

</details>

If dist(u,c)=3 and best[c]=4, what candidate results?

<details class="answer">
<summary>Add the two original distances.</summary>

Seven: 3 to the centroid and 4 from there to its nearest marked vertex.

</details>

Which common centroid lies on the original path between two vertices?

<details class="answer">
<summary>Look at their first separation.</summary>

The first centroid that separates them, or that is one of the two. Up to this moment, both were in the same piece.

</details>

Can a candidate through another centroid underestimate their true distance?

<details class="answer">
<summary>Use triangle inequality.</summary>

No. It is the length of a real walk over that centroid, and no walk is shorter than the distance.

</details>

What should a query at a marked vertex return?

<details class="answer">
<summary>It can choose itself.</summary>

Zero. The vertex is its own centroid at some level, with distance 0.

</details>

Why can two equal multiset values not be removed together?

<details class="answer">
<summary>They may belong to different marked vertices.</summary>

Only one vertex is unmarked at a time. The other entry belongs to a different vertex and must stay.

</details>

What cost difference separates insertion-only and toggle updates?

<details class="answer">
<summary>Compare a minimum update and multiset update.</summary>

Insertion-only O(log n), toggling O(log^2 n). Both have O(log n) ancestor scans.

</details>

### Change one thing

In the seven-vertex example, mark only 0 and 5, then deactivate 5. Query vertex 6. Its only marked station is now 0 at distance four. At centroid 4, the multiset becomes empty because 5 was its sole marked contributor.

### Variants and extensions

For weighted trees with nonnegative edge weights, cache weighted original distances and use the same proof with the triangle inequality. If queries require the identity of the nearest station, store pairs (distance,vertex) in the multisets and define tie-breaking. If marks only become active, keep the best distance and corresponding label rather than a multiset.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-08/04.trace.md}}

### Quick recap

Every marked vertex contributes its distance to every centroid ancestor. Query the minimum of caller-to-centroid distance plus that centroid's closest marked distance. A first separating centroid attains the true nearest route, while all other candidates are safe upper bounds.
