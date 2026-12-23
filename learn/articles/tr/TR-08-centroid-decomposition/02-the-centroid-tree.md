---
id: TR-08.02
title: "The centroid tree"
level: L6
hard: true
prereqs: [TR-08.01]
cues: ["the centroid tree"]
---

> [!story]
> Finding one centroid lets us split a large tree into balanced regions. But we want to answer questions about vertices everywhere in the original tree. The next step is to repeat the splitting procedure inside each surviving region. The chosen centroids form a new rooted tree whose height is logarithmic, even if the original tree is a chain.

### The picture

> [!picture]
> Imagine a coordinator dividing a town into balanced districts. The coordinator chooses a local office, then delegates each remaining district to a new local office. Those offices repeat the process with their own districts. Draw an organisational chart connecting each new office to the office that delegated its district.
>
> | In the situation | In the method |
> |---|---|
> | Local office | Centroid of a current component |
> | Surviving district | Component after removing the centroid |
> | Office that delegated a district | Centroid parent |
> | Levels of organisational chart | Decomposition recursion levels |

![Repeated centroid removals create a separate parent tree of balanced recursive components.](img/02.svg)

### The idea in plain words

Choose a centroid of the original tree. Record it as the root of a new tree, called the centroid tree. Temporarily remove it from the original tree. Every surviving connected component has at most half the original tree's vertices.

Recursively repeat the operation on every surviving component. Each new centroid receives the centroid that created its component as its centroid parent. Remove it, then process its smaller surviving components. Stop when there is no component left.

Every original vertex eventually becomes the centroid of some component. Each receives one parent in the centroid tree, except the initial centroid, which is its root. The centroid tree has the same vertex labels as the original tree but usually different edges.

A centroid-tree edge expresses a decomposition relationship. It may connect two vertices separated by several original edges. Therefore distances must still be measured in the original tree. The centroid tree tells us which centroids are relevant to each vertex and provides a logarithmic hierarchy for queries.

### A tiny example by hand

Use the seven-vertex tree with edges 0-1,1-2,2-3,2-4,4-5,4-6. Its initial centroid is 2. Removing it leaves components {0,1}, {3}, and {4,5,6}.

For {0,1}, both vertices satisfy the centroid condition. Choose the smaller label, 0. Record centroid parent[0]=2. Removing 0 leaves vertex 1, whose centroid parent becomes 0.

For the singleton {3}, its centroid is 3. Record parent[3]=2. Removing it leaves nothing.

For {4,5,6}, the centroid is 4 because removing it leaves two singleton components. Record centroid parent[4]=2. Vertices 5 and 6 then become centroid children of 4.

| Original vertex | Centroid parent | Component when chosen |
|---:|---:|---|
| 0 | 2 | {0,1} |
| 1 | 0 | {1} |
| 2 | -1 | All seven vertices |
| 3 | 2 | {3} |
| 4 | 2 | {4,5,6} |
| 5 | 4 | {5} |
| 6 | 4 | {6} |

The centroid-tree edges are 2-0,0-1,2-3,2-4,4-5,4-6. The edge 2-0 is not an original edge; the original route between those vertices is 2-1-0.

For vertex 1, the centroid ancestor chain is [1,0,2] if read upward from its own centroid-tree vertex. Their original-tree distances from 1 are respectively 0,1,1. The stored ancestor list in the implementation is built in the reverse order [2,0,1], with distances [1,1,0].

> [!pause] What is the original-tree distance between 0 and 2? What is their centroid-tree edge distance?

The original distance is two because the route passes through vertex 1. The centroid-tree distance is one because 0 is a centroid child of 2. Always use original-tree distances for path queries.

### The precise version

Maintain blocked[u] to identify vertices already chosen as centroids. Initially all vertices are live. Call build(start=0,parent=-1).

In a build call, collect exactly the live component containing start. Choose a centroid c of that component using local sizes. Set centroid_parent[c] to the centroid parent supplied by the caller and set blocked[c]=true.

For every live neighbour v of c, the vertices reachable from v without crossing blocked vertices form one surviving component. Before recursively processing those components, record useful distance information. Add (c,0) to anc[c]. For every vertex u in each neighbour component, calculate its original-tree distance d to c and append (c,d) to anc[u]. Store the list of distances from c to each separate neighbour component as groups[c].

Then recursively call build(v,c) for every still-live neighbour v. The calls only traverse live vertices. Because removing c separates its neighbour components, a recursive call on one cannot visit vertices in another.

We store two kinds of information. The centroid parent array describes the new hierarchy. The ancestor-distance lists describe original-tree distances to every centroid encountered while splitting each vertex's containing component. The component distance groups support counting paths.

### Why it forms a tree

At the start all vertices belong to one component. A build call on a nonempty component chooses one live vertex c and blocks it. Thus every build call chooses a distinct vertex. Every surviving component is eventually processed, and the total number of live vertices decreases by one per call. Eventually each original vertex has been chosen exactly once.

The first chosen centroid has no parent. Every later centroid is chosen in a component created by a previous centroid, so it receives exactly one parent that was chosen earlier. Following centroid parent pointers always moves to an earlier choice. This prevents cycles. Each chain of parent pointers eventually reaches the first centroid because each recursive call has a parent call. The resulting n-1 edges form a rooted tree.

### Why the height is logarithmic

After removing a centroid from a component of size m, every surviving component has size at most floor(m/2). A recursion branch therefore processes component sizes no greater than n,n/2,n/4 and so on. The last nonempty size is at least one.

Thus a vertex can belong to at most floor(log2 n)+1 recursive components before it is selected as a centroid. Equivalently, every vertex's centroid ancestor list contains O(log n) entries. On a singleton, the list has just (itself,0).

> [!picture]
> Imagine a stack of district reports. The first report covers all n people. Each next report on one branch covers at most half the preceding report. A particular person appears on at most logarithmically many reports.
>
> | Report level | Bound on component size |
> |---|---|
> | Initial | n |
> | Next | n/2 |
> | Two splits | n/4 |
> | Last nonempty component | at least 1 |

### Why the original distance lists are correct

When c is chosen, its current live component is a connected subtree of the original tree. The unique original path between any two vertices of that component lies inside it. If the path left through a blocked vertex, that blocked vertex's removal would have separated the two vertices, contradicting their being in one live component.

For every neighbour component of c, start a traversal with distance one at that neighbour. Following each live edge adds one. The removal of c prevents crossing between its neighbour components. Every vertex belongs to exactly one of those groups, except c itself at distance zero.

Consequently the appended distances are exact original-tree distances. The list for u includes each centroid selected on the unique decomposition branch containing u, ending when u itself is chosen. No unrelated centroid appears in that list.

> [!pause] Why must distance lists be collected before calling build on the surviving components?

Those recursive calls block more vertices. If we tried collecting distances afterwards, the current component's vertices would no longer all be live and many required distances would be missed.

### What it costs

At each decomposition depth, the current components partition a subset of the original vertices. A vertex participates in at most one component per depth. The work to collect components, calculate local sizes, choose their centroids and collect distances is bounded by adjacency scans over the participating vertices.

The original tree has total degree 2(n-1). At any one decomposition level, every participating vertex's adjacency list is scanned a constant number of times. Thus the work per level is O(n) even when some scanned edges lead to blocked vertices. There are O(log n) levels, giving O(n log n) preprocessing time.

The centroid parent array and scratch arrays use O(n) memory. Each vertex stores O(log n) ancestor-distance records. Every non-centroid vertex in a component appears in one distance group of that component, giving O(n log n) total stored group entries. The code keeps those entries because later counting and dynamic query examples both use them.

The recursive build calls have logarithmic depth. The component traversals and distance traversals use explicit vectors and stacks, so a long original chain does not produce n nested DFS calls.

### C++20 code

{{code: TR-08/centroid.hpp region=find}}

The constructor stores a reference to the original adjacency list, so that list must remain alive while the CentroidTree object is in use. It allocates the arrays once. Each local component collection overwrites the local parent and size entries of its live vertices, then chooses its centroid using the current component size.

{{code: TR-08/centroid.hpp region=build}}

The build method records its chosen centroid's parent and marks it blocked. It appends the zero-distance record for c. Each live neighbour starts an explicit distance traversal, accumulating that group's distances and appending the current centroid record to each visited vertex.

After recording all groups, the second neighbour loop recursively processes each still-live component. A completed recursive call blocks its whole region before returning, but the other neighbour regions remain live because they are disjoint.

The blocked flags are permanent for the construction. At the end all vertices are blocked, since every vertex has become a centroid. Later queries use the precomputed parent and ancestor records rather than traversing live components.

### Example problem E1

A city wants a balanced responsibility hierarchy to support later distance queries. Given an arbitrary tree, print the centroid parent of each original vertex, using -1 for the root and smaller-label tie-breaking.

Construct CentroidTree directly. Print its parent array, indexed by original label. For the seven-vertex example, the output is [2,0,-1,2,2,4,4].

To verify a construction, remove the first centroid from the original tree and independently enumerate its connected components. Each must contain at most half the original vertices. For each component, find the centroid child assigned to that component and repeat. This checks the actual decomposition, rather than just confirming that the returned parent array is an acyclic tree.

On a chain of n vertices, choosing central vertices gives nested components of roughly half sizes. The centroid tree has logarithmic height instead of the original chain's linear height. On a star, the original centre is the first centroid and every leaf becomes its direct centroid child.

This balanced hierarchy is the basis for the path-counting and nearest-marked algorithms that follow.



### Where the picture breaks

The organisational chart describes who delegated a component. It does not represent physical roads. Two adjacent vertices in the centroid tree can be several edges apart in the original tree. Use stored original distance records for distance calculations.

### Mistakes and misconceptions

> [!watch] Using the subtree sizes of the whole tree
> After removing 2, the part {4, 5, 6} has three vertices. The old sizes still speak of seven, so "at most half" is tested against the wrong number, and a bad centroid is chosen. Compute the sizes again in each component.

> [!watch] Connecting a centroid to its original parent
> The chain 0, 1, …, 6 has the centroid 3. The left piece 0, 1, 2 has the centroid 1. In the new tree, the parent of 1 is 3, although its neighbour in the chain is 2. If you use the old parent, the depth of the new tree is no longer small. Pass the last centroid on as a parameter.

> [!watch] Entering a removed vertex again
> From 4 the neighbour 2 is still in the adjacency list, although it was removed. If you do not test, the walk returns to the whole tree, components overlap, and the recursion never ends. Skip blocked neighbours in **every** walk.

> [!watch] Measuring distances after the recursion
> When the children are finished, all their vertices are blocked. A walk from the centroid then sees nobody, and the lists stay empty. Measure all distances in the component **first**, then block the centroid and recurse.

> [!watch] Using centroid-tree edge count as original distance
> In the chain 0 to 6, the centroid 1 hangs directly below the centroid 3. That is one edge in the new tree, but the road from 1 to 3 has length 2. If you add up new edges, all distances are too short. Store the original distance to each centroid during its search.

> [!watch] Assuming every level contains all n vertices
> In a chain of 7, the levels contain 7, 6 and 4 vertices, because the chosen centroids are gone. If you allocate or test with "exactly n per level", the count is wrong from the second level on. For the running time, `n` is only the upper limit of each level.

> [!watch] Recursive walks on a long path
> The centroid tree is only about 17 levels deep, but the first walk covers the original tree. On a path with 200,000 vertices that is 200,000 nested calls. Write the walks inside the components with your own list.

### Check yourself

What is the centroid parent of the initial centroid?

<details class="answer">
<summary>There is no preceding split.</summary>

-1: it was created by no other centroid.

</details>

Why is each original vertex selected exactly once?

<details class="answer">
<summary>Look at blocking.</summary>

Each call removes its centroid for good, and a removed vertex is never part of a later piece. Every vertex remains until it is chosen.

</details>

What is the maximum recursion depth order?

<details class="answer">
<summary>Every component size halves.</summary>

`O(log n)`. Each level at least halves the component.

</details>

What does anc[u] store?

<details class="answer">
<summary>Think of all components containing u.</summary>

Pairs of a centroid and the distance to it, measured in the **original** tree.

</details>

Why do two child components never overlap?

<details class="answer">
<summary>Removing their common centroid disconnects them.</summary>

The original graph is a tree, so no alternate edge reconnects them.

</details>

How many vertices does the centroid tree have?

<details class="answer">
<summary>Every original label is eventually selected.</summary>

Exactly `n`. Every vertex becomes a centroid once.

</details>

Why store groups separately rather than just one combined distance list?

<details class="answer">
<summary>The next path-counting lesson needs branch identity.</summary>

Two vertices of the same group may be connected without passing the centroid. With separate lists, such pairs can be left out.

</details>

### Change one thing

Use a chain with four vertices. With smaller-label tie-breaking the first centroid is 1. Its remaining components are {0} and {2,3}; choose 0 and 2 respectively, then 3 below 2. The centroid parent array is [1,-1,1,2].

### Variants and extensions

A centroid decomposition can call user-defined processing code while each component is live, instead of retaining all its distance lists. That reduces memory if queries are purely offline. The version here stores ancestor distances and grouped distances to support several independent applications.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-08/02.trace.md}}

### Quick recap

Choose and block a centroid in every live component. Link newly chosen centroids to the previous centroid that created their component. The balanced recursion gives logarithmic height. Store original distances to ancestor centroids before recursing.
