---
id: TR-05.06
title: "The best path through each node"
level: L5
hard: false
prereqs: [TR-05.05]
cues: ["the best path through each node"]
---

> [!story]
> A hiking organiser wants to mark the longest simple hiking route that passes through each junction of a tree-shaped trail network. The earlier rerooting lesson found the farthest destination when a route starts at a junction. Here a route can approach from one direction and leave in another. For a junction in the middle of a long trail, this can be much greater than its farthest distance.

### The picture

> [!picture]
> Imagine standing in a traffic circle with roads branching in several directions. A long trail through the circle uses one road for its approach and another for its departure. Each direction has a sign showing the greatest possible distance before reaching a dead end. Pick the two greatest signs from different roads, with the option of stopping at the circle instead of using a road.
>
> | In the situation | In the method |
> |---|---|
> | Road direction | Component reached across a neighbouring edge |
> | Sign distance | Longest path contribution from that component |
> | Approach and departure | Two distinct branches |
> | Stop at junction | Zero-length arm |

![Choose two longest arms through a junction from distinct incident edges.](img/06.svg)

### The idea in plain words

A simple path passing through u may have u as an endpoint, or it may enter u along one edge and leave along a different edge. If it uses two directions, its two arms lie in distinct connected components obtained by removing u from the tree.

For each direction, find the longest possible arm from u. The longest path through u is obtained by combining the two greatest arms from different directions. If fewer than two directions are available, use a zero-length arm for the missing one.

We have already calculated all the needed information in the rerooting lesson. The two largest child contributions describe the best downward directions. The outward contribution describes the best route through the parent. Compare these three values to choose the two best distinct directions.

This is why preserving the second-best downward contribution matters even after computing eccentricities. It lets us combine two branches, and it also lets us exclude one branch when computing outward messages.

### A tiny example by hand

Use the six-vertex tree again. Edges are 0-1,0-2,1-3,1-4,2-5. Root at 0. From the earlier directional calculations, the top child arms and upward arm are as follows.

| Vertex | First child arm | Second child arm | Parent arm | Longest path through |
|---|---:|---:|---:|---:|
| 0 | 2 | 2 | 0 | 4 |
| 1 | 1 | 1 | 3 | 4 |
| 2 | 1 | 0 | 3 | 4 |
| 3 | 0 | 0 | 4 | 4 |
| 4 | 0 | 0 | 4 | 4 |
| 5 | 0 | 0 | 4 | 4 |

At vertex 0, choose the two length-two downward arms. One ends at leaf 3 or 4, the other at leaf 5. Their combined path has four edges.

At vertex 1, choose the parent arm of length three and either child arm of length one. For instance, the route from 3 to 5 is 3-1-0-2-5. It passes through 1 and has length four.

At vertex 2, combine the direction to 5 of length one and the parent direction of length three. At any leaf, the route must have that leaf as an endpoint. Its other arm has length zero.

This particular tree has all vertices lying on some diameter path. Consider a different tree with edges 0-1,1-2,2-3,3-4,2-5. The main chain has length four, and leaf 5 hangs from its middle. The longest path through 5 has length three, reaching 0 or 4. The longest path through vertex 2 still has length four.

> [!pause] At vertex 2 in the second tree, can the longest route through it use both endpoints from the same branch?

A route from two vertices in the same component of the tree after removing 2 cannot pass through 2. Their unique path stays within that component.

### The precise version

Use the Directions values from [[TR-05.01]]. Let first[u] and second[u] store the best two downward arm lengths from different children, with zero fillers. Let up[u] be the longest arm through the parent, also zero for the bookkeeping root.

There are two relevant kinds of candidate pair. We may choose two downward arms, giving first[u]+second[u]. We may choose one downward arm and the parent arm, giving first[u]+up[u]. A path using only one direction is covered because the other length can be zero.

The maximum of those two quantities is first[u]+max(second[u],up[u]). This formula is valid even when the parent arm exceeds the first downward arm, because addition is symmetric and the chosen arms still lie in different components.

At a leaf, first and second are both zero, so the answer equals its upward arm. At a singleton, all three values are zero. At the root, up is zero and the formula chooses its two greatest child arms.

### Why it works

Fix u. A simple path containing u splits into two subpaths at u, each running from u to an endpoint of the original path. Either subpath may have length zero when u is an endpoint.

If both arms are nonempty, their first edges must differ. Using the same first edge twice would visit the neighbouring vertex twice, violating simplicity. Since the tree has a unique path between vertices, the two arms then remain in disjoint components of the tree with u removed.

Each arm lies either below one child or in the parent component. Its length is bounded by the longest arm in that component. For two downward directions, the greatest possible total is the sum of the top two downward contributions. For a downward and parent direction, the greatest possible total is the first downward contribution plus the upward one. Two distinct parent directions are impossible because there is at most one parent edge.

Conversely, for any two directions chosen from these alternatives, take a longest arm in each. The arms share only u. Joining them forms a simple path through u of length equal to the sum. If one arm is zero, the other arm alone is a valid path with endpoint u.

Taking the maximum therefore matches an upper bound with an achievable path. It gives the exact optimum through u.

The earlier proof establishes that the stored downward and upward values equal the true longest arm lengths. Thus the formula produces the desired answer at every vertex after the two passes.

### What it costs

The Directions constructor costs O(n) time and memory. After that, calculating the longest path through a particular vertex requires one maximum and one addition. Computing all n answers adds O(n) total work.

Each simple path uses at most n-1 edges, so the answers fit in int for n<=200,000. Combining two arms does not double-count any edge because their directions are distinct. For weighted nonnegative edges, use an appropriate type for the arm lengths and their sum.

A naive approach can calculate distances between all vertex pairs, then check which of their paths pass through each vertex. There are O(n^2) pairs, and checking every vertex can add another factor n. The direction decomposition reduces all that work to a constant amount per edge.

To verify the formula independently on small trees, calculate pairwise distances with searches. A vertex u lies on the unique path between endpoints a and b exactly when dist(a,u)+dist(u,b)=dist(a,b). For each u, enumerate pairs satisfying that equality and take the greatest dist(a,b). This directly checks the required property rather than relying on the same arm recurrence.

### C++20 code

{{code: TR-05/tree_dp.hpp region=directions}}

The inward pass computes the greatest two child arms, storing a winning child's identity for exclusion in the outward pass. The outward pass uses the best sibling direction and up[u] to compute up[v]. Both passes work for n=1 because the arrays start at zero and there are no child edges.

{{code: TR-05/tree_dp.hpp region=through}}

The final function combines the best child contribution with whichever is larger: the second child contribution or the parent contribution. The two selected values represent distinct directions if they are positive. Zero values allow the endpoint case.

If a task requests the length in vertices instead of edges, return this value plus one. A zero-edge path contains a single vertex. Keep this convention explicit when translating between a statement and the recurrence.

### Example problem E1

A hiking festival uses a tree network and wants statistics for every checkpoint. For each checkpoint, report the length of the longest simple route that contains it. A route may start or finish at the checkpoint, and length counts edges.

Read all roads and build Rooted and Directions once. Evaluate best_through for vertices in label order. No separate traversal per checkpoint is needed.

Consider the chain 0-1-2-3-4 with extra leaf 5 attached to 2. Root at 0. The inward arm from 2 through 3 reaches vertex 4 at distance two. The other downward direction to 5 has length one. The parent direction reaches vertex 0 at distance two.

For vertex 2, combine two and two to get four. For leaf 5, the parent arm has length three and no downward arm exists, giving three. For vertex 4, its parent arm reaches 0 at distance four. Vertices 0,1,2,3,4 all appear on the main chain, so their answers are four. The expected output in label order is 4,4,4,4,4,3.

Suppose the festival instead asks whether each checkpoint lies on any longest possible route. Compute the maximum best_through value over all vertices. This is the diameter length: every path contributes to at least one vertex's through value, and every through value comes from a real path. Mark each vertex whose value equals the maximum.

In this example the diameter length is four. Checkpoints 0 through 4 lie on a diameter route, while 5 does not. In a tree with several diameter routes, the test marks every vertex lying on at least one of them.

### Distinguishing three path quantities

There are three related quantities worth naming carefully. Eccentricity(u) is the greatest distance from u to any destination. The through value is the length of the longest path containing u, with either or neither endpoint equal to u. The diameter is the greatest simple-path length anywhere in the tree.

In a chain of five vertices, the middle vertex has eccentricity two, through value four and diameter four. At an endpoint its eccentricity and through value are both four. In the extended chain with the extra middle leaf, the leaf's through value and eccentricity are both three while the diameter is four.

If a statement says "longest path starting from u", use the maximum of incoming directional contributions. If it says "longest path passing through u", combine two different directions. If it asks for the longest path anywhere, maximise either eccentricity or through values across vertices.

This difference affects the final operation even though all three problems can share the same directional preprocessing.

### Recovering endpoints

To recover endpoints rather than just lengths, store the terminal vertex accompanying each directional contribution. A child contribution inherits its child's downward endpoint. An upward contribution inherits whichever endpoint supplies the best permitted arm from the parent. A zero arm ends at the current vertex.

When combining two arms, output the stored terminal vertices as the endpoints. For tie-breaking, compare candidate lengths and then the endpoint labels according to the problem's rule. If the desired tie rule concerns the pair of endpoints, check whether separate local tie decisions preserve the global pair ordering.

The unique path between those endpoints can be reconstructed with parent and LCA information. The length-only code avoids storing such extra data because its tasks ask only for lengths.



### Where the picture breaks

The traffic-circle picture uses distinct directions that never meet again. In a graph with cycles, two chosen arms might rejoin at another junction and no longer form a simple path together. The tree's unique paths justify their disjointness.

### Mistakes and misconceptions

> [!watch] The larger arm instead of the sum
> In the middle of a chain with 5 vertices both arms are 2 long. The path through it has 4 edges, not 2. The larger arm alone answers the question "how far is the farthest vertex?".

> [!watch] Using the longest arm twice
> A leaf has one arm of length 4. `4 + 4 = 8` would mean to walk there and back over the same edges. The second arm must begin with **another** edge. If there is none, it is 0.

> [!watch] Forgetting the way upwards
> Vertex 3 is a leaf and has no arm below. Without the way over its parent you get 0, although the path 3–1–0–2–5 begins here. There are three candidates: the two best children and the parent. Add the two largest.

> [!watch] Two copies of the same child
> Child 1 gives the length 2, child 2 gives the length 1. A loop that visits child 1 twice, or stores its value in both places, reports 4 instead of 3. Move the old best value to the second place only when a **new** child arrives.

> [!watch] Printing the diameter for every vertex
> The longest path of the tree has 4 edges. But through a leaf that hangs at the middle, the best path has only 3. Not every vertex lies on a longest path. Compute the value for each vertex separately.

> [!watch] Mixing up edges and vertices
> The path 3-1-0-2-5 has 4 edges and 5 vertices. If the task counts towns and you print roads, every answer is one too small. A single vertex shows the difference: 0 edges, 1 vertex.

> [!watch] An upward arm that comes back
> For child 1 the upward value may use the best arm of 0. If this arm leads through 1 itself, the path goes up and down the same edge. For each child, exclude its own part: use the second best if the best one is its own.

### Check yourself

What is the through value at a single vertex?

<details class="answer">
<summary>Length in edges.</summary>

0. There is no edge, so both arms have the length 0.

</details>

What does a leaf's through value equal?

<details class="answer">
<summary>One available direction.</summary>

Its distance to the farthest vertex: a leaf has only one direction.

</details>

If first=7, second=4, up=8, what is the answer?

<details class="answer">
<summary>Choose two different directions.</summary>

`8 + 7 = 15`. There are three directions with 7, 4 and 8, and a path through the vertex uses the best two.

</details>

Why can the root use up=0?

<details class="answer">
<summary>There is no parent road.</summary>

Above the root there is nothing, so the arm upwards has the length 0.

</details>

When does a vertex lie on some diameter path?

<details class="answer">
<summary>Compare its local and global through values.</summary>

Exactly when its longest path has the length of the diameter.

</details>

Can two distinct child contributions tie?

<details class="answer">
<summary>Think of two leaves below a parent.</summary>

Yes. Their equal values are both usable because the directions differ.

</details>

### Change one thing

Extend the extra leaf 5 in the second example with vertex 6. The arm through 5 from vertex 2 now has length two. All three directions at 2 have equal length two. The diameter remains four and each vertex now lies on some diameter route.

### Variants and extensions

For nonnegative weighted edges, the same argument applies using weighted directional lengths. For signed edge weights, define whether a zero-edge path is allowed and retain zero as a stopping option only if permitted. Vertex-weighted paths can add the central vertex weight exactly once and combine arms that exclude it.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-05/06.trace.md}}

### Quick recap

Find the longest child and parent arms using the two rerooting passes. Add the best child arm to the greater of the second child arm and the parent arm. The two positive arms come from different directions and form one simple path.
