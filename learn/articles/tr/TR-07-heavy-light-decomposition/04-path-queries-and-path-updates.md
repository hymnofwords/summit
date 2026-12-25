---
id: TR-07.04
title: "Path queries and path updates"
level: L6
hard: true
prereqs: [TR-07.03]
cues: ["path queries and path updates"]
---

> [!story]
> A railway operator receives two commands. One adds a delay adjustment to every junction along an arbitrary route from a to b. The other asks for the sum of adjustments along a route. Walking the route can be too slow. We can extract logarithmically many chain intervals and give each interval to a lazy segment tree that supports both range additions and range sums.

### The picture

> [!picture]
> Imagine a maintenance route split into stretches on a railway map. The dispatch ledger stores consecutive stations of each heavy chain together. Instead of recalculating one station at a time, issue one update or sum request for every stretch. A station at a chain junction must appear in exactly one stretch of the route.
>
> | In the situation | In the method |
> |---|---|
> | Maintenance route | Original tree path |
> | Stretch in one chain | Half-open HLD interval |
> | Add adjustment to stretch | Lazy segment range addition |
> | Combine stretch totals | Sum of disjoint path pieces |

![A route crossing three chains becomes three disjoint half-open array ranges.](img/04.svg)

### The idea in plain words

The path extraction loop compares chain heads of the current endpoints. If they differ, pick the deeper head and process the interval from that head to its endpoint. Then jump above that head to its parent.

Each processed interval lies on the original path and does not overlap the remaining path. When the endpoints share a chain, process the single remaining interval between them. This covers every requested vertex exactly once.

For a path sum, query each extracted interval and add the results. For a path addition, add the given difference to each extracted interval. Because intervals are disjoint, no vertex receives the change twice.

To support both operations efficiently, maintain one lazy segment tree over the flattened array. Its internal sum represents a whole interval. A lazy tag records a uniform addition that has already been reflected in that interval's sum but may still need to be passed to its children.

### A tiny example by hand

Use the eight-vertex tree and heavy-first order [0,1,3,5,4,2,6,7]. Values in that order are 4,-2,3,-1,5,6,8,2.

Query the path from 4 to 7. The heads are 4 and 2 at depths two and one. Process vertex 4's chain interval [4,5), giving value five. Move endpoint 4 to its parent 1.

Now the heads are 0 and 2. The deeper head is 2, so process the segment from 2 to 7, positions [5,8). Its sum is 6+8+2=16. Move its endpoint to parent[2]=0.

Both endpoints now lie on the root chain. The remaining path between 0 and 1 uses positions [0,2), sum 4-2=2.

| Step | Chain interval | Vertices | Sum |
|---|---|---|---:|
| 1 | [4,5) | 4 | 5 |
| 2 | [5,8) | 2,6,7 | 16 |
| 3 | [0,2) | 0,1 | 2 |
| Total | | 4,1,0,2,6,7 | 23 |

Now add three to every vertex on that route. Perform the same three interval additions. The flattened array becomes 7,1,3,-1,8,9,11,5. The two vertices 3 and 5 are untouched.

Query the route again. Its new sum is 8 + (9+11+5) + (7+1)=41. There are six path vertices, so the total increased by 6*3=18, confirming 23+18=41.

> [!pause]
> Why does the root receive exactly one addition despite being the common ancestor of both endpoint branches?

The two processed chain intervals stop before the root. The final same-chain range includes the root once. The algorithm never processes the same remaining vertex twice.

### The precise version

For endpoints u,v, repeat while head[u]!=head[v]. If depth[head[u]] < depth[head[v]], swap u and v. Visit the half-open vertex interval [pos[head[u]],pos[u]+1). Set u=parent[head[u]].

When the heads agree, ensure depth[u]<=depth[v] by swapping if needed. Visit [pos[u],pos[v]+1). This includes the LCA vertex as part of the final range.

The range tree maintains two arrays sum and lazy. A node representing [l,r) stores the sum of its elements and an outstanding addition tag. To add d over its whole interval, increase sum by d*(r-l) and lazy by d.

For a partial overlap, push the pending addition to both children before descending. After an update, recompute the parent's sum from its children. A disjoint query contributes zero. A fully covered query returns the stored sum. A partial query pushes before retrieving the child contributions.

### Why the decomposition is correct for updates

Initially the remaining path is the entire route. When heads differ, choose endpoint u whose head is deeper. The segment from u to head[u] is contained in the route. Its next edge upward is a light edge to parent[head[u]], and the other endpoint lies beyond that edge.

Processing this interval and setting u to the parent of its head removes exactly that segment from the remaining path. No vertex in the removed segment can occur in the new remaining path because the tree has unique paths and the chain segment has been left behind.

By induction, the already emitted intervals and the remaining route form a disjoint partition of the original vertices. Every loop iteration removes at least one vertex and crosses a light edge. When heads agree, the remaining path lies entirely in one chain and is represented by the final contiguous interval. The intervals therefore cover the original path exactly once.

For summation, adding their range sums gives the total of every path vertex once. For uniform addition, visiting each interval once increases all path values by the requested amount and leaves all non-path vertices unchanged.

> [!picture]
> Think of cutting a long tape into non-overlapping labelled pieces. Reading the sum over every piece counts all entries once, and painting each piece colours every marked entry once.
>
> | Tape operation | Path operation |
> |---|---|
> | Cut at boundaries | Emit a heavy-chain interval |
> | Read each piece's subtotal | Range sum |
> | Paint each piece once | Range add |

### Why the lazy segment tree works

A fully covered range addition changes every element in a segment by the same d. Its total changes by d times the number of elements. Storing that change at the segment node is sufficient until a later operation needs individual child segments.

The lazy tag represents the amount of uniform addition still owed to the children. When pushing, apply that same amount to each child's total using its own length and increase its tag. Then clear the parent's tag. The sum of both child totals equals the existing parent total because their lengths partition the parent interval.

A partial update changes only the intersecting child segments. Pushing first ensures their stored values include all previous additions. Pulling after the recursive updates recomputes the correct parent sum. A partial query likewise pushes before visiting children so their returned totals reflect the current values.

By induction over segment tree operations, every node sum is correct when accessed and every outstanding tag describes exactly the updates its children have yet to absorb. This allows efficient updates without changing each leaf separately.

> [!pause] A node covers four entries and has sum 20
> Add -2 to the entire range. What are the new sum and tag change?

The sum becomes 12 and the pending addition decreases by two. Each of the four entries loses two.

### What it costs

There are O(log n) extracted path intervals. Each lazy range operation takes O(log n) time because at each level only the boundary-crossing nodes need further splitting. Thus path addition and path sum each cost O(log^2 n). Segment-tree preprocessing and HLD construction take O(n) time, and their storage is O(n).

If initial vertex values and update deltas have absolute value at most 10^6, n<=200,000 and q<=200,000, a vertex may grow to around 200 billion in absolute value. A path sum can then approach 40 quadrillion, below the signed long long limit. Larger constraints need independent arithmetic checks. The multiplication d*(r-l) has a long long left operand.

### C++20 code

{{code: TR-07/hld.hpp region=segment}}

The tree uses half-open node boundaries throughout. Build stops at length one. Apply updates both sum and lazy. Push passes an outstanding addition to children only when the segment is not a leaf and the tag is nonzero. Pull restores the parent total after partial additions.

The public add and query wrappers handle empty ranges. The query is allowed to push tags, so it is non-const even though the represented vertex values do not change.

{{code: TR-07/hld.hpp region=operations}}

TreeRanges owns the range tree and references a precomputed HLD whose lifetime must exceed its own. The path methods pass a lambda into HLD::path. The sum lambda adds each interval's result; the update lambda applies each interval addition. Neither needs to know which chain produced the interval.

### Example problem E1

A power network receives commands to boost every junction's setting along a route by a signed integer and to report the total setting along a route. Build HLD and TreeRanges from the initial values. For every command, read two original labels and call path_add or path_sum.

Use the eight-vertex example and add three along 4 to 7 as above. Now query path 3 to 5. Both vertices lie on the same heavy chain with positions two and three. Their sum is 3-1=2, unchanged by the earlier boost.

Next add -4 along route 3 to 4. The route vertices are 3,1,4. Their current values 3,1,8 become -1,-3,4. A query from 4 to 7 now totals 4-3+7+9+11+5=33. It decreased from 41 by eight because the two routes share vertices 4 and 1.

The decomposition handles overlap between different operations over time. Within one operation, however, each vertex is represented by exactly one interval.

### Edge-path convention

Suppose the operation applies to roads rather than junctions. Store each edge weight at its deeper endpoint, and use edges=true in the path routine.

For every segment where the two heads differ, the interval includes the chain head. Its stored edge is the light edge to its parent, which is exactly the edge crossed after processing that range.

In the final same-chain segment, the shallower endpoint is the LCA. Exclude its position because its incoming edge lies above the path. The final interval becomes [pos[LCA]+1,pos[deeper]+1). A query from a vertex to itself is empty and has edge sum zero. This is handled by the callback skipping an empty range.

For a static minimum or maximum path query, use the corresponding aggregate in a segment tree with an appropriate identity. For a noncommutative operation, such as concatenating characters along the path, the emitted intervals must be combined in route order. Store oriented forward and reverse aggregates, and separate pieces from the two endpoint sides before combining them.



### Where the picture breaks

The dispatch ledger can process pieces in any order for sums and uniform updates because these operations are insensitive to the order of the pieces. A route string or matrix product has an order. The callback loop alone does not preserve its orientation.

### Mistakes and misconceptions

> [!watch] Counting the LCA twice
> On the path 4–2–5 the values are 1, 10 and 1. If you add the ways 4–2 and 5–2, the 10 comes in twice, and you get 22 instead of 12. The usual loop avoids this: both ends jump until they are in one chain, and the **last** piece contains the LCA once.

> [!watch] Skipping a chain head in an intermediate edge range
> You know that the LCA must be left out for edges, and you leave out the first vertex of **every** piece. But the head of a lower chain stores the light edge to its parent, and the path uses it. If this edge weighs 5, the sum is 5 too small. Leave out only the LCA, in the last piece.

> [!watch] Applying a point change instead of a range change
> You want to add 3 to a route whose piece has the positions 5 to 8. `add(5, 3)` changes one vertex, and three others keep their old value. With pieces of length 1 the test passes. Use a structure that adds to the range `[5, 9)`.

> [!watch] Forgetting segment length when adding
> A node stands for 4 vertices, and each of them gets 3. The sum grows by 12, but `sum += 3` adds only 3. At a leaf the length is 1, and nothing looks wrong. Write `sum += value * (r - l)`, and store the tag without this factor.

> [!watch] Forgetting to pass on a waiting addition
> A node says "add 5 to all below", and then only its left part gets 2 more. If you go down without passing the 5 on, the children do not know about it, and when the parent is computed again from them, the 5 is lost. Push first, then go down.

> [!watch] Using int for accumulated sums
> One vertex receives 3 additions of `10^9`. The value `3·10^9` appears in an `int` as −1294967296. The limits of a single update look harmless, but they add up over all updates and all vertices. Use `long long` for the sums **and** for the waiting tags.

> [!watch] Using one large interval between unrelated chain endpoints
> Two vertices have the positions 3 and 9, but they lie in different chains. The interval `[3, 10)` contains whatever stands in between, for example a foreign branch. And the common ancestor, at position 1, is missing. An interval is a path only inside **one** chain. Let the loop with the heads produce the pieces.

### Check yourself

How many times does a vertex appear in one emitted path decomposition?

<details class="answer">
<summary>The intervals partition the path.</summary>

Exactly once. The pieces do not overlap, and the last one contains the fork.

</details>

For an edge path from u to u, what is the sum?

<details class="answer">
<summary>No edges are crossed.</summary>

Zero. The path has no edge.

</details>

Why does a fully covered segment's sum grow by d*(r-l)?

<details class="answer">
<summary>Every entry increases by d.</summary>

There are `r - l` entries, and each grows by `d`.

</details>

What should happen before a partial query descends?

<details class="answer">
<summary>Remember pending additions.</summary>

The waiting addition must be passed on to both children first. Otherwise the query reads values from before the last update.

</details>

What value does a disjoint sum query return?

<details class="answer">
<summary>Identity for addition.</summary>

Zero, because the ranges have nothing in common, and adding 0 changes no sum.

</details>

Why include a light chain head when operating on edges?

<details class="answer">
<summary>Its array cell represents an incoming edge.</summary>

The edge from the head to its parent is crossed when the path jumps. It is stored at the head, so the head must be in the range.

</details>

What is the full complexity of a path range update?

<details class="answer">
<summary>Each piece is logarithmic.</summary>

`O(log² n)`: up to about `2 log n` pieces, each with a range update of `log n` steps.

</details>

### Change one thing

From the initial example, add two along the single-vertex path 3 to 3. Only its position changes from 3 to 5. Its vertex query returns five, whereas its edge query from itself to itself returns zero.

### Variants and extensions

Point assignments can use a segment tree or express a replacement as a delta after reading the old value. For max plus range addition, a lazy segment tree stores maximum values and applies d to the maximum while accumulating tags. For ordered aggregates, retain direction-aware values and combine chain pieces from both endpoints in correct sequence.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-07/04.trace.md}}

### Quick recap

Use the path callback to emit disjoint chain intervals. Apply range addition or range sum to each interval. Lazy tags allow one segment to be updated efficiently. Vertex mode includes the LCA once, and edge mode skips only its incoming edge.
