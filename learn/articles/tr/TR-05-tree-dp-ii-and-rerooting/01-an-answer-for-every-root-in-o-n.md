---
id: TR-05.01
title: "An answer for every root in O(n)"
level: L5
hard: false
prereqs: [GR-03]
cues: ["an answer for every root in O(n)"]
---

> [!story]
> A courier must choose a depot in a road network shaped like a tree. For every possible depot, the courier wants to know the largest distance to any village. Running a search from each depot would calculate the right answer, but a tree of 200,000 villages would require about forty billion vertex visits. The routes from neighbouring depots share almost all their structure. We can reuse the work by passing information in both directions along each edge.

### The picture

> [!picture]
> Imagine a group of villages sending reports across roads. A report entering a village from one neighbour describes the farthest village on that neighbour's side of the road. To send a report back through a road, gather the best reports from all other directions and add one road. The report must not include the neighbour it is sent to.
>
> | In the situation | In the method |
> |---|---|
> | Road between two villages | Tree edge |
> | Report from below | down contribution |
> | Report from above | up contribution |
> | Best report excluding destination | Maximum over the other directions |

![Upward and downward reports enter a village from different branches.](img/01.svg)

### The idea in plain words

Root the tree at any convenient vertex. That root is a bookkeeping choice. It helps us organise which calculations need to happen first.

Start with the farthest reachable vertex below each vertex in the rooted tree. A leaf has no child, so its downward distance is zero. A non-leaf can walk to a child and then take that child's longest downward route. Choose the largest such distance.

Now a vertex also has destinations outside its subtree. The route to any such destination goes first through its parent. The parent has already calculated information about its own children and the part of the tree above it. We can use those pieces to calculate an outward answer for the current vertex.

There is one important restriction. A route that goes from a child to its parent cannot then go straight back through that child. Such a walk repeats an edge, and the intended distance is the length of a simple path.

To handle this, store the two best downward contributions at each parent, identifying which child supplies the largest one. When passing information to that child, use the second contribution. For any other child, the first is still available. Together with the contribution from above the parent, these give the farthest distance outside the child's subtree.

### A tiny example by hand

Use six vertices. Edges are 0-1, 0-2, 1-3, 1-4 and 2-5. Root at vertex 0. The leaves are 3,4,5.

Vertices 3,4,5 have downward distance zero. Vertex 1 has two child contributions of length one. Its best and second best downward lengths are both one. Vertex 2 has one child contribution of length one. Its second best length is zero, representing stopping at 2.

Vertex 0 receives downward contributions of length two from vertices 1 and 2. Its top two lengths are both two.

| Vertex | Down | First child contribution | Second child contribution |
|---|---:|---:|---:|
| 0 | 2 | 2 | 2 |
| 1 | 1 | 1 | 1 |
| 2 | 1 | 1 | 0 |
| 3 | 0 | 0 | 0 |
| 4 | 0 | 0 | 0 |
| 5 | 0 | 0 | 0 |

For vertex 1, we can leave through parent 0 and then use the branch of vertex 2. This gives 1+2=3. For vertex 2, the branch through vertex 1 gives the same distance.

For vertex 3, its parent 1 has a contribution of 3 from above and another child contribution of 1 from vertex 4. Take max(3,1)+1=4. The same holds for vertex 4. For vertex 5, the parent 2 has up=3 and no other child, so the outward distance is 4.

| Vertex | Down | Up | Farthest distance |
|---|---:|---:|---:|
| 0 | 2 | 0 | 2 |
| 1 | 1 | 3 | 3 |
| 2 | 1 | 3 | 3 |
| 3 | 0 | 4 | 4 |
| 4 | 0 | 4 | 4 |
| 5 | 0 | 4 | 4 |

> [!pause] Consider a chain 0-1-2-3 rooted at 0
> At vertex 1, which downward branch must be excluded when sending information to 2?

Exclude the contribution from child 2. The only usable outward direction is toward 0, so the farthest outside the subtree of 2 is vertex 0 at distance two.

### The precise version

The eccentricity of a vertex is its maximum distance to any vertex. Distances count edges. Let down[u] be the maximum distance from u to a vertex in its subtree. Include u itself, so down[u] is at least zero.

For a child v of u, define its contribution as 1+down[v]. Maintain first[u] and second[u] as the largest two contributions from different children, filling missing contributions with zero. Store who[u], the ID of one child providing first[u].

Calculate these values in a child-before-parent order. Set down[u]=first[u]. Then begin an outward pass with up[root]=0. For each child v of u, choose bestSibling as second[u] if who[u] equals v, or first[u] otherwise.

Set up[v]=1+max(up[u],bestSibling). Up[v] is the longest distance from v to any vertex outside its subtree, except that the root uses the artificial zero contribution as a stopping option. The answer for every vertex u is max(down[u],up[u]).

Because parent-before-child order works for the outward pass and its reverse works for the inward pass, we do not require recursive functions. An array of rooted vertices can organise both.

### Why it works

Fix a vertex u. Every vertex reachable from u lies either in its subtree or outside it. For a descendant different from u, the unique path starts by entering exactly one child v. After that first edge, the remainder of the path stays inside that child's subtree. Its largest possible length is down[v]. Taking the maximum over children and the option of staying at u gives the exact down recurrence.

For a non-root vertex v with parent u, every vertex outside v's subtree is reachable by crossing the edge from v to u. Once at u, the path can finish at u, enter another child's subtree, or go through u's parent to a vertex outside u's subtree. These destinations partition the allowed outside vertices.

The three best lengths measured from u are zero, the largest sibling contribution and up[u]. Thus the farthest distance from v to an outside vertex is one plus their maximum.

The top-two rule excludes the child correctly. If v is the stored winner, the best available alternative is the second value. If it is another child, the winner remains allowed. When two children tie, their contributions occupy both first and second slots, so the exclusion still preserves the tied value.

An induction over reverse rooted order establishes every down value. An induction over forward rooted order establishes every up value. Their maximum accounts for all possible destinations, so it gives the eccentricity.

### What it costs

The rooting step reads every adjacency entry once. The inward pass checks every edge from the parent and child viewpoints, using constant work per neighbour. Updating the two largest values needs at most two comparisons. The outward pass examines each child and obtains its excluded maximum in constant time.

Total time is O(n) and auxiliary memory is O(n). A single vertex has eccentricity zero. In a chain of n vertices the largest possible eccentricity is n-1, which fits in int for 200,000 vertices.

Without storing the second best, you might search the other children afresh for every child. On a star with n-1 children, that takes about n squared work at its centre. The two stored maxima remove that repeated search.

### C++20 code

{{code: TR-05/tree_dp.hpp region=rooted}}

This rooting routine appends children of every processed vertex to order. It is a parent-before-child traversal using a vector as a queue. It assumes a connected undirected tree. Skipping the recorded parent suffices to prevent revisiting vertices.

Unlike an entry preorder, this list does not promise contiguous subtree intervals. For rerooting we need only the parent-before-child dependency. Reading it backwards ensures all children have been processed.

{{code: TR-05/tree_dp.hpp region=directions}}

The constructor creates five integer arrays. First process the rooted order backwards. For every child, form d=down[v]+1. When d beats first[u], move the old first into second and record the new winning child. Otherwise, compare with second. Equal positive contributions from another child can fill the second slot.

Next process vertices forwards. For each child, select the largest sibling contribution using the recorded winner. The outward distance is one plus the larger of the sibling value and the parent's outward value. Finally eccentricity(u) compares the two sides.

### Example problem E1

A delivery firm must select a village as a distribution centre. The time limit is strict enough to rule out one traversal per possible centre. For every village the firm needs its worst delivery time, assuming all roads have unit travel time. It then selects a village with the smallest worst time. If several villages tie, select the smallest label.

Build the rooted structure once. Construct Directions, then inspect eccentricity(u) for all u. Track the smallest pair (eccentricity(u),u).

On the six-vertex tree, the centre is 0 with worst time two. Vertex 1 and vertex 2 have worst time three, and all leaves have worst time four. A route from leaf 3 to leaf 5 has length four, so a centre at either leaf would be expensive. The centre can reach every village in at most two edges.

On a chain of four vertices, the eccentricities are 3,2,2,3. The centre is vertex 1 under the tie rule. There is no requirement to choose the root of the bookkeeping tree as the centre.

A helpful correctness test is to run a search from each vertex on small random trees and compare its largest distance to the computed answer. Include stars, chains and symmetric branches. These test the sibling exclusion and tied maxima.

### From two passes to rerooting

An edge divides a tree into two components. You can think of every inward or outward value as information about one side of such a cut. Calculating all answers means getting the relevant information from both sides of each edge.

This perspective applies when the contribution from one side combines with contributions from others. For maximum, two largest contributions are sufficient to remove one direction. For sums, subtraction is often available. For products modulo a number, division may be unavailable; prefix and suffix combinations of child messages can support exclusions without division.

To derive a rerooting DP, first specify what a message along a directed edge represents. Then find how to combine incoming messages while excluding the destination edge. Check what contribution the current vertex makes. If both the combination and exclusion are efficient, the two passes can compute all messages in linear or near-linear time.



### Where the picture breaks

The road reports assume every destination lies on one side of a unique incident edge. A graph with cycles can have multiple possible paths to the same destination. The side-of-edge argument and parent-only traversal depend on the tree guarantee.

### Mistakes and misconceptions

> [!watch] Reusing the winner when excluding it
> On chain 0-1-2, using the route through child 1 to compute up[1] would suggest three edges. Exclude 1.

> [!watch] Keeping only different maxima
> Vertex 1 has two leaves, both at distance 1. If you store "best" and "second best **different** value", the second is 0. For the first leaf the other one is then forgotten, and its distance is too small. Equal values from two children are two entries.

> [!watch] Counting vertices instead of edges
> If a leaf starts with 1, a tree of a single vertex has the largest distance 1, although there is nowhere to go. All values are one too large. Leaves start with 0, and each edge adds 1.

> [!watch] Computing the upward values from the leaves
> On the chain 0-1-2 the value for 2 needs the one for 1, and that needs the one for 0. If you go from the leaves up, it is still 0. The first pass goes from below, the second from the root down.

> [!watch] Looking only downwards
> At the end of a chain with 5 vertices there is nothing below, so you report the distance 0. The other end is 4 away. The farthest vertex may lie above. Take the larger one of the downward and the upward value.

> [!watch] Asking all siblings again for each child
> In a star with 100,000 leaves each leaf would look at 99,999 siblings: 10^10 steps. The two best values of the centre are enough. If the child itself gave the best one, take the second.

> [!watch] Expecting a subtree as one block
> The list was made with a queue, level by level: 0, 1, 2, 3, 4, 5. The subtree of 1 is {1, 3, 4}, with a gap. The list guarantees only that parents stand before children. For blocks you need a depth-first order.

### Check yourself

What is the eccentricity of a one-vertex tree?

<details class="answer">
<summary>Count edges.</summary>

0. The vertex itself is the only goal, and it is 0 edges away. Good code gives this without a special case.

</details>

What are the eccentricities of a four-vertex star?

<details class="answer">
<summary>Look at centre and leaves.</summary>

The centre has one, leaves have two.

</details>

Why keep the winning child's label?

<details class="answer">
<summary>An excluded contribution might tie.</summary>

For this one child the largest contribution came from itself. If it asks for the best way **outside** its subtree, you must use the second largest. The label tells you when.

</details>

If first=5, second=3 and v supplies first, what sibling value is used?

<details class="answer">
<summary>Remove v.</summary>

Three. The first value came from `v` itself, so it does not count for `v`.

</details>

What direction does up[v] describe?

<details class="answer">
<summary>Remove edge to parent.</summary>

To goals outside the subtree of `v`, measured from `v`. The first edge of each such way leads to the parent.

</details>

Does choosing another bookkeeping root change final eccentricities?

<details class="answer">
<summary>Distances are independent of rooting.</summary>

No. "Up" and "down" exchange their roles for some vertices, but together they always cover all other vertices. The farthest of these does not depend on the root.

</details>

### Change one thing

Attach a new vertex 6 to leaf 5 in the example. The longest path from 3 to 6 has length five. Vertex 0's down becomes three, its other child contribution stays two, and vertex 1's up becomes four. The farthest distance of 3 becomes five.

### Variants and extensions

For nonnegative weighted edges, replace the constant one by the edge's weight and store lengths in long long if needed. The zero-length option remains valid when stopping at the current vertex is allowed. For a maximum-sum path with signed weights, carefully define whether the empty path is acceptable and how negative contributions are handled.

If the weights change between the questions, see [[TR-09.07]].

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-05/01.trace.md}}

### Quick recap

Use one rooted order and two passes. Down gathers information from children. Up uses the parent direction and the best other child. Preserve the top two contributions from distinct children to avoid sending a route back along its entering edge.
