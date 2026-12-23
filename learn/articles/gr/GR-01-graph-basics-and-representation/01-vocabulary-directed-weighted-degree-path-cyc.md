---
id: GR-01.01
title: "Vocabulary (directed, weighted, degree, path, cycle, connected, bipartite)"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["graph vocabulary", "nodes and edges", "vertices", "directed graph", "undirected graph", "weighted graph", "degree of a node", "indegree and outdegree", "handshake lemma", "sum of degrees is twice the edges", "path and cycle", "simple graph", "self-loop", "multiple edges", "connected graph", "connected components", "tree has n minus one edges", "complete graph", "bipartite graph", "isolated node", "sparse and dense graph"]
---

> [!story] The village map
> Nadia has moved to a valley with six villages. The bus company sends her a leaflet: a dot for every village and a line for every road. She reads it the way you read any graph. Village 3 has three roads, so she calls it the busiest. From village 1 she can get to village 5 by going through villages 3 and 4, which is three roads, and the leaflet notes that the road from 3 to 4 is one-way. The road from 4 to 5 has a number 7 beside it, the minutes it takes. Village 6 has no road at all, so nobody can get there or leave it. Every one of these remarks is a graph word: degree, path, directed, weighted, isolated, component. This article gives you the words, because every later graph article uses them without stopping to explain.

A **graph** is a set of things, called **nodes** (or vertices), and a set of links between them, called **edges**. Towns and roads, people and friendships, files and imports, squares of a board and the moves between them: all are graphs. In a statement the number of nodes is usually `n` and the number of edges `m`, and the nodes are numbered `1` to `n`. The words below are small, but a misread word ("simple", "directed", "connected") is behind a large share of wrong answers.

### The picture: six villages and their roads

> [!picture] A map of villages
> Draw a dot for each village and a line for each road, and every graph word has a place on the map.
>
> | On the map | In graph language |
> |---|---|
> | a village | a node (vertex) |
> | a road between two villages | an edge |
> | the number of roads at a village | the degree of the node |
> | a one-way road | a directed edge: it can be used in one direction only |
> | the minutes written beside a road | the weight of the edge |
> | a trip from village 1 to 5 along roads | a path; its length is the number of roads (or the sum of the weights) |
> | a trip that ends where it began | a closed walk, which may repeat roads |
> | a maximal group linked by roads when directions are ignored | a component of the underlying undirected graph |
> | a village with no road | an isolated node (degree 0) |

![A map of six villages: villages one to five joined by roads, village six alone. A cycle one, two, three; a path one, three, four, five; a one-way road three to four; weight seven on four to five.](img/village.svg)

The trace takes a smaller graph, five nodes and five edges, and reads the edges one at a time. Watch the degrees grow, and watch the total.

{{trace: GR-01/degrees.trace.md}}

Every edge adds 2 to the sum of the degrees: one for each end. The last edge is a **loop**, a road from a village to itself. It adds 2 to the same village, which is why node 2 ends with degree 4, not 3.

### The idea in plain words

**Nodes, edges, and the sizes** `n` **and** `m`. The cost of nearly every graph algorithm is written with these two numbers, as `O(n + m)` or `O(m log n)`. A graph can have no edges at all, or at most `n(n - 1) / 2` edges between different nodes if it is undirected, or `n(n - 1)` if it is directed. A graph with about as many edges as nodes is **sparse**. One with close to `n²/2` edges is **dense**. Contest graphs are usually sparse, and the next articles show why that matters for the choice of representation.

**Undirected and directed.** In an *undirected* graph an edge `u - v` can be used both ways. In a *directed* graph an edge `u → v` can be used from `u` to `v` only, like a one-way street. A two-way road in a directed graph is a pair of edges, one each way. When a statement says "road" with no word about direction, it normally means undirected. When it says "from `u` to `v`", it means directed. Read the sentence twice.

**Simple graphs, loops and repeated edges.** A **loop** joins a node to itself. Two edges are **parallel** (or *multiple*) if they join the same pair of nodes. A graph with neither is **simple**. Many results quietly assume a simple graph: the bound `m ≤ n(n - 1)/2`, the idea that a degree is the number of different neighbours, the formulas for triangles. If the statement does not forbid loops or repeated edges, assume they can appear and test them.

**Degree.** The **degree** of a node is the number of edges that touch it. A loop counts twice, because both of its ends touch the node. Two nodes are **neighbours** (or *adjacent*) if an edge joins them. In a directed graph the **out-degree** counts edges leaving the node and the **in-degree** counts edges arriving. A node with in-degree 0 is a *source*, and one with out-degree 0 is a *sink*.

**The handshake rule.** The degrees of all the nodes add up to exactly `2m`. Each edge has two ends, and each end adds 1 to some degree. In a directed graph the out-degrees add up to `m` and so do the in-degrees. A consequence that comes up in puzzles: the number of nodes with *odd* degree is always even, since an odd count of odd numbers would give an odd total.

**Walks, paths and cycles.** A **walk** is a sequence of nodes where each pair of consecutive nodes is joined by an edge; it may repeat nodes. A **path** usually means a walk with no repeated node (a *simple path*). Its **length** is the number of edges in it, or, in a weighted graph, the sum of their weights. A **cycle** follows edges back to its starting node without reusing an edge or repeating any other node. In a simple undirected graph it needs at least three edges. Walking along one road and back uses that road twice, so it is a closed walk but no cycle. Whether a statement lets a path repeat nodes decides the algorithm, so check which meaning is used.

**Connectivity.** An undirected graph is **connected** if every node can reach every other. If not, it falls into **connected components**: maximal groups in which everyone can reach everyone. Here *maximal* means that you cannot add another vertex and keep the group connected. It says nothing about which group is biggest. Village 6 above is a component by itself. A directed graph has a stronger and a weaker notion of "connected", which [[GR-07]] treats. Here we stay with undirected graphs.

**Trees.** A **tree** is a connected graph with no cycle. Every tree on `n` nodes has exactly `n - 1` edges, and any connected graph with `n` nodes and `n - 1` edges is a tree (the proof is below). A graph whose components are all trees is a **forest**. Trees get their own article, [[TR-01]].

**Special families.** A graph is **regular** if all degrees are equal, **complete** if every pair of nodes is joined (`m = n(n - 1)/2`, every degree `n - 1`), and **bipartite** if its nodes can be coloured with two colours so that every edge joins different colours. A graph is bipartite exactly when it has no cycle of odd length. [[GR-02.06]] gives the colouring algorithm; for now it is a word.

**Weights.** In a **weighted** graph each edge has a number, often a length, a cost or a time. The usual convention in contests is to read the weights as extra numbers on the edge line, `u v w`. Whether weights can be zero or negative decides which shortest-path algorithm works, which is the business of [[GR-04]].

### A tiny example by hand

Five nodes and the edges `1-2`, `1-3`, `2-3`, `3-4`, `2-2` (the last is a loop).

- Degrees: node 1 has edges `1-2`, `1-3`, so 2. Node 2 has `1-2`, `2-3` and the loop counted twice, so 4. Node 3 has `1-3`, `2-3`, `3-4`, so 3. Node 4 has 1. Node 5 has none.
- Sum of degrees: `2 + 4 + 3 + 1 + 0 = 10`, which is `2 × 5` edges. The handshake rule holds.
- Odd-degree nodes: 3 and 4. That is two of them, an even number.
- Components: `{1, 2, 3, 4}` and `{5}`, so the graph is not connected. Node 5 is isolated.
- Is it simple? No: node 2 has a loop.

### The precise version

The first code you need is the degree table. Read the edges, add 1 at each end, and a loop adds twice without any special case, because both ends are the same node.

{{code: GR-01/snippets.cpp region=degree-count}}

Rules to remember:

1. **Arrays of size** `n + 1` if the statement numbers nodes from 1. Position 0 stays unused ([[GR-01.06]] returns to this).
2. **Count a loop twice** in an undirected degree. With `++degree[u]; ++degree[v];` that happens by itself.
3. **Use** `long long` **for sums of weights.** `m` weights of size `10^9` do not fit in 32 bits.
4. **Decide what repeated edges mean** before you write code: are they two roads, or one?
5. **Check the handshake sum in a test.** `sum(degree) == 2 * m` catches a missing increment at once.

### Why it works

**In one breath.** Almost every fact here is a counting argument on the ends of edges: each edge has two ends, and everything else follows from that or from adding edges one at a time.

**The full argument.** We prove three facts.

*Fact 1: the degrees add up to `2m`.* Take the edges one at a time. Before any edge all degrees are 0, so the sum is 0. An edge between two different nodes raises two degrees by 1. A loop raises one degree by 2. Either way the sum rises by exactly 2. After `m` edges the sum is `2m`.

*Fact 2: a connected graph on `n` nodes has at least `n - 1` edges.* Start with the `n` nodes and no edges: that is `n` components. Add the edges one at a time. An edge between two different components merges them, so the number of components falls by 1. An edge inside a component changes nothing. To end with 1 component the count must fall by `n - 1`, so at least `n - 1` of the edges must be merging edges.

*Fact 3: a connected graph with exactly `n - 1` edges has no cycle.* By Fact 2's argument all `n - 1` edges must be merging edges, since each merge removes one component and there are exactly `n - 1` to remove. An edge that closes a cycle joins two nodes that are already in the same component, and so it is not a merging edge. There is no room for any such edge, so no cycle exists. The converse, that a graph without cycles and with `n` nodes and `n - 1` edges is connected, follows in the same way and is treated in [[TR-01]].

**Check on the tiny example.** The five-node graph has 5 edges and the degree sum is 10 (Fact 1). It has two components, 4 nodes in one and 1 in the other, so a connected version would need at least `5 - 1 = 4` edges to join all five nodes, and a tree would use exactly 4.

### What it costs

Reading a graph costs `O(n + m)`: one pass over the edges and one array of `n + 1` numbers. The degree table is built in the same pass. Nothing in this article needs more. The vocabulary matters because it tells you which size is large. A graph with `n = 10^5` and `m = 2 · 10^5` is sparse: an algorithm that costs `O(n + m)` is instant, while one that costs `O(n²)` is `10^10` steps and too slow. [[GR-01.02]] and [[GR-01.03]] return to this when we choose how to store the graph.

### Example problem E1: facts from an edge list

> **Problem.** A graph has `n` nodes and `m` edges, given as pairs `u v`. Loops and repeated pairs may occur. Print four numbers: the number of loops, the number of *extra* copies of repeated pairs (a pair listed three times has two extra copies), the largest degree (a loop adds 2), and the number of isolated nodes.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `5 6` and the edges `1 2`, `2 1`, `1 3`, `3 3`, `3 4`, `1 2`. Sample output: `1 2 4 1`.

The pair `{1, 2}` is listed three times, so two copies are extra. Node 1 has degree 4 (three copies of `1-2` and `1-3`), node 3 has degree 4 as well (`1-3`, the loop counted twice, and `3-4`), and node 5 is isolated.

**Plan.**
1. **Degrees.** One array, as in the snippet.
2. **Loops.** Count edges with `u = v`.
3. **Repeated pairs.** Store each pair as `(smaller, larger)`. Count how often each pair appears. The extra copies are the sum of `count - 1` over all pairs.
4. **Read off the rest.** The largest degree is a maximum over the array, and the isolated nodes are the zeros.

{{code: GR-01/degrees.teach.cpp region=solve}}

The program was compared with a brute-force program that, for every edge, looks back through all the earlier edges for the same pair, and that computes each degree by scanning all the edges. The 1,000 random inputs have 1 to 8 nodes and up to 14 edges, with loops and repeated pairs in many of them. The hand-made inputs include one node and no edges, one loop, a pair listed three times in both directions, a triangle, a star, four nodes with no edges, nodes with only loops, a mix of loops and repeats, and a complete graph on four nodes.

**Cost.** `O(n + m log m)`, since the map takes `log m` per edge.

**Contest version.** Pack each pair into one 64-bit number, for example `1LL * u * (n + 1) + v`, then sort the numbers and count how many are equal to their predecessor. The `1LL` widens the multiplication before it happens; without it, two `int` operands could overflow first. This avoids the map and is shorter.

{{code: GR-01/degrees.contest.cpp region=snippet}}

### Example problem E2: one-way streets

> **Problem.** A city has `n` junctions and `m` one-way streets, each given as `u v`: the street runs from `u` to `v`. Loops are allowed. Print four numbers: the number of *sources* (in-degree 0 and out-degree above 0), the number of *sinks* (out-degree 0 and in-degree above 0), the number of *balanced* junctions (in-degree equals out-degree and is above 0), and the largest value of `out-degree - in-degree` over all junctions.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `4 5` and the streets `1 2`, `1 3`, `3 2`, `3 4`, `4 3`. Sample output: `1 1 2 2`.

Junction 1 is a source (two streets out, none in), junction 2 is a sink, junctions 3 and 4 are balanced, and junction 1 has the largest surplus, 2.

**Plan.**
1. **Two arrays.** `out[u]` and `in[v]`, each raised by one per street.
2. **One pass over the nodes** applies the four tests.
3. **Start the maximum low enough.** The surplus can be negative for every junction, so start it at a very small number, not at 0.

{{code: GR-01/inout.teach.cpp region=solve}}

The program was compared with a brute-force program that scans all the streets for every junction. The random inputs have 1 to 8 junctions and up to 14 streets. The hand-made inputs include a single junction with no street or a loop, one street, a directed triangle, three streets into one junction, three streets out of one junction, a pair of two-way streets, junctions with only loops, and a graph with no street at all.

**Cost.** `O(n + m)`.

**Contest version.** The same arrays and one loop; only the input is read with `scanf`.

{{code: GR-01/inout.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A leaflet shows the roads that exist
> A map shows what is drawn. A graph in a statement is a list of numbers, and the numbers can say things a map would never draw.
>
> | The leaflet shows | The input can also contain |
> |---|---|
> | each road once | the same pair listed twice, or three times |
> | roads that join two different villages | loops, a road from a village to itself |
> | villages laid out in the plane | no picture at all: the layout carries no meaning |
> | a tidy count of villages | nodes that appear in no edge (isolated) or edges that appear in a different order |
> | direction drawn as arrows | direction only in the words of the statement, and sometimes only in the sample |

### Mistakes and misconceptions

> [!watch] Reading "road" as undirected without checking
> If the statement says an edge goes "from `a` to `b`", it is directed. Storing it both ways gives paths that do not exist. Read the sentence, and check the sample.

> [!watch] A loop counted once
> A loop adds 2 to the degree. If you test `u != v` before incrementing, the handshake sum is wrong, and so is every formula built on it.

> [!watch] Assuming the graph is simple
> A repeated pair or a loop that the statement did not rule out will appear in the tests. Check the constraints before you rely on `m <= n(n - 1)/2`.

> [!watch] Mixing up the length of a path
> The length is the number of edges, not the number of nodes. A path through four nodes has length 3. In a weighted graph the length is the sum of the weights, and the "shortest" path by edges can differ from the shortest by weight.

> [!watch] A graph that is not connected
> An algorithm that starts at node 1 sees only node 1's component. Nodes in other components are never reached. Decide whether the task needs every component, and loop over all start nodes if it does ([[GR-02.02]]).

> [!watch] A 32-bit total of weights
> `2 · 10^5` roads of weight `10^9` add up to `2 · 10^14`. Use `long long`.

> [!watch] Calling every graph with `n - 1` edges a tree
> Take 4 nodes and the edges 1-2, 2-3, 3-1. There are `n - 1 = 3` edges, but there is a cycle, and node 4 is alone. The count is only one half of the test. Check as well that the graph is connected, or that it has no cycle.

### Check yourself

**1. Handshake.** A graph has 7 edges and degrees `3, 3, 3, 2, 2, 1`. Is that possible?

<details class="answer">
<summary>Show answer</summary>

The sum is `3 + 3 + 3 + 2 + 2 + 1 = 14`, and twice the edges is `2 × 7 = 14`. The sum matches, and the number of odd degrees (four: three 3s and one 1) is even, so both tests pass. These tests are necessary, not sufficient, but here the answer is yes: the edges `1-2`, `1-3`, `1-4`, `2-3`, `2-5`, `3-6` and `4-5` give the degrees 3, 3, 3, 2, 2, 1 to the nodes 1 to 6.

</details>

**2. Odd corners.** Can a graph have exactly three nodes of odd degree?

<details class="answer">
<summary>Show answer</summary>

No. The degrees add up to `2m`, an even number. The sum of the even degrees is even, so the sum of the odd degrees must also be even. A sum of three odd numbers is odd. So the number of odd-degree nodes is always even.

</details>

**3. Path length.** A path goes through the villages 5, 2, 9, 4. What is its length?

<details class="answer">
<summary>Show answer</summary>

3, the number of roads between the four villages. The length counts edges, not nodes.

</details>

**4. Tree or not?** A graph has 6 nodes and 5 edges. Is it a tree?

<details class="answer">
<summary>Show answer</summary>

Not necessarily. A tree must be connected. A triangle (3 nodes, 3 edges) together with a separate path of three nodes (2 edges) has 6 nodes and 5 edges, but it has a cycle and it is not connected. If you also know the graph is connected, Fact 3 says it is a tree.

</details>

**5. Directed or not?** The statement says: "there are `m` bridges; bridge `i` lets you walk from island `a_i` to island `b_i`". You store each bridge in both directions. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The program finds paths that use a bridge backwards. The count of reachable islands is too large, and a shortest path may be shorter than the real one. The wording "walk from `a_i` to `b_i`" makes the graph directed.

</details>

**6. Sparse or dense?** `n = 5000` and `m = 12,000,000`. Sparse or dense?

<details class="answer">
<summary>Show answer</summary>

Dense. The most edges a simple undirected graph on 5000 nodes can have is `5000 × 4999 / 2`, about `12.5 · 10^6`. So `m` is nearly the maximum: almost every pair of nodes is joined.

</details>

### Variants and extensions

- **Multigraphs.** Some problems allow several roads between the same pair on purpose, and each counts. Then the degree is the number of edges at a node and not the number of different neighbours.
- **Degree sequences.** Given a list of degrees, can a simple graph have them? There is a classical test, but you do not need it to start.
- **Complement graph.** Join exactly the pairs that were not joined. Degrees become `n - 1 - d`.
- **Hypergraphs and multi-edges with labels** appear in rare modelling problems. They are all still nodes and edges at heart.
- **Directed acyclic graphs.** A directed graph with no cycle has a source and a sink. They are treated in [[GR-06]].

### What to practise next

- Continue with [[GR-01.02]]: adjacency lists, the standard way to store a sparse graph.
- Write a program that reads any graph and prints `n`, `m`, the degree sequence and the handshake check. Run it on graphs with loops and repeated edges.
- Take a statement from a contest and write down, before coding, the answers to: directed? weighted? simple? connected? What is the largest `m`?

### Quick recap

- A graph is nodes and edges; `n` and `m` drive the cost, and sparse graphs (`m` about `n`) are the usual case.
- Directed edges go one way; undirected edges go both. The sentence in the statement decides.
- In an undirected graph, count each edge end once. A loop contributes two ends and all degrees sum to `2m`. In a directed graph, indegrees sum to `m` and outdegrees sum to `m`.
- A path's length counts edges (or sums weights). Components are the maximal groups that can reach each other.
- A connected undirected graph on n vertices needs at least `n - 1` edges. At equality it is a tree. Without connectivity the count alone fails. A triangle plus an isolated vertex also has three edges on four vertices.
- Check for loops, repeated edges and isolated nodes before trusting a formula.
