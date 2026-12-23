---
id: TR-07.03
title: "Positions for a segment tree"
level: L6
hard: true
prereqs: [TR-07.02]
cues: ["positions for a segment tree"]
---

> [!story]
> Heavy-light decomposition tells us that a tree route consists of only a few chain segments. We could create a separate segment tree for each chain, but managing many little structures is awkward. Instead, assign every vertex a position in one global array so consecutive vertices on each heavy chain occupy consecutive array cells. Then use a single segment tree for the entire network.

### The picture

> [!picture]
> Imagine arranging books from several labelled series along one shelf. Put the books of one series together in their reading order before starting another series. Every consecutive stretch of one series is then an interval on the shelf. Heavy-first DFS creates this shelf while also keeping every subtree together.
>
> | In the situation | In the method |
> |---|---|
> | Book | Tree vertex |
> | Series | Heavy chain |
> | Shelf index | pos[u] |
> | First book in a series | head[u] |

![Heavy-first entry order places every heavy chain consecutively and also preserves contiguous subtree ranges.](img/03.svg)

### The idea in plain words

We already know how to flatten a rooted tree with preorder entry positions. Ordinary preorder places every subtree in one interval, but it might visit a light child before continuing the heavy chain. That would place the light subtree's entries between two vertices of the same heavy chain.

The fix is to enter the heavy child first whenever a heavy child exists. Keep assigning position numbers on first entry, then finish light subtrees after that heavy continuation has been explored.

On a chain, this visits all its vertices consecutively from head to tail. Every light branch waits until the chain's heavy continuation is complete. At the same time, the traversal remains a valid depth-first preorder, so each subtree also occupies consecutive positions.

We now have one array representation with two useful properties. A segment of a heavy chain is contiguous. A rooted subtree is contiguous. The range structure can handle either kind of interval.

### A tiny example by hand

Use the eight-vertex tree with edges 0-1,0-2,1-3,1-4,3-5,2-6,6-7. The heavy chains are [0,1,3,5], [2,6,7], [4].

Start at 0, assign position zero. Its heavy child is 1, so enter 1 at position one. Its heavy child is 3, then 5. Assign positions two and three. Vertex 5 is a leaf. Return through 3 to 1, and enter its light child 4 at position four. Then return to 0 and enter its light child 2 at position five. Follow its heavy children 6 and 7 to positions six and seven.

| Position | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Vertex | 0 | 1 | 3 | 5 | 4 | 2 | 6 | 7 |
| Head | 0 | 0 | 0 | 0 | 4 | 2 | 2 | 2 |

The original chain from 0 to 5 occupies [0,4). The chain from 2 to 7 occupies [5,8). Chain 4 occupies [4,5).

Suppose vertex values in label order are 4,-2,6,3,5,-1,8,2. The flattened array becomes 4,-2,3,-1,5,6,8,2.

The subtree of vertex 1 includes vertices 1,3,5,4. Its position is one and its size is four, so the range [1,5) contains precisely those vertices. The sum is -2+3-1+5=5.

The chain segment from 1 to 5 occupies [1,4), whose sum is -2+3-1=0. The same array supports both requests, but their boundaries differ.

> [!pause] Why is [pos[1],pos[4]+1) a valid subtree interval here but not a heavy-chain segment from 1 to 4?

Vertex 4 is a light child with head 4. The interval includes vertices 3 and 5, which are in another branch and not on the route 1-4. Only use two positions directly for a chain segment when the endpoints share a chain.

### The precise version

After computing parent, size and heavy, perform a preorder traversal. Record order[pos[u]]=u and assign pos[u] to the current length of order before appending u.

Visit the heavy child first, if it exists, and give it the same head. Visit each light child afterwards, starting a new head at that child. The relative order among light children can be arbitrary as long as each is fully explored before the next.

For a chain segment between ancestor a and descendant b on the same heavy chain, the represented interval is [pos[a],pos[b]+1). For a subtree rooted at u, the interval is [pos[u],pos[u]+size[u]).

Given values a indexed by vertex labels, define flattened[pos[u]]=a[u]. The flattened array has length n and stores each vertex value exactly once.

Build any suitable range structure on this array. For static range sums, prefix sums suffice. For point changes and sums, a BIT or segment tree works. For range additions and range sums, use a lazy segment tree or a suitable range-update BIT construction.

### Why both interval properties hold

First prove the chain property. At the moment we visit a vertex u, we assign its position and, if it has a heavy child h, visit h immediately before any light child. Thus pos[h]=pos[u]+1.

Apply this statement successively along the chain. Every heavy edge increases position by exactly one. Therefore vertices of a segment on a heavy chain occupy consecutive positions in depth order, with endpoints matching pos[a] and pos[b].

Now prove the subtree property. The heavy-first rule changes only the order in which children are visited. It is still a depth-first traversal that finishes all descendants of a child before entering another child's subtree.

On entering u, the traversal remains inside its descendants until all children have finished. It assigns one new position per visited vertex. The number of assigned positions during that call is exactly size[u]. No outside vertex is assigned a position between those entries. Hence the subtree occupies [pos[u],pos[u]+size[u]).

> [!picture]
> A shelf can contain several consecutive series; the books from one publisher's entire department might contain multiple series next to one another. The department's shelf space can still be counted as one consecutive block.
>
> | Shelf grouping | Tree grouping |
> |---|---|
> | One series | Heavy chain |
> | Department's whole block | Subtree |
> | Positions of the first and last book | Range endpoints |

The two properties are compatible because a subtree can contain several entire heavy chains or parts of the chain it belongs to. The heavy-first preorder never interleaves entries from a sibling subtree inside it.

> [!pause] Reverse the order of processing light children but keep the heavy child first
> Do the two properties survive?

Yes. Each heavy continuation is still consecutive. Each child subtree is still fully processed before the next. The actual positions can change but the interval guarantees remain.

### What it costs

The initial size computation costs O(n). The heavy-first traversal visits each vertex once and inspects each adjacency entry a constant number of times. Hence the position assignment costs O(n) time and memory.

Building the flattened values is another O(n) pass. A segment tree can be built in O(n) time and uses O(n) memory. The implementation in this topic allocates 4n nodes for each internal array, which accommodates its recursive tree layout.

For n=200,000, two long long arrays of length 4n occupy about 12.8 million bytes of raw storage. The recursion depth of the segment tree is O(log n), which is much smaller than the possible tree depth n. We use an explicit stack for decomposition and recursive segment operations, reflecting their different depth bounds.

One global range tree avoids storing an individual container for each heavy chain. A light crossing is represented by choosing another index interval in the same array.

### C++20 code

{{code: TR-07/hld.hpp region=positions}}

The explicit stack stores a vertex and its inherited chain head. Since it pops the most recently pushed item, push light children first in reversed adjacency order. Push the heavy child last. The next popped vertex is therefore the heavy continuation.

When a light child is eventually popped, it receives its own head. Because its descendants are pushed above the pending sibling frames, its subtree is fully processed before the next sibling. This is exactly the desired heavy-first preorder.

The subtree helper uses pos and the already computed size directly. There is no need to store a separate exit array.

{{code: TR-07/hld.hpp region=flatten}}

Flatten uses original vertex labels to read values and position indices to write them. The range structure works entirely on flattened positions. To report a vertex label from a position later, use order[position].

### Example problem E1

A train operator assigns a signed delay adjustment to every station. It wants the total adjustment along a segment that is guaranteed to stay within one heavy chain. Preprocess the tree and flatten the values. For a query a,b on the same chain, order them by depth and use the inclusive vertex interval converted to [pos[a],pos[b]+1).

For the example, route 2-6-7 belongs to one chain. Its interval is [5,8), containing values 6,8,2. The sum is sixteen. Route 3-5 belongs to the root chain and has interval [2,4), containing 3 and -1, sum two.

If the input asks for a route between 4 and 7, those heads differ. Do not use the interval between positions 4 and 7 directly, which contains 4,2,6,7 but omits ancestors 1 and 0. Use the chain decomposition to extract multiple intervals.

Try a point change at vertex 3 from 3 to 10. The position of that vertex is two. Apply a difference of seven or assign ten at that position, depending on the range structure. The chain segment 3-5 now totals nine. Subtree 1 increases from five to twelve. A query on chain 2 stays sixteen.

This demonstrates that one range tree can remain the source of truth for all data changes. There is no need to maintain separate copies for chain queries and subtree queries.

### Edge values in the array

If the original problem stores a value on each edge, put the edge's value at its deeper endpoint. Then pos[v] holds the edge from parent[v] to v. The root has no incoming edge, so its placeholder can be zero.

A chain segment of edges from ancestor a to descendant b occupies [pos[a]+1,pos[b]+1). Exclude the entry of a because it represents an edge to a's parent, which lies outside the segment.

Similarly, all edges strictly within the subtree of u occupy [pos[u]+1,pos[u]+size[u]). They include every non-root vertex of that subtree as a deeper endpoint and exclude the incoming edge to u. For a leaf this is an empty interval. The next path-operation lesson extends this convention across multiple chains.



### Where the picture breaks

The shelf picture can make arbitrary pairs of books look like a valid interval. In the flattened tree, positions between vertices from different chains may represent unrelated branches. Use direct position boundaries only for a proven same-chain segment or subtree.

### Mistakes and misconceptions

> [!watch] Visiting light child before heavy
> Vertex 1 has the heavy child 2 and the light child 4, and 2 has the child 3. If 4 is visited first, the order is 1, 4, 2, 3. The chain 1, 2, 3 is torn, and its range also contains 4. The heavy child must come **directly** after its parent. With a stack, push it last.

> [!watch] Using vertex labels for positions
> In the example vertex 4 has pos 4 by coincidence but vertex 2 has pos 5. Always map through pos.

> [!watch] Giving out positions when leaving a vertex
> Then the deepest vertex of a chain gets the smallest number, and a subtree ends at its root instead of beginning there. All formulas such as `[pos, pos + size)` point to the wrong places. Give the number on **entry**.

> [!watch] Using inclusive right endpoint with half-open code
> For vertices at positions 2 and 3, pass [2,4), not [2,3).

> [!watch] Asking for a whole path as one range
> From 4 to 7 the positions are 4 and 7. The range between them also contains 5 and 6, that is the vertices 2 and 6, but the path needs 1 and 0 too, at the positions 1 and 0. Ask chain by chain.

> [!watch] Using a subtree size as a right endpoint
> For pos=5 and size=3, the endpoint is 8. Add the position.

> [!watch] Including the root's incoming edge in an internal edge sum
> The value of an edge is stored at its lower end. So `pos[u]` holds the edge from `u` up to its parent, and this one is not inside the subtree. If the edge weighs 9 and those inside 2 and 3, the full range gives 14 instead of 5. Begin at `pos[u] + 1`.

### Check yourself

If heavy[u]=v, what position relation holds?

<details class="answer">
<summary>Heavy is visited next.</summary>

`pos[v] = pos[u] + 1`, because the heavy child is entered directly after its parent.

</details>

What range represents a subtree of size one at position 6?

<details class="answer">
<summary>One entry.</summary>

`[6, 7)`: one position, the vertex itself.

</details>

What is the flattened value at pos[u]?

<details class="answer">
<summary>Use the vertex's own value.</summary>

`a[u]`. The array for the segment tree is filled by positions, `flat[pos[u]] = a[u]`.

</details>

For same-chain vertices at positions 2 and 5, what vertex range should be queried?

<details class="answer">
<summary>Include both endpoints.</summary>

`[2, 6)`. Both ends belong to the path, and the right end of a half-open range is one further.

</details>

What is their internal edge range?

<details class="answer">
<summary>Exclude the shallower endpoint.</summary>

`[3, 6)`. The value at position 2 belongs to the edge above the upper vertex, which is not on the path.

</details>

Does reversing light-child order break subtree contiguity?

<details class="answer">
<summary>Each subtree remains fully explored.</summary>

No. A subtree is still entered and left in one go. Only the order inside changes.

</details>

Why use a single segment tree?

<details class="answer">
<summary>Chain pieces and subtrees both map to array intervals.</summary>

It handles every range using one consistent copy of values.

</details>

### Change one thing

Change the example's vertex 7 value from 2 to -4. Its entry index is seven. Chain segment 2-7 now sums to ten, and subtree 1 remains five. No HLD position changes.

### Variants and extensions

Separate data structures per chain also work for path queries, although subtree operations may require additional machinery. One heavy-first preorder array gives both intervals at once. For an order-sensitive aggregate, store forward and reverse results in each range node to reconstruct the required path order.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-07/03.trace.md}}

### Quick recap

Visit the heavy child first in preorder. Every heavy-chain segment becomes one consecutive array interval and every subtree retains its interval. Flatten vertex or deeper-endpoint edge values by position and build one suitable range data structure.
