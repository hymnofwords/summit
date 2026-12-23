---
id: TR-07.05
title: "Subtree queries with the same positions"
level: L6
hard: true
prereqs: [TR-07.04]
cues: ["subtree queries with the same positions"]
---

> [!story]
> The same railway network now supports four operations: add a value along a path, query a path sum, add a value to all descendants of a junction, and query a subtree sum. Keeping separate data structures for the path operations and the subtree operations would risk different copies becoming out of sync. The heavy-first preorder already makes both kinds of range available in one array.

### The picture

> [!picture]
> Imagine a warehouse ledger arranged so that every product series appears consecutively and every department's full collection also occupies a consecutive block. A request can modify one series stretch or a whole department block. Both modifications alter the same ledger entries, so every later report sees the changes.
>
> | In the situation | In the method |
> |---|---|
> | Series stretch | Segment of a heavy chain |
> | Department block | Subtree interval |
> | Ledger entry | One vertex's current value |
> | Shared reporting system | One lazy segment tree |

![Path updates and subtree updates modify overlapping intervals of the same flattened array.](img/05.svg)

### The idea in plain words

The heavy-first preorder gives a consecutive block to each subtree. Its left boundary is pos[u]. Its length is size[u]. Therefore every subtree query becomes one range operation over [pos[u],pos[u]+size[u]).

A path query needs several such range operations, as we learned earlier. The key is that both operation types refer to exactly the same positions. A value exists once in the range tree. Updating it through a path changes the value that a later subtree query sees. Updating it through a subtree changes the value that a later path query sees.

For subtree addition and subtree sum, no chain jumps are needed. Use the interval directly. The heavy-first order remains an ordinary entry traversal with a specific child ordering.

### A tiny example by hand

Use eight vertices and heavy-first order [0,1,3,5,4,2,6,7]. The flattened values are initially [4,-2,3,-1,5,6,8,2]. The subtree intervals are as follows.

| Vertex | Position | Size | Subtree interval |
|---:|---:|---:|---|
| 0 | 0 | 8 | [0,8) |
| 1 | 1 | 4 | [1,5) |
| 2 | 5 | 3 | [5,8) |
| 3 | 2 | 2 | [2,4) |
| 4 | 4 | 1 | [4,5) |
| 5 | 3 | 1 | [3,4) |
| 6 | 6 | 2 | [6,8) |
| 7 | 7 | 1 | [7,8) |

First query subtree 1. Its range contains -2,3,-1,5, giving sum five.

Now add four to every vertex in subtree 1. Only indices [1,5) change. The flattened values become [4,2,7,3,9,6,8,2]. The subtree sum becomes 21 because four vertices each increased by four.

Query the path from 4 to 7. It contains 4,1,0,2,6,7, whose new values are 9,2,4,6,8,2. Their total is 31. The path includes only two of the four updated subtree vertices, so it increased by eight from the initial sum 23.

Then add -3 along that path. The array becomes [1,-1,7,3,6,3,5,-1]. The subtree of 1 now totals -1+7+3+6=15, and subtree 2 totals 3+5-1=7.

| Operation | Result |
|---|---:|
| Initial sum of subtree 1 | 5 |
| Add 4 over subtree 1 | |
| Sum of subtree 1 | 21 |
| Sum of path 4 to 7 | 31 |
| Add -3 over path 4 to 7 | |
| Sum of subtree 1 | 15 |
| Sum of subtree 2 | 7 |

> [!pause] Why does querying subtree 1 after the path update return 15 rather than 21?

Both operations modify the same underlying array. Vertices 1 and 4 belonged to the updated path and are also members of subtree 1. Each lost three.

### The precise version

Keep a reference to HLD and a single lazy segment tree over flattened values. For every subtree request at u, compute l=pos[u] and r=pos[u]+size[u].

A subtree addition of d calls seg.add(l,r,d). A subtree sum calls seg.query(l,r). No LCA or heavy-chain traversal is necessary.

For path operations use the existing path callback. It emits one interval at a time into that same segment tree. All array ranges are half-open. The root's subtree has interval [0,n), and a leaf's interval has length one.

For an edge-valued problem, every non-root vertex stores its incoming edge. If the subtree operation means all edges whose endpoints both lie in u's subtree, use [pos[u]+1,pos[u]+size[u]). This excludes the incoming edge to u. A leaf then has no internal edges.

If the statement instead includes the edge from the parent into the selected subtree, it may require including pos[u] when u is not the root. Interpret the statement before choosing the boundary.

### Why it works

The heavy-first ordering is a depth-first preorder. When a vertex u receives its position, the traversal goes through all descendants before leaving its subtree permanently. Every later position assigned during that process belongs to one vertex of the subtree.

It has exactly size[u] vertices, including u. Therefore those assigned positions are precisely pos[u] through pos[u]+size[u]-1. The flattened array maps each vertex to its entry position, so querying this range returns the desired subtree aggregate. Applying a uniform update to that range changes all and only the subtree vertices.

The path decomposition establishes that its emitted intervals form a disjoint partition of the path. Each path operation therefore accesses only the desired vertices as well.

Both mappings use the same assignment pos[u]. Consider any finite sequence of path and subtree operations. Initially the array holds the correct value for every vertex. Assume that holds before the next operation. An update applies to exactly the positions representing its requested vertex set, so it preserves correspondence for every vertex. A query returns the aggregate of precisely the requested set, so its answer is correct. Induction proves correctness for the full mixed sequence.

> [!picture]
> Mark the values affected by two requests on the same sheet of paper. Their marked sets may overlap. If a cell is marked by both updates, it must receive both changes; cells marked only once receive only that update.
>
> | Marked region | HLD intervals |
> |---|---|
> | One subtree block | One contiguous range |
> | Arbitrary path | A small collection of disjoint ranges |
> | Overlap between two separate requests | Updates accumulate at shared cells |

This argument also shows that combining separate operations over time can create overlapping ranges without a correctness issue. The decomposition of a single path must be disjoint. Different requests may overlap freely, and the range tree remembers all their changes.

> [!pause]
> If the initial root subtree receives an addition of two, how much does the sum of a six-vertex path increase?

It increases by twelve because every vertex on the path gained two.

### What it costs

Computing the subtree interval costs O(1). A lazy segment operation on this interval costs O(log n), so subtree additions and queries each take O(log n). Path operations still cost O(log^2 n) because they use multiple intervals.

Preprocessing is O(n) for HLD and O(n) for building the range tree. Total storage is O(n).

With 200,000 mixed commands, the exact operation type matters for performance estimates. A subtree update uses one range operation, while a path update may visit several chain segments. Both are efficient under ordinary constraints when the logarithmic factors are acceptable.

There is no extra cost for keeping data synchronised between the two operation types because they share a single tree. A duplicate array of current values would become stale after a range update unless maintained separately. The range tree itself stores the authoritative values and aggregates.

### C++20 code

{{code: TR-07/hld.hpp region=operations}}

The TreeRanges constructor flattens the initial values and builds its segment tree. It retains a reference to the HLD object. The two subtree methods obtain the pair of boundaries from t.subtree and directly call the range structure.

The path methods continue using HLD::path and the same seg member. This reuse is what allows an update through either interface to be visible through the other.

{{code: TR-07/hld.hpp region=positions}}

The subtree method returns pos[u] and pos[u]+size[u]. The position assignment uses the heavy child first, but still remains a preorder traversal. No separate Euler traversal is required.

### Example problem E1

An organisation stores a balance at each office in its reporting tree. It supports regional adjustments, which add a number to every office below one manager, and route adjustments, which add a number to all offices along the reporting path between two employees. Queries may ask for either a regional sum or a route sum.

Build HLD once. Instantiate TreeRanges with the initial balances. On a regional adjustment, call subtree_add; on a route adjustment, call path_add. The two query methods produce their respective totals.

Test a star with centre 0 and leaves 1,2,3, initial balances 10,1,2,3. Add five to the subtree of leaf 1. Only its balance changes to six. Query path 1 to 2, which includes 1,0,2; the total is eighteen. Add -2 along path 2 to 3. The centre and leaves 2,3 change to 8,0,1. Query the root subtree: 8+6+0+1=15. Query leaf 1 remains six.

This test exposes an implementation that maintains separate arrays for subtree and path commands. It also covers overlapping updates, root membership and a leaf interval.

### What if the queried root changes?

The HLD positions depend on a fixed bookkeeping root. Sometimes a query gives a different logical root r while the original edges remain fixed. To find the subtree of u with respect to r, there are several cases.

If u=r, its logical subtree contains the whole tree. If r is outside u's original subtree, the logical subtree of u equals its original subtree. The edge toward r is then the original parent edge.

If r lies inside u's original subtree and u differs from r, find the child v of u along the original path to r. Under the changed root, v becomes the direction toward the new root. The desired logical subtree of u consists of every original vertex except those in the original subtree of v.

For sums, compute the whole-tree sum minus the sum of v's subtree. For a subtree addition over the complement, update the two intervals outside [pos[v],pos[v]+size[v]). The child v can be found using a kth-ancestor routine or an HLD climb with positions on a final chain. This is a different query policy, so the basic TreeRanges helper assumes the fixed original root.

The case distinction follows from removing the edge toward the logical parent of u: whichever component remains with u is its logical subtree. It is often possible to handle this without rebuilding all positions.



### Where the picture breaks

The shared ledger model assumes a fixed reference hierarchy. If an edge changes, the subtree positions may no longer be valid. A logical root change can sometimes be handled using component complements, but a structural tree change requires different maintenance.

### Mistakes and misconceptions

> [!watch] Using size[u] as the endpoint
> For pos[u]=5 and size[u]=3, the right boundary is 8. Add the position.

> [!watch] Taking the rest of the chain as the subtree
> Below vertex 1 lie 3, 5 and also 4. The chain from 1 downwards contains only 1, 3 and 5. With the end of the chain as the border, vertex 4 is missing. The subtree is `[pos, pos + size)`, here `[1, 5)`.

> [!watch] Maintaining separate unsynchronised structures
> One tree is for paths, a second one for subtrees. A path update adds 3 in the first, and the next subtree question reads the second and misses the 3. Each part alone passes its tests. The positions serve both kinds of question, so keep **one** tree.

> [!watch] Changing only the top vertex
> "Everybody in the subtree of 1 gets 3 points" concerns 1, 3, 5 and 4: the sum grows by 12. If you change only position 1, it grows by 3. Update the complete interval, with a waiting addition in the segment tree.

> [!watch] Including the incoming edge in an internal edge sum
> A leaf has no edges below it, so the answer must be 0. With the full range `[pos[u], pos[u] + 1)`, you get the weight of the edge above it. For edge values, use `[pos[u] + 1, pos[u] + size[u])`. For a leaf this range is empty.

> [!watch] Assuming subtree size stays valid after changing edges
> A branch with 10 vertices is moved from u to w. `size[u]` still counts them, and the range of u still contains their positions. The answers belong to the old tree. The decomposition is made for a **fixed** tree. Rebuild it after a change, or use a dynamic structure such as [[DS-18.02]].

> [!watch] Ignoring logical-root changes
> The tree has the edges 1–2, 2–4 and 2–5, stored with root 1. Now 4 becomes the root. The subtree of 2 is then `{2, 1, 5}`, but the range gives `{2, 4, 5}`. If the new root lies below u, take the whole tree without the child branch that contains it.

### Check yourself

What is the root's interval?

<details class="answer">
<summary>It contains every vertex.</summary>

`[0, n)`: the root is entered first, and all others follow.

</details>

What is the interval of vertex 6 in the eight-vertex example?

<details class="answer">
<summary>Position six, size two.</summary>

`[6, 8)`: vertex 6 has position 6 and size 2.

</details>

If subtree size is five and you add -3, how does its total change?

<details class="answer">
<summary>Five affected values.</summary>

It falls by fifteen: five vertices, 3 less each.

</details>

What does a leaf's internal edge subtree contain?

<details class="answer">
<summary>No child edges.</summary>

An empty interval, `[pos + 1, pos + 1)`. A leaf has no edge below it.

</details>

Can a path update affect a sibling subtree that it never enters?

<details class="answer">
<summary>The path pieces are exact.</summary>

No. The path changes only the positions of its own vertices, and the intervals of siblings do not overlap.

</details>

What is the subtree of a vertex u when it is the logical root?

<details class="answer">
<summary>All vertices are descendants of the root.</summary>

The entire tree. Everything lies below the root.

</details>

Why is a subtree query asymptotically cheaper than a path query under HLD?

<details class="answer">
<summary>Count emitted ranges.</summary>

A subtree is one interval. A path may consist of up to about `log n` intervals, and each costs a question of its own.

</details>

### Change one thing

From the initial eight-vertex values, add -2 to all vertices in subtree 3. Positions [2,4) become 1 and -3. The path 3 to 5 sums to -2. The root total falls from 25 to 21, while the path from 4 to 7 remains 23.

### Variants and extensions

For static subtree sums only, ordinary preorder and prefix sums answer queries without a heavy decomposition. For point updates and subtree sums, an ordinary flattened BIT is sufficient. HLD becomes attractive when the same task also needs broader arbitrary path operations.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-07/05.trace.md}}

### Quick recap

The heavy-first entry order preserves contiguous subtree intervals. Use [pos[u],pos[u]+size[u]) for vertex subtree operations and the existing path loop for arbitrary routes. Both access one shared range structure so overlapping updates accumulate correctly.
