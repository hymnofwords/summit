## The 60-second version

When a parent needs the data from all its children, avoid rebuilding a large collection from scratch at every vertex. Process children before parents. Answer offline queries at a completed subtree, retain the larger map and merge the smaller one. For frequency maps with duplicate keys, bound the insertion work by disjoint original vertex masses.

The sack method uses one reversible frequency structure. Clear light-child subtrees after processing them, keep the largest child's data, rebuild the smaller intervals and add the current vertex. A light edge reduces subtree size by at least half, so each vertex is rebuilt only logarithmically many times.

Size-aware tree knapsack has another accounting technique. A merge between disjoint groups of masses A and B tries at most A*B pairs of size indices. Each pair of original vertices meets for the first time in exactly one merge, giving an O(n^2) bound.

For fixed-length paths, count cross-group pairs at their LCA using depth complements before inserting keys. For descendant-level queries, translate relative levels into absolute depths, so maps can be moved without shifting keys.

When the tables are indexed by depth alone, keep the child with the greatest height instead. The parent shares its memory, moved by one slot, and the total cost is linear ([[TR-06.06]]).

## Use this when

- You need offline results for many subtrees and can consume their collections afterwards.
- Your statistic is naturally maintained by insertions, or by both insertion and removal.
- A subtree supplies a table indexed by selected vertex count.
- Paths can be partitioned by their LCA, and a cross-group compatibility condition uses a lookup.
- The table of a subtree has one entry per depth, or the number of states is bounded by the height ([[TR-06.06]]).

If original containers must remain available independently after every merge, consuming them is unsuitable. If queries arrive after dynamic changes, check whether the offline process can still be used. When only static exact-depth counts are needed, a sorted list of entry indices per depth offers a simpler specialised approach.

## When you're stuck on a problem like this

Write down what each collection represents. Is every key a single vertex, or does a key stand for several vertices? What state must be available before a merge? Which query answers must be saved before a container is consumed? For sack, trace the exact contents as a light call returns, then as the heavy call returns. For knapsack, draw the merge rectangle and account for table initialisation as well as pair iterations. For paths, identify the unique first merge joining the two endpoints. For depth keys, ask whether a fixed global coordinate can avoid repeated shifts.

Test a chain, a star and a balanced branch. Use repeated colours and all-distinct colours. Check an absent requested key, a zero-depth query, negative connected-set weights and a zero-length path request. Compare small examples with brute force enumeration before trusting a performance proof.

## Cheat card

| Method | Core invariant | Cost |
|---|---|---|
| Ordered frequency maps | Retain larger map, sum counts | O(n log^2 n+q log n) |
| Sack with O(1) updates | Light clear, heavy keep, rebuild light | O(n log n) |
| Size-limited tree knapsack | Each merge charges A*B cross-pairs | O(n^2) |
| Fixed-length path count | Query cross-pairs before merging | O(n log^2 n) |
| Relative-level counts | Target depth[u]+d | O(n log^2 n+q log n) |

Use long long for path pair totals and weighted scores. Frequency counts fit in int for these limits. Query missing map keys with find rather than creating zero entries. The frame-based traversal avoids recursive call-stack depth issues on long chains.

### Book shelf

[[book:GCP:161|GCP pp. 161–163, 10.2.4 Merging data structures]] presents offline subtree frequency queries, merging child maps into a larger retained map and using constant-time container swaps. Lesson 01 develops that example with a duplicate-safe mass argument. Lesson 02 uses reversible updates and heavy-light size accounting. Lesson 03 counts cross-component pairs for size-indexed knapsack, while lessons 04 and 05 apply depth-frequency maps to path counts and exact-level queries.

### Before practice

Explain why map-size doubling needs care when duplicate keys collapse. Draw the stages of one sack call and prove its contents at the answer moment. Calculate the merge rectangles of a five-vertex chain. Explain why path queries must finish reading complementary depths before insertion starts. Finally, translate three relative level requests into absolute keys. Each exercise should be independently solvable before moving to a larger combined problem.

### Practice assignment

#### Task 01: Department code frequencies

Read n q, followed by the parent of each vertex 1 through n-1 (each parent smaller than the child), then n signed job codes. Each query gives u x. Count vertices in the subtree of u, including u, whose code equals x. All queries are known before any answer is printed.

**Constraints.** 1<=n,q<=200,000. Codes and requested x have absolute value at most 10^9. Root is 0; labels are zero-based.

**Output.** Print one count per query in input order.

**Sample input**

```input
6 3
0 0 1 1 2
8 3 8 5 3 5
1 3
0 8
2 3

```

**Sample output**

```output
2
2
0
```

With codes 8,3,8,5,3,5, vertex 1 contains two copies of code 3. The root contains two copies of 8. Vertex 2 contains no code 3.

<details class="spoiler">
<summary>A hint for task 01</summary>

Attach each query to its vertex with an original ID. Merge smaller maps into larger and answer before moving the completed map.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 3

-5
0 -5
0 -5
0 999999999

```

```output
1
1
0
```

```input
4 3
0 1 2
-100 7 8 -1
0 -100
3 -1
0 999999999

```

```output
1
1
0
```

```input
5 3
0 0 0 0
-5 -4 -3 -2 -1
0 -5
4 -1
0 999999999

```

```output
1
1
0
```

```input
5 3
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000
0 1000000000
4 1000000000
0 999999999

```

```output
5
1
0
```

</details>

<details class="spoiler">
<summary>Task 02: Species in each zone</summary>

Read n, then the parent of each vertex 1 through n-1 (each parent smaller than its child), then n signed species codes. Output the number of distinct codes in each vertex's subtree.

**Constraints.** 1<=n<=200,000. Codes have absolute value at most 10^9. Root is 0.

**Output.** Print n space-separated counts in original label order.

**Sample input**

```input
6
0 0 1 1 2
0 1 0 2 1 2

```

**Sample output**

```output
3 2 2 1 1 1
```

The codes 0,1,0,2,1,2 give root count three, vertex 1 count two, vertex 2 count two and every leaf count one.

<details class="spoiler">
<summary>A hint for task 02</summary>

Compress labels. Process light children and clear them, then keep the heavy child's sack and restore light intervals.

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
0 1 2
-100 7 8 -1

```

```output
4 3 2 1
```

```input
5
0 0 0 0
-5 -4 -3 -2 -1

```

```output
5 1 1 1 1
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

<details class="spoiler">
<summary>Task 03: Budgeted trail repair</summary>

Read n k, then parents of vertices 1 through n-1 (each parent smaller than its child), then n signed benefits. Choose exactly k vertices forming a connected induced subgraph and maximise their benefit. The selection may lie anywhere in the tree.

**Constraints.** 1<=k<=n<=2,000. Absolute benefits at most 10^9. Root is 0.

**Output.** Print maximum signed benefit. A connected set of any requested size exists.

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

With weights 4,-2,6,3,5,-1 and k=3, the best region is {0,2,5}, worth nine.

<details class="spoiler">
<summary>A hint for task 03</summary>

Use actual allocated size limits. A pair of original vertices accounts for at most one cross-group merge.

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
5 5
0 0 1 1
1000000000 1000000000 1000000000 1000000000 1000000000

```

```output
5000000000
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Routes of a fixed length</summary>

Read n K followed by the parent of every vertex 1 through n-1 (each parent smaller than its child). All roads have unit length. Count unordered pairs of distinct vertices whose unique path has exactly K edges.

**Constraints.** 1<=n<=200,000. 0<=K<=10^9. Root is 0.

**Output.** Print the number of unordered pairs as a 64-bit integer. Do not count single-vertex paths.

**Sample input**

```input
6 2
0 0 1 1 2

```

**Sample output**

```output
5
```

At K=2 on the six-vertex sample, the pairs are {0,3}, {0,4}, {0,5}, {1,2}, {3,4}. There are five.

<details class="spoiler">
<summary>A hint for task 04</summary>

At a child merge count only cross-group depth complements, then insert the smaller map.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0


```

```output
0
```

```input
4 2
0 1 2

```

```output
2
```

```input
5 2
0 0 0 0

```

```output
6
```

```input
5 1
0 0 1 1

```

```output
4
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Levels below a committee</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child). Each of the q queries gives u d. Count the vertices in u's subtree exactly d edges below u. Level zero includes u itself.

**Constraints.** 1<=n,q<=200,000. 0<=d<=10^9. Root is 0.

**Output.** Print one count per query in original input order.

**Sample input**

```input
6 3
0 0 1 1 2
1 1
2 1
0 2

```

**Sample output**

```output
2
1
3
```

Vertex 1 has two children at level one, vertex 2 has one child at level one, and root 0 has three vertices at level two.

<details class="spoiler">
<summary>A hint for task 05</summary>

Use fixed absolute depth as the map key. Translate a query target by adding depth[u].

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 4

0 0
0 0
0 1
0 1

```

```output
1
1
0
0
```

```input
4 4
0 1 2
0 0
3 0
0 4
0 1

```

```output
1
1
0
1
```

```input
5 4
0 0 0 0
0 0
4 0
0 5
0 1

```

```output
1
1
0
4
```

```input
5 4
0 0 1 1
0 0
4 0
0 5
0 1

```

```output
1
1
0
2
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-06.01]] for frequency merges and query ordering.

Task 02: [[TR-06.02]] for the sack invariant and light-edge bound.

Task 03: [[TR-06.03]] for the quadratic bound and exact-size transitions.

Task 04: [[TR-06.04]] for LCA-based pair counting and merge order.

Task 05: [[TR-06.05]] for depth coordinates.
