## The 60-second version

Root a fixed tree. Run depth-first search, numbering each vertex on first entry. Store the next unused entry number when each vertex finishes. The subtree of u occupies precisely the half-open interval [tin[u],tout[u]). This one observation lets you replace many tree queries with array queries.

For static additive data, use a prefix array. For vertex replacements and subtree sums, use a sum BIT with point additions. For vertex replacements and root-to-vertex path sums, maintain differences of path sums instead. A changed vertex alters every root path ending below it, so update that subtree interval. For static distinct colours, process backwards and merge sets.

## Use this when

- The root and edges are fixed while values change.
- A subtree or a root path recurs in each query, often under large constraints.
- You can turn the query into an aggregate over entry positions or contributions from ancestors.
- You need all distinct-colour counts and can consume child collections after saving their answer.

If you need a path between arbitrary vertices, additive path sums can combine two root sums and an LCA. Broader path updates may require heavy-light decomposition. If the root changes, the meaning of descendants changes as well. Check the task's root policy first.

## When you're stuck on a problem like this

Draw a tree of five vertices containing a branch. Write the order in which the vertices first enter DFS. Record each exclusive exit. Check a leaf, then a branch, then the root. What exactly is changing in the original problem? Which array cells represent that change? For a vertex assignment, can you get the difference from the old value? For a path query, which destinations include the changed vertex? For distinct counts, can you preserve a set and discard the smaller collection when you merge?

When testing, use a single vertex, a chain, a star, and a branch in which labels differ from entry indices. Test equal and negative values, repeated assignments, updates at the root, and sibling queries. These reveal many errors that a balanced tree with increasing values hides.

## Cheat card

| Operation | Representation | Cost after Tour |
|---|---|---|
| Test ancestor u of v | tin[u] <= tin[v] and tin[v] < tout[u] | O(1) |
| Size of subtree u | tout[u] - tin[u] | O(1) |
| Static subtree sum | Prefix difference | O(1) |
| Assign and query subtree sum | Point addition and range sum BIT | O(log n) |
| Assign and query root path sum | Range addition on differences and point query | O(log n) |
| All distinct subtree counts | Reverse preorder, merge sets | O(n log^2 n) total |

Tour costs O(n) time and space. Use a 64-bit type for large totals. Internal Fenwick cells start at 1, but the public interface in this topic uses zero-based positions and half-open ranges. The exclusive right boundary of a root is n.

### Book shelf

[[book:GCP:156|GCP pp. 156–159, 10.2.2]] introduces traversal arrays, subtree-size intervals, vertex-value sums and root path sums. [[book:CPH:174|CPH pp. 174–176]] covers the same two query types with traversal arrays and difference updates. The lessons use a zero-based exclusive end in place of a start and size column. The distinct-colour lesson previews the later small-to-large topic.

### Before practice

Explain why returning from a DFS call leaves an exclusive boundary. Rebuild the Tour from memory, then solve the static subtree problem. For updates, write a tiny direct brute solution and compare it on generated small trees. For path updates, read the changed vertex's descendants before writing the interval operations. For set merges, explain the duplicate-safe complexity bound using the original vertex groups.

### Practice assignment

#### Task 01: Inspection groups

Given a rooted tree with vertices numbered 0 through n-1 and root 0, read n q, then the parent of each vertex 1 through n-1 in label order (each parent is smaller than its child). Next read n signed vertex values. Each of the q lines contains u v. Report whether v is in u's subtree, counting u itself, and the sum of values in u's subtree.

**Constraints.** 1 <= n,q <= 200,000. Values have absolute value at most 10^9. All labels are valid. For n=1 the parent list is empty.

**Output.** For each query print 1 or 0 for membership, then the subtree sum on the same line.

**Sample input**

```input
7 3
0 0 1 1 2 5
8 -2 5 6 3 -4 7
1 3
1 2
0 6

```

**Sample output**

```output
1 7
0 7
1 23
```

The first query asks whether vertex 3 belongs to vertex 1. It does, and vertices 1,3,4 sum to 7. The second asks whether vertex 2 belongs to vertex 1, which it does not, but the subtree sum remains 7.

<details class="spoiler">
<summary>A hint for task 01</summary>

Build the preorder and a static prefix over flattened values. Compare the entry of v with u's two boundaries.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 3

-5
0 0
0 0
0 0

```

```output
1 -5
1 -5
1 -5
```

```input
4 3
0 0 0
7 7 7 7
1 3
0 3
3 0

```

```output
0 7
1 28
0 7
```

```input
4 3
0 1 2
-3 2 -1 4
1 3
0 3
3 0

```

```output
1 5
1 2
0 4
```

```input
5 3
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000
1 4
0 4
4 0

```

```output
1 3000000000
1 5000000000
0 1000000000
```

</details>

<details class="spoiler">
<summary>Task 02: Regional balances</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child), then n signed balances. Root is vertex 0. Process q commands online. A command 1 u x assigns value x to u. A command 2 u requests the sum of all current balances in the subtree of u, including u.

**Constraints.** 1 <= n,q <= 200,000. Initial and assigned balances have absolute value at most 10^9. All labels are zero-based and valid.

**Output.** Print the signed sum for each type 2 command, one per line. Type 1 produces no output. There is at least one type 2 command.

**Sample input**

```input
7 5
0 0 1 1 2 5
8 -2 5 6 3 -4 7
2 1
1 3 10
2 1
2 3
2 2

```

**Sample output**

```output
7
11
10
8
```

The initial subtree of 1 contains vertices 1,3,4 with values -2,6,3. Assigning vertex 3 to 10 increases its sum from 7 to 11.

<details class="spoiler">
<summary>A hint for task 02</summary>

Separate vertex labels and entry indices. A replacement is a change of new minus old.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 5

-5
2 0
1 0 -10
2 0
1 0 -10
2 0

```

```output
-5
-10
-10
```

```input
4 5
0 0 0
7 7 7 7
2 0
1 3 -10
2 3
1 3 -10
2 0

```

```output
28
-10
11
```

```input
4 5
0 1 2
-3 2 -1 4
2 0
1 3 -10
2 3
1 3 -10
2 0

```

```output
2
-10
-12
```

```input
5 5
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000
2 0
1 4 -10
2 4
1 4 -10
2 0

```

```output
5000000000
-10
3999999990
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Route toll corrections</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child), then n signed tolls. Root is vertex 0. Command 1 u x replaces the toll of u by x. Command 2 u requests the current sum of tolls along the path from 0 to u, including both endpoints.

**Constraints.** 1 <= n,q <= 200,000. Tolls and replacements have absolute value at most 10^9. All labels are zero-based and valid.

**Output.** Print the signed path sum for each type 2 command, one per line. There is at least one type 2 command.

**Sample input**

```input
7 5
0 0 1 1 2 5
8 -2 5 6 3 -4 7
2 1
1 3 10
2 1
2 3
2 2

```

**Sample output**

```output
6
6
16
13
```

The initial path to vertex 1 includes 0 and 1 for a sum of 6. Assigning vertex 3 changes its own route, and the path ending at 1 remains 6.

<details class="spoiler">
<summary>A hint for task 03</summary>

A changed vertex affects every destination in its subtree. Store differences in entry order.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 5

-5
2 0
1 0 -10
2 0
1 0 -10
2 0

```

```output
-5
-10
-10
```

```input
4 5
0 0 0
7 7 7 7
2 0
1 3 -10
2 3
1 3 -10
2 0

```

```output
7
-3
7
```

```input
4 5
0 1 2
-3 2 -1 4
2 0
1 3 -10
2 3
1 3 -10
2 0

```

```output
-3
-12
-3
```

```input
5 5
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000
2 0
1 4 -10
2 4
1 4 -10
2 0

```

```output
1000000000
1999999990
1000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Language diversity</summary>

Read n, then parents of vertices 1 through n-1 in label order (each parent smaller than its child), then n integer colour labels. Root is vertex 0. For every vertex u, find the number of distinct colours in its subtree, including its own colour.

**Constraints.** 1 <= n <= 200,000. Colour labels are signed integers in [-10^9,10^9].

**Output.** Print n space-separated counts in vertex-label order on one line.

**Sample input**

```input
7
0 0 1 1 2 5
1 2 1 2 3 3 2

```

**Sample output**

```output
3 2 3 1 1 2 1
```

In the first sample the colours are 1,2,1,2,3,3,2. Vertex 1 contains colours 2 and 3, vertex 2 contains 1,3,2, and the root contains all three colours.

<details class="spoiler">
<summary>A hint for task 04</summary>

Process the preorder backwards. Save each count before transferring the set to the parent.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1

-5

```

```output
1
```

```input
4
0 0 0
7 8 9 10

```

```output
4 1 1 1
```

```input
4
0 1 2
-3 2 -1 4

```

```output
4 3 2 1
```

```input
5
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000

```

```output
1 1 1 1 1
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-04.01]] for membership and [[TR-04.02]] for flattening and static prefix sums.

Task 02: [[TR-04.03]] for point assignments and range sums.

Task 03: [[TR-04.04]] for subtree range additions and point reconstruction.

Task 04: [[TR-04.05]] for distinct colours and small-to-large merging.
