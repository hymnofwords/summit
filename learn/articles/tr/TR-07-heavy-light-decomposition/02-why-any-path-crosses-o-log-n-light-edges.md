---
id: TR-07.02
title: "Why any path crosses O(log n) light edges"
level: L6
hard: true
prereqs: [TR-07.01]
cues: ["why any path crosses O(log n) light edges"]
---

> [!story]
> A decomposition of a tree into paths is easy to invent. A poor decomposition could cut every edge and leave each vertex in a separate one-vertex chain. On a path-shaped tree, a question from one endpoint to the other would then touch n chains. The heavy-child rule is designed to avoid exactly this failure. Even though there can be n-1 chains overall, any particular route crosses only logarithmically many.

### The picture

> [!picture]
> Imagine following a side route on a map that lists how many villages remain below each junction. Whenever you choose a light road, the region you enter holds less than half as many villages as the current region. You can halve a finite positive number only a limited number of times before reaching one village.
>
> | In the situation | In the method |
> |---|---|
> | Region ahead | Subtree of current vertex |
> | Size written on region | size[u] |
> | Side route | Light child edge |
> | Halving step | Child size less than half parent size |

![Every light edge cuts the remaining subtree size by at least half; an arbitrary path has two ancestor-descendant halves.](img/02.svg)

### The idea in plain words

At every vertex, the heavy child has a subtree at least as large as any light child's subtree. Therefore each individual light child's subtree is strictly less than half of its parent's subtree.

Why? The parent subtree contains both the light child and some heavy child, with disjoint descendants. It also contains the parent itself. The heavy child is at least as large as the light one. The parent's total must exceed twice the light child's size.

Every time a downward route takes a light edge, the size of the current region drops by a factor of at least two. Heavy edges may also decrease the size, but we do not need to charge them. The total subtree size never increases on a downward route.

A root-to-vertex path can therefore cross only O(log n) light edges. An arbitrary path from a to b climbs to their lowest common ancestor and then descends to b. Each half has at most logarithmically many light edges. Combining the halves gives the same asymptotic bound.

Between consecutive light edges, the route stays in one heavy chain. This means a route can be represented by only O(log n) contiguous chain pieces.

### A tiny example by hand

Return to the eight-vertex tree from [[TR-07.01]]. Its heavy chains are [0,1,3,5], [2,6,7] and [4].

The light edge 0-2 leads from subtree size eight to size three. The other light edge 1-4 leads from size four to size one. Both child sizes are less than half their parent sizes.

Follow the route from vertex 0 to vertex 7. It crosses a light edge at the very first step, from 0 to 2. The remaining steps 2-6-7 are heavy. Thus the route uses two chain pieces: [0] and [2,6,7].

Now follow vertex 4 to vertex 7. Its lowest common ancestor is 0. On the upward half, 4 climbs through the light edge 4-1 and then traverses the heavy edge 1-0. On the downward half, 0-2 is light and 2-6,6-7 are heavy. Two light edges separate three chain pieces.

| Route | Light edges | Chain pieces |
|---|---|---:|
| 0 to 5 | none | 1 |
| 0 to 7 | 0-2 | 2 |
| 4 to 7 | 4-1 and 0-2 | 3 |
| 3 to 4 | 1-4 | 2 |

> [!pause] The star on 200,000 vertices has nearly 200,000 chains
> How many chain pieces does a route between two light leaves need?

It uses the first leaf, the root and the second leaf. There are at most three pieces. The total number of chains does not determine the cost of one path.

### The precise version

Fix n>=1. For every non-root vertex v with parent u, let the edge u-v be light if v is not heavy[u].

Since u has child v, it has some heavy child h. If v is light, h differs from v. The two child subtrees are disjoint, so size[u] >= 1+size[v]+size[h]. By the choice of h, size[h]>=size[v]. Hence size[u]>=1+2*size[v], which implies size[v] < size[u]/2.

Let a downward path traverse L light edges. The subtree sizes at successive light-edge endpoints decrease by at least a factor of two each time. Between those steps, sizes decrease or stay bounded above by their previous values. The final size is at least one. Therefore 1 <= n/2^L, so L <= floor(log2 n).

An ancestor-descendant path has at most that many light edges. Split any simple path between a and b at its lowest common ancestor c. The two halves each satisfy the ancestor-descendant bound. Therefore the whole path has at most 2 floor(log2 n) light edges. Each light edge separates adjacent heavy-chain pieces, so there are at most 2 floor(log2 n)+1 pieces.

This bound is safe and sufficient for implementation. It may overestimate the actual number for many trees and paths.

### Why the proof matters

The halving argument is what allows a logarithmic chain decomposition without needing the tree to be balanced. In a chain all edges can be heavy, which is ideal. In a highly branching tree with many small child subtrees, those light branches may create many chains but each downward route can enter only a few dramatically smaller regions.

> [!picture]
> Picture a budget of n tokens. At a light crossing you must discard at least half your remaining tokens. Heavy crossings may discard fewer. You can never gain tokens while moving downward.
>
> | Token rule | Tree fact |
> |---|---|
> | Start with at most n tokens | Subtree size at the first vertex |
> | Light move halves remaining amount | size[light child] < size[parent]/2 |
> | At least one token remains | Every vertex belongs to its own subtree |

This proof counts light edges on a downward path. For an upward traversal, the same edges are crossed in reverse, so their number is unchanged. You do not need to claim that subtree size halves while travelling upward. It can increase by a factor of two or more in that direction.

A second important distinction concerns chain pieces and individual vertices. A chain can contain n vertices and still contribute only one contiguous interval to a path. Later, an array range query will handle all those vertices together.

> [!pause] Suppose an implementation walks all vertices along each extracted chain segment in a loop
> Does the logarithmic number of segments imply logarithmic query time?

No. A single segment can contain n vertices. The range data structure must process that segment efficiently to achieve the desired overall bound.

### From chains to a query algorithm

Let head[u] denote u's chain head. If two vertices u and v have different heads, compare the depths of their heads. Choose the endpoint whose head is deeper. Its chain segment from that endpoint up to its head belongs completely to the remaining path. After processing it, jump to the parent of that chain head, crossing one light edge.

Repeat while the heads differ. When both endpoints lie in the same heavy chain, the rest of the route is a single contiguous chain segment between them.

Why compare head depths rather than endpoint depths? A deep endpoint may lie on a chain whose head is above the lowest common ancestor. Climbing all the way to that head could overshoot the path we need. The deeper chain head has no such problem: if that head were an ancestor of the other endpoint, the other endpoint's different chain would have a strictly deeper head. That contradicts its selection as the shallower one. Therefore the deeper head's parent edge lies on the remaining path.

When heads tie in depth but differ, neither can be an ancestor of the other. Either one may be processed first.

Every iteration crosses a light edge by moving from a chain head to its parent. The halving proof bounds these iterations by O(log n). The final same-chain segment adds one range.

### What it costs

Preprocessing computes all sizes, heavy children and heads in O(n) time and memory. Extracting the chain ranges for one path takes O(log n) iterations. Each iteration compares two head depths, possibly swaps endpoint variables and uses one parent jump.

For n=200,000, floor(log2 n)=17. The safe bound on light edges crossed by an arbitrary path is 34, and the path is represented using at most 35 chain pieces. In practice many paths need far fewer.

If the range data structure performs a query or update in O(log n), the full path operation takes O(log^2 n). If a task only asks for the lowest common ancestor, HLD can use the same jumps without querying the array and obtain O(log n).

None of this requires constructing an LCA binary-lifting table. Conversely, an existing LCA method may still be convenient when the operation depends only on ancestor relationships or static distances.

### C++20 code

{{code: TR-07/hld.hpp region=path}}

The method accepts u and v by value so it can move the endpoint variables without changing the caller's labels. It passes each extracted interval to a callable f, which will perform a range operation.

While heads differ, swap endpoint variables if necessary so head[u] is at least as deep as head[v]. Process the entire segment from head[u] through u; then set u to parent[head[u]]. That jump crosses a light edge. The chosen head cannot be the global root while the heads differ, because the root has smaller depth than every other head.

The final segment uses vertices on the same chain. Their depths identify the shallower and deeper endpoint. In vertex mode, include both. In edge mode, remove the shallower endpoint from the final range. We derive the edge convention in the path-operation lesson.

{{code: TR-07/hld.hpp region=lca}}

The LCA method makes the same jumps but emits no ranges. When the heads finally match, the shallower endpoint is the lowest common ancestor of the remaining path. By the jump argument, no jump has gone above the original LCA. Hence that endpoint is also the original LCA.

### Example problem E1

A route-planning service receives 200,000 ancestor requests in a tree with 200,000 stations. It has already built HLD to handle future value queries. It can use lca directly without a second ancestor data structure.

On the eight-vertex example, query lca(4,7). Heads are 4 and 2 with depths two and one. Move 4 to parent[4]=1. The new heads are 0 and 2. Move endpoint 7 up to parent[2]=0. Both endpoints now have head 0. The shallower of 1 and 0 is 0, the correct LCA.

For lca(3,5), both have head 0 immediately. The shallower vertex is 3. For lca(7,2), both have head 2; return 2. For lca(4,4), the endpoints are identical and the result is 4.

These examples cover paths within a single chain, paths crossing multiple light edges and the trivial same-vertex request. A stress test can compute LCA independently by climbing an endpoint until it becomes an ancestor of the other on small random trees.

The same range-extraction loop will support path sums and updates in the next lessons. Commutative operations such as addition do not care in which order the pieces are emitted. An order-sensitive aggregate needs extra bookkeeping because the loop can alternate between the two path endpoints.



### Where the picture breaks

The token-halving metaphor applies when moving downward. It does not assert that sizes decrease on an upward walk. Count the upward half by viewing it in reverse. It also bounds chain pieces, not the number of vertices inside each piece.

### Mistakes and misconceptions

> [!watch] Choosing heavy edges by another rule
> Suppose that you take the first child as heavy. On a tree where the first child is always a leaf, the long way down consists of light edges only: `n` of them. The bound `log n` comes from the largest child. Do not change the rule.

> [!watch] Assuming all heavy edges halve subtree size
> In a chain of 100,000 vertices, every edge is heavy, and the size falls only by 1 each time. The path has 99,999 heavy edges, and "at most 17 edges" would be false. Only a **light** edge at least halves the size. Heavy edges are cheap for another reason: a whole piece is one range.

> [!watch] Counting total chains instead of path chains
> A star with 1000 leaves has 1000 chains, and this looks like a disaster. But the route between two leaves touches at most three: leaf, centre, leaf. The bound speaks about one **path**, not about the whole tree. Count the light edges on the way from each end to the LCA.

> [!watch] Comparing endpoint depths
> Vertex a has depth 5 and lies in the chain of the root. Vertex b has depth 3 and is the head of its own chain. If the deeper endpoint jumps, a leaves the root's chain and falls out of the tree. Compare the depths of the **heads**: 0 against 3, so b jumps.

> [!watch] Stopping at the head of the chain
> After the segment from the head to `u` is done, `u = head[u]` stays in the same chain, and the loop handles the same segment for ever, or counts the head twice. The next vertex is `parent[head[u]]`, across the light edge.

> [!watch] Moving the wrong side up
> Compare the depths of the two **heads**, not of the vertices. If you move the side whose head is the root, `parent[root]` is -1, and the program reads outside. As long as the heads differ, the deeper head is never the root.

> [!watch] Scanning each vertex of a chain range
> A path has only a few pieces, but one piece can have 100,000 vertices. If you add them one by one, 100,000 questions need `10^10` steps. The number of pieces is small, not their length. Ask the segment tree for each piece as one range.

### Check yourself

A light child has size 10. What is the minimum possible parent size?

<details class="answer">
<summary>Include a heavy sibling and parent.</summary>

At least 21: the light child 10, a heavy child with at least 10, and the parent itself.

</details>

What does a downward light edge do to size?

<details class="answer">
<summary>Use the heavy sibling inequality.</summary>

The child has less than half of the parent's vertices. After about `log2 n` such steps nothing is left.

</details>

Can a heavy edge have the same halving property?

<details class="answer">
<summary>Consider a balanced branch.</summary>

Yes, but we only rely on the property for light edges.

</details>

Why may a path have twice the root-path bound?

<details class="answer">
<summary>Split it at its LCA.</summary>

The path goes up from one end to the fork and down to the other. Each half can cross up to `log2 n` light edges.

</details>

If two heads have equal depth and differ, which may be processed?

<details class="answer">
<summary>Neither head can be ancestor of the other.</summary>

Either one. Two different heads of equal depth are not ancestors of each other, so both must be passed.

</details>

How many segments does a path contained in one chain need?

<details class="answer">
<summary>No light edges.</summary>

One. All its vertices lie in the same chain, so their positions follow each other.

</details>

What is the cost if each of logarithmically many pieces takes logarithmic time?

<details class="answer">
<summary>Multiply the two factors.</summary>

`O(log² n)`: about `log n` pieces with about `log n` steps each.

</details>

### Change one thing

Add an extra leaf to vertex 2 in the eight-vertex example. Depending on the tie rule, the root's heavy child may remain 1. Follow the path from vertex 4 to the new leaf. It crosses 4-1, 0-2 and the light edge to the new leaf, giving four chain pieces.

### Variants and extensions

The alternate convention that marks a child heavy only when its subtree has at least half its parent's vertices makes every light edge shrink by definition. It can create more chains, but retains the same O(log n) crossing bound. We consistently choose a largest child.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-07/02.trace.md}}

### Quick recap

A light child's subtree is less than half its parent's size. Any downward path crosses at most logarithmically many light edges. Split arbitrary paths at their LCA and process each heavy chain segment using head-depth comparisons and parent jumps.
