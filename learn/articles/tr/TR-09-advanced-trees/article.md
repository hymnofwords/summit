## The 60-second version

Advanced tree problems often require choosing the right representation before adding a data structure. A virtual tree retains only selected vertices and required LCAs, giving O(k) relevant vertices for a query of size k. Heavy-light decomposition can reuse its path intervals with a richer lazy update algebra. Centroid decomposition can maintain additive distances by correcting for the query's own child component at every ancestor.

Tree isomorphism compares complete rooted shapes using sorted child signatures and one shared interning dictionary. Use invariant centres for unrooted trees. Rerooting messages generalise subtree DP by describing the component on one side of every directed edge. Prefix and suffix products support exclusions without modular division. Diameter endpoints determine all eccentricities and identify the centres.

When weights change and a tree DP must follow, fold the light children into constants and keep small matrices along heavy paths. The farthest pair of a changing set of vertices fits into a segment tree, since two sets merge through their four ends ([[TR-09.07]]).

## Use this when

- Each query names a small set of vertices in a large fixed tree.
- A task mixes path assignment and addition and needs precise chronological lazy tags.
- Distance queries involve a dynamic collection of marked vertices and an additive aggregate.
- Shape comparison must ignore vertex labels and child order.
- Every vertex needs an answer built from all incident components.
- The question asks about eccentricity, diameter or centre vertices.
- A tree DP must be answered again after each change of a weight, or the farthest pair of a changing set is asked ([[TR-09.07]]).

For simple subtree and root-path operations, use the earlier entry-order representations. For nearest marks rather than total marked distances, the minimum-based centroid method remains suitable. Do not use a compressed virtual edge's length to answer a hidden vertex statistic unless that statistic is stored for the represented path.

## When you're stuck on a problem like this

Write the meaning of each state in terms of actual original vertices. For a virtual tree, separate selected vertices from auxiliary LCAs and ask whether merged paths overlap. For lazy tags, write the new operation as a function applied after the old one. For centroid sums, identify which child component must be subtracted and which centroid its distances are measured to. For isomorphism, compare full child multisets, including duplicates, with the same ID dictionary. For rerooting, write a message describing one side of a directed edge and check how to omit the target side.

Use chains, stars, equal child shapes, composite moduli and repeated assignments to zero as targeted tests. These expose bugs in state semantics that random balanced trees alone may miss.

## Cheat card

| Task | Core construction | Cost |
|---|---|---|
| Virtual tree for k vertices | Adjacent preorder LCAs, ancestor stack | O(k log k+k log n) |
| Assignment and add tags on HLD | New assignment replaces old effect | O(log^2 n) |
| Marked distance sums | Centroid total minus same-child subtotal | O(log n) per operation |
| Exact tree isomorphism | Sorted child-ID vectors in shared dictionary | O(n log n) |
| All-root connected subset counts | Directed messages, prefix/suffix products | O(n) |
| Diameter and eccentricities | Two endpoint sweeps plus endpoint distances | O(n) |

For virtual edge pair sums, multiply edge length by selected count below and selected count outside. For centroid correction, the child subtotal is measured to its centroid parent. In lazy tags, zero is a valid assignment, so use an explicit flag. For rerooting modulo arbitrary M, avoid division.

### Book shelf

[[book:CP4-2:237|CP4-2 pp. 237–240, 9.9 Tree Isomorphism]] discusses adjacency-preserving bijections, failures of degree and neighbourhood-degree summaries, rooted bracket encodings, integer representations, and choosing invariant centres or centroids for unrooted comparison. Lessons 04 and 06 develop exact dictionary interning and the diameter-centre proof. The other planned lessons extend the tested HLD, centroid and rerooting representations from earlier topics.

### Before practice

Reconstruct the virtual tree of the three selected example vertices. Trace assign-then-add and add-then-assign on a whole segment. Prove why subtracting a centroid child correction leaves each marked vertex counted exactly once. Explain why ID comparisons require a shared dictionary. Derive a product excluding one neighbour without division. Finally prove why diameter endpoints determine all eccentricities.

### Practice assignment

#### Task 01: Compressed depot network

Read n k, then parents of vertices 1 through n-1 (each parent smaller than its child), then k selected vertex labels. Repeated selected labels are treated as one vertex. Find the number of edges in the smallest connected subgraph containing the selected vertices, and the sum of distances over all unordered pairs of distinct selected vertices.

**Constraints.** 1<=n<=200,000, 0<=k<=200,000. Edges have unit length. Root is 0.

**Output.** Print the connecting edge count and pairwise distance sum on one line. For an empty or singleton set, print 0 0.

**Sample input**

```input
8 3
0 0 1 1 3 2 6
5 4 7

```

**Sample output**

```output
7 14
```

Selected vertices 5,4,7 have a virtual tree with edge lengths 1,2,1,3. The connecting length is seven and their pairwise distances sum to fourteen.

<details class="spoiler">
<summary>A hint for task 01</summary>

Sort selected vertices by entry index, add adjacent LCAs and connect via nearest retained ancestors.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0



```

```output
0 0
```

```input
4 3
0 1 2
0 3 3

```

```output
3 3
```

```input
5 5
0 1 2 3
0 1 2 3 4

```

```output
4 20
```

```input
5 5
0 0 1 1
0 1 2 3 4

```

```output
4 18
```

</details>

<details class="spoiler">
<summary>Task 02: Set, add and sum along routes</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child). All vertex values start at zero. Command 1 u v x assigns x to every vertex on the path from u to v. Command 2 u v d adds d on that path. Command 3 u v asks for the path sum. Both endpoints included.

**Constraints.** 1<=n,q<=200,000. Assignment values and deltas have absolute value at most 10^6. At least one query.

**Output.** Print the signed sum for each type 3 command.

**Sample input**

```input
8 6
0 0 1 1 3 2 6
1 4 7 5
3 4 7
2 3 4 3
3 4 7
1 1 3 -2
3 4 7

```

**Sample output**

```output
30
36
26
```

Assigning five along 4 to 7 gives total thirty. Adding three along 3 to 4 increases the first route's sum to 36. Assigning -2 along 1 to 3 reduces that sum to 26.

<details class="spoiler">
<summary>A hint for task 02</summary>

A newer assignment discards all earlier pending effects. A newer addition augments the old tag.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 6

3 0 0
1 0 0 5
2 0 0 3
3 0 0
1 0 0 0
3 0 0

```

```output
0
8
0
```

```input
4 6
0 1 2
3 0 3
1 0 3 5
2 3 3 3
3 0 3
1 3 3 0
3 3 3

```

```output
0
23
0
```

```input
5 6
0 1 2 3
1 0 4 7
2 0 4 3
2 0 4 2
3 1 1
1 2 4 0
3 0 4

```

```output
12
24
```

```input
5 6
0 0 1 1
3 0 4
1 0 4 5
2 4 4 3
3 0 4
1 4 4 0
3 4 4

```

```output
0
18
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Active depot distance totals</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child). All vertices are initially inactive. Command 1 u toggles u between active and inactive. Command 2 u asks for the sum of original-tree distances from u to every currently active vertex.

**Constraints.** 1<=n,q<=200,000. Edges have unit length. At least one query.

**Output.** Print one 64-bit sum per query, using zero for an empty active set.

**Sample input**

```input
7 6
0 1 2 2 4 4
2 6
1 0
1 5
2 6
1 0
2 6

```

**Sample output**

```output
0
6
2
```

Activating vertices 0 and 5 makes the distance sum from 6 equal to 4+2=6. Deactivating 0 leaves sum two.

<details class="spoiler">
<summary>A hint for task 03</summary>

Maintain total counts and distance sums at ancestors, and subtract the query's own child component at each level.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 8

2 0
1 0
1 0
2 0
1 0
2 0
1 0
2 0

```

```output
0
0
0
0
```

```input
4 8
0 1 2
2 0
1 0
1 3
2 3
1 0
2 0
1 3
2 3

```

```output
0
3
3
0
```

```input
5 8
0 1 2 3
2 0
1 0
1 4
2 4
1 0
2 0
1 4
2 4

```

```output
0
4
4
0
```

```input
5 8
0 0 1 1
2 0
1 0
1 4
2 4
1 0
2 0
1 4
2 4

```

```output
0
2
2
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Unlabelled tree comparison</summary>

Read n, then n-1 undirected edges of a first tree, then n-1 undirected edges of a second tree. The labels range from 0 to n-1 in each tree. Determine whether an adjacency-preserving bijection exists between the two trees. They are guaranteed connected and acyclic.

**Constraints.** 1<=n<=200,000. Edge order and vertex labelling are arbitrary.

**Output.** Print YES for isomorphic trees and NO otherwise.

**Sample input**

```input
4
0 1
0 2
0 3
3 0
3 1
3 2

```

**Sample output**

```output
YES
```

Both sample trees are four-vertex stars whose centres have different labels. They are isomorphic.

<details class="spoiler">
<summary>A hint for task 04</summary>

Use exact rooted shape IDs with one shared dictionary. Try all invariant centre roots.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1

```

```output
YES
```

```input
7
0 1
0 2
0 3
0 4
1 5
0 6
0 1
0 2
0 3
0 4
1 5
1 6

```

```output
NO
```

```input
6
0 1
0 2
0 3
3 4
4 5
1 0
2 1
5 2
5 3
5 4

```

```output
YES
```

```input
5
0 1
0 2
1 3
1 4
4 3
4 2
3 1
3 0

```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Connected teams for every vertex</summary>

Read n M then parents of vertices 1 through n-1 (each parent smaller than its child). For every vertex count the connected vertex subsets of the tree that contain that vertex. Return every count modulo M, which need not be prime.

**Constraints.** 1<=n<=200,000, 1<=M<=1,000,000,007. Labels zero-based.

**Output.** Print n residues in label order.

**Sample input**

```input
5 6
0 0 0 0

```

**Sample output**

```output
4 3 3 3 3
```

The five-vertex star has counts sixteen at its centre and nine at each leaf. Modulo six these become four and three respectively.

<details class="spoiler">
<summary>A hint for task 05</summary>

Compute directed-edge messages. Use prefix and suffix products to exclude a neighbour without modular division.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1


```

```output
0
```

```input
4 6
0 1 2

```

```output
4 0 0 4
```

```input
5 1000000007
0 1 2 3

```

```output
5 8 9 8 5
```

```input
5 2
0 0 1 1

```

```output
0 0 0 1 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 06: Diameter and station centres</summary>

Read n then parents of vertices 1 through n-1 (each parent smaller than its child). Find the tree diameter length, all vertices of minimum eccentricity, and eccentricity of every vertex.

**Constraints.** 1<=n<=200,000. Edges have unit length. Labels zero-based.

**Output.** On line one print diameter length. On line two print the number of centres followed by their labels in ascending order. On line three print n eccentricities in label order.

**Sample input**

```input
6
0 1 2 3 2

```

**Sample output**

```output
4
1 2
4 3 2 3 4 3
```

The path 0-1-2-3-4 with extra leaf 5 at vertex 2 has diameter four, unique centre 2, and eccentricities 4,3,2,3,4,3.

<details class="spoiler">
<summary>A hint for task 06</summary>

Find diameter endpoints by two searches, then get all eccentricities from distances to both endpoints.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1


```

```output
0
1 0
0
```

```input
4
0 1 2

```

```output
3
2 1 2
3 2 2 3
```

```input
5
0 1 2 3

```

```output
4
1 2
4 3 2 3 4
```

```input
5
0 0 1 1

```

```output
3
2 0 1
2 2 3 3 3
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-09.01]] for virtual tree construction and edge contributions.

Task 02: [[TR-09.02]] for chronological tag composition.

Task 03: [[TR-09.03]] for centroid child corrections.

Task 04: [[TR-09.04]] for exact rooted signatures and unrooted comparison.

Task 05: [[TR-09.05]] for rerooted message products.

Task 06: [[TR-09.06]] for endpoint and centre properties.
