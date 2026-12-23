---
id: TR-09.01
title: "Virtual (auxiliary) trees"
level: L7
hard: true
prereqs: [DP-08]
cues: ["virtual (auxiliary) trees"]
---

> [!story]
> A country has 200,000 stations in a tree network. Each query identifies a small group of important stations and asks for the size of the smallest connecting network, or the sum of distances among those stations. Running a DFS across the entire country for every small group repeats unnecessary work. A virtual tree retains the selected stations and only the junctions where their connecting paths branch.

### The picture

> [!picture]
> Imagine drawing a route map for a few selected towns. Long stretches with no selected town and no branching point can be replaced by a single labelled line showing their length. Where two selected routes join, preserve that junction. The smaller map keeps the important connections and their distances.
>
> | In the situation | In the method |
> |---|---|
> | Selected towns | Distinct marked query vertices |
> | Preserved branching junction | Lowest common ancestor needed in the query |
> | Compressed line | Virtual edge to a nearest retained ancestor |
> | Label on line | Distance in original tree |

![A small set of selected tree vertices and their required LCAs connected by weighted virtual edges.](img/01.svg)

### The idea in plain words

Root the big tree once. For every request you receive a set of k vertices. The union of paths connecting them may include many intermediate vertices, but usually only a few places are important for the request.

Add the lowest common ancestors needed to connect the selected vertices. Then connect every retained vertex to its nearest retained proper ancestor. A virtual edge stands for the original path between those two vertices, with its length equal to their depth difference.

We want to construct this small tree without scanning all n vertices. The key observation is that if we sort selected vertices by DFS entry order, adding LCAs of consecutive selected vertices gives every necessary branching junction.

There are k-1 consecutive pairs, so at most k-1 extra LCA candidates. After removing duplicates, the virtual tree contains at most 2k-1 vertices. This lets us run a tree algorithm over just the relevant structure.

### A tiny example by hand

Use eight vertices with edges 0-1,0-2,1-3,1-4,3-5,2-6,6-7. Root at 0. A valid preorder is 0,1,3,5,4,2,6,7. Select vertices 5,4,7.

In entry order, the selected list is 5,4,7. The LCA of 5 and 4 is vertex 1. The LCA of 4 and 7 is vertex 0. Add these vertices. The retained vertices in entry order are now 0,1,5,4,7.

| Retained vertex | Depth | Nearest retained ancestor | Virtual edge length |
|---:|---:|---:|---:|
| 0 | 0 | none | 0 |
| 1 | 1 | 0 | 1 |
| 5 | 3 | 1 | 2 |
| 4 | 2 | 1 | 1 |
| 7 | 3 | 0 | 3 |

The edge from 1 to 5 represents the original path 1-3-5. The edge from 0 to 7 represents 0-2-6-7. The sum of virtual edge lengths is 1+2+1+3=7, the number of edges needed to connect the three selected vertices.

The pairwise distances are dist(5,4)=3, dist(5,7)=6 and dist(4,7)=5, totalling fourteen. Compute them without expanding virtual edges. Every virtual edge splits the k=3 selected vertices into groups of sizes s and k-s. Exactly s*(k-s) unordered selected pairs cross that edge. Multiply by its length and sum.

| Virtual edge | Selected below it | Crossing pairs | Contribution |
|---|---:|---:|---:|
| 0-1 | 2 | 2 | 2 |
| 1-5 | 1 | 2 | 4 |
| 1-4 | 1 | 2 | 2 |
| 0-7 | 1 | 2 | 6 |

Total fourteen, matching the direct pair distances.

> [!pause] Why do we need vertex 1 even though it is not selected?

The paths from selected vertices 5 and 4 meet there. Without retaining 1, two virtual edges from 0 could overlap along 0-1 and double-count that original edge.

### The precise version

Precompute a rooted order with entry positions, subtree sizes, depths and an LCA operation. The HLD from [[TR-07.01]] already provides all those pieces. Any preorder with an accurate ancestor test and LCA can be used.

Deduplicate the selected vertices, then sort them by entry position. For each consecutive pair, compute its LCA and append that vertex to a candidate array. Sort all candidates by entry position and remove duplicates.

Use a stack of retained vertices, processed in entry order. For each candidate u, pop while the top is not an ancestor of u. If the stack is nonempty, its top p is the nearest retained proper ancestor of u. Add virtual edge p-u of length depth[u]-depth[p]. Push u.

The ancestor test uses pos[p]<=pos[u]<pos[p]+size[p]. The virtual root is the first retained vertex, which is the LCA of the entire selected set. An empty selected set produces an empty virtual tree. A singleton produces one vertex and no virtual edges.

For edge-union size, sum all virtual edge lengths. For pairwise distance sum, process the virtual vertices backwards. Let count[i] be the number of selected vertices in the virtual subtree rooted at virtual index i. If the current vertex was selected, add one. For each non-root vertex, add count[i]*(k-count[i])*length[i] to the pair sum and transfer count[i] to its virtual parent.

### Why consecutive LCAs suffice

Consider any branching vertex u needed in the smallest rooted tree connecting the selected vertices. If u is itself selected, it is already present. Otherwise, at least two distinct child subtrees of u contain selected vertices; if only one did, u would not be needed as a junction.

In preorder, each child subtree occupies a contiguous interval. Among the selected vertices of u's descendants, take two consecutive occupied child subtrees. The last selected vertex from the first occupied subtree and the first selected vertex from the next occupied subtree are consecutive in the globally sorted selected list. There can be no selected vertex from outside u's subtree between them because that entire subtree is contiguous. Their LCA is u.

Therefore every necessary unselected branching vertex occurs as an LCA of a consecutive selected pair. The LCA of the whole selected set is either itself selected or such a branching junction. The candidate set includes it in either case.

Conversely, an LCA of two selected vertices lies on their connecting path and is a relevant junction or a selected ancestor. Thus adding these LCAs preserves only vertices belonging to the connecting network, without requiring every intermediate degree-two vertex.

> [!picture]
> Consider the preorder list as a row of folders. Selected entries inside each child subtree occupy a contiguous block. At the boundary between two occupied blocks, the neighbouring selected entries identify the parent junction.
>
> | Boundary in sorted list | Tree fact |
> |---|---|
> | Last selected in first child block | One endpoint below u |
> | First selected in next child block | Endpoint in a different child |
> | LCA of consecutive endpoints | u |

### Why the ancestor stack works

The candidate ordering is preorder. At any moment the retained ancestors of the current candidate precede it in the ordering. The stack stores the path of retained ancestors relevant to the most recently processed candidate.

When processing u, any stack vertex that is no longer an ancestor of u belongs to a subtree that has been fully passed in preorder. It cannot become an ancestor of a later vertex outside that subtree, so pop it. After popping these vertices, the top is the deepest retained ancestor of u, if one exists. Connecting u to that top gives exactly the nearest retained ancestor edge.

The candidate set contains every branching junction, so the original paths represented by distinct virtual edges have disjoint interiors and can meet only at retained endpoints. They cover the minimal connecting network. Therefore summing their lengths counts each original connecting edge precisely once.

For a virtual edge, removing it separates all selected vertices into two parts of sizes count and k-count. The unique path of each cross-part pair traverses the entire original segment represented by that virtual edge. Every pair's distance is the sum of lengths of exactly those virtual edges separating its endpoints. Summing contributions over edges gives the same total as summing over pairs.

> [!pause]
> If a query selects only vertex 5 three times, how many retained vertices and what pair sum should the code return?

Deduplicating selected vertices leaves one vertex and no edges, so the pair sum is zero. This task treats the input as a set. A multiplicity-based variant needs different counting semantics.

### What it costs

For k input vertices, sorting and deduplicating costs O(k log k). There are at most k-1 LCA computations, each taking O(log n) using HLD. Sorting up to 2k-1 candidates costs O(k log k). The ancestor stack pushes and pops each retained vertex once, so construction after sorting is O(k).

Total per-query cost is O(k log k+k log n), excluding the initial O(n) HLD construction. The virtual tree and per-query count arrays use O(k) storage. If binary lifting supplies LCA, its preprocessing is O(n log n), but the per-query LCA bound is still logarithmic.

A pairwise distance sum can exceed 32-bit range. There are O(k^2) pairs, each of length at most n-1. With n,k<=200,000 the bound is below 4 quadrillion, which fits in signed long long. The code stores counts and contributions as long long.

### C++20 code

{{code: TR-09/advanced.hpp region=virtual_tree}}

The function sorts by HLD position, which is a valid preorder. It adds LCAs only from the deduplicated original selected list. It does not append pairs while iterating the expanding candidate array.

The output stores original vertex labels and virtual parent indices separately. The stack contains indices in the candidate list. Edges have length computed from original depth rather than virtual edge count.

{{code: TR-09/advanced.hpp region=virtual_stats}}

This function deduplicates the mark list by original label to support binary search for selected membership. The auxiliary builder creates the compressed tree. Every virtual parent precedes its children in the resulting order, so reverse iteration is sufficient for subtree counts.

The total edge-union length sums every virtual edge. The pair contribution multiplies the selected count below the edge, the count outside and the original segment length.

### Example problem E1

A rail maintenance team receives many lists of depots. For each list it wants the number of original roads in the smallest connected network joining the selected depots, and the total distance of all unordered depot pairs. The sum of list sizes across all queries is limited.

Build HLD once. For each list read the selected vertices, call virtual_stats and print both totals. The runtime scales with list size instead of scanning all original vertices per request.

Try a chain of n vertices selecting only endpoints. The virtual tree contains those two vertices and one edge of length n-1. Both requested totals equal n-1. Try selecting every vertex of that chain. The union length is n-1, and the pair sum is n(n-1)(n+1)/6.

When the task needs additional constraints at compressed junctions, include those required vertices in the retained set and distinguish original selected vertices from auxiliary ones. A virtual edge carries an entire original path. If the operation needs a minimum or other aggregate on that path, precompute or query that aggregate for every virtual edge instead of storing only its length.



### Where the picture breaks

The compressed route map preserves distances and branching among retained vertices. It does not automatically preserve properties of hidden intermediate vertices. If an operation needs their weights, capacities or constraints, store the required aggregate along each virtual edge or retain additional vertices.

### Mistakes and misconceptions

> [!watch] Forgetting the meeting points
> The chosen vertices are 4 and 5, both below 2. Without 2, both hang directly under the root, and the road from the root to 2 is counted twice. Sort by entry time, and add the lowest common ancestor of each neighbouring pair.

> [!watch] Adding the LCA of every pair
> 200,000 selected vertices have 2 · 10^10 pairs. That is not needed: in entry order the LCA of any two is already the LCA of some neighbouring pair between them. So `k - 1` calls are enough.

> [!watch] Sorting by label
> Root 0 has the children 1 and 3, and 1 has the leaves 2 and 4. Select 2, 3, 4. By label the neighbours are (2,3) and (3,4), and both LCAs are 0. The branching point 1 of 2 and 4 is missing. Sorted by entry time, 2 and 4 stand side by side.

> [!watch] Leaving repeated vertices in the list
> Two selected pairs can have the same LCA, or the LCA is itself selected. If vertex 1 stands in the list twice, it becomes its own child with an edge of length 0, and it is counted twice. Sort and remove repeats **after** adding the LCAs.

> [!watch] Taking the new index for the old label
> The small tree has the vertices 0 to 3, and vertex 2 stands for the original 17. If you print the parent index 2, the reader looks for vertex 2 of the large tree. Translate with `vertex[...]`.

> [!watch] Counting virtual edges as roads
> The edge from 0 to 7 in the small tree stands for three roads: 0-2, 2-6, 6-7. If you add 1 for each edge, distances are too small. Use `depth[child] - depth[parent]` as the length.

> [!watch] Counting all vertices of the small tree
> Three vertices were chosen, two were added as meeting points. For "pairs of chosen ones over this edge" you count 5 instead of 3. Mark the chosen ones with 1, the added ones with 0, and add up the marks.

### Check yourself

How many extra LCA candidates can k distinct selected vertices create?

<details class="answer">
<summary>Count consecutive pairs.</summary>

At most `k - 1`, one for each neighbouring pair in entry order.

</details>

Why is preorder essential?

<details class="answer">
<summary>Consider the boundary between occupied child subtrees.</summary>

Each child subtree occupies a contiguous block, allowing a consecutive selected pair to expose the junction.

</details>

What should an empty selection return?

<details class="answer">
<summary>No retained network.</summary>

An empty virtual tree and sums of 0. Without chosen vertices there is no root, so code that reads `v[0]` without a test would crash.

</details>

Why pop a non-ancestor from the stack?

<details class="answer">
<summary>Preorder has moved beyond its subtree.</summary>

The current vertex lies outside its subtree, and so do all later ones. It can never be an ancestor again.

</details>

An edge separates two selected vertices from three. How many pairs cross it?

<details class="answer">
<summary>Choose one from either side.</summary>

`2 · 3 = 6`. Each of the two on one side forms a pair with each of the three on the other, and exactly these paths use the edge.

</details>

What is the virtual edge length from ancestor depth 2 to descendant depth 7?

<details class="answer">
<summary>Subtract depths.</summary>

Five, `7 - 2`: the depths count the roads from the root.

</details>

What is the query cost with HLD LCA?

<details class="answer">
<summary>At most O(k) LCA calls plus sorting.</summary>

`O(k log k + k log n)`: sorting `k` vertices, and `k − 1` common ancestors for `log n` steps each. The size `n` of the large tree occurs only in the logarithm.

</details>

### Change one thing

Select vertices 3 and 5 instead of 5,4,7. Vertex 3 is already their LCA and both are on one chain. The virtual tree has two vertices joined by an edge of length one, so both sums equal one.

### Variants and extensions

With weighted edges, replace depth differences by differences of root-to-node weighted distances. If a query includes repeated marked vertices as distinct tokens, retain one virtual vertex per label but accumulate its multiplicity and use total token counts when computing pair contributions.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-09/01.trace.md}}

### Quick recap

Sort selected vertices by preorder, add LCAs of consecutive pairs and connect the retained vertices with an ancestor stack. The resulting O(k)-vertex weighted tree retains the original connecting paths and supports queries without scanning the full tree.
