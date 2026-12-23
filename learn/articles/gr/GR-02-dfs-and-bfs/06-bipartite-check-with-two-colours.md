---
id: GR-02.06
title: "Bipartite check with two colours"
level: L3
hard: false
prereqs: [GR-02.05]
cues: ["bipartite graph", "two colouring", "two-colourable", "odd cycle", "no odd cycle", "colour alternately", "clash means odd cycle", "split into two sides", "parity of the distance", "same or different statements", "consistency check with parity", "BFS colouring", "DFS colouring", "count the valid colourings", "two to the number of components", "bipartite check for every component", "xor along the edges", "even cycle"]
---

> [!story] The two dance floors
> At a wedding, the organiser must split the guests onto two dance floors. Some pairs of guests have fallen out, and a fallen-out pair must not be on the same floor. She puts the first guest on floor A. Everyone who has fallen out with that guest must go to floor B. Everyone who has fallen out with *those* guests must go to A again, and so on, alternating as she follows the quarrels. If she ever finds two guests on the same floor who have fallen out, she has to give up, because every choice was forced. Three guests who have all quarrelled with each other can never be split between two floors: whichever floor the third one takes, he meets an enemy.

A graph is **bipartite** if its nodes can be given two colours so that every edge joins nodes of different colours. Equivalently, the nodes split into two sides with no edge inside a side. The check is a search that colours as it goes, and it is the first example of a search that carries a *value* along the edges instead of only marking nodes. The same search also decides "same or different" consistency questions, and counts the colourings.

### The picture: two dance floors

> [!picture] Alternate along every quarrel
> Each quarrel forces the two guests onto different floors. Following quarrels, the floor alternates.
>
> | At the wedding | In the program |
> |---|---|
> | a guest | a node |
> | a quarrel | an edge |
> | floor A or floor B | colour 0 or colour 1 |
> | "the other floor" | `colour[w] = colour[v] ^ 1` |
> | the first guest of a group is placed freely | the start node of a search gets colour 0 |
> | two quarrelling guests on one floor | an edge whose ends have the same colour: a **clash** |
> | a group of guests who all quarrelled in a circle of three | an odd cycle: it can never be coloured |

![Left: a square one, two, three, four coloured A, B, A, B so every road joins different colours. Right: a triangle where the third node touches both colours and has none left.](img/sides.svg)

The trace colours two graphs of five nodes by breadth-first search from node 1. They differ by a single edge, `2-4`.

{{trace: GR-02/colour.trace.md}}

In graph 1 the search colours 2, 4 and 5 with B (neighbours of node 1, which is A), then colours 3 with A from node 2, and every other edge it looks at joins different colours. In graph 2 the extra road `2-4` joins two nodes that both got B from node 1. The search finds the clash at once. The three nodes 1, 2, 4 form a triangle: an odd cycle.

### The idea in plain words

**The method.** Give the start node colour 0. Search from it. Every time the search goes along an edge from `v` to an uncoloured `w`, give `w` the opposite colour. Every time it looks at an edge to an already coloured `w`, compare: if the colours are equal, the graph is not bipartite.

**Every component separately.** A graph can have several components. Loop over all nodes, and start a fresh colouring from every uncoloured one ([[GR-02.02]]). The graph is bipartite exactly when every component is.

**The colours are forced inside a component, but free between components.** Once the start of a component has a colour, every other node of that component has its colour decided by the alternation. The start can be 0 or 1, and swapping all colours of a component gives another valid colouring. For two named colours, with no preassigned colours or requirement that both be used, a bipartite graph with `c` components has exactly `2^c` valid colourings, and a non-bipartite one has none.

**Why odd cycles are exactly the obstacle.** Going along a cycle, the colours must alternate. After an even number of steps you are back to the starting colour, which is right, and after an odd number you are on the opposite colour, which is wrong, because the last edge would join two nodes of the same colour. So an odd cycle cannot be coloured. The other direction, that a graph with no odd cycle can always be coloured, is the theorem proved below.

**A loop is an odd cycle of length 1.** An edge from a node to itself puts the same colour at both ends. The code finds it as a clash on the first look: `colour[w] == colour[v]` when `w == v`.

**Same or different statements.** Suppose the edges carry a label: `0` means "these two must be the same" and `1` means "these two must be different". The same search works with one change: along an edge with label `s`, the forced colour of `w` is `colour[v] XOR s`. A clash is an edge whose label disagrees with the colours. Edges with label 1 only are the ordinary bipartite check.

**Distance parity.** In a bipartite graph, the colour of a node is the parity of its distance from the start of its component. This is why breadth-first search is a natural fit: the layers alternate colours.

**Depth-first or breadth-first.** Both work. The recursive depth-first form is shortest; the breadth-first form has no depth problem. Use the breadth-first form (or an explicit stack) for large inputs.

### A tiny example by hand

Graph 1 of the trace: edges `1-2`, `2-3`, `3-4`, `4-1`, `1-5`. Start at node 1 with colour A.

- Take 1: neighbours 2, 4, 5 are new, all get B.
- Take 2: neighbour 1 is A (differs from B: fine); neighbour 3 is new and gets A.
- Take 4: neighbours 1 (A, fine) and 3 (A, differs from B: fine). Take 5: neighbour 1 is A, fine. Take 3: neighbours 2 and 4 are B, differing from A: fine.
- No clash: side A is `{1, 3}` and side B is `{2, 4, 5}`. Every road goes between the sides.

Now add the road `2-4`. When the search takes 2, it looks at 4, which is B, the same as 2: clash. The triangle `1-2-4` is an odd cycle.

### The precise version

The check with a queue. It fills `colour` and returns `false` as soon as it meets a clash.

{{code: GR-02/snippets.cpp region=two-colour}}

Rules to remember:

1. **Use three states:** `-1` for uncoloured, `0` and `1` for the two colours. A plain `0` for uncoloured would clash with a real colour.
2. **Compare when you see a coloured neighbour,** not only when you colour a new one. The clash is found on an edge between two nodes that are both coloured.
3. **Search from every uncoloured node,** so that every component is checked.
4. **Colour when you push,** as in every search.
5. **A loop** `v - v` **is always a clash.** The comparison catches it without extra code.
6. **For counting colourings,** multiply by 2 for every component you start, and take the answer modulo the prime the statement asks for. If a clash was found the answer is 0.

### Why it works

**In one breath.** The colours inside a component are forced one edge at a time, so the search makes the only possible choice at every step; a clash means that no choice works, and no clash means that the colouring it built is valid.

**The full argument.** We prove the theorem behind the check: *a graph is bipartite if and only if it has no cycle of odd length.* Then we show that the search finds a clash exactly when an odd cycle exists.

*Bipartite implies no odd cycle.* Take a valid colouring and a cycle `x₀, x₁, …, x_{k-1}, x₀`. Every edge joins different colours, so the colours alternate along the cycle. After `k` steps we are back at `x₀`, whose colour is the same as at the start, and alternation gives the same colour only after an even number of steps. So `k` is even.

*No clash implies bipartite.* If the search finishes without a clash, every node has a colour and every edge it examined joined two nodes of different colours when it was examined. Every edge is examined (from both ends), and colours never change after being set, so every edge joins different colours: the colouring is valid.

*A clash implies an odd cycle.* Suppose the search from `s` finds an edge `v - w` where `v` and `w` have the same colour. Each node's colour is the parity of its number of steps in the search tree from `s`: the tree path from `s` to `v` has `dv` edges and the one to `w` has `dw` edges, and the colours of `v` and `w` are `dv mod 2` and `dw mod 2`. Equal colours mean that `dv + dw` is even. Now the tree path from `s` to `v`, the edge `v - w`, and the tree path from `w` back to `s` form a closed walk of length `dv + 1 + dw`, which is odd. Why does that give us an odd **cycle**? A walk can revisit a node.

Take `1 → 2 → 3 → 4 → 2 → 1`. The two visits to 2 split the five edges into the triangle `2 → 3 → 4 → 2` and the return trip `1 → 2 → 1`. Here we keep the triangle. Throwing away the part between the repeated visits would lose the very cycle we need.

In general, if a vertex repeats apart from the closing return, split there into two shorter nonempty closed walks. Their lengths add to an odd number, so exactly one is odd. **Keep the odd part**, whichever part it is. Each split reduces the length, so eventually only the closing vertex repeats. That is an odd cycle. A self-loop already gives a cycle of length one.

Together: the search reports a clash if and only if the graph has an odd cycle, and by the theorem, if and only if it is not bipartite.

*Counting the colourings.* Inside a component with a valid colouring, the colour of the start decides every other colour, since each step is forced. So a component has exactly two valid colourings (the start is 0 or 1), and the choices for different components are independent. For `c` components that is `2^c` colourings. A component with a clash has none, so the total is 0.

*Same or different statements.* Replace "different" by "differs by the label `s`". The forced colour of `w` is `colour[v] XOR s`, and everything above goes through: a closed walk is consistent if and only if the sum of its labels is even.

**Check on the tiny example.** Graph 1 has one component, so it has `2^1 = 2` colourings: A on `{1, 3}` or A on `{2, 4, 5}`. Graph 2 has the odd cycle `1-2-4-1` of length 3, so it has 0.

### What it costs

`O(n + m)`: each node is coloured once and each edge is looked at twice. Memory is one array of `n + 1` colours plus the queue. For the counting version the extra work is one multiplication per component.

### Example problem E1: count the two-colourings

> **Problem.** `n` people and `m` rivalries `a b` (loops and repeated pairs may appear). Every person must be given one of two colours so that no rivalry joins two people of the same colour. Print the number of ways to do it, modulo 998244353.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `7 5` and the rivalries `1 2`, `2 3`, `3 4`, `4 1`, `1 5`. Sample output: `8`.

The graph of the trace has one component with nodes 1 to 5 (bipartite, so two colourings) and two single nodes, 6 and 7, each free to take either colour. That gives `2 · 2 · 2 = 8`. A triangle `1-2-3` would give `0`.

**Plan.**
1. **Search** each component, colouring as you go and recording any clash.
2. **Multiply by 2** for every component. If a clash exists, print 0.

{{code: GR-02/colourings.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every one of the `2^n` colourings and checks every edge. The random graphs have 1 to 9 nodes and up to 8 edges, and half of them are built to be bipartite, with every edge between an odd and an even node. The hand-made inputs include one node with no edge or with a loop, two nodes joined by one edge or by two copies of it, a triangle, cycles of 4, 5 and 12, six nodes with no edge, a star and a triangle in one graph, four separate pairs, and the complete bipartite graph with three nodes on each side.

**Cost.** `O(n + m)`. The recursive teaching version is safe for small graphs only.

**Contest version.** A queue, and the clash test made when an edge to a coloured node is examined.

{{code: GR-02/colourings.contest.cpp region=snippet}}

### Example problem E2: are the statements consistent?

> **Problem.** There are `n` people, and each is in team 1 or team 2. You are given `m` statements `a b s`. If `s = 0` the statement says that `a` and `b` are in the same team, and if `s = 1` it says that they are in different teams. A person may be mentioned with themselves. Print `YES` if some assignment of teams makes every statement true, and `NO` otherwise.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `4 4` and the statements `1 2 1`, `2 3 1`, `3 4 0`, `1 4 1`. Sample output: `NO`.

Statements 1 and 2 put 1 and 3 together, statement 3 puts 3 and 4 together, so 1 and 4 are together, but statement 4 says they differ. Changing the last label to 0 gives `YES`.

**Plan.**
1. **Edges carry the label** `s`.
2. **Search:** along an edge with label `s` the forced team of `w` is `team[v] XOR s`.
3. **A clash** is an edge whose label disagrees with the teams already given.

{{code: GR-02/parity.teach.cpp region=solve}}

The program was compared with a brute-force program that tries all `2^n` assignments and checks every statement. The random inputs have 1 to 9 people and up to 9 statements; half are built from a hidden assignment (so they are consistent) with an occasional wrong label put in. The hand-made inputs include one person with no statement, a statement about a person with themselves (label 0 and label 1), two statements that contradict each other, a triangle of three differences (contradiction) and of two differences and one same (consistent), a chain joined across two groups, five people with no statement, a chain of 12 people all different from the next, and a graph of two triangles, one with all labels 1 and one with all labels 0.

**Cost.** `O(n + m)`.

**Contest version.** A queue; the statements are stored with their labels.

{{code: GR-02/parity.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The organiser can see everyone
> She sees the whole room. A program works from edges, and a few cases hide.
>
> | The wedding says | The program must also handle |
> |---|---|
> | quarrels join two different guests | a loop (a guest quarrelling with themselves) is allowed in some inputs and makes the answer 0 |
> | the room is one group | the graph may have several groups, each coloured separately, and each doubles the count |
> | only two floors exist | with three or more colours the problem is much harder: three-colouring is NP-complete, and this method does not extend |
> | a quarrel is a quarrel | with "same" statements as well, the labels must be carried along every edge |
> | she gives up on one clash | the program must still read the rest of the input, even after finding a clash |

### Mistakes and misconceptions

> [!watch] Checking only the start component
> A search from node 1 colours node 1's component only. A clash in another component goes unseen. Start a search from every uncoloured node.

> [!watch] Uncoloured equal to colour zero
> If `colour` starts at 0 and the first colour is also 0, every node looks coloured, and the search never goes on. Use `-1` for "no colour".

> [!watch] Comparing only when colouring
> A clash is on an edge between two nodes that already have colours. If the code compares only when it gives a new colour, such edges are never checked.

> [!watch] Stopping the input early
> If you print the answer as soon as you find a clash but you are still reading the edges, the rest of the input is left unread. Read the whole test case first, then search.

> [!watch] Forgetting the factor 2 per component
> A bipartite graph with 3 components has 8 colourings, not 2. Every component has its own free choice for its start node.

> [!watch] Looking only for triangles
> Five people in a ring, each against both neighbours: no triangle, and still two teams do not work. With the colours 0, 1, 0, 1 the fifth one has neighbours of both colours. Every ring of odd length is an obstacle, not only the shortest.

> [!watch] Giving both ends the colour of the start
> The line `colour[w] = colour[v]` instead of `1 - colour[v]` paints the whole group in one colour. The next test then finds a clash on the very first edge, and each graph is reported as "not possible". Test with a single edge: the ends must get 0 and 1.

### Check yourself

**1. Cycles.** Which of these graphs are bipartite: a cycle of 6 nodes, a cycle of 7 nodes, a path of 10 nodes, a star?

<details class="answer">
<summary>Show answer</summary>

The cycle of 6, the path and the star are bipartite. The cycle of 7 is an odd cycle, so it is not. Paths and stars have no cycle at all.

</details>

**2. Count.** A bipartite graph has 5 components, one of which is a single node. How many valid two-colourings does it have?

<details class="answer">
<summary>Show answer</summary>

`2^5 = 32`. Each component, including the single node, has two colourings, and the choices are independent.

</details>

**3. Distance.** In a connected bipartite graph, what does the colour of a node say about its distance from the start?

<details class="answer">
<summary>Show answer</summary>

Its parity. Nodes of the start's colour are at even distance and nodes of the other colour are at odd distance, because every step changes the colour.

</details>

**4. Same or different.** Statements: `1 2 0`, `2 3 0`, `1 3 1`. Consistent?

<details class="answer">
<summary>Show answer</summary>

No. The first two put 1, 2, 3 in the same team, and the third says 1 and 3 differ. The closed walk 1-2-3-1 has labels summing to 1, which is odd.

</details>

**5. Loop.** What does the program do with the edge `4 4` in the bipartite check?

<details class="answer">
<summary>Show answer</summary>

When it takes 4 from the queue and looks at the edge to 4, node 4 is coloured, and its colour equals itself, so the clash test fires. A loop always means "not bipartite" (and 0 colourings).

</details>

**6. Spot the bug.** The code colours with `colour[w] = !colour[v]` but initialises `colour` to 0 for all nodes and tests `if (colour[w] == 0)` for "new". What goes wrong?

<details class="answer">
<summary>Show answer</summary>

Nodes of colour 0 look uncoloured, so they are coloured again and again, and clashes are missed. Use a third value, `-1`, for "no colour yet".

</details>

### Variants and extensions

- **Bipartite matching and flows** start from a bipartite graph, with the two sides as the two kinds of object (workers and jobs): [[GR-10]].
- **2-SAT** turns "either `x` or `y`" statements into implications between literals and uses strongly connected components, not colouring, but the "no contradiction" idea is the same ([[GR-11]]).
- **Parity in other forms.** Weighted union–find carries the same "same or different" label and answers the consistency question for statements arriving online ([[DS-06]]).
- **Odd cycle in a bipartite check.** To print an odd cycle, keep parent links and walk from both ends of the clashing edge up to their meeting node ([[GR-02.05]]).
- **Four-neighbour grids** are bipartite under `(r + c) mod 2`, including when some cells are blocked. Knight moves also change that parity. King moves include diagonals that preserve parity and can form triangles.

### What to practise next

**Try assignment 06 without the example code.** Open `06.cpp` in the GR-02 Practice folder and run `node check.mjs 06`. Predict the sample result before compiling.

<details class="answer">
<summary>Check your program by hand</summary>

Expect `NO`. A search from guest 1 alone misses the triangle. Replace `5 3` with `5 6` and expect `YES`. Now add `6 6` and expect `NO`. A person cannot sit opposite themselves.

</details>

- Go on to [[GR-03]]: breadth-first search with several kinds of move, and cycle detection.
- Prove for yourself that a tree is bipartite, then colour one by depth parity.
- Add a statement type meaning “either team relationship is allowed”. Such a statement imposes no constraint, so omit its edge. Do not treat it as an XOR label of 2.

### Quick recap

- A graph is bipartite if two colours can be given so that every edge joins different colours, and this holds exactly when it has no odd cycle.
- Colour along a search: a new neighbour gets the opposite colour; a coloured neighbour with the same colour is a clash.
- Search from every uncoloured node, so that every component is checked.
- A bipartite graph with `c` components has `2^c` colourings; any odd cycle (a loop included) makes it 0.
- With "same or different" labels carry `colour[v] XOR s` along each edge.
- Use `-1` for uncoloured, and compare on every edge you look at.
