---
id: TR-06.05
title: "Merging maps of depths"
level: L6
hard: true
prereqs: [TR-06.04]
cues: ["merging maps of depths"]
---

> [!story]
> A school has a rooted network of committees. A question asks how many members lie exactly d levels below committee u. When thousands of questions refer to different roots and levels, scanning each subtree is costly. We can reuse the map-merging method, but using rooted depth as the key. Choosing the right coordinate prevents us from updating every key whenever a collection moves upward.

### The picture

> [!picture]
> Imagine floors in a building numbered from the ground floor. Each committee knows the absolute floor of its members. If a committee on floor two asks how many of its members are three levels below it, consult the count on floor five. The floor numbers on membership cards stay fixed even as the cards pass to a different committee.
>
> | In the situation | In the method |
> |---|---|
> | Absolute floor number | depth[v] from fixed root |
> | Levels below committee | Requested relative depth d |
> | Requested floor | depth[u]+d |
> | Members on each floor | Depth-frequency map |

![Absolute depth keys remain unchanged while a relative query is translated at the requested vertex.](img/05.svg)

### The idea in plain words

For a fixed global root, every vertex has an absolute depth. If v is a descendant of u, the unique path from u to v goes down the rooted tree, so its length is depth[v]-depth[u].

Thus the query asking how many descendants lie d levels below u is equivalent to asking how many vertices in u's subtree have absolute depth depth[u]+d. A frequency map of absolute depths can answer that question directly.

Why not store relative depth in each subtree map? That coordinate is convenient when reading one subtree. But moving the map from a child to its parent would increase every relative key by one. Updating every key, including in the large retained map, might repeatedly perform expensive work on a long chain.

Using absolute keys avoids this problem. The reference point changes when we answer the query, rather than when we move the collection. The previous small-to-large merging routine can work unchanged if the vertex key is its absolute depth.

### A tiny example by hand

Use the six-vertex tree from the previous lessons. Edges are 0-1,0-2,1-3,1-4,2-5. Absolute depths are 0,1,1,2,2,2.

| Vertex | Absolute depth | Depth frequencies at completion |
|---:|---:|---|
| 3 | 2 | {2:1} |
| 4 | 2 | {2:1} |
| 5 | 2 | {2:1} |
| 1 | 1 | {1:1,2:2} |
| 2 | 1 | {1:1,2:1} |
| 0 | 0 | {0:1,1:2,2:3} |

A query (1,1) requests vertices one level below vertex 1. Translate it to absolute depth 1+1=2. The completed map for vertex 1 has two occurrences at depth two, so the answer is two.

A query (2,1) also translates to absolute depth two. The map for vertex 2 has one occurrence, so the answer is one. A query (0,2) translates to depth two under the root, where the answer is three.

A query (1,0) asks for vertices zero edges below 1. Only vertex 1 itself has the same depth as the subtree root, so the answer is one. A query (3,1) has target depth three; the leaf's map does not contain it, so the answer is zero.

> [!pause]
> Why is the map at vertex 1 not the same as the map at vertex 2 even though they have the same absolute depth?

They represent different subtrees. The depth keys use a shared coordinate system, but every map counts only its own group's vertices.

### The precise version

For each query, read vertex u and nonnegative integer d. Attach a pair (depth[u]+d,query ID) to u. Build an array key indexed by vertex labels, with key[v]=depth[v].

Run the frequency-map merging algorithm with these absolute keys and attached queries. At the turn of u, the completed map contains the number of vertices at each absolute depth in its subtree. Answer each associated request by lookup. Save zero for absent target depths.

In the code, a wrapper receives relative queries, copies them and adds depth[u] to the requested level for every query attached to u. It passes the resulting absolute keys and absolute queries into merge_queries.

The original query lists remain available if the caller needs the relative levels later. The output vector uses IDs to restore input order.

Use long long for the requested key if d can be large. An excessively large target depth misses the map. Under constraints d<=10^9 and n<=200,000 the addition fits easily in long long.

### Why it works

For any descendant v of u, the unique path from the root to v passes through u. The root-to-v path length is the root-to-u path length plus the u-to-v length. Therefore the number of edges below u equals depth[v]-depth[u].

The requirement that v lies exactly d edges below u is equivalent to depth[v]=depth[u]+d. This is a condition on a fixed attribute of v. Since the completed collection at u contains precisely its descendants and itself, counting vertices in that collection with the translated key gives exactly the requested number.

The frequency-map invariant from the first lesson establishes that every vertex in the represented group contributes one to its key. Depth keys are fixed at traversal time. Swapping or merging collections does not change them. Combining two disjoint groups adds frequencies at the same absolute depths, preserving the invariant.

Query answers are recorded before consuming the complete map at u. Thus even after an ancestor modifies or clears the collection, the saved count at the original query ID remains correct.

> [!picture]
> Picture an address written with a fixed global street number. A visitor standing at number 12 requests the house five numbers ahead. Translate the request to number 17 instead of rewriting every other house number relative to the visitor.
>
> | Fixed coordinate | Tree quantity |
> |---|---|
> | Street number | Absolute depth |
> | Visitor's position | depth[u] |
> | Requested offset | Relative level d |
> | Matching address | depth[u]+d |

This coordinate choice also helps with the path-counting method from [[TR-06.04]]. A depth key can stay unchanged while moving to an ancestor. The LCA depth appears in the complement formula, so there is no need to shift each map when it is transferred.

> [!pause] Consider a chain 0-1-2-3
> A relative-depth map at vertex 3 has key zero. What must happen to that key at vertex 2, then at 1, then at 0?

Its relative key becomes one, two, then three. If each transfer physically shifts every existing map key, the growing map causes repeated work. The absolute key stays three throughout.

### What it costs

The traversal creates all depths in O(n) time. Translating q requests costs O(q). Small-to-large frequency-map merging scans O(n log n) entries in total by the vertex-mass proof. With ordered map operations the time is O(n log^2 n+q log n).

The original and copied query lists each require O(q) storage. Active map entries use O(n) storage, including temporary merging copies. The other tree arrays use O(n). Total memory is O(n+q).

In a chain of n vertices, there are n distinct absolute depths. If the parent retains its child's map, adding the parent introduces one new key. This costs O(log n) per vertex. Physically increasing every relative key instead would visit maps of sizes one through n-1, causing quadratic work. Choosing absolute coordinates prevents this avoidable shift.

If all queries ask only about exact depths and the tree never changes, a more specialised method is possible. Group entry indices by absolute depth and keep those lists sorted. Each subtree query becomes a count of entries in a depth list inside [tin[u],tout[u]). Two binary searches answer it in O(log n), with O(n) preprocessing after the DFS. This gives a good alternative when depth counts are the only required statistic.

### C++20 code

{{code: TR-06/merging.hpp region=depth_queries}}

The wrapper changes query keys, not the map contents. It copies the relative query vector, then visits every query and adds the depth of its associated vertex. The structured binding gives access to the key and query ID. The latter is preserved unchanged.

The keys vector is built directly from the Tree depth array. Passing those keys to merge_queries reuses the same implementation from the frequency lesson.

{{code: TR-06/merging.hpp region=queries}}

No extra offset update is needed in this routine. It merges maps whose keys already use the same global coordinate. Two keys equal to depth five describe the same level, even if the original vertices lie in different child subtrees.

The read-only query lookups still use find. A target deeper than the entire tree contributes zero without allocating a new map entry. This matters when many requests ask for nonexistent large levels.

### Example problem E1

A training organisation arranges its chapters in a prerequisite tree with one root. Every chapter belongs to one branch. For each query (u,d), report how many chapters in u's subtree are exactly d prerequisite links below u.

There can be 200,000 chapters and 200,000 offline queries. Build the rooted traversal, attach the requests by vertex, translate the levels and perform the map merges. Store one answer for each request ID.

Test a chain of n vertices rooted at its first vertex. Every vertex has exactly one descendant at each level between zero and the number of vertices below it. A request (u,d) returns one when d<=n-1-u and zero otherwise, assuming the chain uses consecutive labels. For a 200,000-vertex chain, querying the root at level 199,999 returns one. The next level returns zero.

Test a star of n vertices. Root requests at level one return n-1. Root requests at level zero return one. Every leaf request at level zero returns one and at any positive level returns zero. These cases distinguish the starting vertex from strict descendants.

Suppose a query instead asks for all descendants within d levels. A map holding depth frequencies can answer by summing counts with keys between depth[u] and depth[u]+d. But iterating through those keys may be expensive when there are many queries. An augmented order-statistics structure or an offline method with a Fenwick tree can supply range counts more efficiently. The exact-depth routine's find operation does not provide an efficient prefix of map frequencies by itself.

### Where shifted coordinates still help

Some problems need all distances from a changing boundary vertex, especially when the structure is reused in a setting where there is no fixed global root. A relative key may then be natural. You can sometimes store a lazy offset alongside a map: interpret a stored key d as d+offset, and adjust offset rather than rewriting keys.

When merging maps with different offsets, translate each scanned key into the retained map's coordinate before insertion. If physically swapping map ownership, swap the matching offset as well. The represented distance must stay the same after a container swap.

For our fixed rooted subtree problem, absolute depths eliminate that additional machinery. For arbitrary weighted edges, use absolute weighted root distances in place of unweighted level numbers. If the problem asks for number of edges instead of weighted distance, keep ordinary depth. If the problem requests paths that can go outside the subtree, depth difference alone is not the distance; the LCA correction is needed.



### Where the picture breaks

A building's floor numbers can identify all rooms on that level. A tree also needs the subtree membership restriction. Counting all vertices at a matching absolute depth across the whole tree would include unrelated branches.

### Mistakes and misconceptions

> [!watch] Looking up d directly
> For (u,d)=(1,1) with depth[1]=1, the target key is two. Add the subtree root's depth.

> [!watch] Changing all keys when moving to the parent
> If the map stores the depth **below** the vertex, every key grows by 1 at each step. On a path that costs `n²`. Store the depth from the root: it never changes, and the question adjusts, `depth[u] + d`.

> [!watch] Forgetting level zero
> "How many descendants are 0 levels below `u`?" is 1, the vertex itself. If you insert the vertex after answering its questions, you say 0. Insert first, then answer.

> [!watch] Counting the depth in the whole tree
> Two levels below `u` lie 3 vertices, but at this depth the whole tree has 40. If you ask a table for all vertices, you get 40. Ask the map of `u` at the moment when it contains exactly its subtree.

> [!watch] Storing only whether a depth occurs
> Under vertex 1 there are two vertices of depth 2. A set of depths knows only "2 occurs" and gives 1. Store the frequency for each depth.

> [!watch] Creating entries for levels that do not exist
> A question for level 10^9 with `operator[]` adds an empty entry. With 200,000 questions the maps fill with zeros, and pouring becomes slower. Use `find`, and answer 0 if nothing is there.

> [!watch] Using the depth difference for any two vertices
> Vertex 3 has the depth 2 and vertex 5 also: difference 0. Still they are 4 edges apart, over the root. The difference is a distance only if one lies **below** the other. Otherwise use the common ancestor.

### Check yourself

At depth u=5, a query asks for level 3. Which key is needed?

<details class="answer">
<summary>Add the offset to the root depth.</summary>

Eight: the vertex stands at depth 5, three levels deeper is 8.

</details>

What is answer(u,0) for any valid u?

<details class="answer">
<summary>Only the root of that subtree has its depth.</summary>

One: `u` itself.

</details>

Why does a parent map keep the child's absolute depth keys unchanged?

<details class="answer">
<summary>The global root is fixed.</summary>

The keys are depths measured from the root of the whole tree. They do not depend on which vertex holds the map. With depths relative to the owner, every key would have to change.

</details>

Which two binary-search boundaries can the specialised depth-list method use?

<details class="answer">
<summary>The subtree is a half-open entry range.</summary>

`lower_bound(tin[u])` and `lower_bound(tout[u])` in the sorted entry times of this depth. The difference is the number of vertices of this level that lie in the subtree.

</details>

Why is the specialised depth-list method valid only for the stated membership condition?

<details class="answer">
<summary>Every matching entry represents a descendant.</summary>

It uses that a subtree is **one** range of entry times. A condition such as "all vertices at distance 3 from `u`" also reaches into other branches, and those are not in this range.

</details>

What extra information does a weighted-distance version need?

<details class="answer">
<summary>Replace level with root distance.</summary>

Store the distance from the root, added up over the edge weights, and look for `distance(u) + D` instead of `depth(u) + D`. The values can be large, so use a map and `long long`.

</details>

What must happen to a lazy offset when its map is swapped?

<details class="answer">
<summary>The offset belongs to the representation.</summary>

The offset belongs to the map, so both must be swapped together. Otherwise all keys are read with the wrong shift.

</details>

### Change one thing

Add a child vertex 6 below vertex 5 in the example. Its absolute depth is three. Query (2,2) now finds one vertex at depth three, and (0,3) also finds one. Query (1,2) still finds zero because vertex 6 lies in the other branch.

### Variants and extensions

For static exact-depth counts, the per-depth sorted entry lists avoid map merging altogether and answer queries with two binary searches. For coloured depth queries, key the map by a pair (absolute depth, colour). Its entry count remains bounded by represented vertices, but comparison costs and memory constants grow.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-06/05.trace.md}}

### Quick recap

Translate a requested relative depth into a fixed absolute depth, then query the completed subtree frequency map. Avoid shifting whole collections. Use the global coordinate consistently and account for both subtree membership and depth equality.
