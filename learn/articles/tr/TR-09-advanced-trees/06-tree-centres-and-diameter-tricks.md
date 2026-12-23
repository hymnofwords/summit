---
id: TR-09.06
title: "Tree centres and diameter tricks"
level: L7
hard: true
prereqs: [TR-09.05]
cues: ["tree centres and diameter tricks"]
---

> [!story]
> An emergency service wants to place a single station so the farthest village is as close as possible. It also wants to report the farthest distance from every vertex, and identify the longest road route. A tree's diameter endpoints contain enough information to solve all these questions after just a few searches. This method also identifies the centres used in the unrooted isomorphism lesson.

### The picture

> [!picture]
> Imagine stretching the longest trail in a tree out as a straight spine. Every other branch attaches somewhere along that spine. A village sitting off the spine must first reach its attachment junction before travelling along the spine toward either endpoint. No branch can be taller than the available distance to the spine ends, because that would create an even longer trail.
>
> | In the situation | In the method |
> |---|---|
> | Longest spine | Diameter path from a to b |
> | Attachment junction | Projection of a vertex onto that path |
> | Branch height | Distance from vertex to projection |
> | Middle of spine | One or two tree centres |

![A diameter spine with off-path branches, showing that eccentricity is determined by its endpoints.](img/06.svg)

### The idea in plain words

The diameter of a tree is the largest distance between any two vertices. A diameter path connects a pair attaining that maximum. Its endpoints are useful because every vertex has one of them among its farthest destinations.

To find a diameter, start a search at any vertex and find one farthest vertex a. Search again from a to find a farthest vertex b. Then a and b are diameter endpoints. Save the parents from the search from a to reconstruct their path.

For unit-edge distances, breadth-first search is convenient. Because a tree has a unique path between vertices, a properly implemented DFS measuring depths also obtains exact distances.

After finding a and b, calculate distances from both. For every vertex u, its eccentricity equals max(dist(a,u),dist(b,u)). The centre is a vertex with minimum eccentricity. It lies at the middle of any diameter path. An even diameter length gives one centre; an odd diameter length gives two adjacent centres.

The centroid from the previous topic balances component sizes after removal. The centre minimises the greatest distance. They are different definitions and need not choose the same vertex.

### A tiny example by hand

Use a chain 0-1-2-3-4 with one additional leaf 5 attached to vertex 2. Start from vertex 5. Distances in label order are [3,2,1,2,3,0]. Vertices 0 and 4 tie for farthest. Choose the smaller label, 0.

Search from 0. Distances are [0,1,2,3,4,3]. The farthest vertex is 4. The diameter length is four, and the reconstructed path is 0-1-2-3-4.

Search from 4. Distances are [4,3,2,1,0,3].

| Vertex | dist(0,u) | dist(4,u) | Eccentricity |
|---:|---:|---:|---:|
| 0 | 0 | 4 | 4 |
| 1 | 1 | 3 | 3 |
| 2 | 2 | 2 | 2 |
| 3 | 3 | 1 | 3 |
| 4 | 4 | 0 | 4 |
| 5 | 3 | 3 | 3 |

Vertex 2 is the unique centre, with eccentricity two. Leaf 5 lies one edge off the middle of the diameter. Its farthest vertices are endpoints 0 and 4, both distance three.

> [!pause] Why is vertex 5's eccentricity three even though the tree's diameter is four?

The diameter is the maximum distance over all pairs. Vertex 5 is not an endpoint of a diameter in this tree, and its own farthest distance is smaller.

### The precise version

Given a nonempty undirected tree with unit-length edges, BFS from any start s. Store the distance array, initialising unseen vertices to -1. Choose a vertex a attaining the maximum distance.

BFS from a and choose a vertex b attaining its largest distance. Call that distance D. Retain the parent array from this second search. Following parent pointers from b back to a gives the diameter path, with D+1 vertices.

BFS from b to obtain the second endpoint distance array. For every original vertex u, compute ecc[u]=max(da[u],db[u]).

For even D, select the path vertex at index D/2. For odd D, select the two vertices at indices floor(D/2) and floor(D/2)+1. The path may be listed from b to a instead of a to b; its middle positions are the same vertices. Sort the resulting centre labels when deterministic output is needed.

### Why diameter endpoints determine eccentricities

Fix any diameter path from A to B, of length D. Every vertex u has a unique projection x on this path: the junction where its route to the diameter first meets it. Let t be the distance from A to x along the diameter, and let h be dist(u,x).

The distances from u to the two endpoints are h+t and h+D-t. Since D is the maximum distance between any vertices, each of those endpoint distances is at most D. Therefore h<=t and h<=D-t. In other words, the height of any branch attached at distance t is at most min(t,D-t).

Now take any second vertex v, with projection y at coordinate s and height j. A route from u to v that travels through their projections has length h+abs(t-s)+j. If the true unique path avoids part of that detour, its length is even smaller. Because j<=min(s,D-s), we can bound the expression.

If s<=t, then abs(t-s)=t-s and j<=s. Thus dist(u,v)<=h+t. If s>=t, then abs(t-s)=s-t and j<=D-s. Thus dist(u,v)<=h+D-t.

Combining both cases, every distance from u is at most h+max(t,D-t), which equals max(dist(u,A),dist(u,B)). The endpoints themselves attain these two distances. Hence the eccentricity of u equals their maximum.

> [!picture]
> Place coordinate marks along the diameter from 0 to D. At a projection s, any attached branch has height at most both s and D-s. Otherwise its tip would be farther than D from one diameter endpoint.
>
> | Diameter coordinate | Distance bound |
> |---|---|
> | Branch to the left of query projection | dist(u,v) <= dist(u,A) |
> | Branch to the right of query projection | dist(u,v) <= dist(u,B) |

This proof is valid even if the projections coincide. The route through the shared projection gives an upper bound on the original path, and the endpoint distances still achieve the desired maximum.

### Why the farthest search finds a diameter endpoint

Start from arbitrary u and let v be any farthest vertex found by BFS. Using the projection notation above, the maximum distance from u is h+max(t,D-t).

Suppose v's projection coordinate s<=t. The previous inequality gives dist(u,v)<=h+t. Because v is farthest, equality must hold, and t must be at least D-t. Equality in the earlier bound also requires j=s. Then dist(v,B)=j+D-s=D, so v is itself a diameter endpoint.

If s>=t, the symmetric argument requires j=D-s and gives dist(v,A)=D. Either way, any farthest v belongs to some diameter path, even when several vertices tie.

Consequently the first BFS finds a diameter endpoint a. A farthest vertex b from a has distance D, since a is a diameter endpoint and no pair can exceed the diameter. The second BFS therefore finds a diameter path.

> [!pause] Does BFS need a special tie-breaking rule to obtain a valid diameter endpoint?

No. The argument applies to every farthest vertex. A deterministic tie rule is useful for reproducible outputs, but does not affect correctness.

### Why the centre is the diameter midpoint

For vertex u with projection coordinate t and height h, its eccentricity is h+max(t,D-t). On the diameter, h=0. The function max(t,D-t) is smallest when t is as close as possible to D/2.

A vertex outside the diameter has h>=1 in a unit-edge tree. Its eccentricity is strictly greater than the eccentricity of its own projection, so it cannot minimise the maximum distance.

Thus the centre set contains precisely the middle vertex of an even-length diameter or the two middle adjacent vertices of an odd-length diameter. The minimum eccentricity, called the radius, is ceil(D/2).

This also establishes that the centre set is an invariant of the unrooted tree. It is defined by eccentricities, rather than by which diameter endpoint labels the algorithm happened to select.

### What it costs

Every BFS in a tree visits each vertex and examines every adjacency entry once. Each search costs O(n) time and O(n) memory. Finding farthest vertices scans distance arrays in O(n). Reconstructing the diameter path visits at most n vertices. Three searches therefore cost O(n) total time and memory.

Distances count edges, at most n-1. All distance fields fit in int for n<=200,000. The arrays of parents, distances and order are heap allocated. BFS uses an explicit queue-like vector and does not depend on the original tree's height.

For weighted trees with positive edge lengths, distance computation still follows unique paths, but ordinary unweighted BFS levels do not represent weights. Use a tree traversal accumulating weighted distances. A weighted diameter midpoint may be inside an edge, so if the centre must be a vertex, its exact definition and selection need care.

### C++20 code

{{code: TR-09/advanced.hpp region=distances}}

bfs_tree creates distance and parent arrays initialised to -1. The start receives distance zero and the vector q stores discovered vertices. Reading q in increasing index order implements a queue; appending an unseen neighbour sets its distance to its parent's distance plus one.

Diameter first searches from vertex zero, then from a, then from b. It reconstructs the path from b back to a through the parents saved from the second search. Select the middle index or indices and calculate eccentricities using the endpoint distance arrays.

{{code: TR-09/advanced.hpp region=iso}}

The isomorphic function reuses these centre labels as invariant root choices. It does not compare the centre labels themselves. It compares rooted canonical descriptions at those vertices using one shared dictionary.

### Example problem E1

A country needs to report its diameter length, a list of centre labels and the eccentricity of every town. All roads are unit length and form a tree.

Construct Diameter. Print length, centre and ecc as requested. No rerooting table is necessary for these specific quantities. In a seven-vertex chain, the diameter length is six, the centre is index three, and eccentricities are 6,5,4,3,4,5,6.

In a chain of six vertices, the diameter length is five and the centres are indices two and three. Both have eccentricity three. A program that always chooses just one middle index would miss a valid second centre.

In a star with n>=3, any two distinct leaves form a diameter of length two. The centre is the hub. The hub has eccentricity one and leaves have eccentricity two. For n=2, both vertices are centres with diameter length one. For n=1, the only vertex is a centre and eccentricity and diameter are zero.

Try a case where centre and centroid differ. Take a long path of vertices 0 through 8 and attach ten leaves directly to vertex 0. The diameter goes from an attached leaf through 0 to vertex 8, with length nine. Its centres are path vertices 3 and 4. The original tree has nineteen vertices. Removing 0 leaves one path component of size eight and ten singleton components, all at most nine. Thus 0 is a centroid even though it is not a centre.

The two notions optimise different structural objectives. Centroid decomposition uses balance for efficient recursion. The diameter method uses distances for eccentricities and centres.



### Where the picture breaks

A stretched diameter spine explains distances in a unit-edge tree. A graph with cycles may have multiple routes and no unique projection onto a chosen longest shortest path. Weighted continuous centres can also occur inside roads, while the implementation here returns vertex centres for unit edges.

### Mistakes and misconceptions

> [!watch] Taking the first farthest distance for the diameter
> On a chain of 5 vertices you start in the middle and find the distance 2. The diameter is 4. The first search only finds an **end** of a longest path. Search again from there.

> [!watch] Assuming that there is one farthest vertex
> In a star every leaf is equally far from the others. If your proof or program relies on "**the** farthest vertex", it seems to fail on ties. It does not matter which one you take: each of them is the end of a diameter.

> [!watch] Printing the diameter for all vertices
> On the chain of 5 the ends have the largest distance 4, the middle has only 2. For each vertex take the larger one of its distances to the two ends of the diameter.

> [!watch] Returning one centre for an odd diameter
> The path 0-1-2-3 has the length 3. Vertices 1 and 2 both have the largest distance 2. If you return only one, two drawings of the same tree may get different roots. For an odd length return both middle vertices.

> [!watch] Mixing up edges and vertices
> A diameter with 4 edges has 5 vertices, and the middle one has the index 2 in the list. If you compute `5 / 2` from the number of vertices, that fits by chance; with 5 edges there are **two** middles, 2 and 3. Compute with the number of edges.

> [!watch] Taking the centroid for the centre
> A path of four roads carries ten extra leaves at one end. The centroid sits at that end, where most vertices are. The centre is in the middle of the path, because it minimises the **farthest** distance. Two questions, two places.

> [!watch] Breadth-first search on weighted edges
> One road of length 10 and three roads of length 1 each lead away from a vertex. The search by number of roads calls the end of the three "farthest", with distance 3. Add the lengths: in a tree there is only one path, so any walk that adds weights will do.

### Check yourself

What is the diameter of a singleton?

<details class="answer">
<summary>No edges.</summary>

Zero: the only path has no edges.

</details>

If the diameter length is eight, how many centres exist?

<details class="answer">
<summary>Eight is even.</summary>

One. With an even length, one vertex stands exactly in the middle, 4 from both ends.

</details>

If the diameter length is nine, what is the radius?

<details class="answer">
<summary>Round half upward.</summary>

Five: the longer half of 9.

</details>

Why can a branch height at projection t not exceed D-t?

<details class="answer">
<summary>Compare its tip to endpoint A.</summary>

Its distance to A would otherwise exceed D.

</details>

How do you calculate eccentricity with two endpoint arrays?

<details class="answer">
<summary>Use the greater distance.</summary>

`max(da[u], db[u])`: one of the two ends of the diameter is always among the farthest vertices.

</details>

Why does any farthest vertex found in the first BFS work?

<details class="answer">
<summary>Equality in the diameter-projection bound.</summary>

Whatever vertex you start from, the farthest one is always an end of some longest path. Otherwise you could make the longest path longer by going to it. So the second search finds the full length.

</details>

Why are centres useful for unrooted isomorphism?

<details class="answer">
<summary>Their definition uses distances.</summary>

They depend only on the shape, so both drawings are rooted at the same place.

</details>

### Change one thing

Attach vertex 6 below leaf 5 in the five-vertex main chain example. The new arm from vertex 2 to 6 has length two, matching the main arms to 0 and 4. Diameter length remains four, the centre stays 2, and vertex 6 now has eccentricity four.

### Variants and extensions

For nonnegative weighted trees, the double-traversal and endpoint eccentricity arguments extend to weighted distances, with care for zero-length ties. When choosing a vertex centre on a weighted tree, inspect the weighted diameter positions or minimise computed eccentricities, rather than using middle array indices.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-09/06.trace.md}}

### Quick recap

Find a farthest endpoint, then its farthest endpoint to obtain a diameter. Distances to those two endpoints determine every eccentricity. The midpoint of a unit-edge diameter gives the invariant tree centre set used for distance optimisation and unrooted isomorphism.
