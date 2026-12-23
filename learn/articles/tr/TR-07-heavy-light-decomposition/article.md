## The 60-second version

Root the tree and compute subtree sizes. At each vertex choose one largest child and mark its edge heavy. Every other child edge is light. Heavy edges form disjoint chains. A light child has less than half its parent's subtree size, so every path crosses O(log n) light edges.

Assign positions by heavy-first preorder. Each chain and each subtree occupies a contiguous array interval. For a path operation, compare the depths of endpoint chain heads. Process the deeper head's chain segment and jump above it. Finish with a same-chain interval. For a subtree operation use [pos[u],pos[u]+size[u]) directly.

A range structure such as a lazy segment tree supports queries or additions over each interval. This yields O(log^2 n) arbitrary path operations and O(log n) subtree operations. For edge values, store each edge at the deeper endpoint and exclude the LCA's position in the final same-chain range.

## Use this when

- The tree is fixed but values on its vertices or edges may change.
- The task requires arbitrary path queries or range updates.
- The single-chain version of the operation can be implemented with an efficient array range structure.
- The task mixes arbitrary path and subtree operations and needs one consistent copy of the values.

For purely static subtree sums, ordinary preorder prefixes are sufficient. For kth ancestors, binary lifting is well suited. For point assignments and additive arbitrary path sums, a root-path difference structure plus LCA can be simpler and faster.

## When you're stuck on a problem like this

Draw a chain, a star and a branched tree. Compute actual subtree sizes before marking heavy children. Check that every vertex receives one chain head. Write the heavy-first order and confirm that each heavy edge moves by one position. Extract a path using the deeper chain head rule. Confirm that every emitted interval belongs to the path and none overlap. In edge mode, identify the incoming edge represented by each included vertex and exclude the LCA only once.

For the range structure, check the units of a lazy tag and its effect on the sum. Test a full-range addition followed by a partial query. Use signed values, overlapping path updates, a subtree update followed by a route query and identical endpoints. Compare on small trees against direct parent walks.

## Cheat card

| Quantity | Rule |
|---|---|
| Heavy child | Maximum subtree size, one child only |
| Light edge bound | size[light child] < size[parent]/2 |
| Chain head | Inherit across heavy edge, restart across light edge |
| Position order | Heavy child first, then light subtrees |
| Subtree range | [pos[u],pos[u]+size[u]) |
| Different heads | Process deeper head through endpoint, jump above head |
| Same heads | Process the range between endpoint positions |
| Edge mode | Exclude LCA position in final range |
| Sum range addition | Add delta times segment length to sum |
| Path cost | O(log^2 n) with O(log n) range operations |
| Subtree cost | O(log n) |

Use long long for accumulated values and range sums. The HLD preprocessing is iterative to handle a chain of 200,000 vertices. The segment tree's recursion depth is logarithmic. The callbacks in this topic combine commutative sums and updates; order-sensitive aggregates require oriented pieces.

### Book shelf

[[book:GCP:164|GCP pp. 164–165, 10.3.2 Heavy-Light Decomposition]] describes choosing the maximum-size subtree, logarithmically many heavy-path pieces, range structures and the possibility of simpler alternatives. [[book:CP4-2:229|CP4-2 pp. 229–231, 9.5]] explains chain partitioning, the light-edge size bound, the largest-child implementation, path add/sum and climbing via chain heads. The lessons use one heavy-first preorder array instead of one range tree per chain, while preserving the same chain-piece argument.

### Before practice

Rebuild the decomposition from a tree of eight vertices. Prove the light-edge halving inequality and explain why the deeper chain head can be removed without overshooting the LCA. Predict the resulting intervals for a route crossing three chains. Trace one lazy addition and one partial query. Finally compare vertex and edge paths of a single vertex. Clear definitions make the implementation much easier to debug.

### Practice assignment

#### Task 01: Chain crossings

Read n q, then the parent of each vertex 1 through n-1 (each parent is smaller than its child). For each vertex choose its largest child by subtree size, breaking ties by smaller label. This defines heavy chains. Each query gives u v. Output their LCA and the number of contiguous heavy-chain pieces of their vertex path, including a single vertex as one piece.

**Constraints.** 1<=n,q<=200,000. Root is 0. All labels are valid and zero-based.

**Output.** For each query print LCA and piece count on one line.

**Sample input**

```input
8 4
0 0 1 1 3 2 6
4 7
3 5
7 2
4 4

```

**Sample output**

```output
0 3
3 1
2 1
4 1
```

On the sample tree the path 4 to 7 crosses two light edges and has LCA 0, so it needs three pieces. Path 3 to 5 stays in one chain with LCA 3.

<details class="spoiler">
<summary>A hint for task 01</summary>

When heads differ, jump above the deeper head. Count every emitted nonempty vertex interval.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 3

0 0
0 0
0 0

```

```output
0 1
0 1
0 1
```

```input
4 3
0 0 0
0 3
3 3
3 2

```

```output
0 2
3 1
0 3
```

```input
5 3
0 1 2 3
0 4
4 4
4 3

```

```output
0 1
4 1
3 1
```

```input
5 3
0 0 1 1
0 4
4 4
4 3

```

```output
0 2
4 1
1 2
```

</details>

<details class="spoiler">
<summary>Task 02: Route adjustment totals</summary>

Read n q, then the parents of vertices 1 through n-1 (each parent smaller than its child), then n signed vertex values. Command 1 u v d adds d to every vertex on the path from u to v, including endpoints. Command 2 u v asks for the sum of those vertices.

**Constraints.** 1<=n,q<=200,000. Initial values and deltas have absolute value at most 10^6. Labels are zero-based. There is at least one query.

**Output.** Print the signed sum for each type 2 command on its own line.

**Sample input**

```input
8 4
0 0 1 1 3 2 6
4 -2 6 3 5 -1 8 2
2 4 7
1 4 7 3
2 4 7
2 3 5

```

**Sample output**

```output
23
41
2
```

Initially path 4 to 7 sums to 23. Adding three to its six vertices makes the sum 41. Path 3 to 5 still sums to two.

<details class="spoiler">
<summary>A hint for task 02</summary>

Flatten in heavy-first preorder. Pass each chain interval to a lazy range sum tree.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 4

-5
2 0 0
1 0 0 -3
2 0 0
2 0 0

```

```output
-5
-8
-8
```

```input
4 4
0 0 0
1 2 3 4
2 0 3
1 0 3 -3
2 0 3
2 3 3

```

```output
5
-1
1
```

```input
5 4
0 1 2 3
-3 2 -1 4 5
2 0 4
1 0 4 -3
2 0 4
2 4 4

```

```output
7
-8
2
```

```input
5 4
0 0 1 1
1000000 1000000 1000000 1000000 1000000
2 0 4
1 0 4 -3
2 0 4
2 4 4

```

```output
3000000
2999991
999997
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Regional and route balances</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child), then n initial values. Commands are 1 u v d (add to vertices on path), 2 u v (sum along path), 3 u d (add to every vertex in u's subtree), 4 u (sum of u's subtree). Paths and subtrees include their endpoints and root respectively.

**Constraints.** 1<=n,q<=200,000. Initial values and deltas have absolute value at most 10^6. Fixed root 0; all labels zero-based. At least one query.

**Output.** Print one signed sum for every type 2 or type 4 command.

**Sample input**

```input
8 6
0 0 1 1 3 2 6
4 -2 6 3 5 -1 8 2
4 1
3 1 4
4 1
2 4 7
1 4 7 -3
4 1

```

**Sample output**

```output
5
21
31
15
```

Subtree 1 begins with sum five. Adding four to every vertex in it makes its sum 21. Path 4 to 7 then sums to 31. Subtracting three along that path decreases subtree 1 to 15.

<details class="spoiler">
<summary>A hint for task 03</summary>

Use pos[u] and pos[u]+size[u] for subtree operations on the same segment tree as path operations.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 5

-5
4 0
3 0 -3
2 0 0
1 0 0 10
4 0

```

```output
-5
-8
2
```

```input
4 5
0 0 0
1 2 3 4
4 0
3 0 -3
2 0 3
1 0 3 10
4 3

```

```output
10
-1
11
```

```input
5 5
0 1 2 3
-3 2 -1 4 5
4 0
3 0 -3
2 0 4
1 0 4 10
4 4

```

```output
7
-8
12
```

```input
5 5
0 0 1 1
1000000 1000000 1000000 1000000 1000000
4 0
3 0 -3
2 0 4
1 0 4 10
4 4

```

```output
5000000
2999991
1000007
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Road toll adjustments</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child), then n-1 signed edge tolls in order of deeper endpoint 1 through n-1. Command 1 u v d adds d to every edge on the path u to v. Command 2 u v asks for the sum of those edge tolls. The path of a vertex to itself contains no edges.

**Constraints.** 1<=n,q<=200,000. Initial tolls and deltas have absolute value at most 10^6. All labels zero-based. At least one query.

**Output.** Print the signed sum for every type 2 query.

**Sample input**

```input
4 5
0 1 2
5 7 9
2 1 3
1 1 3 -2
2 1 3
2 0 1
2 1 1

```

**Sample output**

```output
16
12
5
0
```

On chain 0-1-2-3 with tolls 5,7,9, the path 1 to 3 totals sixteen. Adding -2 to that path makes its total twelve and leaves edge 0-1 at five.

<details class="spoiler">
<summary>A hint for task 04</summary>

Store the toll at the deeper endpoint. Include chain-head positions in intermediate pieces, and exclude only the LCA's position in the final piece.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 4


2 0 0
1 0 0 -3
2 0 0
2 0 0

```

```output
0
0
0
```

```input
4 4
0 0 0
2 3 4
2 0 3
1 0 3 -3
2 0 3
2 3 3

```

```output
4
1
0
```

```input
5 4
0 1 2 3
2 -1 4 5
2 0 4
1 0 4 -3
2 0 4
2 4 4

```

```output
10
-2
0
```

```input
5 5
0 0 1 1
1 2 3 4
2 3 2
1 3 2 9
2 3 2
2 0 4
2 4 4

```

```output
6
33
14
0
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-07.01]] and [[TR-07.02]] for chain decomposition and LCA.

Task 02: [[TR-07.03]] and [[TR-07.04]] for the shared array and path updates.

Task 03: [[TR-07.05]] for mixed operations.

Task 04: [[TR-07.04]] and [[TR-07.06]] for edge path conventions and structure choice.
