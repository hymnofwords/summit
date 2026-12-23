## The 60-second version

**A graph that can be cut into small overlapping bags arranged as a tree can be solved by dynamic programming over the bags.**

A tree decomposition covers every vertex and edge with bags, and keeps the bags holding any one vertex connected. The width is the largest bag size minus one. Forests have width 1; cycles and series-parallel networks have width 2. Eliminating vertices one at a time always builds a valid decomposition, and for width at most 2 this recognises the graph exactly. A dynamic program then costs time exponential only in the width. Full lesson: [[RARE-20.01]].

## Use this when

**The graph is nearly a tree:** a cactus, a ring with chords that do not cross, a few extra edges, or a narrow grid.

**A tree dynamic program would work** if only there were no loops.

**The input hands you bags** and promises they are small.

**Not this article:**
- Real trees: [[DP-05]].
- Grids filled cell by cell with a profile: [[DP-08]].
- General graphs with no special shape: the width may be as large as the number of vertices.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Is it a forest?** Use ordinary tree DP.
2. **Count the extra edges** beyond a spanning tree. If tiny, try all choices for their ends.
3. **Is it a cactus or ring-like?** Width is 2.
4. **Is a grid involved?** The short side bounds the width.
5. **Can vertices of degree at most 2 be removed until nothing is left?** Then width is at most 2.
6. **Decide what one bag vertex must remember:** chosen or not, a colour, dominated or waiting.
7. **Estimate the table size** as states to the power of width plus one.
8. **If the width is large,** look for another structure.

## Cheat card

| Item | Rule |
|---|---|
| rule 1 | each vertex in a bag |
| rule 2 | each edge inside a bag |
| rule 3 | bags of a vertex connected |
| width | largest bag minus one |
| build | remove vertex, bag it with neighbours, join them |
| width at most 2 | remove degree at most 2 until empty |
| merge | pile child rows by shared vertices |
| maximise | maximum in the pile, add into parent |
| count | add in the pile, multiply into parent |

**Do not double count.** When weights are added, remove the weight of chosen shared vertices from the child side.

### A checklist before submitting

**Components** are handled separately and combined at the end. **Constraints** are checked against real edges, never fill edges. **Order** of processing puts every child before its parent. **Values** are stored in 64 bits, and impossible rows use a sentinel that cannot overflow when added. **Memory** is released for finished children when bags are many.

### Why the separator matters

The vertices shared by two neighbouring bags cut the graph in two. After a decision has been made for them, whatever happens on one side cannot break a rule on the other. That is why a single table indexed by the shared decision is enough to summarise an entire subtree, however large it is. The same idea underlies dynamic programming on trees, where the separator is one vertex, and broken-profile dynamic programming, where it is a column of a grid.

### Reading the limits

A statement promising that bags have at most five vertices, with a hundred thousand vertices, is asking for exactly this method. A limit of twenty vertices instead points to subsets of the whole vertex set, which is simpler. If a problem allows dense graphs and large sizes together, treewidth is not the intended tool.

### What to remember for contests

Writing general treewidth code during a contest is rare. What pays off is the habit: ask what the smallest separator is, what must be remembered about it, and whether the pieces on each side can be solved independently. Many problems on cactuses and ring-like networks are solved by hand-specialised versions of this walk.

### Deriving a new problem on bags

Start by writing the tree version, because it shows what one vertex must remember. For independent sets it is chosen or not. For colourings it is the colour. For domination it is chosen, satisfied, or still waiting for a chosen neighbour. Then replace the single vertex by a bag: a row assigns one state to every bag vertex.

Next decide where each rule and each weight is counted. A rule about an edge may be checked in every bag that holds both ends, since repeating a yes or no test does no harm. A weight or a cost must be counted exactly once, so either subtract the shared part when folding, or add it only at the bag where the vertex is forgotten.

Finally decide how two children agree. They never talk to each other directly: each is folded into the parent in turn, and the parent row is what keeps them consistent. When the state has a waiting value, folding must combine the two flags, so that a vertex satisfied by either side counts as satisfied.

### A worked estimate

Suppose a network of one hundred thousand stations is known to be series-parallel and three colours are allowed. Bags hold at most three vertices, so a table has at most twenty-seven rows. Folding one child costs a few dozen operations for the pile and the same again for the parent, giving a few million operations in total. Reading the input will take longer than the dynamic program. With the same number of stations and bags of fifteen vertices, a table would have more than fourteen million rows, and the method would be hopeless in both time and memory.

### Signs that the idea is wrong for a problem

The statement allows any graph and gives no structural promise. The number of vertices is tiny, so that subsets of all vertices are simpler. The quantity depends on distances across the whole graph, which a bag cannot summarise in a few states. The structure changes between queries, which forces the decomposition to be rebuilt. In each case look for a different handle before writing bag tables.

### Before trusting your own decomposition

Run the three rules over it with a checker on small random inputs, and print the width it reaches. A wrong parent link usually breaks the third rule, and a missing fill edge usually breaks the second. Both faults can leave the sample answer correct, so the sample alone proves little. Compare the final values against an exhaustive search over all choices on graphs of at most ten vertices, mixing sparse graphs, rings, and complete graphs. Include a graph with no edges, a single vertex, and two separate components, since each exercises the handling of roots.

If the statement supplies the decomposition, do not assume that bag one is convenient as a root or that bags are numbered from the leaves. Build an order by traversing the tree, and process it backwards.

### Practice assignment

Three original tasks. The files are in this article's Practice folder; run `node check.mjs 01` after writing your solution.

### Problem 1: Check the blueprint

Decide whether the given bags satisfy the three rules, printing `OK` and the width, or `NO` and the first rule that fails.

```input
4 4 4
1 2
2 3
3 4
1 4
3 1 2 4
3 2 3 4
2 3 4
1 4
1 2
2 3
3 4

```

```output
OK 2
```

### Problem 2: Three paints on a thin map

Count the ways to colour vertices with three colours so that neighbours differ, using the decomposition supplied.

```input
4 4 4
1 2
2 3
3 4
1 4
3 1 2 4
3 2 3 4
2 3 4
1 4
1 2
2 3
3 4

```

```output
18
```

### Problem 3: Count the safe choices

Count the sets of vertices with no two joined, or print `-1` if the treewidth exceeds two.

```input
4 4
1 2
2 3
3 4
1 4

```

```output
7
```

### Where to return if you get stuck

- Task 01: the three rules in [[RARE-20.01]].
- Task 02: folding tables with three states.
- Task 03: the width-two builder and the counting walk.
