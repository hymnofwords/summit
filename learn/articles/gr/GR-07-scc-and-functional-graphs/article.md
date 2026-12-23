## The 60-second version

A directed graph is strongly connected if every vertex can reach every other vertex. Mutual reachability partitions any directed graph into strongly connected components. Contract these SCCs and discard internal edges to obtain an acyclic condensation graph. Kosaraju finds SCCs with a finishing-order DFS and a reversed DFS. Tarjan finds them in one traversal, keeping discovery counters, low-link values and a stack of unresolved vertices.

Functional graphs have exactly one outgoing edge per vertex. Every weak component contains one directed cycle, with tails leading into it. Peel zero-indegree vertices to identify the cycles, then restore peeled vertices backwards to obtain their depths and cycle entries. Binary lifting answers large jump counts, while cycle positions and depths give minimum directed distances. Floyd and Brent discover a single orbit's tail and period using constant extra state storage.

## Use this when

- Group directed vertices by mutual reachability: extract SCCs.
- Simplify cyclic dependencies for a DAG recurrence: contract SCCs and prove that the chosen group information preserves your objective.
- Test the whole graph for strong connectivity: search from one root both in the graph and in its transpose.
- Follow a compulsory successor many times: preprocess functional graph metadata or binary lifting.
- Find the period of one large implicit orbit: use Floyd or Brent when storing all visited states is impractical.

## When you're stuck on a problem like this

Begin by determining the graph's direction. A single reachability search establishes outward travel only. For SCCs, remember the difference between discovery order and finish order. Kosaraju records vertices after exploring every outgoing edge and then uses the transpose with decreasing finish order. Tarjan's active stack holds every discovered unassigned vertex, including some whose DFS frames already returned.

For condensation DP, verify the assumptions before summing vertex weights. If visits can repeat and rewards are nonnegative and collected once, every visited SCC can give up all its rewards before you choose its exit. A shortest path or a simple-path restriction may require different information. Cross-component arcs go forward in the reference numbering, so a best-future recurrence processes IDs backwards.

For functional graphs, draw a long tail entering a short cycle, and a separate branch entering the same cycle. This tests whether a target actually occurs on the unique orbit. Equal component IDs prove that the eventual cycle is shared. They do not guarantee that one tail can reach another. A tail target has one possible depth difference; a cycle target is reached by wrapping forward from the entry position.

For cycle finding on implicit states, write out a short orbit to test the three Floyd phases. The first meeting is not necessarily the entry; the reset phase aligns the pointers. Brent uses doubling checkpoints and then advances one pointer by the detected cycle length before finding the entry.

## Cheat card

| Need | Method | Time |
|---|---|---|
| SCCs | Kosaraju or Tarjan | O(n+m) |
| Condensation DAG | Map cross-group arcs | O(n+m) |
| Strong connectivity | Two searches | O(n+m) |
| Functional structure | Indegree peeling | O(n) |
| k-th successor | Binary lifting | O(log k) per query |
| Tail/cycle distance | Depth and lifting | O(log n) per query with suitable levels |
| Single orbit period | Floyd or Brent | O(μ+λ) |

A component ID from the SCC routines identifies a mutually reachable set. A component ID from the functional decomposition identifies the weak component containing one cycle, including all its feeding tails. Keep those concepts distinct.

### Book shelf

CPH and GCP introduce successor graphs and SCCs using two DFS passes. Erickson develops the finish-order proof and Tarjan's active-stack invariant. CLRS provides the strongly connected component theorem and condensation ordering. CP4-1 discusses both SCC algorithms and CP4-2 develops cycle-finding techniques including Brent. Kleinberg and Tardos explain the two-search strong-connectivity criterion, Skiena covers directed DFS and component extraction, and the mapped EPI excerpt introduces linked-list cycle approaches. The public ACL SCC interface is covered in the final lesson.

### Before practice

For the SCC tasks, print the requested canonical representative or group size rather than relying on a particular traversal's numeric labels. Verify mutual reachability independently on small graphs. For maximum reward, remember that a path on the condensation chooses a single next group. For the directed distance task, check impossible tail-to-tail and cycle-to-tail cases. Test self-loops, disjoint components and long chains before the largest inputs. The implicit register task uses a function rather than a stored graph; the modulus ensures a finite orbit.

### Practice assignment

#### Task 01: SCC representative

Read n m followed by m directed arcs. For each vertex print the smallest vertex in its SCC.

**Constraints.** 1 ≤ n ≤ 200000, 0 ≤ m ≤ 200000. Zero-based IDs.

**Output.** n representative IDs in vertex order.

**Sample input**

```input
5 6
0 1
1 0
1 2
2 3
3 2
3 4

```

**Sample output**

```output
0 0 2 2 4
```

The smallest representative gives a unique output for a partition.

<details class="spoiler">
<summary>A hint for task 01</summary>

Use the first SCC implementation and scan each group for its minimum ID.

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
0 1
1 2
2 3

```

```output
0 1 2 3
```

```input
4 4
0 1
1 2
2 3
3 0

```

```output
0 0 0 0
```

```input
3 3
0 0
2 1
2 1

```

```output
0 1 2
```

</details>

<details class="spoiler">
<summary>Task 02: Group sizes</summary>

Read n m and directed arcs. Print the size of the SCC of every vertex using Tarjan's method.

**Constraints.** Same limits as Task 01.

**Output.** n component sizes in original vertex order.

**Sample input**

```input
5 6
0 1
1 0
1 2
2 3
3 2
3 4

```

**Sample output**

```output
2 2 2 2 1
```

A loop-free isolated vertex still has component size one.

<details class="spoiler">
<summary>A hint for task 02</summary>

Keep low-link values and active marks separately.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
1
```

```input
4 3
0 1
1 2
2 3

```

```output
1 1 1 1
```

```input
4 4
0 1
1 2
2 3
3 0

```

```output
4 4 4 4
```

```input
3 3
0 0
2 1
2 1

```

```output
1 1 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Collect the maximum reward</summary>

Read n m, n nonnegative rewards, then m directed arcs. You may choose a start and follow any walk, collecting each vertex reward once. Return the maximum total.

**Constraints.** 1 ≤ n ≤ 200000, 0 ≤ m ≤ 200000, rewards ≤ 10^9.

**Output.** One maximum reward.

**Sample input**

```input
5 6
2 3 4 1 6
0 1
1 0
1 2
2 3
3 2
3 4

```

**Sample output**

```output
16
```

The SCC condensation groups rewards that can all be collected before leaving.

<details class="spoiler">
<summary>A hint for task 03</summary>

Sum weights in SCCs and use reverse topological DP.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0
0

```

```output
0
```

```input
4 3
1 2 3 4
0 1
1 2
2 3

```

```output
10
```

```input
4 4
0 4 1 2
0 1
1 2
2 3
3 0

```

```output
7
```

```input
3 3
7 8 9
0 0
2 1
2 1

```

```output
17
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Is the whole graph strongly connected?</summary>

Read n m and directed arcs. Return YES if every vertex can reach every other vertex.

**Constraints.** Same limits as Task 01.

**Output.** YES or NO.

**Sample input**

```input
5 6
0 1
1 0
1 2
2 3
3 2
3 4

```

**Sample output**

```output
NO
```

One original traversal is insufficient for a one-way chain.

<details class="spoiler">
<summary>A hint for task 04</summary>

Use two traversals with the same root.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
YES
```

```input
4 3
0 1
1 2
2 3

```

```output
NO
```

```input
4 4
0 1
1 2
2 3
3 0

```

```output
YES
```

```input
3 3
0 0
2 1
2 1

```

```output
NO
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Distinct states before repetition</summary>

Read n and the n successors. For each start count distinct states before the first repeat.

**Constraints.** 1 ≤ n ≤ 200000. Successors in 0..n-1.

**Output.** n counts in vertex order.

**Sample input**

```input
7
1 2 3 1 2 4 6

```

**Sample output**

```output
4 3 3 3 4 5 1
```

A tail of length d followed by a cycle of length L visits d+L distinct states.

<details class="spoiler">
<summary>A hint for task 05</summary>

Peel zero-indegree vertices and restore them backwards.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
0

```

```output
1
```

```input
4
1 2 3 3

```

```output
4 3 2 1
```

```input
4
1 2 3 0

```

```output
4 4 4 4
```

```input
3
0 1 2

```

```output
1 1 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 06: First arrival queries</summary>

Read n q, n successors, then q ordered pairs u v. Report the least jumps from u to v or -1.

**Constraints.** 1 ≤ n,q ≤ 200000; valid zero-based IDs.

**Output.** One answer per query, each on its own line.

**Sample input**

```input
7 6
1 2 3 1 2 4 6
5 4
5 3
5 1
0 4
2 2
0 6

```

**Sample output**

```output
1
3
4
-1
0
-1
```

A tail target can only occur at one candidate depth.

<details class="spoiler">
<summary>A hint for task 06</summary>

Combine tail metadata, binary lifting and modular cycle positions.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 1
0
0 0

```

```output
0
```

```input
4 4
1 2 3 3
0 3
3 0
1 0
3 3

```

```output
3
-1
-1
0
```

```input
4 3
1 2 3 0
3 0
0 3
2 2

```

```output
1
3
0
```

```input
3 2
0 1 2
0 2
2 2

```

```output
-1
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 07: Implicit register cycle</summary>

Read M a b x. Repeatedly update x to (a*x+b) mod M. Output the tail and period.

**Constraints.** 1 ≤ M ≤ 200000, 0 ≤ a,b,x < M.

**Output.** μ and λ separated by a space.

**Sample input**

```input
12 2 1 0

```

**Sample output**

```output
2 2
```

The first repeated register value establishes the tail and period.

<details class="spoiler">
<summary>A hint for task 07</summary>

Use Floyd or Brent without storing all states.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0 0 0

```

```output
0 1
```

```input
7 0 3 1

```

```output
1 1
```

```input
10 1 1 0

```

```output
0 10
```

```input
15 1 0 8

```

```output
0 1
```

</details>

</details>

### Where to return if you get stuck

Return to lesson 1 for the two DFS passes.

Return to lesson 2 for active stack membership.

Return to lesson 3 for the reduction proof.

Return to lesson 4 for the reversed search argument.

Return to lesson 5 for cycle and tail metadata.

Return to lesson 6 for the distance cases.

Return to lesson 7 for alignment after a collision.
