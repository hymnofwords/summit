## The 60-second version

Root a tree once and build a parent-before-child order. Tree DP often describes the information a child subtree must pass across its edge to the parent. Process the order backwards to calculate those states. When answers need information outside every subtree, process the order forwards as well, passing messages to children while excluding their own contributions.

For longest distances, store two downward arms from distinct children plus one upward arm. Eccentricity is the larger of the best downward and upward arm. The longest path containing a vertex combines two different directions. For distance sums, moving to child v changes the total by n-2*size[v].

When a subtree must supply a connected selection of exactly k vertices, keep a size-indexed table and merge child tables one at a time. When only the boundary vertex's choice matters, condition on that choice. Proper colouring states use each possible colour. Independent-set states use included or excluded.

## Use this when

- You have a rooted or unrooted tree with local restrictions.
- Each child subtree connects to the rest through one edge.
- You need an optimum or a count that can be combined from child subproblems.
- Every vertex needs an answer involving information from both sides of its incident edges.

Build the smallest state that captures what the rest of the tree needs to know. A subtree sum may need only one number. A colouring requires conditional counts. A budget introduces a size dimension. If choices across subtrees interact through extra edges, identify the necessary boundary information before applying tree DP.

## When you're stuck on a problem like this

Draw a leaf, a parent and two branches. State exactly what each table entry represents. Are you requiring the root of the subtree to be chosen? Are you counting all ways or optimising a score? Can the same child be reused? Is an empty choice permitted? For rerooting, draw the cut made by the parent-child edge and ask which information belongs to each side. When combining maximum directions, exclude the direction that would return to the receiver.

Trace one negative-weight example, one tied maximum example, one all-equal colour mask and a chain. A large star exposes repeated sibling scans. A long chain exposes stack depth problems. Use small brute force enumeration to check tree knapsack and membership states before trusting a recurrence.

## Cheat card

| Goal | State or transition | Bound |
|---|---|---|
| Farthest from every vertex | max(down,up) | O(n) |
| Distance sum at every vertex | parent sum+n-2*child size | O(n) |
| Exact k connected maximum | Connected containing-root table, merge sizes | O(nk^2) conservative |
| Proper colouring count | Conditional colour counts, multiply compatible child totals | O(nc) |
| Maximum independent set | in adds child out, out adds child max | O(n) |
| Longest path through every vertex | first+max(second,up) | O(n) |

Use long long for sums. For count products modulo 1,000,000,007, two residues fit in a signed 64-bit product. For impossible maximum states, use NEG and test feasibility before combining values. The explicit rooted order works for a chain without recursive stack use.

### Book shelf

[[book:CPH:147|CPH pp. 147–148, All longest paths]] and [[book:GCP:154|GCP pp. 154–155, 10.1.3]] derive the two-direction technique and explain why the parent's best contribution may need to be replaced by the second best. Lessons 01 and 06 develop those directional ideas. Lessons 02–05 extend the general child-combination approach to distance sums, connected selections, colouring and membership states.

### Before practice

Explain why two tied maxima from different children must both be retained. Derive the distance-sum edge change without looking at the formula. Fill a connected-knapsack row for one new child, then describe how to prevent reusing it. Explain why colouring uses multiplication and why the independent-set optimisation uses addition. For each task, test the singleton and a path before moving to random trees.

### Practice assignment

#### Task 01: Festival checkpoints

Read n and then the parent of each vertex 1 through n-1, in label order. Vertex 0 is the root and each parent is smaller than its child. All edges have unit length. For every vertex print its eccentricity and the length of the longest simple path containing it (possibly as an endpoint).

**Constraints.** 1<=n<=200,000. Vertex labels are zero-based. Length means number of edges.

**Output.** n lines in label order, each containing eccentricity and longest through length separated by a space.

**Sample input**

```input
6
0 0 1 1 2

```

**Sample output**

```output
2 4
3 4
3 4
4 4
4 4
4 4
```

The root has farthest distance two and a through path of length four. Each of the three leaves has farthest distance and through length four.

<details class="spoiler">
<summary>A hint for task 01</summary>

Compute the best two downward arms and an upward arm; do not reuse the child's own contribution.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1


```

```output
0 0
```

```input
4
0 1 2

```

```output
3 3
2 3
2 3
3 3
```

```input
5
0 0 0 0

```

```output
1 2
2 2
2 2
2 2
2 2
```

```input
5
0 0 1 1

```

```output
2 3
2 3
3 3
3 3
3 3
```

</details>

<details class="spoiler">
<summary>Task 02: Postal distance totals</summary>

Read n and the parent of each vertex 1 through n-1 (each parent smaller than its child). Edges have unit length. For every vertex calculate the sum of distances from that vertex to all n vertices, including the distance zero to itself.

**Constraints.** 1<=n<=200,000. Vertex labels are zero-based, root 0.

**Output.** Print n space-separated signed 64-bit integer totals in vertex-label order.

**Sample input**

```input
6
0 0 1 1 2

```

**Sample output**

```output
8 8 10 12 12 14
```

The root totals 8, vertex 1 also totals 8, and vertex 2 totals 10. The three leaves total 12,12,14 respectively.

<details class="spoiler">
<summary>A hint for task 02</summary>

Compute component sizes and root sum, then use the change when crossing each child edge.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1


```

```output
0
```

```input
4
0 1 2

```

```output
6 4 4 6
```

```input
5
0 0 0 0

```

```output
4 7 7 7 7
```

```input
5
0 0 1 1

```

```output
6 5 9 8 8
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Connected repair crew</summary>

Read n k, then the parent of each vertex 1 through n-1 (each parent smaller than its child), then n signed repair benefits. Choose exactly k vertices whose induced subgraph is connected, and maximise their total benefit. You may select vertices anywhere in the tree.

**Constraints.** 1<=k<=min(n,40), n<=800. Benefits have absolute value at most 10^9.

**Output.** Print the largest feasible signed total. A connected k-vertex subset always exists.

**Sample input**

```input
6 3
0 0 1 1 2
4 -2 6 3 5 -1

```

**Sample output**

```output
9
```

For k=3 the group {0,2,5} has weight 4+6-1=9, and no connected group of three has greater total.

<details class="spoiler">
<summary>A hint for task 03</summary>

Keep a table of connected selections containing the current vertex. Merge children in fresh rows and maximise over every highest selected vertex.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1

-5

```

```output
-5
```

```input
4 2
0 1 2
-100 7 8 -1

```

```output
15
```

```input
5 3
0 0 0 0
-5 -4 -3 -2 -1

```

```output
-8
```

```input
5 2
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000

```

```output
2000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Permitted channel assignments</summary>

Read n c, then the parent of each vertex 1 through n-1 (each parent smaller than its child), then n masks. Bit j of a mask means that colour j is permitted at that vertex. Count proper colourings of all vertices so adjacent colours differ.

**Constraints.** 1<=n<=100,000, 1<=c<=20, 0<=mask<2^c. Colours are distinct labels 0 through c-1.

**Output.** Print the count modulo 1,000,000,007.

**Sample input**

```input
5 3
0 0 1 1
3 7 5 2 6

```

**Sample output**

```output
7
```

In the sample, vertices 0,1,2,3,4 have masks 3,7,5,2,6. Fixing root colour 0 contributes one assignment, and fixing root colour 1 contributes six.

<details class="spoiler">
<summary>A hint for task 04</summary>

Keep conditional counts by colour. For each child subtract the matching colour count from the row total.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1

0

```

```output
0
```

```input
4 1
0 1 2
1 1 1 1

```

```output
0
```

```input
5 3
0 0 0 0
7 7 7 7 7

```

```output
48
```

```input
5 2
0 0 1 1
3 2 3 1 3

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Interference-free sensors</summary>

Read n, then the parent of each vertex 1 through n-1 (each parent smaller than its child), then n signed weights. Choose a subset containing no adjacent vertices and maximise the sum of chosen weights. The empty subset is permitted.

**Constraints.** 1<=n<=200,000. Weights have absolute value at most 10^9. Vertex labels are zero-based.

**Output.** Print the maximum sum as a signed 64-bit integer.

**Sample input**

```input
6
0 0 1 1 2
4 -2 6 3 5 -1

```

**Sample output**

```output
14
```

The optimal subset {2,3,4} has score 6+3+5=14. It contains no adjacent vertices.

<details class="spoiler">
<summary>A hint for task 05</summary>

Keep selected and excluded scores for each subtree. Fixing the current vertex determines what each child may do.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1

-5

```

```output
0
```

```input
4
0 1 2
-100 7 8 -1

```

```output
8
```

```input
5
0 0 0 0
-5 -4 -3 -2 -1

```

```output
0
```

```input
5
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000

```

```output
3000000000
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-05.01]] and [[TR-05.06]] for directional exclusions and combining arms.

Task 02: [[TR-05.02]] for distance sums and the signed cut-size formula.

Task 03: [[TR-05.03]] for exact-size transitions and impossible states.

Task 04: [[TR-05.04]] for the multiplication rule and compatibility.

Task 05: [[TR-05.05]] for the two membership states.
