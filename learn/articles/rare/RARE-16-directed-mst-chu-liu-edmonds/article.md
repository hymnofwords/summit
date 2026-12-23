## The 60-second version

**A cheapest directed spanning tree comes from cheapest incoming edges plus contraction of cycles.**

A minimum arborescence gives every vertex except the root exactly one incoming edge and makes every vertex reachable from the root. Chu-Liu/Edmonds takes the cheapest incoming edge everywhere, subtracts those costs, shrinks any ring to a single vertex and repeats. The plain form runs in `O(nm)`; mergeable heaps and a rollback union-find bring it to `O(m log n)`. Full lesson: [[RARE-16.01]].

## Use this when

**Links are one-way** and every item needs exactly one provider.

**The source is fixed,** or can be modelled by one extra vertex.

**You need the cheapest way** to make everything reachable.

**Not this article:**
- Two-way links: [[GR-05]].
- Only some vertices must be reached: that is a Steiner problem.
- Only reachability matters and there are no costs: [[GR-02]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Name the root.** If none is given, add one.
2. **Check that edges are directed.** If both directions cost the same, use an ordinary spanning tree.
3. **Does each vertex need exactly one parent?** Then it is an arborescence.
4. **Is the graph acyclic?** Take the cheapest incoming edge and stop.
5. **Compare** `n·m` **with the limit** to choose the version.
6. **Need the edges themselves?** Keep the origin of every contracted edge.

## Cheat card

| Item | Rule |
|---|---|
| reduced cost | edge cost minus cheapest cost into its head |
| no incoming edge | no solution |
| no cycle | finished |
| unknown root | super root with price above the sum of all costs |
| optional purchases | super root with real prices |
| plain time | n times m |
| fast time | m log n |

**Do not use Prim.** A directed graph can reward a vertex reached late with a much cheaper way into one reached early.

### A checklist before submitting

**Self-loops and parallel edges** must not break the loop. **Edges into the root** are ignored. **Costs** are summed in 64 bits. **Unreachability** is tested in every round, not only the first. **Labels** of contracted vertices are all assigned before the edge list is rebuilt.

### What the answer means

The total counts one edge per non-root vertex. A vertex may feed any number of others, so the method says nothing about limits on out-degree. If the statement bounds how many children a vertex may have, or lets some vertices be skipped, the problem is different and usually much harder; look for small limits that allow a search over subsets.

### Reading the limits

Up to a few hundred vertices, even with every pair connected, the plain method is comfortably fast and short to type. From around ten thousand vertices with sparse edges, plan on the heap version and have it prepared in advance, since writing it from nothing during a contest is slow.

### Relation to other methods

Kruskal and Prim solve the undirected problem by growing safe edges one at a time. Here no edge is safe on its own until cycles have been resolved, which is why the algorithm works in rounds. The argument is still an exchange argument: subtract the minimum, observe that a cycle of free edges can be used all but once, and recurse on a smaller graph.

### A worked modelling example

A company stores many versions of a document. Each version can be saved in full, at the cost of its size, or saved as the list of changes from another version, at the cost of that list. Reading a version means following changes back to some full copy, so the dependencies must never form a loop. The task is to use the least disk space.

Make a vertex for every version and one extra vertex for "nothing". An edge from the extra vertex to a version carries its full size. An edge from one version to another carries the size of the changes, which is usually different in the two directions, since deleting text is cheaper to record than adding it. Every version needs exactly one way of being stored and no loop is allowed, so the cheapest plan is the minimum arborescence rooted at the extra vertex.

The same shape appears whenever objects may be built from scratch or derived from one another: compiling modules from cached results, transferring settings between devices, or choosing which tables of a database to materialise. If the derivation costs happen to be symmetric, the problem collapses to an ordinary spanning tree with one extra vertex, which is worth checking before typing the longer algorithm.

### What to test on your own input

Take three vertices where two prefer each other, the smallest case that needs a contraction. Then take a case where the contracted ring joins a second ring, so that the expansion has to unwind two levels. Finally remove all edges into one vertex and make sure the program reports failure rather than a large number. These three cases find most errors before any random testing starts.

### How to study this topic

Read the irrigation story and trace both examples by hand before looking at code. The first shows one contraction; the second shows rings inside rings and a round that pays nothing. Then write the plain version from memory and compare it with the brute force on random graphs. Only after that add edge recovery, and treat the heap version as a separate exercise: type it once carefully, test it against your plain version on thousands of random graphs, and keep it in your notes. When a problem arrives, the work is usually in choosing what the vertices are and what the extra root means, not in the algorithm itself.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-16/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The cheapest broadcast

A file starts at office r and can be forwarded along one-way links. Print the cheapest total that reaches every office, or -1.

`n m r`, then m lines `from to price`, offices numbered from 0.

**Sample input**

```input
3 4 0
0 1 10
0 2 10
1 2 1
2 1 1

```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 01</summary>

Cheapest incoming edges, then contract rings.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 0 0

```

```output
0
```

**Test 2** — An edge case

```input
2 0 0

```

```output
-1
```

**Test 3** — A random case

```input
4 5 0
0 1 5
1 2 1
2 3 1
3 1 1
0 3 2

```

```output
4
```

**Test 4** — A larger case

```input
5 8 0
0 1 9
1 2 1
2 1 1
2 3 1
3 4 1
4 3 1
3 2 7
0 4 9

```

```output
12
```

**Test 5** — Another large case

```input
3 3 2
2 0 3
0 1 1
1 0 1

```

```output
4
```

</details>

<details class="spoiler">
<summary>Task 02 · Buy it or copy it</summary>

#### 02 · Buy it or copy it

Machine v may download a dataset for c_v or copy it along a one-way cable. Print the cheapest total.

`n m`, then n download prices, then m lines `from to price` with machines numbered from 1.

**Sample input**

```input
2 2
10 10
1 2 1
2 1 1

```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 02</summary>

Add an outside vertex.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 0
7

```

```output
7
```

**Test 2** — An edge case

```input
3 0
4 5 6

```

```output
15
```

**Test 3** — A random case

```input
3 2
10 1 10
2 1 2
2 3 3

```

```output
6
```

**Test 4** — A larger case

```input
4 4
20 20 20 20
1 2 1
2 1 1
3 4 2
4 3 2

```

```output
43
```

**Test 5** — Another large case

```input
3 3
5 9 9
1 2 1
2 3 1
3 1 1

```

```output
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Choose the source</summary>

#### 03 · Choose the source

Pick any one vertex as the source and reach all others. Print the cheapest total, or -1.

`n m`, then m lines `from to price`, numbered from 0.

**Sample input**

```input
3 3
0 1 4
1 2 5
2 0 6

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 03</summary>

A super root with a very large price.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 0

```

```output
0
```

**Test 2** — An edge case

```input
2 0

```

```output
-1
```

**Test 3** — A random case

```input
3 2
0 1 1
2 1 1

```

```output
-1
```

**Test 4** — A larger case

```input
4 5
1 0 3
1 2 3
2 3 1
3 2 1
0 3 9

```

```output
7
```

**Test 5** — Another large case

```input
3 4
0 1 10
0 2 10
1 2 1
2 1 1

```

```output
11
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the precise version in [[RARE-16.01]].
- Task 02: example problem E2 in [[RARE-16.01]].
- Task 03: the unknown-root construction in [[RARE-16.01]].
