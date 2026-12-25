---
id: TR-10.01
title: "Hard tree patterns: which tool to combine with which"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Hard tree patterns"]
---

> [!story]
> At the hardest tree problems, the tree itself is often familiar. The difficulty is the amount of work repeated across many small requests or the interaction between a global objective and local updates. Consider three challenge variants. Sum distances between all equally coloured pairs in a large tree. Find the shortest walk visiting a small requested set of vertices. Maintain the sum of distances of all active pairs as vertices toggle. Each has a quadratic-looking direct solution. We will combine the previously built virtual-tree, diameter and centroid techniques to avoid that work.

### The picture

> [!picture]
> Imagine a logistics map used for three different reports. For a report about one group of depots, draw a smaller map containing just that group and its important junctions. For an itinerary, inspect which roads on that map must be travelled twice and which can be travelled once. For live activation, keep an accounts book of distances to active depots and update the total by only the new or removed depot's relationships.
>
> | In the situation | In the method |
> |---|---|
> | One group of depots | One colour class or selected set |
> | Compressed map | Virtual tree with original lengths |
> | Road taken once instead of twice | Start-to-finish path of a walk |
> | Change in total relationships | Distances from a toggled vertex to the active set |

![Three capstone patterns use virtual-tree compression, diameter savings and incremental active-pair sums.](img/01.svg)

### The idea in plain words

A useful strategy for advanced tree tasks is to separate structure from objective. First identify the relevant vertex set or edge partition. Then find a way to compute the objective using that structure.

For equally coloured pair distances, each colour class is a selected vertex set. The virtual tree for that set is small. Every original vertex belongs to only one colour class, so the sum of all selected list sizes equals n. Compressing each class avoids scanning unrelated vertices.

For a walk visiting selected vertices, the same virtual tree represents the minimal connecting subtree. Every road of that subtree must be travelled. If the start and finish can differ, the roads on the path between them can be visited once, while other roads must be visited at least twice. Choose the longest possible start-to-finish path to maximise that saving.

For active pair distance sums, a toggle changes only pairs touching the toggled vertex. We already have a centroid structure that queries the sum of distances from any vertex to the active set. Use that one query to update a global pair total, rather than recomputing all pairs.

These three methods share a theme. Instead of repeating a full traversal or enumerating all endpoint pairs, express the objective as contributions of compressed edges or a change affected by one update.

### A tiny example by hand

Use eight vertices with edges 0-1,0-2,1-3,1-4,3-5,2-6,6-7. Root at 0. Assign colours by vertex label as [B,G,B,B,R,R,G,R].

The red vertices are 4,5,7. Their virtual tree has retained vertices 0,1,5,4,7. The four virtual edge lengths are 1,2,1,3. The number of selected vertices below these respective edges is 2,1,1,1.

Each virtual edge of length w separating s selected vertices from k-s contributes w*s*(k-s) to the pair distance total. For red the contributions are 2,4,2,6, totalling fourteen.

Green vertices are 1 and 6. Their distance is three through the root, so their class contributes three. Blue vertices are 0,2,3. Distances are one between 0 and 2, two between 0 and 3, and three between 2 and 3. Their class contributes six.

| Colour | Selected labels | Pair distances | Sum |
|---|---|---|---:|
| R | 4,5,7 | 3,5,6 | 14 |
| G | 1,6 | 3 | 3 |
| B | 0,2,3 | 1,2,3 | 6 |
| Total | | | 23 |

Now suppose a maintenance itinerary must visit red vertices 4,5,7, with free start and finish. Their connecting subtree has seven edges. Their greatest pair distance is six, between 5 and 7. The minimum walk length is twice seven minus six, or eight. One such route starts at 5, reaches 1 through 3, visits the red leaf 4 and returns to 1, then proceeds through 0,2,6 to 7. The detour to 4 uses two roads; the six-edge route from 5 to 7 is travelled once.

Finally start with an empty active set and activate 5, then 4, then 7. The total pair distances change from zero to three, then to fourteen. When deactivating 4, remove its distances to both active partners, 3+5=8. The remaining pair {5,7} has distance six.

> [!pause] Why is the pair total not the sum of all active vertices' distance-to-set answers?

Each unordered pair is present in the answer for both of its endpoints. Summing all such answers counts it twice. Maintaining the total incrementally adds or removes each new relationship only once.

### The precise version

**Pattern A: partition marked sets.** Group vertices by colour. For each group, deduplicate if necessary, construct its virtual tree and calculate the pairwise distance sum using the edge-cut formula from [[TR-09.01]]. Add those group totals. For colours assigned once per vertex, no pair can belong to two groups.

**Pattern B: save one diameter path.** Given a selected set, build its virtual tree. Let L be the sum of all virtual edge lengths, equal to the original connecting subtree edge count. Calculate the diameter D of that weighted virtual tree. The minimum length of a walk with free start and finish visiting all selected vertices is 2L-D. Empty and singleton selections have L=D=0.

To calculate the virtual diameter, process virtual indices in reverse order. Store the best two downward arm lengths at each index. When processing index i, combine its two arms to update the diameter. Send its best arm plus incoming virtual edge length to its virtual parent, retaining the parent's two greatest contributions.

**Pattern C: update one endpoint's relationships.** Maintain the current active pair sum P, initially zero. Use the centroid MarkDistances structure from [[TR-09.03]] to query S(u), the sum of distances from u to currently active vertices. Before activating u, add S(u) to P. Before deactivating u, subtract S(u). Then toggle its state in the underlying centroid summaries. The query includes distance zero to u itself if already active, so this causes no error. Report P after each toggle.

### Why the grouped distance method works

Fix one colour class with k selected vertices. Its virtual tree contains the class members and the branching junctions needed to connect them. Every virtual edge stands for a chain of original edges that separates the same selected vertices on its two sides.

Let the virtual child side contain s selected vertices. Exactly s*(k-s) unordered pairs have one endpoint on each side. Their paths cross every original edge represented by that virtual edge. Multiplying by the edge length counts the contribution of that segment to their total distances.

Distinct virtual edges represent disjoint original segments. Each pair's path is the union of the virtual segments separating its endpoints. Therefore summing all edge contributions gives the sum of distances for that class.

The classes partition the vertices by colour, so a pair has equal colours exactly when both belong to one class. Adding class totals covers every requested pair exactly once.

> [!picture]
> Imagine separate envelopes for colour classes. One envelope may contain many cards and another just one. Process each envelope using its own small connecting map, rather than making a full copy of the country map for each colour.
>
> | Envelope property | Complexity consequence |
> |---|---|
> | Each vertex appears in one class | Sum of class sizes = n |
> | At most 2k-1 virtual vertices in a class | Total compressed size is O(n) |
> | At most k-1 adjacent-LCA operations | Total LCA calls are O(n) |

### Why the free-endpoint walk formula works

Let T be the smallest original connected subtree containing all selected vertices. Consider any walk starting at a selected vertex s and ending at a selected vertex t, visiting every selected vertex. We may assume endpoints are selected, because a prefix before visiting the first selected vertex or a suffix after visiting the last selected vertex can be removed without violating the requirement.

Every edge of T separates the selected vertices into two nonempty groups. If that edge lies on the path from s to t, the walk must cross it an odd number of times: it starts on one side and finishes on the other. It must therefore cross at least once.

If that edge is outside the s-to-t path, the start and finish lie on the same side. The walk must still enter the other side to reach a selected vertex, then return. It crosses the edge at least twice.

The walk length is thus at least twice the sum of all T edge lengths, minus the length of the s-to-t path. This bound is achieved by walking along the s-to-t path, and at each path vertex traversing every attached off-path branch out and back once. A depth-first traversal of each off-path branch visits its entire content and returns along the same edges. The main path edges are traversed once, all others twice.

To minimise this length, maximise dist(s,t). The endpoints of a diameter of T can be chosen among selected vertices: every leaf of the minimal connecting subtree is selected, since an unselected leaf could be removed without losing connectivity of selected vertices. In a tree with positive unit edge lengths, a maximum-length path has leaf endpoints, because otherwise it can be extended. Thus a diameter provides a suitable selected endpoint pair.

Virtual compression preserves lengths between retained vertices and represents all edges of T without duplication. Its weighted diameter equals T's diameter. Hence the desired optimum is 2L-D.

> [!pause] If the selected vertices form one straight path of length nine, what is the minimum walk length?

The connecting subtree is that path and its diameter is nine. The answer is 18-9=9, achieved by walking once from one endpoint to the other.

### Why the active pair update is correct

Let A be the current active vertex set. Its total P is the sum of dist(x,y) over unordered pairs of distinct elements of A.

When activating u outside A, all pairs already contained in A remain unchanged. The new pairs are precisely {u,x} for x in A. Their total distance is S(u). Therefore new P=old P+S(u).

When deactivating u in A, all pairs not involving u remain unchanged. The removed pairs are precisely {u,x} for x in A other than u. Their distance sum is S(u), because the extra self-distance included in the centroid distance query is zero. Therefore new P=old P-S(u).

Apply this arithmetic before toggling the underlying centroid structure. Its query then unquestionably refers to the old active set that the formula uses. By induction over toggles, the stored P is exact after every update.

The centroid distance-sum proof ensures that S(u) counts each active vertex's true original distance once through component subtraction. Thus this global update builds on an exact local aggregate.

### What it costs

For colour classes, the list sizes sum to n. Each virtual tree for k vertices uses O(k log k+k log n) time with HLD LCA. Since log k<=log n, summing over all classes gives O(n log n). Grouping colours using an ordered map also costs O(n log n). Memory is O(n) for grouping, HLD and the virtual tree being processed.

For a selected-set walk of k input vertices, construct the virtual tree in O(k log k+k log n). The reverse diameter pass is O(k) time and storage. The length L is at most n-1 for unit original edges, so 2L-D is bounded by 2(n-1).

For active pair totals, centroid preprocessing takes O(n log n) time and memory. Each toggle needs one distance-sum query and one update, both O(log n). Reporting the stored total is O(1). With q toggles, total runtime is O((n+q)log n). No O(n^2) pair storage is needed.

Pair distance sums may reach O(n^3): at most n(n-1)/2 pairs, each of distance at most n-1. For n<=200,000, the bound is below 4 quadrillion and fits in long long. Intermediate edge products use long long counts and lengths.

### C++20 code

{{code: TR-10/patterns.hpp region=same_colour}}

The function makes a map from each colour to its vertex list. It visits the vertices once, grouping by actual label value rather than allocating a vector indexed by potentially huge colours. Each call to virtual_stats returns the pair sum for that one class. The grouping ensures the total retained-set complexity stays near linear-logarithmic.

{{code: TR-10/patterns.hpp region=walk}}

The walk function constructs a virtual tree and accumulates total virtual length. In reverse order it computes the best two arms from each virtual vertex. Arm lengths use original edge lengths, so the resulting diameter is weighted correctly. If the virtual tree is empty, both lengths stay zero.

For a virtual vertex, first[i] and second[i] represent two distinct downward directions. Each child sends exactly one arm to its parent. Combining the two largest arms at the current vertex gives its best path contained below it. The maximum over all virtual vertices gives the virtual diameter by considering the highest vertex of every path.

{{code: TR-10/patterns.hpp region=active_pairs}}

ActivePairs reuses MarkDistances and retains a signed 64-bit total. Each toggle queries before changing marked status. If the vertex was marked, subtract the returned contribution; otherwise add it. The existing structure then updates all relevant centroid totals.

### Example problem E1: classify the request before selecting the technique

A city receives several types of analytical reports about the same fixed road tree. Colour reports group every vertex by service type and sum pair distances within each service type. Itinerary reports give a small set of priority depots and ask for the shortest possible walk visiting all of them. Active reports toggle depot availability and ask for the current sum over all active depot pairs.

The first two reports share HLD preprocessing and virtual tree construction. The first partitions all vertices into disjoint lists and calculates pair contributions. The second builds one virtual tree per requested list and calculates the weighted diameter saving. Neither needs a dynamic array range update.

The third report uses the centroid decomposition because the set evolves online. Rebuilding the active virtual tree after every toggle would be expensive when many vertices are active. The incremental distance-sum method only processes logarithmically many ancestors per toggle.

Test a star with four leaves. A walk visiting all leaves uses each leaf's road; that minimal subtree has four edges and diameter two. The optimal length is six, travelling two endpoint roads once and the other two twice. If all five vertices have the same colour, the total pair distance is four centre-leaf distances plus six leaf-pair distances of two, equal to sixteen.

For a chain of n vertices with all one colour, the sum of all pair distances is n(n-1)(n+1)/6. A walk visiting both endpoints has length n-1. With only the endpoints active, the active pair total is n-1; after deactivating one it becomes zero. These closed forms give useful independent large tests.

The decision rule is to identify whether the relevant vertices form small static sets, a changing online set, or a path-shaped update. Use compression for small selected sets, incremental centroid summaries for active-set distance statistics, and HLD for direct path range updates. The correct data structure follows from the operation's structure.



### Where the picture breaks

Compressed maps preserve the connecting network and distances, but additional constraints on hidden vertices may require storing more data. The walk formula assumes edges have nonnegative lengths, repeating vertices is allowed, and start and finish are freely chosen. The incremental pair formula assumes the maintained statistic is the sum of additive pair distances.

### Mistakes and misconceptions

> [!watch] Building a full n-vertex tree for every colour
> There are 10^5 vertices and 10^5 different colours. A walk over the whole tree for each colour takes 10^10 steps, although most colours have a single vertex. Build the virtual tree of the class only: its members and their LCAs, fewer than twice as many vertices as members, plus perhaps the root.

> [!watch] Counting auxiliary LCAs as colour members
> For the red vertices 4, 5 and 7, the virtual tree holds 0, 1, 4, 5, 7. If you count all five as red, the sum becomes 30 instead of 14. The vertices 0 and 1 are not red, and they only hold the paths together. Count `s` and `k` over the red ones alone.

> [!watch] Using the unweighted virtual diameter
> For the red vertices 4, 5 and 7, the way from 5 to 7 has 3 virtual edges, but `2 + 1 + 3 = 6` real roads. The total length is 7. With 6 the walk needs `2·7 − 6 = 8`, and with 3 you print 11. Add the stored lengths, and do not count the edges.

> [!watch] Assuming a walk visits every road once
> The red vertices 4, 5 and 7 are connected by seven roads, so you print 7. But a walk that goes into a side branch must come back. Only the roads between start and finish are walked once, and here these are at most 6. The answer is `2 · 7 − 6 = 8`.

> [!watch] Forgetting that the walk may start and finish anywhere
> With free ends, the red walk costs 8, because the longest distance, 6, is saved. If the walk must start at 4 and finish at 5, their distance is 3, and the cost is `2 · 7 − 3 = 11`. Read the statement. Fixed ends must also be part of the connecting subtree.

> [!watch] Updating active-pair total by twice S(u)
> Vertex 5 is active, and you switch on 4. Their distance is 3, so the total is 3. If you add `2 · S(u)`, you get 6. The factor 2 belongs to a sum over all vertices, where each pair is seen from both ends. Here each new pair contains the switched vertex once: add `S(u)`.

> [!watch] Using centroid-tree edge lengths in the distance sum
> On the path 0 to 6, the centroid is 3, and the left part has the centroid 1. In the centroid tree, 3 and 1 are neighbours, "distance 1". In the real tree the distance is 2. Edges of the centroid tree are not roads. Store for each vertex its **original** distance to every centroid above it.

### Check yourself

Why is the sum of input colour-class sizes n?

<details class="answer">
<summary>Every vertex has exactly one colour.</summary>

The colour classes partition the vertices: each vertex has exactly one colour and is counted once.

</details>

What does a virtual edge of length 3 separating two and four selected vertices contribute?

<details class="answer">
<summary>Multiply length and cross-pair count.</summary>

`3 · 2 · 4 = 24`: each of the 8 separated pairs crosses the 3 roads once.

</details>

A connecting subtree has total length 10 and diameter 6. What is the free-endpoint walk optimum?

<details class="answer">
<summary>Twice total minus saved path.</summary>

14: `2 · 10 − 6`. Walk each road twice, except for those on the longest path.

</details>

Why must every leaf of a minimal connecting subtree be selected?

<details class="answer">
<summary>Try removing an unselected leaf.</summary>

An unselected leaf could be removed, and the selected vertices would still be connected. So the subtree would not be minimal.

</details>

When activating a new vertex u, which pairs change?

<details class="answer">
<summary>Only relationships involving u.</summary>

One pair with each vertex that was active before. All other pairs stay as they are.

</details>

Why is deactivation safe when S(u) includes u itself?

<details class="answer">
<summary>Self-distance is zero.</summary>

Its distance to itself is 0, so it adds nothing to the total that is removed.

</details>

What is the per-toggle time with cached centroid distances and additive summaries?

<details class="answer">
<summary>Two ancestor scans.</summary>

`O(log n)`: one constant step for each centroid above the vertex, and there are at most about `log n`.

</details>

### Change one thing

In the eight-vertex example, activate 5 and 7 first. Their pair distance is six. Activate 4, adding distances 3 and 5, so the total becomes fourteen. Deactivate 5, subtracting its distances to 4 and 7, namely nine. The remaining pair {4,7} has distance five.

### Variants and extensions

If the maintenance walk must start at a specified vertex and finish at another, include both in the connecting subtree and subtract their distance instead of a free diameter. If the walk must return to its start, every separating edge must be crossed an even number of times, giving double the connecting length. If active vertices have multiplicities or signed weights, extend the centroid totals to weighted counts and distance sums and account for the pair-weight convention.

### Verified program outputs

These are real outputs of the three finished solutions, for two small inputs each.

{{trace: TR-10/01.trace.md}}

### Quick recap

For static small groups, construct virtual trees and aggregate by edge cuts. For free-endpoint walks, double the minimal connecting length and subtract its weighted diameter. For dynamic pair sums, query the toggled endpoint's distance to the old active set and adjust the total once.
