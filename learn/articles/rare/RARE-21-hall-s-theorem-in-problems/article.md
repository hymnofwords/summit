## The 60-second version

Hall's matching theorem decides whether a finite bipartite graph has a matching covering every left vertex. For a left subset S, let N(S) be the set of its distinct right neighbours. The required condition is |N(S)| ≥ |S| for every S. A subset with too few neighbours is a certificate that a full assignment is impossible.

The necessity follows directly because a matching sends the members of S to distinct right neighbours. Sufficiency has a proof by strong induction with two cases: if every nonempty proper subset has extra neighbours, match one arbitrary valid pair and recurse. If some proper subset is tight, match it to its equally sized neighbourhood, then match the remainder. The remaining graph satisfies the same condition.

On an explicit graph, do not enumerate every subset except as a small testing oracle. Find a maximum matching and then start an alternating traversal from all unmatched left vertices. The reached left vertices form S and the reached right vertices form N(S). When the matching is maximum, all reached right vertices are matched, and the difference |S|-|N(S)| equals the total number of unmatched left vertices.

## Use this when

- Assign distinct resources to requests with compatibility constraints.
- Choose one distinct representative from each of several finite sets.
- Prove that a bipartite assignment exists by counting neighbours for arbitrary subsets.
- Produce an impossibility certificate when a left-covering matching cannot exist.
- Determine how many requests must remain uncovered, rather than requiring all of them.

The graph edges specify feasible pairings. Preferences and costs are separate objectives. A graph may satisfy Hall's condition and have many feasible matchings, including some that would be unstable under an additional preference model.

## When you're stuck on a problem like this

Identify precisely which objects must all be assigned and place them on the left. Decide what counts as a distinct resource on the right. If two original labels represent the same physical resource, compress them to the same ID. Edges record compatibility. Multiple compatible entries pointing to one resource do not create extra capacity.

Before attempting a proof, look for a deficient subset. A singleton with no neighbour is the smallest possible obstruction. A larger group can share too few options even when every member has positive degree. The entire left side can have enough neighbours while a proper subset does not.

When the graph has a useful degree constraint, try counting edges rather than solving an explicit matching. If every left vertex has degree at least d and every right vertex has degree at most d, with d positive, at least d|S| edges leave any left subset and at most d|N(S)| of them enter its neighbourhood. This establishes Hall's inequality immediately. A positive regular bipartite graph is a special case and therefore contains a perfect matching.

For an arbitrary graph, use maximum matching. A greedy choice of currently empty neighbours may get stuck even when a full assignment exists, because an earlier match may need to be rerouted. An augmenting path performs exactly such a rerouting. After no more augmenting paths exist, the alternating reachability sets expose the obstruction if there are unmatched left vertices.

## Cheat card

| Concept | Meaning |
|---|---|
| N(S) | Set of distinct right neighbours of left subset S |
| Covering matching | Every left vertex has a distinct compatible partner |
| Hall condition | Every left subset has at least its own size in neighbours |
| Bottleneck | S with fewer neighbours than members |
| Deficiency | Left subset size minus neighbour count |
| Minimum uncovered | Number of left vertices minus maximum matching size |

### Book shelf

The mapped Mathematics for Computer Science pages introduce bipartite graphs and matching, the neighbour condition, the strong-induction proof of Hall's theorem, and the degree-constrained graph criterion. The lesson also gives the augmenting-path interpretation to connect the existence theorem with practical contest algorithms and verifiable negative witnesses.

### Checking an answer

A positive assignment can be checked by scanning the matched edges, verifying that all required left vertices are present, all selected right IDs are valid, and no selected right ID is repeated. This establishes a concrete covering matching independently of the construction used.

A negative certificate is equally convenient. Given the claimed set S, first check that all IDs are valid and distinct. Count the distinct right neighbours by marking a Boolean array. If their count is strictly smaller than the number of selected left vertices, Hall's necessary condition has failed. If the statement asks for the maximum deficiency, compare the difference to the minimum uncovered count computed by a trusted matching reference.

For small random graphs, independently enumerate all left subsets and compute their neighbourhoods. The largest deficiency should equal the number of unmatched left vertices in the maximum matching. This provides a test of both the augmentation algorithm and the obstruction extraction. Testing positive and negative instances with duplicate edges ensures that the code counts neighbours as vertices rather than adjacency entries.

A feasible matching need not use all right-side resources when there are more resources than requests. Be especially careful in the empty-left case: the empty matching satisfies the covering requirement. If the left side is nonempty and the right side is empty, the entire left set is an immediate bottleneck. These two cases are useful tests of the algorithm's initial state. When a matching is maximum and covers all left vertices, the alternating-search queue starts empty, correctly giving deficiency zero.

### Before practice

Try an isolated left vertex, a right side smaller than the left, and a graph with sufficient global resources but a deficient proper subset. Also try a graph where choosing a compatible edge greedily blocks another left vertex until an augmenting path reroutes the first choice. These cases test different parts of the argument. In the witness task, any maximum-deficiency subset is acceptable, so the checker validates its neighbourhood rather than requiring a fixed ordering of vertices.

### Practice assignment

#### Task 01: Minimum unassigned

Read nL nR m and m compatible left-right pairs. Print the minimum number of uncovered left vertices.

**Constraints.** 0 ≤ nL,nR ≤ 500, 0 ≤ m ≤ 20000. IDs zero-based within each side. Duplicate edges allowed.

**Output.** One nonnegative integer.

**Sample input**

```input
4 4 8
0 0
0 1
1 0
1 1
2 0
2 1
3 2
3 3

```

**Sample output**

```output
1
```

Three left vertices share two possible right vertices, creating deficiency one.

<details class="spoiler">
<summary>A hint for task 01</summary>

Find a maximum matching, then subtract its size from nL.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
3 3 4
0 0
0 1
1 0
2 2

```

```output
0
```

```input
0 0 0

```

```output
0
```

```input
1 0 0

```

```output
1
```

```input
3 2 4
0 0
0 0
1 0
2 1

```

```output
1
```

</details>

<details class="spoiler">
<summary>Task 02: Find a Hall bottleneck</summary>

Read the same bipartite graph. If every left vertex can be covered, print YES. Otherwise output a subset S proving maximum Hall deficiency.

**Constraints.** Same graph limits as Task 01.

**Output.** YES if a cover exists. Otherwise print NO, then the size of S followed by its distinct left IDs. The deficiency of S must equal the minimum uncovered count.

**Sample input**

```input
4 4 8
0 0
0 1
1 0
1 1
2 0
2 1
3 2
3 3

```

**Sample output**

```output
NO
3 0 1 2
```

The checker verifies the actual distinct neighbour set of the selected left vertices.

<details class="spoiler">
<summary>A hint for task 02</summary>

Start alternating traversal at all unmatched left vertices of a maximum matching.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
3 3 4
0 0
0 1
1 0
2 2

```

```output
YES
```

```input
0 0 0

```

```output
YES
```

```input
1 0 0

```

```output
NO
1 0
```

```input
3 2 4
0 0
0 0
1 0
2 1

```

```output
NO
2 0 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Verify a deficient set</summary>

Read the graph, then k and k claimed left IDs. Decide whether they are distinct valid vertices whose neighbour set is strictly smaller.

**Constraints.** Same graph limits as Task 01. 0 ≤ k ≤ 500. Candidate IDs may be -1, nL or duplicated.

**Output.** YES if the supplied subset is a Hall bottleneck, otherwise NO.

**Sample input**

```input
4 4 8
0 0
0 1
1 0
1 1
2 0
2 1
3 2
3 3
3 0 1 2

```

**Sample output**

```output
YES
```

Repeated adjacency entries do not introduce new distinct neighbours.

<details class="spoiler">
<summary>A hint for task 03</summary>

Mark the selected left IDs and their distinct right neighbours.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
3 3 4
0 0
0 1
1 0
2 2
2 0 1

```

```output
NO
```

```input
0 0 0
0 

```

```output
NO
```

```input
1 0 0
1 0

```

```output
YES
```

```input
3 2 4
0 0
0 0
1 0
2 1
2 0 1

```

```output
YES
```

</details>

</details>

### Where to return if you get stuck

Return to the matching and deficiency formula in the lesson.

Return to the alternating-search proof of the bottleneck.

Return to the definition of N(S) and the independent certificate checker.
