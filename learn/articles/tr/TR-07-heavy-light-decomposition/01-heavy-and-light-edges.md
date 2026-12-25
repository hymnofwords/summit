---
id: TR-07.01
title: "Heavy and light edges"
level: L6
hard: true
prereqs: [DS-09]
cues: ["heavy and light edges"]
---

> [!story]
> A train network shaped like a tree needs to support questions about the maximum delay anywhere along a route between two stations. A route can climb one branch and descend another. A segment tree works well for a line of stations, but how can we use that strength on a branching network? Heavy-light decomposition breaks the tree into carefully chosen chains so that arbitrary routes use only a small number of chain pieces.

### The picture

> [!picture]
> Imagine a railway planner marking one main continuation at each junction. The main continuation leads toward the branch containing the most stations. All other continuations are side lines. Main continuations join into stretches without forks, while side lines start new stretches.
>
> | In the situation | In the method |
> |---|---|
> | Number of stations beyond a branch | Size of child subtree |
> | Main continuation | Heavy edge to largest child |
> | Side line | Light edge |
> | Maximal connected stretch of main continuations | Heavy chain |

![The heavy edges join a tree into disjoint chains while light edges connect their heads to parents.](img/01.svg)

### The idea in plain words

Root the tree once. For each vertex, calculate how many vertices lie in each child subtree, including the child itself. Choose one child whose subtree is largest. Mark its connecting edge as heavy. Mark all the other child edges as light.

If a vertex has no children, it has no heavy continuation. If several children tie for largest, choose any one of them. Each internal vertex with at least one child has exactly one chosen heavy child.

Now follow heavy edges downward. At each vertex there is at most one heavy edge going to a child. There can also be at most one heavy edge from its own parent. Therefore heavy edges form disjoint chains rather than branching networks.

The top vertex of a chain is its head. The root is the head of its own chain. Every light child starts another chain. This creates a partition: every vertex belongs to exactly one heavy chain.

The original edges are still present. Light edges are needed to move between chains during queries. The decomposition is a way to organise tree vertices, rather than physically changing the tree.

### A tiny example by hand

Use eight vertices labelled 0 through 7. Edges are 0-1,0-2,1-3,1-4,3-5,2-6,6-7. Root at 0.

Leaves 4,5 and 7 have subtree size one. Vertex 3 contains itself and 5, so its size is two. Vertex 6 contains itself and 7, so its size is two. Vertex 1 contains 1,3,4,5, so its size is four. Vertex 2 contains 2,6,7, so its size is three. The root contains all eight vertices.

| Vertex | Size | Heavy child |
|---:|---:|---:|
| 0 | 8 | 1 |
| 1 | 4 | 3 |
| 2 | 3 | 6 |
| 3 | 2 | 5 |
| 4 | 1 | none |
| 5 | 1 | none |
| 6 | 2 | 7 |
| 7 | 1 | none |

The chosen heavy edges are 0-1,1-3,3-5,2-6,6-7. The light edges are 0-2 and 1-4. Following the heavy edges produces the chains [0,1,3,5], [2,6,7] and [4]. Their heads are 0,2 and 4 respectively.

A route from vertex 4 to vertex 7 follows 4-1-0-2-6-7. It uses a one-vertex segment in the chain headed by 4, a two-vertex segment in the chain headed by 0, and a three-vertex segment in the chain headed by 2. The later lessons show how to extract exactly those segments without walking each vertex.

> [!pause] Could choosing 2 instead of 1 as the heavy child of 0 give a valid chain partition?

Yes, but that choice would violate the largest-child rule in this example. The partition alone does not establish the logarithmic guarantee. The selection rule is what gives the guarantee.

### The precise version

Let parent[u] identify the neighbour toward a fixed root. Set parent[root]=-1. Let depth[u] count the number of edges from the root, and set size[u]=1 plus the sizes of its children.

Build a parent-before-child order by traversing the tree. Process the order backwards to compute every subtree size. At each vertex, compare completed child sizes and store one child of maximum size in heavy[u]. If there are no children, heavy[u]=-1.

Define an edge from parent u to child v as heavy when v=heavy[u]. Every other parent-child edge is light.

To assign chain heads, begin with head[root]=root. A heavy child inherits its parent's chain head. A light child becomes its own head. Applying this rule down the tree assigns every vertex a unique head.

The decomposition uses only tree structure, not vertex weights or future queries. Changing a vertex's value or an edge's weight does not change which child has the largest number of vertices. Reconnecting an edge or changing the bookkeeping root can require rebuilding the decomposition.

### Why the chains are disjoint

Consider the graph consisting of the original vertices and only the heavy edges. Each vertex has at most one heavy edge to a child. It also has at most one parent in the original rooted tree and therefore at most one heavy edge towards the root.

Every vertex has degree at most two in this reduced graph. It contains no cycles because removing edges from a tree cannot create a cycle. Each connected component of an acyclic graph of maximum degree two is a path or isolated vertex.

Thus every heavy component is a chain. Its unique shallowest vertex is its head. This vertex is either the original root or is connected to its parent by a light edge. Every other vertex on that chain is entered from its parent by a heavy edge.

The head assignment rule preserves that component membership. Along a heavy edge the head is inherited. Across a light edge the child starts a different component, so its head is itself. Induction away from the root shows that all vertices receive the correct chain head.

> [!picture]
> Imagine removing the side-line connections on a railway map but keeping every station. The main-line connections remain as separate straight stretches. A single isolated station is a stretch of length one.
>
> | Railway piece | HLD fact |
> |---|---|
> | At most one main line continuing downward | One heavy child |
> | At most one main line arriving from above | One parent edge |
> | No circular routes | Heavy-edge components are paths |

The term heavy does not mean an edge has a large numeric weight. It describes which child is selected based on subtree vertex count. In a chain every edge is heavy. In a star only one edge from the root is selected as heavy, and every other leaf forms its own one-vertex chain.

> [!pause] On a perfect binary tree, two children of a vertex have equal sizes. Must both be heavy?

No. Choose one. The other is light, and its size is strictly less than half the parent's size because the parent itself contributes one vertex.

### What it costs

Rooting the undirected tree examines every edge in both directions. A parent-before-child list takes O(n) time and memory. Processing the list backwards examines child edges and calculates size and heavy child in O(n) time.

Assigning chain heads and array positions requires another traversal. This also costs O(n). The number of chains can be large, even linear in n on a star, but the key property concerns how many chains a single route crosses. The next lesson derives that bound.

Parent labels, sizes, depths and positions fit in int for n<=200,000. Structure arrays use O(n) memory. An explicit traversal avoids a call stack of size n on a chain.

### C++20 code

{{code: TR-07/hld.hpp region=sizes}}

The constructor first constructs visit, a list whose parents appear before their children. The loop uses the list as a queue, adding unvisited child vertices after skipping the recorded parent edge. The connected-tree guarantee makes the parent check sufficient.

In reverse visit order, every child's size is known. The current vertex begins with size one. For each child, add its size and update the selected heavy child if it is larger than the one previously chosen. Ties keep the first encountered maximum.

The constructor finally calls decompose to assign heads and positions. In this region, those later steps use the already computed heavy array.

{{code: TR-07/hld.hpp region=positions}}

An explicit stack holds pairs of vertex and chain head. Pop a pair, store its head and assign its position. Push light children with their own heads, then push the heavy child with the inherited head. A stack is last-in-first-out, so the heavy child is visited next. This ordering will make each heavy chain consecutive in a single array.

### Example problem E1

A utility network has a fixed tree and requests information about the signals along routes. It needs a structural preprocessing stage that identifies each vertex's heavy chain. Before writing any range query code, test this stage independently.

Take the eight-vertex example. The expected head array in label order is [0,0,2,0,4,0,2,2]. All vertices in the chain from 0 through 1,3 and 5 share head 0. Vertex 4 is its own chain and the branch 2,6,7 shares head 2.

Print the subtree sizes and heavy children as a diagnostic. For every vertex u with heavy[u]!=-1, verify that parent[heavy[u]]=u and that its size is at least the size of every other child. For every light child v, verify head[v]=v. For every heavy child, verify head[v]=head[u].

Test a chain of n vertices. There should be one chain with all head values equal to the root. Test a star. The root and one chosen leaf form a chain, and the remaining leaves are isolated chains. The number of chains is n-1 when n>=2.

These tests establish that your arrays capture the intended decomposition. The actual performance advantage still needs a proof: why does a path between arbitrary vertices cross only logarithmically many side lines?



### Where the picture breaks

A railway network can contain loops and junctions with several main lines. The decomposition requires a rooted tree and chooses at most one heavy child per vertex. Numeric railway traffic and edge weights do not determine the heavy choice.

### Mistakes and misconceptions

> [!watch] Choosing the biggest edge weight
> Child A hangs on a road of weight 100 and is a leaf. Child B hangs on a road of weight 1 and has 50 vertices below it. If the "heavy" edge goes to A, the walk into B is a light step that does not halve anything. "Heavy" means the size of the subtree. Weights of roads play no part.

> [!watch] Using number of children instead of subtree size
> Child A has three leaves: size 4. Child B has one child, but a chain of 10 vertices in total. Counting children, you choose A. Then the step into B goes to the larger part, and the proof with halving breaks. Compute `size` from the leaves upwards, and compare that.

> [!watch] Marking all children of equal size
> If two children have the largest subtree, and you mark both edges, the chain splits into two arms. A chain must be a line, so that its vertices get consecutive positions. Take exactly one of them, for example the first.

> [!watch] Using the heavy child of a leaf
> A leaf has none. If the entry is 0, the program believes that vertex 0 continues the chain, and it walks in a circle. Fill the array with -1 and test before you use it as an index.

> [!watch] Computing sizes from the top down
> Vertex 1 has size 4, but only after 3, 4 and 5 are finished. If it is computed first, it sees children of size 0 or 1, and the wrong child may become heavy. Go through the parent-first order **backwards**.

> [!watch] Passing the chain head to every child
> In the example vertex 4 is a light child of 1. If it inherits the head 0, the program treats 0-1-4 as one chain, and the positions between do not fit. Only the heavy child takes over the head. A light child is its own head.

> [!watch] Removing light edges from the query graph
> The tree is cut into chains for the **storage** only. A route from one chain to another still uses the light edge between them. If you delete these edges, most pairs seem to have no route, and their values are missing. Jump over the light edge from the head to its parent.

### Check yourself

How many heavy children can one vertex have?

<details class="answer">
<summary>Check the maximum-choice rule.</summary>

At most one, namely the child with the largest subtree. This is why heavy edges form lines and never branch.

</details>

What is the heavy child of a leaf?

<details class="answer">
<summary>There are no candidates.</summary>

None, because a leaf has no children. The entry holds -1.

</details>

Why can heavy components not form cycles?

<details class="answer">
<summary>They are a subgraph of a tree.</summary>

The heavy edges are part of a tree. Removing edges from a tree cannot create a cycle.

</details>

On a 10-vertex chain, how many heavy chains?

<details class="answer">
<summary>Every non-leaf has one child.</summary>

One. Each vertex has a single child, and that one is heavy.

</details>

What is the head of a light child?

<details class="answer">
<summary>It starts a new component.</summary>

The light child itself. The edge above it is light, so no chain comes in from above and a new one begins.

</details>

Can a change in vertex scores alter the heavy choice?

<details class="answer">
<summary>The rule uses vertex counts.</summary>

No. The choice depends only on subtree sizes, and scores do not change them.

</details>

Does an arbitrary chain partition have the logarithmic crossing property?

<details class="answer">
<summary>Think about a chain cut at every edge.</summary>

No. The proof needs that a light child has less than half of the parent's subtree. Only the "largest child" rule gives that.

</details>

### Change one thing

Attach a vertex 8 to 7 in the example. The size of subtree 2 becomes four, tying subtree 1. With the given child ordering the heavy child at 0 remains 1, while chain 2 extends to 8. Both largest-child choices would be valid.

### Variants and extensions

Some sources mark a child heavy only if its size is at least half of the parent's size. That can leave a non-leaf with no heavy child. The largest-child convention always chooses one when possible and preserves the needed light-edge halving property. The remaining lessons use that convention consistently.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-07/01.trace.md}}

### Quick recap

Root the tree, compute subtree sizes, and choose a single largest child as heavy. Heavy edges form disjoint chains. Assign the same head along each heavy edge and a new head across each light edge.
