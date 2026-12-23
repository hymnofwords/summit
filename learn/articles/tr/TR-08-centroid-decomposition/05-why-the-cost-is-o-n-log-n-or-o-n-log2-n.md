---
id: TR-08.05
title: "Why the cost is O(n log n) or O(n log² n)"
level: L6
hard: true
prereqs: [TR-08.04]
cues: ["why the cost is O(n log n) or O(n log² n)"]
---

> [!story]
> Two solutions labelled centroid decomposition can have different runtimes. One counts exact-distance paths in O(n log n). Another counts distance ranges in O(n log^2 n), and a dynamic nearest-marked solution has logarithmic queries but logarithmic-squared toggles. The decomposition contributes one logarithmic factor because every recursive component shrinks. The local work inside each level determines whether another factor appears.

### The picture

> [!picture]
> Imagine auditing a sequence of balanced districts. Every year a district splits into smaller districts, and each resident appears in at most one district report that year. If checking a report takes time proportional to its population, the total yearly work is linear. If checking each report requires sorting all its residents, the yearly work can be a linear-logarithmic amount.
>
> | In the situation | In the method |
> |---|---|
> | Year | Centroid decomposition depth |
> | District population | Component size m |
> | Residents in disjoint districts | Sum of component sizes at a level |
> | Work per report | Cost of local processing |

![At each decomposition level components are disjoint, and their maximum size halves from the previous level.](img/05.svg)

### The idea in plain words

Centroid decomposition has two independent cost questions. How many levels can there be, and how much work happens at one level?

A centroid splits every live component into components whose sizes are at most half its own size. That gives O(log n) levels. At each fixed depth, live components are disjoint. Their total number of vertices is at most n.

If the algorithm processes a component of size m in O(m), then the total work at one level is O(n). Across logarithmically many levels it becomes O(n log n).

If processing a component takes O(m log m), the sum at one level is at most O(n log n). Across the levels it becomes O(n log^2 n).

But there is another useful accounting method. Instead of summing levels, charge each vertex for participating in its containing component. Every vertex participates in at most O(log n) components. If each participation requires constant work, total work is O(n log n). If it requires O(log n) work, total is O(n log^2 n).

These viewpoints also explain the cost of dynamic updates using ancestor lists. Each update or query visits only logarithmically many centroids. The cost at each centroid determines the final per-operation bound.

### A tiny example by hand

For a fifteen-vertex chain, choose the middle vertex as centroid. The two surviving components each have seven vertices. Each seven-vertex component splits into two components of size three, and each size-three component splits into two singletons.

| Decomposition level | Component sizes | Total live vertices |
|---:|---|---:|
| 0 | 15 | 15 |
| 1 | 7,7 | 14 |
| 2 | 3,3,3,3 | 12 |
| 3 | 1,1,1,1,1,1,1,1 | 8 |

If each component is processed in linear time, the number of vertex participations is 15+14+12+8=49. There are four levels, and every level contains at most fifteen vertices. Thus 49 is bounded by 15*4=60.

A vertex that is chosen as the initial centroid participates once. A vertex chosen at the last level participates in four nested components. The decomposition does not repeat the full fifteen-vertex tree for every recursive call.

Now imagine a star with fifteen vertices. Removing its centre leaves fourteen singletons. The total vertex participations are fifteen plus fourteen, or twenty-nine. There are only two levels. The logarithmic height bound is a worst-case guarantee, not a statement that every tree has that many levels.

> [!pause] Why is a recurrence like T(m)=T(m/2)+O(m) inadequate as a description for the full decomposition?

There can be several surviving components at each step. The algorithm processes all of them. The relevant recurrence sums their costs, with their sizes adding to at most m-1 and each at most m/2.

### Why the cost bound works

Let C_i be the set of live components at decomposition depth i. For each component C let m(C) be its number of vertices. The components in C_i are disjoint, so their sizes sum to at most n. Every component at depth i has size at most n/2^i.

A component remains nonempty only if n/2^i >= 1, so i <= floor(log2 n). Including the initial level, there are at most floor(log2 n)+1 levels.

Suppose the local work is bounded by A*m(C) for a fixed constant A. Summing over one level gives at most A*n. Across all levels the bound is A*n*(floor(log2 n)+1), hence O(n log n).

If local work is bounded by A*m(C)*log(m(C)+1), the logarithm is at most log(n+1), so one level costs at most A*n*log(n+1). Multiplying by the number of levels gives O(n log^2 n).

This proof does not require all component splits to be exactly balanced or binary. A centroid can create many components. It needs only the halving upper bound and the disjointness of components at each level.

### Adjacency scans and blocked edges

An implementation may inspect the original adjacency list of a vertex even when some neighbours have already been blocked. So it is useful to be precise about the actual traversal cost.

At a decomposition level, every currently live vertex belongs to exactly one component. Each collection traversal examines its adjacency entries a constant number of times. A blocked edge may be inspected and skipped, but its entry was already part of the vertex's original degree. The sum of all original degrees is 2(n-1). Thus scanning all live vertices' original adjacency entries once at a level costs at most O(n).

The implementation also scans neighbours to choose the centroid and collect grouped distances. These add a constant number of scans at each level. Therefore the complete decomposition construction remains O(n log n).

> [!picture]
> Imagine each original vertex carrying a fixed number of inspection tickets, one per adjacent road. During a level, its district auditor can inspect its tickets, including closed roads. Since a vertex appears in at most one district at that level, the total ticket count never exceeds the original degree sum.
>
> | Ticket detail | Complexity accounting |
> |---|---|
> | Road already closed | A blocked neighbour check |
> | Tickets at one vertex | Degree in original tree |
> | All tickets in one level | At most 2(n-1) |

### Applying the bound to exact paths

The exact-length counter allocates a frequency vector of size m for one component. It visits every recorded branch distance once to count complements and once to insert. The local work is O(m), including initialising the vector.

If we instead allocated and zeroed a vector of length n for every chosen centroid, a star would produce n-1 singleton components. Initialising n cells for each singleton would already cost quadratic time. Sizing the vector to m is part of the complexity guarantee.

In the implemented exact counting method, when k>=m the entire component can be skipped. When k>0 and k < m, every accessed complement k-d lies in the frequency vector. This ensures the array is both bounded and safe.

The decomposition construction and exact counting each cost O(n log n). Sequential phases add together and preserve O(n log n), because a constant number of phases with the same bound still has that bound.

### Applying the bound to range path counting

For a component of size m, the all-distance list has m entries. Its branch groups together have m-1 entries. Sorting the combined list costs O(m log m). Sorting each branch costs at most O(b log m) for branch size b; summing their sizes gives at most O(m log m).

Counting pairs with a two-pointer sweep after sorting is linear. Computing two thresholds doubles the local sorting and sweep costs by a constant factor. Building the combined list and subtracting group contributions also remain within O(m log m).

Across all decomposition levels this becomes O(n log^2 n). We cannot claim O(n log n) for this sorting-based implementation because a new list is sorted at many levels.

> [!pause]
> If the exact method stored distances in an ordered map and performed one logarithmic lookup and insertion per distance, what overall bound would result?

Each component would require O(m log m) map work, giving a conservative O(n log^2 n) total. The dense frequency array avoids that extra factor for bounded unit-edge distances.

### Applying the bound to nearest marks

Each vertex's anc list corresponds to its unique branch of decomposition components. It contains one record per centroid encountered, so its length is O(log n).

For insertion-only marking, updating best[c] is one comparison at each ancestor. Marking costs O(log n). A nearest query reads best[c] and adds distances for every relevant record, also O(log n).

For toggles, every ancestor receives one multiset insertion or removal. A multiset operation is O(log n) in its size, which is at most n. Multiplying by the O(log n) records yields O(log^2 n) toggle time. Reading begin to get the smallest entry is constant time, so nearest queries remain O(log n).

If distances were calculated on demand with a logarithmic LCA routine for each centroid ancestor, every query would gain another logarithmic factor. Storing original distances in anc records moves that repeated work into the O(n log n) preprocessing.

### What memory does the implementation use?

The centroid parent and scratch arrays are each length n. The number of ancestor-distance records is at most n*(floor(log2 n)+1), giving O(n log n) storage. The groups lists collectively contain one distance per non-centroid vertex in each live component, also O(n log n).

When n=200,000, there are at most eighteen records per vertex under the halving bound. A pair of two int values generally occupies eight bytes, so the raw ancestor records can be around 28.8 million bytes at this upper bound. Group distance entries add up to about 14.4 million bytes. Vector allocation and capacity overhead, original adjacency lists and other arrays require additional memory.

For toggle queries, active multisets can hold O(n log n) entries and have higher per-entry overhead than raw integers. If the problem only asks for insertions, the minimum-array version saves this storage. If path counting is the only required task, process each centroid's groups immediately and discard them rather than retaining all lists.

The implementation chooses to retain both groups and ancestor distances so the lessons and reference programs can share one decomposition. Problem-specific versions can omit data not needed by that operation.

### C++20 code

{{code: TR-08/centroid.hpp region=build}}

The construction uses explicit stacks for collecting distances within a current component. It uses recursive calls only for the balanced decomposition itself, whose depth is O(log n). It records one ancestor pair for every vertex touched and one distance per surviving branch vertex.

{{code: TR-08/centroid.hpp region=exact}}

The exact counting version creates a length-m frequency array and performs two linear scans of each branch. This is the O(m) local work analysed above.

{{code: TR-08/centroid.hpp region=range}}

The interval version uses sorting and two-pointer sweeps. That changes the local bound, while the balanced decomposition structure remains exactly the same.

### Example problem E1

A contest provides a tree with n=200,000 vertices. The first task asks for all unordered pairs at exact distance K. The second asks for all pairs with distances in [L,R]. A third task gives 200,000 operations toggling rescue stations and querying the nearest active one.

For the exact path task, use the bounded frequency approach. It performs O(n log n) total work. A frequency index represents a distance smaller than the component size, and each array is allocated to that size.

For the interval task, sorting each component and branch list is an O(n log^2 n) method; measure constants against the actual time and memory limits. An alternative tailored solution might avoid repeatedly sorting lists, but needs its own proof and implementation.

For the toggle task, build ancestor records once, then use the multiset approach. The overall time is O(n log n + q log^2 n) in the worst case when every operation is a toggle, with queries themselves costing O(log n). If operations only add marks, replace multisets with minimum arrays and the total becomes O((n+q) log n).

In all three tasks, test a chain and a star. The chain exercises the largest possible original tree depth and many decomposition levels. The star exercises a large number of singleton calls, many equal distances and high-degree adjacency scans. Both have known answers for exact distances, range distances and marked queries.

There is no single guaranteed complexity for everything built with centroid decomposition. Establish the local work and storage for the concrete method, then apply the balanced level argument.



### Where the picture breaks

A district report might contain one complicated computation whose cost is not proportional to population. Similarly an algorithm inside a centroid component could be quadratic in its size. The halving property alone does not make such work linear-logarithmic. Count the actual local operations.

### Mistakes and misconceptions

> [!watch] Following only one child component
> For the chain of 15 you might count 15 + 7 + 3 + 1 = 26. But both parts of 7 are processed, and all four parts of 3. Per level the work is up to 15, 14, 12 and 8. Add up whole **levels**, not one branch.

> [!watch] Assuming `n` vertices at each level
> At the second level only 14 of 15 vertices are alive, at the last one 8. The removed centroids are gone. For the bound `O(n log n)` "at most `n`" is enough. For an exact count, use the real sums.

> [!watch] Confusing decomposition depth with original tree height
> A chain with 1023 vertices has the height 1022 if it hangs from one end. It is easy to fear 1022 levels. But the centroid is the middle, and the pieces have 511, then 255, and so on: 10 levels. The search **inside** a piece can still be deep, so watch the recursion there.

> [!watch] Resetting n frequency cells at each centroid
> A star with 100,000 vertices falls apart into 99,999 single vertices after the first step. Each of them is a piece and a centroid. Clearing 100,000 cells every time costs `10^10` steps for almost no work. Clear only as many cells as the piece is large.

> [!watch] Calling sorting-based counting O(n log n)
> There are about 17 levels for `n = 10^5`, and on each level lists with together `n` entries are sorted. Sorting brings a second factor of about 17. So it is `O(n log² n)`, about `3·10^7` steps. That is usually fine, but the estimate matters for `n = 10^6`. Counting arrays avoid the second factor.

> [!watch] Forgetting the cost of the multiset
> Marking a vertex changes one multiset at each of about 17 levels. Each change costs another `log n`. So a toggle takes `O(log² n)`, not `O(log n)`. For 10^5 toggles that is about 3·10^7 steps, still fine.

> [!watch] Computing distances with the LCA in each query
> A query looks at about 17 centroids. If each distance needs an LCA with binary lifting, that is another factor of 17. Store the distance to each centroid while building: `n log n` numbers, and then each is read in one step.

### Check yourself

What is the sum of component sizes at one depth?

<details class="answer">
<summary>They do not overlap.</summary>

At most `n`. The components of one depth do not overlap.

</details>

Why are there only O(log n) levels?

<details class="answer">
<summary>Every surviving component is at most half.</summary>

Repeated halving reaches one after at most logarithmically many splits.

</details>

What total follows if processing m vertices costs O(m)?

<details class="answer">
<summary>Multiply per-level work by levels.</summary>

`O(n log n)`: at most `n` per level and about `log n` levels.

</details>

What if the local algorithm sorts m elements?

<details class="answer">
<summary>Sorting adds log m.</summary>

`O(n log² n)`: the sorting adds a factor `log n` at each level.

</details>

Why does scanning blocked neighbours not break O(n) per level?

<details class="answer">
<summary>Use original degrees.</summary>

All live vertices of a level together have at most `2(n-1)` neighbours in their lists. Blocked ones are part of this number.

</details>

What is the per-query nearest-marked time with cached distances?

<details class="answer">
<summary>Scan centroid ancestors.</summary>

`O(log n)`: one stored distance and one stored minimum for each centroid above.

</details>

When can all group distances be discarded?

<details class="answer">
<summary>Think about online needs.</summary>

When all questions are known before, and each piece adds its share at once. Later questions, as in [[TR-08.04]], need the lists.

</details>

### Change one thing

Modify exact counting to use an ordered map of distance counts rather than a bounded vector. Each complement lookup and insertion now costs O(log m), so the local bound changes to O(m log m). The decomposition is unchanged, but the total bound becomes O(n log^2 n).

### Variants and extensions

The same level accounting applies when local work is proportional to original adjacency entries or another quantity that sums linearly over disjoint components. For non-unit weighted distances, consider sparse frequency structures instead of indexing by an enormous path length. Include their lookup costs in the bound.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-08/05.trace.md}}

### Quick recap

Balanced components give O(log n) levels and disjoint components give O(n) total size at each level. Linear local processing yields O(n log n); sorting or logarithmic operations per element can add another logarithmic factor. Cached centroid distances support logarithmic ancestor scans.
