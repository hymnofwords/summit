## The 60-second version

In a directed graph with a start vertex `r`, vertex `d` **dominates** vertex `v` if every path from `r` to `v` passes through `d`. The closest dominator other than `v` itself is the **immediate dominator**, `idom(v)`. Joining every vertex to its immediate dominator gives the **dominator tree**.

One sentence turns most problems into tree problems: **closing** `d` **cuts off exactly the vertices in the subtree of** `d`**.** So "how many are lost" is a subtree size. "Which places must every route to `t` pass" is the path from `t` up to the root. "Which place do all routes to both `a` and `b` share last" is a lowest common ancestor.

Building the tree takes one of two methods. If the graph has no cycles, walk it in topological order and hang each vertex under the LCA of its predecessors. Otherwise use Lengauer–Tarjan: number a depth-first search, find each vertex's semidominator, then check for a higher detour. Both run in O((n + m) log n).

Check three things before you code. Is the graph directed? Is there one start, or do you need to add one? Is the question about vertices, or about edges that you must split first?

## Use this when

- The statement asks what every route from one place must pass, in a graph with one-way edges.
- It asks what becomes unreachable when one vertex or one edge is removed, for **every** choice of it.
- A network has several sources. Add one new source with an edge to each of them.
- The question looks towards a destination. Reverse all edges and start at the destination.
- The removed thing is an edge. Put a new vertex in the middle of every edge and mark those vertices.
- A directed graph problem looks like the bridge or cut vertex problem, but low-link values have no meaning in it.

Leave it alone when the graph is undirected and the question is only about cut vertices or bridges. The low-link method of [[GR-08.02]] is shorter. It is also the wrong tool when edges are added and removed between questions, because the whole tree can change.

## When you're stuck on a problem like this

Write the question for one removed vertex. "If `d` closes, who can the start no longer reach?" If your statement can be phrased that way, you want dominators. One search per `d` is your brute force, and it is also your test oracle.

Then ask where the start is. A problem about factories, warehouses or power plants often has many. One imaginary vertex above them all turns many starts into one. A vertex then dies only when **every** supply is cut, which is usually what the story means.

Next, look at the direction of the question. "Every route **from** the gate **to** a house" dominates from the gate. "Every route from a house **to** the exit" dominates from the exit on reversed edges. Mixing these up produces a tree that looks reasonable and answers a different question.

Finally, check what counts as removable. If the problem removes a road, a dominator tree of junctions cannot name it. Give the road its own vertex. Now the array size is `n + m`, and two parallel roads protect each other, as they should.

If your answers are wrong on random tests, compare the `idom` array first, before any tree code. The usual causes are edges from unreachable vertices, comparing vertex names where DFS numbers are meant, and the missing last pass.

## Cheat card

**Definitions.** `d` dominates `v`: every `r → v` path uses `d`. `idom(v)`: closest strict dominator. Unreachable vertices are not in the tree.

**DAG.** Topological order. `idom(v)` = LCA in the current dominator tree of all reachable predecessors. Add `v` as a leaf and fill its lifting table.

**Lengauer–Tarjan.** Vertices are DFS numbers. For `w` from largest to 2:

1. `semi(w)` = smallest `semi(eval(v))` over edges `v → w`.
2. Put `w` in the bucket of `semi(w)`. Link `w` under its parent `p`.
3. For each `v` in the bucket of `p`: `u = eval(v)`. Store `u` if `semi(u) < semi(v)`, else `p`. Empty the bucket.

Then, in increasing order: if `idom[w]` differs from `semi[w]`, set `idom[w] = idom[idom[w]]`.

| Question | On the dominator tree |
|---|---|
| Who is lost when `d` closes? | subtree of `d` |
| What must every route to `t` pass? | ancestors of `t` |
| Shared compulsory places of `a` and `b` | path from the root to their LCA |
| Compulsory edges | split every edge, keep the new vertices |
| Compulsory places before the exit | reverse edges, root at the exit |

**Cost.** O((n + m) log n) time, O(n + m) memory. Use your own stack for the search.

### Book shelf

The books mapped for this plan have no dedicated treatment of dominator trees, so this article was written from the definitions, with its own proofs and tests. For further reading, the method is due to Lengauer and Tarjan, in "A fast algorithm for finding dominators in a flowgraph" (1979). The repeated-guessing method is usually credited to Cooper, Harvey and Kennedy, in "A simple, fast dominance algorithm". Compiler textbooks cover dominators too, because optimisers use them to find loops.

Ideas you may want to revisit: the DFS tree in [[GR-08.01]], cut vertices in [[GR-08.04]] and lifting in [[TR-03.03]].

### Practice assignment

Three tasks. The first builds the tree and asks about pairs. The second changes the starting point. The third changes what can be removed.

#### Task 01 · The last shared gate

The streets of a town are one-way and form no cycle. Every junction can be reached from the gate, junction 1. You get `q` pairs of junctions `(a, b)`. For each, print the junction closest to them that every route to `a` **and** every route to `b` passes through. It may be `a` or `b` itself.

**Input.** `n m q`, then `m` lines `u v` for a street from `u` to `v`, then `q` lines `a b`.

**Output.** `q` lines, one junction each.

**Constraints.** 1 ≤ n ≤ 50,000, 0 ≤ m ≤ 100,000, 1 ≤ q ≤ 50,000. Repeated streets are allowed.

**Sample input**

```input
6 6 4
1 2
1 3
2 4
3 4
4 5
4 6
5 6
2 3
4 5
5 5
```

**Sample output**

```output
4
1
4
5
```

For (5, 6), every route to either one enters junction 4. For (2, 3), only the gate is shared. For (4, 5), junction 4 itself lies on every route to 5.

<details class="spoiler">
<summary>A hint for task 01</summary>

The shared compulsory junctions are the common ancestors of the two in the dominator tree.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

A single junction:

```input
1 0 1
1 1
```

```output
1
```

Numbers that are not in street order:

```input
3 2 2
1 3
3 2
2 3
1 2
```

```output
3
1
```

</details>

<details class="spoiler">
<summary>Task 02 · What goes dry</summary>

Water flows one way through `m` pipes between `n` stations. `k` of the stations are pumps with their own water. A station is **wet** if some pump reaches it. For every station `v`, print how many currently wet stations would be dry if `v` were shut, counting `v`. A shut pump pumps nothing. A station that is already dry prints 0.

**Input.** `n m k`, then one line with `k` different pump numbers, then `m` lines `u v`.

**Output.** `n` numbers on one line.

**Constraints.** 1 ≤ k ≤ n ≤ 50,000, 0 ≤ m ≤ 100,000.

**Sample input**

```input
6 6 2
1 2
1 3
2 3
3 4
4 5
5 3
2 6
```

**Sample output**

```output
1 2 3 2 1 1
```

Station 3 is fed by both pumps. Shutting it also dries 4 and 5. Shutting pump 2 dries station 6, but station 3 keeps its supply from pump 1.

<details class="spoiler">
<summary>A hint for task 02</summary>

One imaginary reservoir with a pipe to every pump gives you a single starting point.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

One station that is a pump:

```input
1 0 1
1
```

```output
1
```

A station no pump reaches:

```input
4 2 1
1
1 2
2 3
```

```output
3 2 1 0
```

A case where a higher detour matters:

```input
7 9 1
1
1 2
2 3
3 4
4 5
5 6
6 7
7 5
2 4
3 6
```

```output
7 6 1 1 1 2 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Streets you cannot avoid</summary>

A town has `n` junctions and `m` one-way streets, numbered 1 to `m` in input order. A street is **unavoidable** if every route from `s` to `t` uses it. Print how many streets are unavoidable, then their numbers in the order you drive along them.

**Input.** `n m s t`, then `m` lines `u v`.

**Output.** The count on one line, then the street numbers on a second line. If there are none, print only 0. If `t` cannot be reached from `s`, print -1.

**Constraints.** 1 ≤ n ≤ 50,000, 0 ≤ m ≤ 100,000. Loops and repeated streets are allowed, and `s` may equal `t`.

**Sample input**

```input
5 6 1 5
1 2
2 3
2 3
3 4
4 2
4 5
```

**Sample output**

```output
3
1 4 6
```

Every route starts on street 1. Streets 2 and 3 are twins, so neither is unavoidable. Then streets 4 and 6 are the only way on.

<details class="spoiler">
<summary>A hint for task 03</summary>

A street with a junction of its own can be a dominator. Walk up from `t` and reverse what you collect.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

No way through:

```input
2 0 1 2
```

```output
-1
```

Already there:

```input
1 1 1 1
1 1
```

```output
0
```

Streets listed out of driving order:

```input
4 3 1 4
3 4
1 2
2 3
```

```output
3
2 3 1
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the DAG method in "Stage 2" of the lesson, then LCA in [[TR-03.03]].
- Task 02: "Example problem E1" for subtree sizes, and the note about several exits under E2.
- Task 03: "Example 3" on splitting edges.
