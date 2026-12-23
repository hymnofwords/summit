## The 60-second version

Hard tree problems often combine a known representation with a new objective. This topic develops three such combinations. A virtual tree for each colour class counts all equally coloured pair distances in near-linear-logarithmic time because the class sizes sum to n. A virtual tree for a requested set also preserves its connecting network and weighted diameter. The shortest walk with free endpoints visiting that set costs twice its connecting length minus its diameter.

For dynamic sums of pairwise active-vertex distances, maintain the global pair sum incrementally. A vertex activation adds exactly its distances to the old active set; deactivation removes those relationships. Use the centroid distance-to-set query from the preceding topic for O(log n) updates.

## Use this when

- A large tree contains multiple disjoint groups, each of which can be processed as a small selected set.
- A route must visit a set of destinations and repeated edges are allowed.
- Activations and deactivations affect only pairs involving the changed vertex.
- Earlier structures solve the underlying primitive operations but the problem asks for a larger aggregate or a composed objective.

When the operation is a direct path update, HLD remains a useful primitive. When the task depends on tree shape rather than labels, exact rooted interning from TR-09 applies. When a state depends on one incident component, directed-edge rerooting messages can be used. In each case define the objective and the information needed to combine subproblems.

## When you're stuck on a problem like this

For a static group, ask how many vertices will actually matter for the query. Identify required LCAs and give compressed edges their real original lengths. If you must sum pair distances, remove one edge at a time and count how many selected endpoints lie on each side.

For a covering walk, draw the minimal connecting subtree. Mark the start-to-finish path and count the other edges twice. If either endpoint is fixed, include it in the connecting set and adjust the saving accordingly.

For dynamic pair sums, write the entire old and new sets of pairs for a three-vertex example. Only the pairs involving the toggled vertex differ. Query the sum of distances to the old marked set and update the aggregate before changing the state.

Check empty and singleton selections, duplicate input labels, negative colour labels, a long chain, a star and repeated toggles. Test the pair total with direct all-pairs sums on small trees. Test covering walks using a breadth-first search on vertex and visited-set states for tiny trees.

## Cheat card

| Objective | Reduction | Complexity |
|---|---|---|
| Same-colour unordered distance sum | Virtual tree per colour, cut contributions | O(n log n) |
| Minimum free-endpoint covering walk | 2*connecting length - weighted diameter | O(k log k+k log n) |
| Active pair distance total after toggle | Query old active-set distance sum and adjust once | O(log n) per toggle after preprocessing |

A virtual edge's pair contribution is length*s*(k-s), with s counting original selected vertices in the child side. A free-endpoint walk saves exactly the longest path in the minimal connecting subtree. For a dynamic pair sum, the currently active toggled vertex's self-distance is zero, so the old-set query is valid for removal.

Use signed 64-bit pair totals for the stated limits. Store selected membership separately from LCA vertices.

### Book shelf

If a tool feels shaky, go back to [[TR-05.01]], [[TR-06.01]], [[TR-07.01]], [[TR-08.01]] and [[TR-09.01]]. In particular, [[book:GCP:154|GCP 10.1.3]] develops longest directional paths, [[book:GCP:163|GCP 10.3.1]] describes centroid decomposition, and [[book:CP4-2:229|CP4-2 9.5]] describes HLD. The sections here build on those techniques with new problems, and derive the walk formula and the changing pair totals step by step.

Public references, since the books in this library do not cover these methods together: USACO Guide Virtual Tree explains constructing the closure under consecutive preorder LCAs; USACO Guide Centroid Decomposition describes common centroid ancestors and their distance-query role; USACO Guide Heavy-Light Decomposition reviews logarithmically many chain intervals. The examples and solutions here are original.

### Choose the check that reveals your error

For the colour-class problem, give every vertex a different colour. The answer must be zero even if the tree is large. Then give every vertex the same colour and compare the small case against distances calculated by separate searches. A group containing a sole vertex contributes no pair.

For the walk problem, begin with a selected leaf and its parent. The connecting length is one and the minimum walk is one. Add a selected leaf in a different branch and verify that the route includes the junction. Repeating a selected label must not change the result.

For the online problem, activate three vertices of a star in succession and manually list all unordered pairs after each toggle. Removing one vertex removes precisely its relationships to the other two. Toggle the last two off one after another and check that the answer stays zero once only one vertex remains.

### Before practice

Prove the edge-cut contribution independently. Derive the covering walk lower bound and an achieving walk. Explain why activating or deactivating one vertex changes only its incident unordered pairs. Then perform a tiny direct check of each pattern before implementing the faster solution.

### Practice assignment

#### Task 01: Same-colour route totals

Read n, then the parents of vertices 1 through n-1 (each parent smaller than its child), then n signed colour labels. Calculate the sum of distances over all unordered pairs of distinct vertices with equal colour.

**Constraints.** 1<=n<=200,000. Colours have absolute value at most 10^9. Each edge has unit length.

**Output.** Print the 64-bit distance sum.

**Sample input**

```input
8
0 0 1 1 3 2 6
0 1 0 0 2 2 1 2

```

**Sample output**

```output
23
```

The red class contributes fourteen, green contributes three and blue contributes six, for a total of 23.

<details class="spoiler">
<summary>A hint for task 01</summary>

Group vertices by colour. Virtual-tree edge contributions handle one group in time depending on its own size.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1

7

```

```output
0
```

```input
4
0 1 2
0 1 2 3

```

```output
0
```

```input
5
0 0 0 0
7 7 7 7 7

```

```output
16
```

```input
5
0 0 1 1
0 1 2 3 4

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02: Shortest covering walk</summary>

Read n k, then parents of vertices 1 through n-1 (each parent smaller than its child), then k selected vertex labels. Repeated labels select a vertex only once. Find the minimum length of a walk visiting every selected vertex. Its start and finish are free, and vertices and edges may be revisited.

**Constraints.** 1<=n<=200,000, 0<=k<=200,000. Edges have unit length. The empty set has answer zero.

**Output.** Print the minimum number of edge traversals.

**Sample input**

```input
8 3
0 0 1 1 3 2 6
4 5 7

```

**Sample output**

```output
8
```

The three selected depots 4,5,7 have connecting length seven and weighted diameter six. A minimum walk length is eight.

<details class="spoiler">
<summary>A hint for task 02</summary>

Every edge outside the start-to-finish path requires an out-and-back traversal. Choose the longest possible saved path.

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
4 3
0 1 2
0 3 3

```

```output
3
```

```input
5 5
0 0 0 0
0 1 2 3 4

```

```output
6
```

```input
5 5
0 0 1 1
0 1 2 3 4

```

```output
5
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Online active-pair distances</summary>

Read n q, then parents of vertices 1 through n-1 (each parent smaller than its child). All vertices begin inactive. Each of the q lines gives a vertex u to toggle. After every toggle output the sum of distances over all unordered pairs of distinct currently active vertices.

**Constraints.** 1<=n,q<=200,000. Edges have unit length.

**Output.** Print q signed 64-bit totals, using zero when fewer than two vertices are active.

**Sample input**

```input
8 4
0 0 1 1 3 2 6
5
4
7
4

```

**Sample output**

```output
0
3
14
6
```

Toggle vertices 5,4,7,4 in order. After the first activation the total is zero; after activating 4 it is three; after activating 7 it is fourteen; deactivating 4 leaves total six.

<details class="spoiler">
<summary>A hint for task 03</summary>

Query the sum of distances from the toggled vertex to the old active set. Add it for activation and subtract it for deactivation.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 6

0
0
0
0
0
0

```

```output
0
0
0
0
0
0
```

```input
4 6
0 1 2
0
3
0
3
0
0

```

```output
0
3
0
0
0
0
```

```input
5 6
0 0 0 0
0
4
0
4
0
0

```

```output
0
1
0
0
0
0
```

```input
5 6
0 0 1 1
0
4
0
4
0
0

```

```output
0
2
0
0
0
0
```

</details>

</details>

### Where to return if you get stuck

Task 01: [[TR-10.01]] Pattern A and [[TR-09.01]] for virtual trees.

Task 02: [[TR-10.01]] Pattern B and [[TR-05.06]] for two-arm diameters.

Task 03: [[TR-10.01]] Pattern C and [[TR-09.03]] for centroid distance sums.
