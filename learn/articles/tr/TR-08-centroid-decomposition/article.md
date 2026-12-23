## The 60-second version

A centroid of a current tree component leaves no surviving component larger than half its size when removed. Calculate local subtree sizes, including the parent-side complement, and choose a vertex satisfying that condition. Recursively split every surviving component. The chosen centroids form a separate tree of logarithmic height.

Count paths at their first separating centroid. For exact length K, count complementary distances across branches before inserting the current branch into a frequency array. For interval lengths, count pairs of combined distances at most each threshold and subtract same-branch pairs.

For nearest marked vertices, cache the original distance from each vertex to its centroid ancestors. Marking contributes a distance to each ancestor summary. A query takes the minimum of its distance to a centroid plus that centroid's minimum marked distance. The first separating centroid lies on the original path to a nearest marked vertex.

## Use this when

- A path-counting problem benefits from balanced separation into disjoint components.
- Queries ask for distances to a changing collection of marked vertices in a fixed tree.
- You can process pairs crossing a chosen centroid more efficiently than enumerating all endpoint pairs.
- The per-component data can be rebuilt without visiting all original vertices for each recursive call.

Centroid decomposition does not replace the original edges. Centroid parent links express component ancestry, not original road paths. For ordinary subtree sums, a simpler preorder method may suffice. For arbitrary path value changes, HLD is often more direct.

## When you're stuck on a problem like this

Remove a candidate vertex on a tiny tree and explicitly enumerate the resulting connected components. Include the parent side in the balance test. Then repeat the split only inside the surviving regions. Record centroid parents and original distances separately.

For pairs, draw their first separating centroid. Ask whether both endpoints lie in a single branch. Test the complement lookup before inserting the current branch. For an interval, explain why subtracting within-branch candidate sums removes exactly the invalid candidates.

For nearest marks, prove both inequalities. Every consulted centroid gives a route no shorter than the true direct path. At a first separating centroid, a nearest station achieves the exact distance. Test no active stations, a query at an active station, and deleting one of two equal distances.

## Cheat card

| Operation | Core rule | Cost |
|---|---|---|
| Find centroid | Every removal component <= floor(m/2) | Linear component scan |
| Build decomposition | Recurse in disjoint surviving components | O(n log n) |
| Exact path length | freq[K-d], count before insertion | O(n log n) |
| Interval path length | Threshold pair counts minus branch counts | O(n log^2 n) |
| Mark permanently | Update minimum at centroid ancestors | O(log n) |
| Toggle marked state | Insert or erase one multiset entry per ancestor | O(log^2 n) |
| Nearest marked query | Min dist(u,c)+best[c] | O(log n) |

Store original distances to centroid ancestors, never centroid-tree edge counts. Use 64-bit pair totals. The recursive centroid split has logarithmic depth, while original component traversals use explicit stacks. A component of m vertices needs only m frequency entries for exact unweighted distances.

### Book shelf

[[book:GCP:163|GCP pp. 163–164, 10.3.1 Centroid decomposition]] introduces the balanced removal definition, recursive components and counting paths of length x through centroids. Lessons 01–03 derive these ideas with original examples and exact and range counting code. Lesson 04 develops the standard nearest-marked application with cached original distances. Lesson 05 accounts for the distinct local processing costs and memory.

### Before practice

Prove that an oversized removal component is unique, and that moving toward it cannot continue forever. Draw the centroid tree for a four-vertex chain with the stated tie convention. Explain the first-separating-centroid property for two endpoints. Work through an exact-length frequency merge and an interval inclusion-exclusion example. Finally explain why a multiset must erase only one copy of a repeated distance.

### Practice assignment

#### Task 01: Balanced delegation hierarchy

Read n then parents of vertices 1 through n-1 (each parent smaller than its child), describing an undirected tree. Build its centroid decomposition. For every current component, choose the smallest-labelled vertex among all centroids. The first chosen centroid has parent -1. Every other centroid's parent is the centroid that split off its component.

**Constraints.** 1<=n<=200,000. Labels are zero-based.

**Output.** Print n space-separated centroid parent labels, in original vertex-label order.

**Sample input**

```input
7
0 1 2 2 4 4

```

**Sample output**

```output
2 0 -1 2 2 4 4
```

The first centroid is 2. Its surviving components choose 0,3,4, and then 1,5,6 are chosen from their smaller components.

<details class="spoiler">
<summary>A hint for task 01</summary>

Recompute sizes inside each live component, ignoring all earlier blocked centroids.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1


```

```output
-1
```

```input
5
0 0 0 0

```

```output
-1 0 0 0 0
```

```input
5
0 1 2 3

```

```output
2 0 -1 2 3
```

```input
5
0 0 1 1

```

```output
1 -1 0 1 1
```

</details>

<details class="spoiler">
<summary>Task 02: Exact trail lengths</summary>

Read n k then parents of vertices 1 through n-1 (each parent smaller than its child). Count unordered pairs of distinct vertices at distance exactly k edges.

**Constraints.** 1<=n<=200,000, 0<=k<=10^9. All roads have unit length.

**Output.** Print the number of unordered pairs as a 64-bit integer. Single-vertex paths are excluded.

**Sample input**

```input
7 2
0 1 2 2 4 4

```

**Sample output**

```output
7
```

For k=2 the initial centroid 2 contributes six pairs, and the later centroid 4 contributes pair {5,6}. The answer is seven.

<details class="spoiler">
<summary>A hint for task 02</summary>

For each centroid count depth complements against earlier groups before inserting the current group.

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
5 2
0 0 0 0

```

```output
6
```

```input
5 1
0 1 2 3

```

```output
4
```

```input
5 10
0 0 1 1

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Trail length interval</summary>

Read n L R then parents of vertices 1 through n-1 (each parent smaller than its child). Count unordered pairs of distinct vertices with path length in [L,R], inclusive.

**Constraints.** 1<=n<=200,000, 0<=L<=R<=10^9. Roads have unit length.

**Output.** Print the 64-bit count.

**Sample input**

```input
7 2 3
0 1 2 2 4 4

```

**Sample output**

```output
13
```

There are seven pairs at distance two and six pairs at distance three in the sample, giving thirteen.

<details class="spoiler">
<summary>A hint for task 03</summary>

At every centroid count pairs of sorted distances below each threshold, subtracting same-branch pairs.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0 0


```

```output
0
```

```input
5 2 2
0 0 0 0

```

```output
6
```

```input
5 1 4
0 1 2 3

```

```output
10
```

```input
5 10 11
0 0 1 1

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Rescue stations activate</summary>

Read n q then parents of vertices 1 through n-1 (each parent smaller than its child). Initially no vertex is marked. Command 1 u marks u permanently (marking again has no effect). Command 2 u asks for the distance from u to a nearest marked vertex.

**Constraints.** 1<=n,q<=200,000. Vertices are zero-based and edges have unit length. There is at least one query.

**Output.** Print the minimum distance on each query, or -1 when no vertex is marked.

**Sample input**

```input
7 7
0 1 2 2 4 4
2 6
1 0
2 6
1 5
2 6
1 5
2 6

```

**Sample output**

```output
-1
4
2
2
```

The first query has no marked station. After marking vertex 0, vertex 6 is four edges away. After marking 5, its nearest distance becomes two.

<details class="spoiler">
<summary>A hint for task 04</summary>

Maintain one minimum original distance for each centroid. Update every centroid ancestor of a marked vertex.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 5

2 0
1 0
2 0
1 0
2 0

```

```output
-1
0
0
```

```input
5 9
0 0 0 0
1 0
1 1
1 2
2 0
1 1
2 0
2 3
1 0
2 3

```

```output
0
0
1
1
```

```input
5 6
0 1 2 3
2 2
1 0
1 4
2 2
1 4
2 3

```

```output
-1
2
1
```

```input
5 5
0 0 1 1
2 0
1 3
2 3
1 3
2 3

```

```output
-1
0
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Rescue station toggles</summary>

Read n q then parents of vertices 1 through n-1 (each parent smaller than its child). Initially no vertex is marked. Command 1 u toggles u between marked and unmarked. Command 2 u asks for the distance from u to a nearest currently marked vertex.

**Constraints.** 1<=n,q<=200,000. Vertices are zero-based and edges have unit length. There is at least one query.

**Output.** Print the minimum distance for every query, or -1 if currently no station is marked.

**Sample input**

```input
7 7
0 1 2 2 4 4
2 6
1 0
2 6
1 5
2 6
1 5
2 6

```

**Sample output**

```output
-1
4
2
4
```

After marking vertices 0 and 5, the distance from 6 is two. Deactivating 5 raises the nearest distance to four.

<details class="spoiler">
<summary>A hint for task 05</summary>

Use a multiset of marked distances at each centroid. Erase a single occurrence for every removed marked vertex.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 5

2 0
1 0
2 0
1 0
2 0

```

```output
-1
0
-1
```

```input
5 9
0 0 0 0
1 0
1 1
1 2
2 0
1 1
2 0
2 3
1 0
2 3

```

```output
0
0
1
2
```

```input
5 6
0 1 2 3
2 2
1 0
1 4
2 2
1 4
2 3

```

```output
-1
2
3
```

```input
5 5
0 0 1 1
2 0
1 3
2 3
1 3
2 3

```

```output
-1
0
-1
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-08.01]] and [[TR-08.02]] for finding and linking centroids.

Task 02: [[TR-08.03]] for exact-length counting.

Task 03: [[TR-08.03]] and [[TR-08.05]] for interval counting and complexity.

Task 04: [[TR-08.04]] for cached centroid distances and insertion-only minima.

Task 05: [[TR-08.04]] and [[TR-08.05]] for deletions and query costs.
