## The 60-second version

A graph route problem changes dramatically depending on what must occur once. Euler trails use every edge exactly once, and their existence is governed by degrees and connectivity. Hamiltonian paths visit every vertex exactly once, and general graphs require more expensive search. With an Euler trail, repeated vertices are entirely natural. With a Hamiltonian path, returning to a previously visited vertex invalidates the witness.

For a connected undirected edge-bearing graph, either all degrees are even or precisely two odd vertices are needed. The first case yields a circuit and the second an open trail. Directed trails replace odd degree with the differences between out-degree and in-degree. Hierholzer's algorithm constructs the route in linear time with a stack and a unique ID for each edge. De Bruijn sequences come from Euler circuits in a graph of overlapping words.

Knight tours put Hamiltonian search on a sparse graph where a good candidate ordering often makes the problem practical. The postman problem permits repeated edges and asks which repetitions cost least. Its undirected solution pairs odd vertices by shortest path distance.

## Use this when

- Every road or link must be used exactly once: seek an Euler trail. Check whether the problem requires the route to close.
- Every square or vertex must be visited exactly once: look for Hamiltonian structure or a subset DP with manageable n.
- Every length-n word must appear once: construct the overlapping-word graph rather than storing all permutations.
- Every road must be inspected with a return journey: add the minimum cost necessary to repair degree parity.

Check whether the input is directed, whether repeated edges represent distinct items, and whether isolated vertices matter. A graph that passes all local degree tests can still fail if its edge-bearing components are disconnected. A closed trail starting in one component cannot include an edge in another.

## When you're stuck on a problem like this

Begin with a tiny example that has multiple parallel edges or a self-loop. A boolean adjacency matrix cannot represent the distinct obligations of those parallel edges. In an undirected adjacency list both incidences of a given edge must share the same edge ID. That is what lets the used-edge array prevent traversing the original edge twice.

For a directed graph calculate in-degree and out-degree independently. If a trail starts at a vertex different from its end, the start has one extra departure and the end has one extra arrival. Every other vertex has balance zero. Test weak connectivity of vertices incident to an edge.

For construction, maintain a stack of unfinished visits. When a vertex runs out of outgoing unused edges, record it and pop it. The recorded sequence is reversed at completion. Simulate this on two cycles sharing a vertex before coding. The failure of a naive forward route is typically that it closes the wrong cycle too soon. Hierholzer's backtracking order preserves all cycles.

A Hamiltonian DP starts with every possible single vertex and extends endpoints along legal edges to a new vertex. A knight's tour uses backtracking with low onward degree first instead; validate the printed witness independently. The postman DP fixes the lowest remaining odd vertex and tries all possible partners. Each pair clears exactly two bits.

## Cheat card

| Route goal | State | Main operation |
|---|---|---|
| Euler existence | Degree and support | Connectivity and parity or balance |
| Euler construction | Stack and edge IDs | Consume unused edge, pop on exhaustion |
| De Bruijn | Length n-1 words | Append a digit and keep suffix |
| Hamiltonian | Visited mask and endpoints | Extend to unvisited vertex |
| Knight tour | Partial path and used marks | Rank candidates by unvisited degree |
| Chinese postman | Odd-vertex mask | Pair two bits by shortest distance |

An Euler trail through m edges has m+1 vertex occurrences. A Hamiltonian path through n vertices contains n vertex occurrences. A linear De Bruijn string has k^n+n-1 symbols and exactly k^n windows. All three counts are useful when checking outputs, but they express different requirements.

### Book shelf

CPH and GCP introduce Eulerian and Hamiltonian paths, De Bruijn graphs and Warnsdorf ordering. CP4-1 describes Eulerian trails and Hierholzer. CP4-2 connects De Bruijn generation and the route-inspection pairing problem to contest implementations. MCS and ZTZ explain Euler tour structure and parity. ADM highlights applications of route inspection, and ARN gives a lexical combinatorial construction for De Bruijn sequences. The mapped page ranges remain in the master plan and the topic's source record.

### Before practice

For the first two tasks write your edge-based conditions and traversal separately. For a reported trail verify edge IDs rather than just endpoint pairs. The sequence and knight tasks accept multiple valid witnesses, so focus on the property each output needs to satisfy. For Hamiltonian decision, distinguish the set of vertices already visited from the current endpoint. For pairing, test the empty list of odd vertices and the case of two disconnected road components. A tree has a known answer twice its total weight, providing an independent check of postman calculations.

### Practice assignment

#### Task 01: Can every edge be used once?

Read n m d and m pairs of vertices. d is 1 for directed and 0 for undirected. Decide whether an Euler trail exists, starting anywhere.

**Constraints.** 1 ≤ n ≤ 200000, 0 ≤ m ≤ 200000. Zero-based IDs. Loops and parallel edges allowed.

**Output.** YES or NO.

**Sample input**

```input
3 2 0
0 1
1 2

```

**Sample output**

```output
YES
```

The sample is connected with two odd endpoints.

<details class="spoiler">
<summary>A hint for task 01</summary>

Check degrees or directed imbalances and weak connectivity.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
4 3 0
0 1
0 2
0 3

```

```output
NO
```

```input
3 3 1
0 1
1 2
2 0

```

```output
YES
```

```input
2 3 1
0 0
0 1
0 1

```

```output
NO
```

```input
4 0 0

```

```output
YES
```

</details>

<details class="spoiler">
<summary>Task 02: Print the whole Euler trail</summary>

Read the same graph format as Task 01. Construct an Euler trail.

**Constraints.** Same limits as Task 01.

**Output.** Print NO if impossible. Otherwise print YES, then m+1 vertex IDs, then m edge IDs in traversal order. Edge IDs are zero-based input positions.

**Sample input**

```input
3 2 0
0 1
1 2

```

**Sample output**

```output
YES
0 1 2
0 1
```

Every consecutive pair must match its associated edge ID, respecting orientation when directed.

<details class="spoiler">
<summary>A hint for task 02</summary>

Use an edge-ID stack and reverse the result on completion.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
4 3 0
0 1
0 2
0 3

```

```output
NO
```

```input
3 3 1
0 1
1 2
2 0

```

```output
YES
0 1 2 0
0 1 2
```

```input
2 3 1
0 0
0 1
0 1

```

```output
NO
```

```input
4 0 0

```

```output
YES
0

```

</details>

</details>

<details class="spoiler">
<summary>Task 03: All k-ary words</summary>

Read k and n. Print a linear De Bruijn sequence containing every length-n digit word once as a consecutive window.

**Constraints.** 1 ≤ k ≤ 10, 1 ≤ n ≤ 20, k^n ≤ 262144.

**Output.** A single string of k^n+n-1 digits from 0 through k-1.

**Sample input**

```input
2 2

```

**Sample output**

```output
00110
```

The output is one of many valid sequences; the checker verifies all windows.

<details class="spoiler">
<summary>A hint for task 03</summary>

Vertices are length n-1 strings; directed edges are length n strings.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
2 3

```

```output
0001011100
```

```input
1 8

```

```output
00000000
```

```input
3 1

```

```output
012
```

```input
3 3

```

```output
00010020110120210221112122200
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Can every vertex be visited once?</summary>

Read n m d and m edges. Decide if a Hamiltonian path exists from any starting vertex.

**Constraints.** 1 ≤ n ≤ 20, 0 ≤ m ≤ 400. d is 0 or 1. Zero-based vertices.

**Output.** YES or NO.

**Sample input**

```input
3 2 0
0 1
1 2

```

**Sample output**

```output
YES
```

Each vertex occurs once, irrespective of unused edges.

<details class="spoiler">
<summary>A hint for task 04</summary>

Store possible endpoint bits for each visited subset.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
4 3 0
0 1
0 2
0 3

```

```output
NO
```

```input
3 3 1
0 1
1 2
2 0

```

```output
YES
```

```input
2 3 1
0 0
0 1
0 1

```

```output
YES
```

```input
4 0 0

```

```output
NO
```

</details>

</details>

<details class="spoiler">
<summary>Task 05: Knight from any square</summary>

Read a start ID on an 8 by 8 board numbered by row. Print an open knight tour.

**Constraints.** 0 ≤ start ≤ 63.

**Output.** 64 distinct IDs starting at start, successive IDs joined by legal knight moves.

**Sample input**

```input
0

```

**Sample output**

```output
0 17 32 49 59 53 63 46 61 55 38 23 6 12 2 8 25 40 57 51 34 24 9 3 18 1 16 10 4 19 13 7 22 39 54 60 50 56 41 58 48 33 43 28 45 62 47 30 15 5 11 26 36 42 52 35 29 44 27 21 31 37 20 14
```

The checker accepts any valid tour.

<details class="spoiler">
<summary>A hint for task 05</summary>

Rank legal unvisited destinations by onward degree, and undo failed attempts.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1

```

```output
1 16 33 48 58 52 62 47 53 63 46 61 55 38 23 6 12 2 8 18 24 9 3 13 7 22 39 54 60 50 56 41 51 57 40 25 35 45 30 15 5 20 37 31 14 29 44 59 49 43 28 34 19 4 10 0 17 32 42 27 21 36 26 11
```

```input
27

```

```output
27 33 48 58 52 62 47 53 63 46 61 55 38 23 6 12 2 8 25 40 57 42 59 49 32 17 0 10 16 1 18 24 9 3 13 7 22 39 54 60 50 56 41 51 45 35 29 44 34 28 43 37 31 14 4 19 36 30 20 26 11 21 15 5
```

```input
36

```

```output
36 53 63 46 61 55 38 23 6 21 31 14 4 10 0 17 32 49 59 44 54 60 50 56 41 58 48 42 57 51 34 40 25 8 2 19 29 39 45 62 52 35 20 5 15 30 47 37 27 12 22 7 13 3 9 24 18 33 43 28 11 26 16 1
```

```input
63

```

```output
63 53 59 49 32 17 0 10 16 1 11 5 15 30 47 62 52 58 48 42 57 40 25 8 2 12 6 23 38 55 61 46 31 21 4 14 29 39 54 60 45 51 36 19 34 44 27 37 22 7 13 28 43 33 50 56 41 35 20 26 9 24 18 3
```

</details>

</details>

<details class="spoiler">
<summary>Task 06: Minimum street inspection cost</summary>

Read n m and m triples u v w. Compute the minimum cost of a closed walk visiting every undirected edge at least once.

**Constraints.** 1 ≤ n ≤ 200, 0 ≤ m ≤ 2000, 0 ≤ w ≤ 10^9. At most 20 odd vertices. Zero-based IDs.

**Output.** Minimum cost, or -1 if no inspection walk exists.

**Sample input**

```input
4 4
0 1 2
1 2 3
2 0 4
2 3 5

```

**Sample output**

```output
19
```

The base sum includes each road, and extra traversals repair odd junctions.

<details class="spoiler">
<summary>A hint for task 06</summary>

Compute shortest distances and pair the odd vertices.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
4 6
0 1 2
0 2 3
0 3 5
1 2 1
1 3 3
2 3 2

```

```output
20
```

```input
3 0

```

```output
0
```

```input
4 2
0 1 2
2 3 2

```

```output
-1
```

```input
2 3
0 0 3
0 1 0
0 1 2

```

```output
5
```

</details>

</details>

### Where to return if you get stuck

Use lesson 1 for the degree and connectivity conditions.

Use lesson 2 for stack invariants and unique edge IDs.

Use lesson 3 for suffix transitions and the initial prefix.

Use lesson 4 for initial states and transitions.

Use lesson 5 for candidate order and restoration.

Use lesson 6 for the lower bound and pairing recurrence.
