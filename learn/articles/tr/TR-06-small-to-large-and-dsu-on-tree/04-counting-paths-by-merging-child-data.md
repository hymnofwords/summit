---
id: TR-06.04
title: "Counting paths by merging child data"
level: L6
hard: true
prereqs: [TR-06.03]
cues: ["counting paths by merging child data"]
---

> [!story]
> A hiking association wants to count every unordered pair of distinct checkpoints whose distance is exactly K edges. A route is determined by its endpoints because the road network is a tree. Trying every pair of endpoints can take billions of checks. We can count the pairs at their lowest common ancestor using collections of vertex depths. The challenge is making sure each pair is counted once, even while swapping the collections.

### The picture

> [!picture]
> Imagine organising meetings between visitors who arrive at a junction from different branches. Keep a ledger of visitors from branches that have already arrived, plus the junction's own visitor. For a new branch, pair each visitor only with compatible visitors in that existing ledger. Once these meetings are counted, join the new visitors to the ledger. Meetings within a single branch were handled at a lower junction.
>
> | In the situation | In the method |
> |---|---|
> | Junction | Lowest common ancestor u |
> | New branch's visitor collection | One child subtree's depth map |
> | Existing ledger | u and already processed children |
> | Compatible depths | Depths whose sum is K+2*depth[u] |

![Only endpoints from different child groups are paired at their lowest common ancestor.](img/04.svg)

### The idea in plain words

Root the tree arbitrarily. For two vertices a and b with lowest common ancestor u, their distance is depth[a]+depth[b]-2*depth[u]. If we require that distance to equal K, then their depths must sum to K+2*depth[u].

At u, start a depth-frequency map containing u itself. Every child's completed map records the depths of all its descendants. It also has already accounted for pairs whose lowest common ancestor lies inside that child.

When bringing a new child to u's accumulated collection, we need only count pairs with one vertex in the incoming child and one vertex in the accumulated part. Such pairs always have lowest common ancestor u. For each depth d from one collection, find the frequency of the complementary depth K+2*depth[u]-d in the other collection.

Multiply the two frequencies because each endpoint of the first depth can pair with every endpoint of the complementary depth. Sum these contributions before merging the maps.

To reduce work, scan the smaller map and perform lookups in the larger one. The direction of the scan does not matter: the two collections still represent disjoint vertex groups, and the complement condition is symmetric.

### A tiny example by hand

Use the six-vertex tree with edges 0-1,0-2,1-3,1-4,2-5. Root at 0. Depths in original label order are 0,1,1,2,2,2. Let K=2.

At vertex 1, its initial map is {1:1}. Merge child 3 with map {2:1}. The target sum is K+2*depth[1]=4. For depth 2, the complement is 2. The current map contains only depth 1, so there are no new pairs. The merged map becomes {1:1,2:1}.

Merge child 4 with map {2:1}. Its depth 2 needs a partner of depth 2. One exists from vertex 3. The new pair is {3,4}. Merge the counts to obtain {1:1,2:2}.

At vertex 2, merge its child 5. The pair {2,5} is one edge apart, so it does not contribute. Its completed map is {1:1,2:1}.

At vertex 0, begin with {0:1}. The target sum is two. Merge the map of 1. The two depth-two vertices 3 and 4 both pair with root depth zero. Add two pairs: {0,3} and {0,4}. The accumulated map is {0:1,1:1,2:2}.

Merge the map of 2. Its depth-one vertex 2 pairs with the existing depth-one vertex 1, contributing {1,2}. Its depth-two vertex 5 pairs with root 0, contributing {0,5}. Total answer is five.

| LCA | Merge | New pairs |
|---|---|---|
| 1 | child 3 | none |
| 1 | child 4 | {3,4} |
| 2 | child 5 | none |
| 0 | child 1 | {0,3}, {0,4} |
| 0 | child 2 | {1,2}, {0,5} |

> [!pause] Why must the two depth-two vertices from the same child be excluded when counting pairs at 0?

Their common ancestor is inside that child, so their actual distance is smaller than the sum of their depths measured from 0. Those pairs must be handled where their LCA lies.

### The precise version

Build a rooted tree with absolute depth values. Maintain a map bag[u] from absolute depth to the number of vertices at that depth in u's currently accumulated group. Maintain a single answer of type long long, initially zero.

Process vertices in reverse preorder. At u, initialise its map to contain the single pair depth[u] -> 1. Each child map is complete because children occur earlier in the reverse order.

For each child v, compare map sizes and swap ownership if bag[u] is smaller. For every key d with frequency cnt in the smaller map, find complementary key K+2*depth[u]-d in the larger map. If the key occurs with frequency f, add cnt*f to the answer. Only after finishing these lookups, iterate through the smaller map again to add its frequencies into the larger map. Clear the smaller map.

Every merge counts cross-group pairs at the current vertex u. Swapping ownership changes which group is scanned. It does not change that the two groups form the two sides of the same merge.

The function counts unordered pairs of distinct vertices. When K=0 there are no such pairs, so the correct result is zero. If the statement regards single-vertex paths as length-zero paths, add n for that separate case.

### Why it counts each path once

We need to show that every candidate counted represents a correct distance, and that every suitable pair is counted exactly once.

During a merge at u, the accumulated group includes u and entire child subtrees already processed at u. The incoming group is the subtree of one different child. Every vertex in these groups is distinct from every vertex in the other group. The unique path between any pair crossing the groups passes through u. Therefore their LCA is u, including when one endpoint equals u.

For a pair of depths d and e, the path length is d+e-2*depth[u]. The lookup e=K+2*depth[u]-d is therefore equivalent to requiring distance K. If a depth occurs cnt times and its complement occurs f times in the other group, exactly cnt*f unordered cross-group pairs satisfy that equation. Each distinct combination uses one endpoint from each group, so no pair is repeated within this lookup loop.

Now consider any unordered pair {a,b} of distinct vertices. Let u be their LCA. If one endpoint is u, their vertices first share an accumulated group when the child containing the other endpoint is merged into u. If both are descendants, they belong to different child subtrees of u. They first share a group when the later of those two child subtrees is merged.

At that particular merge the two endpoints are in opposite groups. Their depth condition is tested and the pair contributes exactly once if its distance is K. Before this merge their groups are separate, and after it no later merge places them on opposite sides again. Thus the method counts every suitable pair exactly once.

> [!picture]
> Visualise a pair of endpoint markers moving upward in separate child bags. At the first junction where their bags meet, their path crosses that junction. From then onward their markers travel together.
>
> | Marker event | Algorithm event |
> |---|---|
> | First meeting | Their LCA's cross-group merge |
> | Distance test | Lookup complementary absolute depth |
> | Travel together | Both vertices are in one accumulated map |

This also explains why querying and inserting must be separate loops. If we insert a depth from the incoming map before finishing its lookups, a later lookup can accidentally match two vertices from that same incoming group.

> [!pause] Suppose a child map contains depths 2 and 3, and at u the target sum is 5
> What could go wrong if you insert depth 2 before looking up depth 3?

The inserted depth 2 could incorrectly pair with depth 3 from the same child. Their LCA need not be u. Complete all cross-group counting before any insertion.

### What it costs

A merge scans the smaller map twice and performs logarithmic lookups and insertions in the larger map. The frequency map may contain fewer entries than its represented vertex mass. By the mass-charging argument from [[TR-06.01]], the total number of scanned entries is O(n log n). Thus the runtime is O(n log^2 n) with ordered maps.

Memory is O(n) outside the transient copies, which are also O(n). The maps hold absolute depths, all in the range zero to n-1, but storing one full n-length array per subtree would be quadratic. Sparse maps store only depths actually present.

An unordered pair count is at most n(n-1)/2. For n=200,000 this can be 19,999,900,000. Multiplication of two int frequencies can also overflow before being added to a long long. Cast one operand to long long before multiplying. The complement expression uses 2LL for the same reason.

### C++20 code

{{code: TR-06/merging.hpp region=paths}}

The outer loop starts a singleton depth map at each vertex. Unlike the query routine in the first lesson, this routine combines child maps directly at the parent. That lets it count pairs before joining each new group.

The two separate loops over bag[v] are important. The first performs read-only lookups into bag[u]. The second updates bag[u]. The swap can make bag[v] hold the previous accumulated group rather than the original child map, but they remain disjoint and the complement equation is symmetric.

Finally clearing bag[v] releases copied entries. Child pairs have already been counted earlier and do not need to be added separately.

{{code: TR-06/merging.hpp region=traversal}}

Depth is assigned when entering a child as parent depth plus one. That is absolute depth measured from the bookkeeping root. We do not need to shift any map keys while transferring them upward.

### Example problem E1

A transport network has 200,000 junctions and asks how many unordered pairs are exactly K roads apart. Use count_paths with the tree and required integer K.

Consider a star with n vertices and K=2. Every pair of different leaves is two edges apart, while centre-leaf pairs are one edge apart. The answer is (n-1)(n-2)/2. The code merges singleton maps of depth one at the centre. Each new leaf pairs with all earlier leaves via the depth-one complement, producing 0+1+...+(n-2).

For a chain of n vertices, exactly n-K unordered pairs are K edges apart when 1 <= K < n. For K >= n there are none. For K=0 the distinct-endpoint answer is zero. These simple shapes give independent maximum-size checks.

Notice that K may exceed the largest possible distance. A complementary key outside the stored depths will be absent, and find returns the end iterator without inserting anything. The answer remains zero.

If a task asks for every possible K simultaneously, repeatedly running this entire algorithm for all K gives too much work. Histogram convolution or other tree techniques may be needed. For a single K, the map merge performs only one lookup per scanned depth.



### Where the picture breaks

The meeting picture assumes every pair has one unique first meeting and a unique path through it. In a general graph, paths between endpoints may have multiple alternatives. The depth equation and LCA partition of pairs depend on the rooted tree.

### Mistakes and misconceptions

> [!watch] Taking `d + e` for the length
> Both ends have the depth 2, their meeting point has the depth 1. The path has 2 edges, not 4. The way from the root to the meeting point is counted twice: `d + e − 2 · depth`.

> [!watch] Counting pairs within one child
> Two leaves under the same child meet at the child, not here. If you count them at the parent too, the length is computed with the wrong meeting point. Pair only entries from **different** children, and the vertex itself.

> [!watch] Inserting while you are still asking
> Two vertices of the same child map have their meeting point deeper down. If you insert the first and then ask with the second, you count this pair here again. First ask with **all** entries of the child, then insert them all.

> [!watch] Counting depths instead of vertices
> Three vertices of depth 2 on one side and four of the matching depth on the other make 12 pairs. "Found: plus 1" counts one. Multiply the two frequencies.

> [!watch] Doubling the result
> Each pair is found once, when the later of the two child maps arrives. If you multiply by 2 "because (a, b) and (b, a)", you count ordered pairs. The task usually asks for paths, and a path has no direction.

> [!watch] Creating keys while asking
> `depths[x]` with a missing `x` inserts an entry with the value 0. The map grows with every question, and the choice "smaller into larger" is based on wrong sizes. Use `find`.

> [!watch] Multiplying frequencies in `int`
> A star with 100,000 leaves: half of them are already in the table, the other half arrives: `50,000 · 50,000 = 2.5 · 10^9`. The product overflows before it is added. Convert one factor to `long long`.

### Check yourself

Why does a pair with LCA u satisfy dist=d+e-2*depth[u]?

<details class="answer">
<summary>Follow both arms from u.</summary>

Each arm subtracts the LCA depth from the endpoint's depth.

</details>

At depth[u]=3 and K=5, what complement does d=4 need?

<details class="answer">
<summary>Solve 4+e=5+6.</summary>

7. The length is `d + e − 2 · depth = 4 + e − 6 = 5`, so `e = 7`.

</details>

What is the answer for a star with five vertices and K=2?

<details class="answer">
<summary>Choose two among four leaves.</summary>

6. The four leaves are 2 edges apart from each other, over the centre: `4 · 3 / 2` pairs.

</details>

Does swapping maps change which pairs are cross-group?

<details class="answer">
<summary>Only ownership changes.</summary>

No. The same two groups of vertices are paired, only their roles change.

</details>

What is the answer for K=0 when endpoints must be distinct?

<details class="answer">
<summary>Distances in the tree.</summary>

Zero: two different vertices are at least one edge apart.

</details>

Why are pairs counted at the LCA?

<details class="answer">
<summary>The first merge joining their groups happens there.</summary>

Each path has exactly one highest vertex. If it is counted there, and only when the two ends come from different groups, it is counted exactly once.

</details>

What happens if the complement is negative?

<details class="answer">
<summary>Absolute depths cannot be negative.</summary>

Nothing is found, and the contribution is 0. In a map this happens by itself. In an array, a negative index must be tested first.

</details>

### Change one thing

Change K from two to three for the six-vertex example. The qualifying unordered pairs are {1,5}, {2,3} and {2,4}. The new total is three. They are all counted while combining the two root child branches.

### Variants and extensions

For weighted edges, use weighted root distances in the same complement expression and check the numeric range. For a distance interval [L,R], each scanned depth needs a count over a range of complementary values; an ordered map alone does not support range counts in logarithmic time without extra augmentation.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-06/04.trace.md}}

### Quick recap

Count cross-group endpoint pairs exactly at the merge where their groups meet. Use absolute depths and the LCA correction to find complementary depths. Count before inserting and scan the smaller map to keep the total work small.
