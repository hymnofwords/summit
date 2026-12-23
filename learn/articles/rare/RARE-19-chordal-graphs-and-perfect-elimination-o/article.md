## The 60-second version

**In a chordal graph, peeling one simplicial vertex at a time solves problems that are hard in general.**

A graph is chordal when every cycle of four or more vertices has a chord. Visit vertices always taking the one with the most visited neighbours. The graph is chordal exactly when each vertex's earlier neighbours are pairwise joined, which is checked against the latest of them. Colouring, largest clique, largest independent set, clique cover and maximal cliques then take a few lines each. Full lesson: [[RARE-19.01]].

## Use this when

**The statement promises a shortcut** in every ring of four or more.

**The graph is built** by attaching each new vertex to an existing clique.

**The vertices are intervals** or subtrees of a tree, joined when they overlap.

**Not this article:**
- General colouring with few vertices: use a subset dynamic program.
- Bipartite graphs: a two-colouring by search is enough, see [[GR-02]].
- Plain interval scheduling: sorting by endpoint already does it, see [[GRD-03]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Read the structural promise.** Shortcuts, cliques growing one vertex at a time, or overlaps?
2. **Are the objects intervals?** Sort by right endpoint and sweep.
3. **Is chordality promised?** If not, test it before trusting any formula.
4. **Which quantity is asked?** Colours and cliques read the search forwards; independent sets read it backwards.
5. **Is there a weight?** Use the two-pass weighted method.
6. **Is a chordless cycle demanded?** Search for it separately after the test fails.

## Cheat card

| Item | Rule |
|---|---|
| search order | most visited neighbours first |
| elimination order | search order reversed |
| parent | latest earlier neighbour |
| chordal test | other earlier neighbours joined to parent |
| largest clique and colours | largest earlier count plus one |
| colourings | product of k minus earlier count |
| independent set | greedy along elimination order |
| maximal cliques | at most n |
| time | (n plus m) log n |

**Interval graphs** are chordal, and right-endpoint order is already a perfect elimination order.

### A checklist before submitting

**Repeated edges and self-loops** are removed or ruled out by the statement. **Several components** are handled by keeping every vertex in the waiting set. **The direction** of the order matches the quantity asked. **Counts** use 64-bit products reduced modulo the prime.

### What the test proves

A positive answer comes with its proof: the order itself, which anyone can check edge by edge. The independent set likewise comes with a clique cover of equal size, so a judge or a teammate can confirm optimality without trusting the program. Prefer solutions that can be checked this way when debugging.

### Reading the limits

A promise of chordality usually comes with large limits, around a hundred thousand vertices, which rules out anything quadratic in n. A limit around twenty on a graph with no promise points to subsets instead. A guarantee that each new vertex joins at most a few earlier ones signals a small clique size, and then dynamic programming over the clique tree is the intended tool.

### Relation to other methods

Colouring along a degeneracy order gives an upper bound on any graph, by taking the least connected vertex away repeatedly. On chordal graphs the elimination order does more: the bound it gives is matched by a clique, so it is exact. The same pairing of a solution with a matching lower bound drives Konig's theorem on bipartite graphs.

### A worked modelling example

Meetings are branches of an organisation chart: each meeting needs one connected group of departments, and two meetings clash when they share a department. The groups are subtrees of a tree, so the clash graph is chordal and the fewest rooms equals the largest number of meetings that all need one common department. That number can be counted directly on the tree, without building the clash graph at all, which matters when there are many meetings.

### How to study this topic

Draw a few small graphs, mark every simplicial vertex, and peel by hand until either the graph is empty or no corner is left. Then run the search on the same drawings and check that the two methods agree.

### Common wrong turns

A frequent first attempt colours vertices in order of decreasing degree. That rule has no guarantee, even on chordal graphs, because degree says nothing about how the neighbours are connected. A second attempt looks for simplicial vertices by testing every vertex against every pair of its neighbours and deleting them one at a time. It is correct but cubic or worse, and it is best kept as a brute force for testing. A third attempt checks only triangles, on the belief that a graph full of triangles must be chordal. A ring of triangles joined edge to edge around a hole shows otherwise.

### Three questions to ask a statement

Is the promise about every ring, or only about short ones? Are two objects in conflict because they overlap inside something shaped like a line or a tree? Does the construction process add one vertex at a time next to a group that already knows each other? A yes to any of the three points to this method. A statement that only says the graph is sparse does not, since sparse graphs can contain long rings with no shortcut.

### Memory of the method

One sentence is enough to rebuild the whole program: visit the most connected vertex next, and demand that what each vertex saw on arrival is a clique. The colouring reads what was seen, the independent set walks back out, and the clique list keeps the arrivals that nobody else extended.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-19/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Does every ring have a shortcut

Print YES if the graph is chordal, otherwise NO.

`n m`, then m lines `a b`, vertices numbered from 1. No pair repeats.

**Sample input**

```input
4 5
1 2
2 3
3 4
4 1
1 3

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 01</summary>

Search by most visited neighbours, then compare with the parent.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
4 4
1 2
2 3
3 4
4 1

```

```output
NO
```

**Test 2** — An edge case

```input
1 0

```

```output
YES
```

**Test 3** — A random case

```input
5 5
1 2
2 3
3 4
4 5
5 1

```

```output
NO
```

**Test 4** — A larger case

```input
6 8
1 2
1 3
2 3
2 4
3 4
3 5
4 5
5 6

```

```output
YES
```

**Test 5** — Another large case

```input
7 8
1 2
2 3
1 3
4 5
5 6
6 7
7 4
3 4

```

```output
NO
```

</details>

<details class="spoiler">
<summary>Task 02 · Slots and timetables</summary>

#### 02 · Slots and timetables

The graph is chordal. Print the size of its largest clique and the number of proper colourings with k colours modulo 1000000007.

`k`, then `n m`, then m edges.

**Sample input**

```input
4
4 5
1 2
2 3
3 4
4 1
1 3

```

**Sample output**

```output
3 48
```

<details class="spoiler">
<summary>Hint for 02</summary>

Multiply k minus the number of earlier neighbours.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
3
1 0

```

```output
1 3
```

**Test 2** — An edge case

```input
1
2 1
1 2

```

```output
2 0
```

**Test 3** — A random case

```input
3
6 8
1 2
1 3
2 3
2 4
3 4
3 5
4 5
5 6

```

```output
3 12
```

**Test 4** — A larger case

```input
2
5 4
1 2
1 3
1 4
1 5

```

```output
2 2
```

**Test 5** — Another large case

```input
5
4 0

```

```output
1 625
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The fullest stage</summary>

#### 03 · The fullest stage

The graph is chordal. Print the size of a largest set of vertices with no edge inside it.

`n m`, then m edges.

**Sample input**

```input
4 5
1 2
2 3
3 4
4 1
1 3

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Walk the search order backwards.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 0

```

```output
1
```

**Test 2** — An edge case

```input
5 4
5 1
5 2
5 3
5 4

```

```output
4
```

**Test 3** — A random case

```input
6 8
1 2
1 3
2 3
2 4
3 4
3 5
4 5
5 6

```

```output
3
```

**Test 4** — A larger case

```input
3 3
1 2
2 3
1 3

```

```output
1
```

**Test 5** — Another large case

```input
6 0

```

```output
6
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the search and the parent test in [[RARE-19.01]].
- Task 02: example problem E1 in the same lesson.
- Task 03: example problem E2 in the same lesson.
