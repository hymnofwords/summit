---
id: TR-08.01
title: "Finding a centroid"
level: L6
hard: true
prereqs: [DS-09]
cues: ["finding a centroid"]
---

> [!story]
> A disaster-response team wants to temporarily remove one junction from a tree-shaped road network. It wants every remaining disconnected region to contain at most half the original number of junctions. Such a choice lets a divide-and-conquer algorithm solve smaller regions without one large region dominating the work. The remarkable fact is that every nonempty tree has such a vertex, called a centroid.

### The picture

> [!picture]
> Imagine separating a hanging mobile at one connector. Every branch hanging from that connector becomes a separate group of pieces. We want a connector at which no detached group contains more than half of all pieces. Start at any connector and move toward an oversized group if one exists.
>
> | In the situation | In the method |
> |---|---|
> | Connector | Vertex |
> | Detached group after removing connector | Component of tree minus that vertex |
> | Number of pieces | Component size |
> | Balanced connector | Centroid |

![A centroid is a vertex whose removal splits the current tree into components of size at most half.](img/01.svg)

### The idea in plain words

Removing a vertex from a tree disconnects its neighbours into separate components. Every neighbour belongs to exactly one resulting region. If the largest of these components is at most half the original tree size, the removed vertex is a centroid.

Root the current tree anywhere. For each vertex u, calculate the size of its subtree. Removing u creates one component for each child, of size equal to that child's subtree. If u has a parent, the region towards the parent contains every vertex outside u's subtree. Its size is the total number of vertices minus size[u].

To test whether u is a centroid, take the maximum over all these component sizes. For the root there is no parent-side region, so that contribution is zero.

There is always at least one centroid. In a tree with two centroids they are adjacent. A simple way to find a centroid is to start at the root and move into a child region larger than half the current tree. A scan of the component sizes gives another straightforward implementation and allows a deterministic tie rule.

### A tiny example by hand

Use seven vertices. Edges are 0-1,1-2,2-3,2-4,4-5,4-6. Root at 0. The subtree sizes are shown below.

| Vertex | Subtree size | Child component sizes | Parent-side size | Largest after removal |
|---:|---:|---|---:|---:|
| 0 | 7 | 6 | 0 | 6 |
| 1 | 6 | 5 | 1 | 5 |
| 2 | 5 | 1,3 | 2 | 3 |
| 3 | 1 | none | 6 | 6 |
| 4 | 3 | 1,1 | 4 | 4 |
| 5 | 1 | none | 6 | 6 |
| 6 | 1 | none | 6 | 6 |

Half of seven is 3.5, so an integer component size must be at most three. Vertex 2 meets that requirement. Removing it leaves groups {0,1}, {3} and {4,5,6}, of sizes two, one and three.

Start the oversized-group search at 0. Its child 1 has size six, greater than half. Move to 1. Its child 2 has size five, also greater than half. Move to 2. Its largest child region has size three, and the parent region has size two. There is no oversized component, so 2 is a centroid.

> [!pause] Why is vertex 4 not a centroid even though both its child subtrees have size one?

The region through its parent contains the other four vertices. Four exceeds half of seven. The parent-side component matters.

### The precise version

Let C be a connected, nonempty component of the original tree after some other vertices have been removed. Let m be the number of vertices in C. Root C at an arbitrary start vertex. Use local_parent to orient its edges and size[u] to count vertices in u's rooted subtree within C.

For every u in C, define balance[u] as the largest component size after removing u from C. Its value is max(m-size[u], max size[v] over children v in C). Use zero for an empty maximum.

A centroid is any u with balance[u] <= floor(m/2). When multiple vertices satisfy the rule, we select the smallest original label in the code for reproducible outputs.

In later decomposition levels, ignore every previously blocked vertex. The current component size m counts only vertices still connected to the current start. Its subtree sizes are freshly calculated. Using original global subtree sizes would give wrong balance tests.

### Why a centroid exists

Start at any vertex u of C. If removing u creates a component of size greater than m/2, it is the only such component, because the components are disjoint and their combined size is m-1. Move across the edge into that component, to the neighbouring vertex v.

Let that oversized component have size b>m/2. Removing v creates a component towards u of size m-b < m/2. Thus moving back towards u will never be required on the next step. Any new oversized component must lie inside the previous oversized component, excluding v. Its size is strictly smaller than b.

If no oversized component exists, stop: the current vertex satisfies the centroid definition. Otherwise keep moving. The positive integer sizes of oversized components strictly decrease. This process must terminate, and its final vertex has every component size at most half. Hence a centroid exists.

Rooting the component at the initial vertex makes the same argument simpler to implement. Move from a vertex to a child with subtree size greater than m/2 whenever such a child exists. Once that move is made, the parent-side component at the new vertex is smaller than half. At a vertex with no oversized child, neither the parent-side component nor any child exceeds half. That vertex is a centroid.

> [!picture]
> Place a cursor on a map. If one neighbouring region holds more than half the people, move into it. The region behind the cursor now contains less than half, and each further oversized forward region is smaller than the last.
>
> | Cursor action | Tree argument |
> |---|---|
> | Oversized region | One component of size > m/2 |
> | Move across its connecting edge | Go towards that component |
> | Region behind | Size m-b < m/2 |
> | Stop | Every region satisfies the bound |

### Why there can be at most two

Take any centroid u and neighbour v. Let the component on v's side of edge u-v have size b. Since u is a centroid, b<=m/2. If b < m/2, every vertex in that region is separated from at least the remaining m-b>m/2 vertices by removing it, because the unique route toward u leads into those remaining vertices. No vertex there can be another centroid.

Only a region of size exactly m/2 can contain a second centroid. There can be at most one such region, because the child regions at u partition m-1 vertices. Its first vertex v is also a centroid: the component towards u has size m/2, and every other region lies inside the b-vertex component minus v, so is smaller than m/2.

Any vertex farther inside that component would have a region towards u containing more than m/2 vertices, including v. Hence there is no third centroid. A tree has one centroid or two adjacent centroids, with two only when m is even.

> [!pause] What are the centroids of the four-vertex chain 0-1-2-3?

Vertices 1 and 2. Removing either leaves components of sizes one and two, both at most two.

### What it costs

Collecting the current component visits m vertices and all edges incident to them. In a standalone tree this costs O(m) time. With blocked neighbours from earlier decomposition steps, adjacency scans include edges to blocked vertices; across a full decomposition we account for those scans by vertex degrees in the original tree.

Compute subtree sizes in reverse rooted order. The parent-side size is m-size[u]. Scanning all current vertices and their neighbours to calculate the largest removal component takes linear work in those adjacency entries. In the first call it is O(n).

Memory for the local parent, size and traversal list is O(n). An explicit component traversal avoids deep recursive DFS on a chain. Centroid decomposition itself recurses only over balanced components, so its recursion depth is logarithmic, as the next lesson explains.

### C++20 code

{{code: TR-08/centroid.hpp region=find}}

The component method begins at a live vertex and traverses only edges to unblocked neighbours. The local parent prevents immediately reversing a tree edge. It sets every current size to one, then adds child sizes into parents in reverse order.

The choose method knows m from the component list. For each vertex, initialise largest as m-size[u], and inspect every live child to update that maximum. If all components have size at most m/2, it is a centroid candidate. The code keeps the smallest candidate label.

{{code: TR-08/centroid.hpp region=build}}

The build method calls these two routines for the current live component. After selecting c, it marks c blocked, separating the surviving child regions. The remaining lines record distances and recurse; later lessons explain their purposes. Ignore blocked vertices in every component traversal.

### Example problem E1

A logistics network wants a division hub whose removal separates the network into regions containing no more than half its depots. It prefers the smallest label among eligible hubs.

Read the tree, initialise no blocked vertices, collect the component from root 0 and compute the balance value for each candidate. Select the smallest satisfying the condition. Our CentroidTree constructor performs this as the first step of its full decomposition, so the original centroid is the vertex whose centroid parent is -1.

For a chain of six vertices, the two central vertices 2 and 3 both leave at most three vertices in any component. The smallest eligible label is 2.

For a star with five vertices, removing its centre leaves four singleton components. Removing any leaf leaves a component of size four, which exceeds two. The centre is the unique centroid.

For a singleton, removing the only vertex leaves no nonempty components. The maximum component size is zero, so the vertex is a centroid. This base case is important when building a full decomposition.

The balance criterion concerns counts of vertices. It differs from the centre of a tree, which minimises the largest distance to a vertex. A tree centroid and a distance centre can be different vertices.



### Where the picture breaks

The hanging-mobile picture suggests balancing physical weight. Here balance means the number of vertices in each component after removal. A distance centre or a weighted median solves a different objective unless the problem explicitly makes those definitions coincide.

### Mistakes and misconceptions

> [!watch] Ignoring the parent-side region
> In a chain with 5 vertices, you look at an end. It has no children, so the largest child part is 0, and it seems to be a perfect centroid. But if you remove it, 4 vertices stay together. The part above `u` has `m - size[u]` vertices. Include it in the maximum.

> [!watch] Using global n at every level
> The tree has 100 vertices, and the present piece has 3. The test `part <= 100 / 2` is true for every vertex, so the end of the small chain is chosen too. The pieces then shrink slowly, and the depth grows. Count the piece first, and use its own size `m = 3`.

> [!watch] Not counting the vertex itself
> A leaf has size 1. If all sizes start at 0, they stay 0, and every vertex seems to be a centroid at once. Also the part above, `m - size[u]`, comes out too large. Start with 1 and add the children.

> [!watch] Mixing up centroid and centre
> Take a path of 10 vertices with a star of 100 leaves at one end. The centre lies in the middle of the path, where the farthest distance is smallest. The centroid is the middle of the star, where the vertices are. For halving the **number** you need the centroid.

> [!watch] Keeping the parents of an earlier round
> In a smaller component the walk starts at another vertex, and the parents change. With the old ones, the size above is computed in the wrong direction, or the walk enters a removed part. Set the parent of each vertex again in every round.

> [!watch] Rejecting equality at half
> In a chain of 4 vertices, removing a middle one leaves parts of 1 and 2. The larger part is exactly `4 / 2`. With `part < m / 2`, no vertex passes, and the search runs out of the tree. The definition says **at most** half. Use `<=`, or `2 * part <= m`.

> [!watch] Assuming a centroid is unique
> In the chain 1, 2, 3, 4 both 2 and 3 are centroids. Your program prints 3, the sample shows 2, and you look for a bug that does not exist. For the decomposition either is fine. If the statement wants the one with the smaller number, compare both.

### Check yourself

What is a centroid of a one-vertex tree?

<details class="answer">
<summary>Removing it leaves no components.</summary>

The only vertex. After removing it nothing is left, and that is at most half.

</details>

What component sizes result from removing the centre of a five-vertex star?

<details class="answer">
<summary>Each leaf separates.</summary>

Four parts with one vertex each.

</details>

For m=9 and size[u]=6, what is the parent-side component size?

<details class="answer">
<summary>Subtract subtree size.</summary>

Three: `9 - 6`. Everything that is not below `u` hangs together above it.

</details>

When can two centroids occur?

<details class="answer">
<summary>Look for an equal split across an edge.</summary>

When `m` is even and one edge separates two parts of exactly `m/2` vertices. Then both ends of this edge pass the test.

</details>

Why cannot two oversized removal components exist?

<details class="answer">
<summary>Their sizes sum to at most m-1.</summary>

Two parts with more than half each would together have more than `m` vertices.

</details>

What rule excludes already removed vertices?

<details class="answer">
<summary>Check the blocked array.</summary>

Every walk skips neighbours that are marked as removed.

</details>

Why does the oversized-component search terminate?

<details class="answer">
<summary>Each oversized region gets smaller.</summary>

The size of the oversized part falls with every step, and it is a positive whole number.

</details>

### Change one thing

Add a new leaf 7 to vertex 4 in the example. The tree now has eight vertices. Removing 2 leaves components sizes two, one and four. Removing 4 leaves a component of four through 2 and three singleton leaves. Both 2 and 4 are adjacent centroids. The smallest-label rule selects 2.

### Variants and extensions

For weighted balance, define each component's mass as the sum of nonnegative vertex weights rather than its size. The movement argument extends to positive total mass, but the implementation and tie behaviour need care with zero weights. This topic uses ordinary vertex counts.

When the tables are indexed by depth alone, long paths do the same job in linear time: [[TR-06.06]].

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-08/01.trace.md}}

### Quick recap

A centroid of a current component leaves no removal region larger than half its size. Compute local subtree sizes and the parent-side complement. A centroid always exists; two possible centroids are adjacent and split an even-sized tree in half.
