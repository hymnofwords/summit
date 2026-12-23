## The 60-second version

**A global minimum cut splits a weighted undirected graph into two parts as cheaply as possible, with no source or sink given.**

- **Stoer–Wagner** is exact: order vertices by how strongly they are pulled into the chosen set, record the cut around the last one, merge the last two, repeat.
- **Karger** is randomized: glue the ends of random edges until two groups remain, and repeat many times.
- Everything is in one lesson: [[RARE-15.01]].

## Use this when

**The network must fall into two parts** and it does not matter which vertex goes where.

**You need edge connectivity** above what bridge finding can tell you.

**You want to count or sample the cheapest splits.**

**Not this article:**
- Two named vertices to separate: use a maximum flow.
- Single critical edges or vertices: [[GR-14.05]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Is the graph directed?** Then neither method applies.
2. **Are two vertices named?** Use a flow.
3. **Is the threshold one or two?** Connectivity or bridges may be enough.
4. **Are there a few hundred vertices?** Stoer–Wagner with a matrix.
5. **Is the question how many minimum cuts, or a random one?** Contraction.
6. **Must groups be split repeatedly?** Recurse on the two sides.

## Cheat card

| You see | Think |
|---|---|
| split the network in two, cheapest | Stoer–Wagner |
| fewest links to remove to disconnect | unit weights |
| between s and t | maximum flow |
| all pairs of minimum cuts | Gomory–Hu tree |
| count minimum cuts | contraction |
| weights can be negative | a different, hard problem |

**Facts to remember.** The matrix version is cubic. One contraction run keeps a chosen minimum cut with probability at least 2/(n(n−1)). A graph has at most n(n−1)/2 minimum cuts.

### Book shelf

The plan lists Kleinberg and Tardos, pages 740–744, and the Algorithm Design Manual, page 286. They treat randomized contraction. The text here is written independently; check the page numbers against your copy.

### Choosing a reliable check

For at most ten vertices, loop over every split with vertex 0 fixed on one side and add up the crossing edges. That program is short enough to trust. Generate graphs with zero weights, repeated edges, self-loops and several components, and compare the two answers on a thousand of them. For the randomized method use a fixed seed while testing so that a failure can be reproduced.

### Before practice

Make sure you can carry out one phase by hand on a graph of four or five vertices: write the pull of every outside vertex, choose the largest, and update. Then contract the last two and write the new weights. If those two steps are comfortable, the code is short.

### Recognising the problem in a statement

Statements seldom use the words global minimum cut. Look for a network that must be **broken into two groups at least cost**, with nothing said about which members go where. Examples are partitioning servers so that the least traffic is severed, finding the weakest point of a road system, or asking how many cables must fail before some computer is cut off. The last one is edge connectivity, and each cable then has weight 1.

A second sign is a condition on every pair at once, such as "after removing any two links the network is still connected". That is a statement about the global minimum being at least three, not about any particular pair.

A third sign is grouping by strength: keep cutting weak links until every remaining group is robust. That is the recursive use shown in the third example, and it needs a fresh cut for every group, on the edges inside that group only.

### Reporting the split, not only its weight

Many tasks ask which vertices are on one side. Stoer–Wagner supports this if every merged vertex remembers the original vertices it stands for. When a phase improves the best value, copy the list belonging to the last vertex. Printing the complement instead is equally correct, so a checker for such a task must compute the weight of whatever split is printed and compare it with the optimum, and must not compare vertex lists.

The same applies to your own testing. Recompute the crossing weight of the returned side and confirm that it equals the returned number and that the side is neither empty nor everything. This test costs a few lines and catches merging mistakes that the weight alone can hide.

### When the graph is large

With tens of thousands of vertices the cubic method is out of reach. First look for structure. If the graph is a tree, the answer is the lightest edge. If the threshold is small, bridges or a few rounds of spanning forests may settle it. If the graph is planar, shortest cycles in the dual graph correspond to cuts. Contest limits of a few hundred vertices are the usual invitation to use the matrix version unchanged.

### After you finish

Keep the Stoer–Wagner routine in your reference file together with its brute-force companion. It is short, has no tricky data structures and solves a family of problems that otherwise require building a flow network and running it many times. When a new task mentions separating a network, decide first whether any vertex is forced onto a side. That single question separates the global problem from the ordinary one and saves most of the wasted effort.

Note beside the routine that it expects a symmetric matrix, at least two vertices and no negative weights, so that you check these before calling it in a hurry.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-15/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The museum split

Halls are joined by corridors with guard counts. Print the fewest guards that split the museum into two non-empty parts.

`n m`, then m lines `a b w`, halls numbered from 0.

**Sample input**

```input
4 5
0 1 3
1 2 1
2 3 3
0 3 1
1 3 1

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Maximum adjacency order.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
2 0

```

```output
0
```

**Test 2** — An edge case

```input
2 1
0 1 7

```

```output
7
```

**Test 3** — A random case

```input
4 4
0 1 1
1 2 1
2 3 1
3 0 1

```

```output
2
```

**Test 4** — A larger case

```input
6 7
0 1 2
1 2 2
2 0 2
3 4 2
4 5 2
5 3 2
2 3 1

```

```output
1
```

**Test 5** — Another large case

```input
5 6
0 1 5
1 2 5
2 0 5
2 3 2
3 4 9
4 2 2

```

```output
4
```

</details>

<details class="spoiler">
<summary>Task 02 · How many cheapest splits</summary>

#### 02 · How many cheapest splits

For a connected graph, print the number of different cheapest splits.

`n m`, then m lines `a b w`. At most 7 vertices.

**Sample input**

```input
4 4
0 1 1
1 2 1
2 3 1
3 0 1

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 02</summary>

Random contraction, many runs.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
4 5
0 1 3
1 2 1
2 3 3
0 3 1
1 3 1

```

```output
1
```

**Test 2** — An edge case

```input
2 1
0 1 5

```

```output
1
```

**Test 3** — A random case

```input
4 3
0 1 1
1 2 1
2 3 1

```

```output
3
```

**Test 4** — A larger case

```input
5 5
0 1 1
1 2 1
2 3 1
3 4 1
4 0 1

```

```output
10
```

**Test 5** — Another large case

```input
3 3
0 1 2
1 2 2
2 0 2

```

```output
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Strong groups</summary>

#### 03 · Strong groups

Keep splitting any group that can be cut with total weight below k. Print the number of groups at the end.

`n m`, then m lines `a b w`, then `k`.

**Sample input**

```input
6 7
0 1 2
1 2 2
2 0 2
3 4 2
4 5 2
5 3 2
2 3 1
2

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Cut, recurse on both sides.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 0
5

```

```output
1
```

**Test 2** — An edge case

```input
2 1
0 1 3
3

```

```output
1
```

**Test 3** — A random case

```input
2 1
0 1 3
4

```

```output
2
```

**Test 4** — A larger case

```input
4 5
0 1 3
1 2 1
2 3 3
0 3 1
1 3 1
4

```

```output
4
```

**Test 5** — Another large case

```input
4 5
0 1 3
1 2 1
2 3 3
0 3 1
1 3 1
5

```

```output
4
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the phase and the key lemma in [[RARE-15.01]].
- Task 02: the survival bound in the same lesson.
- Task 03: example E3 in the same lesson.
