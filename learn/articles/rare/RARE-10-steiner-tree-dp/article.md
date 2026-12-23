## The 60-second version

**RARE-10 · Steiner tree DP** (L8 · Rare topic).

A **Steiner tree** is the cheapest tree that connects a chosen set of **terminals** and may pass through other vertices. It is NP-hard in general, but with few terminals a dynamic program over subsets solves it exactly: `dp[S][v]` is the cheapest tree containing the terminals in `S` and the vertex `v`. Two moves fill it: **merge** two trees at `v`, then **grow** along edges with a multi-source Dijkstra. Time `O(3^k n + 2^k m log n)`.

The full lesson is [[RARE-10.01]].

## Use this when

**A handful of special places must be connected** inside a large graph or grid, and everything else is optional.

**The limits are lopsided:** the number of special vertices is at most about ten, while the graph has hundreds or thousands of vertices.

**The statement asks for a minimum** total length, number of cells or cost of sites.

**Not this article:**
- Every vertex must be connected: [[GR-05]].
- Only two special vertices: [[GR-04]].
- A single walk must visit all of them: [[DP-05]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Count the special vertices.** If there are two, find a shortest path. If there are three, add three distance arrays and minimise over the meeting vertex.
2. **Few special vertices?** Use the subset table.
3. **Few optional vertices instead?** Try every subset of them and take a spanning tree.
4. **Cost on cells or sites?** Put the price on vertices and subtract it once at each merge.
5. **Several independent groups?** Build the table once, then partition the groups.
6. **A root that must reach the terminals along arrows?** Grow backwards along edges.
7. **Too many of both?** Exact methods are unlikely to be intended; look for special structure such as a tree, a narrow grid or points on a boundary.

## Cheat card

| Situation | Method | Cost |
|---|---|---|
| weighted edges | subset table with Dijkstra | 3 to the k times n |
| weighted cells | same, subtract the shared cell | same |
| unit weights | subset table with BFS | drops the logarithm |
| groups of pairs | table, then partition groups | adds 3 to the p |
| k large, n minus k small | subsets of optional vertices with MST | 2 to the n minus k |
| quick bound only | MST of terminal distances | within factor 2 |

**The recurrence.**

1. `dp[{i}][t_i] = 0`.
2. For each set `S` in increasing order, merge every split of `S` at every vertex.
3. Then run Dijkstra seeded with all finite values of `S`.
4. Answer: the smallest value for the full set.

**Three common bugs.** Seeding Dijkstra from one vertex. Infinity so large that two of them overflow. Counting a shared vertex twice when vertices carry the price.

**Check before submitting.** One terminal gives zero, or the price of that vertex. Disconnected terminals print the impossible marker. A star with terminals as leaves uses the centre. Compare with the exhaustive program on random graphs of up to eight vertices, including zero weights and parallel edges.

**Memory.** The table has `2^k · n` entries of eight bytes. Ten terminals and a hundred thousand vertices already need most of a gigabyte, so read the memory limit before choosing this method.

**Deriving it again in a contest.** Ask what a partial solution needs to remember in order to be extended: which terminals it already serves, and one place where new pipe can attach. That pair is the state. Then ask how the last step of building an optimal tree could look when you stand at that place: either two branches leave it, or one edge does. Those are the two transitions, and no other bookkeeping is needed.

**Reading a grid statement.** Cells are vertices, the four neighbours are edges, a blocked cell is removed, and a price per cell becomes a vertex weight. The answer to the question which cells should be chosen is recovered from the stored choices of the table.

### Three disguises of the same problem

**Paving a garden.** A grid has a price on every cell and a few cells hold trees. Cells must be paved so that all trees are joined by paved cells. Each cell is a vertex with its price, adjacent cells are joined, and the trees are the terminals. The table with vertex prices solves it, and the stored choices say which cells to pave.

**Joining departments.** A company network has many switches. A handful of servers must be able to reach one another through cables that are already laid but not yet rented, each with a rent. The switches are optional vertices, the servers are terminals and the rent is the edge weight.

**Keeping islands in touch.** Several groups of islands each need internal contact, and a ferry line may serve more than one group. Build the table for every island that appears in any group, then decide which groups share one network with the second dynamic program over groups.

### Sizing the answer before writing code

Multiply three to the number of terminals by the number of vertices. A few hundred million is usually acceptable in a compiled language, and a few billion is not. Then multiply two to the number of terminals by the number of vertices and by eight bytes to get the table size. If either figure is out of reach, look for a feature the general method ignores: the graph may be a tree, where the answer is the union of paths to a root; the grid may be only a few rows high, where a profile dynamic program over connectivity is used; or the terminals may be only two or three, where distances are enough.

### Debugging order

Check the single-terminal rows first: they must equal ordinary shortest distances. Then check two terminals: the best entry must equal the shortest path between them. Only then test three or more against the exhaustive search. A failure at the first stage is a Dijkstra bug, at the second a merge or ordering bug, and at the third usually a split that is never enumerated or a shared cost counted twice.

### Questions to ask about a statement

**Is the structure really optional?** If every vertex has to be served, the answer is an ordinary spanning tree and the subset table is wasted effort.

**Is sharing free?** The model assumes that a piece of pipe used by several terminals is paid once. If each terminal pays for its own route, run a shortest path for each and add them up.

**Must the result be one piece?** One connected network gives the basic table. Several independent groups give the forest version.

**Where does the price sit?** On edges, on vertices, or both. With both, seed the start values with the vertex price, add edge plus vertex when growing, and subtract only the vertex price when merging.

**What must be printed?** A cost needs only the table. A list of chosen roads needs the stored choices, and it is worth adding them before the program grows.

### Practice assignment

Three tasks, one for each program in the lesson. Each comes with a sample; the starter file holds the statement.

#### 01 The three farms

Print the cheapest total price of pipe connecting all farms, or -1 if it cannot be done.

```input
4 6 3
0 3 4
1 3 4
2 3 4
0 1 7
1 2 7
0 2 7
0 1 2

```

```output
12
```

#### 02 The head offices

Sites have opening prices and streets are free. Print the cheapest connected set of sites that includes every office, or -1.

```input
4 3 3
2 2 2 5
0 3
1 3
2 3
0 1 2

```

```output
11
```

#### 03 The village pairs

Choose roads so that the two villages of each pair are connected. Print the cheapest total, or -1.

```input
4 5 2
0 1 10
2 3 10
0 2 1
1 3 1
2 1 50
0 1
2 3

```

```output
12
```

### How to run

Open the folder of the pack, write your program in `01.cpp`, and run `node check.mjs 01`.

### Where to return if you get stuck

- All three tasks: [[RARE-10.01]].
