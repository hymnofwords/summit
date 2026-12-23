---
id: GR-01.04
title: "Edge lists"
level: L3
hard: false
prereqs: [GR-01.01, GR-01.02]
cues: ["edge list", "list of edges", "store edges as triples", "sort edges by weight", "edges as input order", "compressed rows", "CSR", "counting sort", "convert edge list to adjacency list", "flat arrays for a graph", "cheapest of repeated edges", "normalise an undirected edge", "sort and unique edges", "edge index", "first of each group after sorting", "graph with 10^6 edges", "memory efficient graph"]
---

> [!story] The ledger of handshakes
> At the end of a village party, the organiser has a ledger with one line for every handshake: two numbers, the guests who shook hands. The ledger is easy to keep and easy to read: she writes a line each time. It is awkward for one kind of question. To find everyone who shook hands with guest 17, she must read every line in the book. But for other questions the ledger is exactly right: to find the longest handshake of the evening she sorts the lines by their duration, and to see whether any pair shook hands twice she sorts by guest numbers and looks for equal neighbours. Later, if she needs to answer many questions about single guests, she copies the ledger onto cards, one per guest. That is the whole story of the edge list.

An **edge list** stores a graph as a plain list of its edges: `(u, v)` for an unweighted graph, `(u, v, w)` for a weighted one. It is what the input gives you, the shortest thing to store, and the right form whenever the algorithm works on *edges* rather than on *nodes*: sorting edges by weight, scanning all edges once, removing duplicates. When the algorithm needs the neighbours of a node, you convert the edge list into the lists of [[GR-01.02]], or into compressed rows, which this article shows.

### The picture: a ledger and a card index

> [!picture] From ledger to rows
> The ledger is in the order of the events. To answer a question about one node, copy it into a card index first, which can be done in two passes without any sorting.
>
> | In the ledger | In the program |
> |---|---|
> | one line per handshake | one `struct Edge { int u, v, w; }` in a `vector<Edge>` |
> | the order of the evening | the order of the input; any order is allowed |
> | sort by duration | `sort` with a comparison on `w` |
> | "did the same pair shake twice?" | sort by `(min(u,v), max(u,v))`, look at neighbours in the sorted list |
> | count the handshakes of each guest | `degree[u]++` in one pass |
> | copy onto cards, one per guest | build adjacency lists or compressed rows |
> | a card's place in the index | `start[v]`: where the entries of `v` begin |

![A ledger of six one-way edges, and below it the start array 0, 2, 3, 6, 6 and the target array 2, 3, 4, 1, 4, 2. Node three owns places three, four and five.](img/ledger.svg)

The trace turns a ledger of six directed edges into **compressed rows** in three steps: count the edges leaving each node, turn the counts into start positions by running totals, and drop each edge into the next free place of its node.

{{trace: GR-01/rows.trace.md}}

After step 2, `start[3] = 3` and `start[4] = 6`, so the neighbours of node 3 are in the places 3, 4 and 5 of the `target` array: `1, 4, 2`, in the order the edges were given. No `vector` per node was needed; there are only two flat arrays.

### The idea in plain words

**The edge list itself.** A `vector` of edges. Adding an edge is a `push_back`. The memory is `m` triples. Order does not matter unless you choose to sort.

**What it is good at.**

- *Sorting by weight.* One `sort` call. This is the first step of Kruskal's algorithm for minimum spanning trees ([[GR-05]]).
- *One pass over every edge.* Bellman–Ford repeats such a pass; many counting problems need one.
- *Removing duplicates and loops.* Normalise each undirected edge to `(min, max)`, sort, and compare neighbours.
- *Feeding a union-find structure* edge by edge ([[DS-06]]).

**What it is bad at.** Anything about a single node: "who are the neighbours of `v`?" needs a pass over all `m` edges.

**Converting to adjacency lists.** Allocate `n + 1` vectors and push each edge, as in [[GR-01.02]]. Simple, but a million tiny vectors cost time to allocate and spread across memory.

**Converting to compressed rows (CSR).** Use two flat arrays. `start[v]` is the first place of node `v` in the array `target`, and the neighbours of `v` are `target[start[v] .. start[v + 1] - 1]`. Build it with counting sort:

1. *Count.* `start[u + 1]` becomes the number of edges leaving `u`.
2. *Add up.* A running total turns counts into starting positions; now `start[v]` is the number of edges whose tail is smaller than `v`.
3. *Place.* Keep a copy `next` of `start`. For each edge in input order, write its target at `next[u]` and increase `next[u]`.

Every edge goes to its own place, edges of the same node stay in input order, and the whole job takes two passes over the edges and one over the nodes.

**Why bother?** CSR uses less memory than `vector<vector<int>>`, since there is no per-vector overhead and no scattered allocation, and it walks faster. It is the version to use when `n` and `m` are in the millions or the time limit is tight. For ordinary limits, `vector<vector<int>>` is fine.

### A tiny example by hand

Directed edges in input order: `3→1`, `1→2`, `3→4`, `1→3`, `2→4`, `3→2`; four nodes.

- Out-degrees: node 1 has two edges, node 2 has one, node 3 has three, node 4 has none: `2, 1, 3, 0`.
- Running totals give the starts: `start = [0, 2, 3, 6, 6]` for nodes 1, 2, 3, 4 and the end.
- Place the edges: `3→1` goes to place 3 (the first free place of node 3), `1→2` to place 0, `3→4` to place 4, `1→3` to place 1, `2→4` to place 2, `3→2` to place 5. The array is `2 3 4 1 4 2`.
- Node 3 owns places 3 to 5: its neighbours are `1, 4, 2`, which is the order of its edges in the ledger.

### The precise version

The edge list type, with the sort that is half of what an edge list is for:

{{code: GR-01/snippets.cpp region=edge-list}}

And the compressed rows, which is also the solution part of the first example below. Study the three loops: count, add up, place.

{{code: GR-01/csr.teach.cpp region=solve}}

Rules to remember:

1. `start` **has** `n + 2` **entries** for nodes numbered from 1, so that `start[v + 1]` is valid for `v = n`.
2. **Count into** `u + 1`**, then add up.** That way `start[v]` is where node `v` begins and `start[v + 1]` is where it ends.
3. **Copy** `start` **before placing.** The placement loop advances a pointer per node, and the original starts are needed to read the rows afterwards.
4. **For an undirected graph** add both `u → v` and `v → u` to the edge list before counting, or count both ends.
5. **Normalise before comparing.** For an undirected edge use `(min(u, v), max(u, v))` as the key.
6. **Keep the edge index** if you need to find the weight or a "used" flag later: store `(neighbour, index)` instead of the neighbour alone.

### Why it works

**In one breath.** Counting sort puts every edge at a place determined by how many edges come before it, so places never collide and nothing needs to be compared.

**The full argument.** After step 2, `start[v]` equals the number of edges whose tail is less than `v`. These edges will occupy places `0 .. start[v] - 1`, because every edge with a smaller tail goes before every edge with tail `v`. The edges with tail `v` are `start[v + 1] - start[v]` in number and they fill the places `start[v] .. start[v + 1] - 1`.

The pointer `next[v]` starts at `start[v]` and rises by one per edge placed at `v`. So it is always inside `[start[v], start[v + 1])` until the last edge of `v` is placed, and the first edge goes to `start[v]`, the second to `start[v] + 1`, and so on. Two edges never get the same place: edges of different tails are in different blocks, and edges of the same tail get different values of `next`. The edges of each node are in input order, so the placement is *stable*.

For the second claim, grouping repeated pairs, sort the triples `(a, b, w)` with `a ≤ b`. Equal pairs `(a, b)` form a contiguous block, since the sort compares `a` first and `b` second. Within a block the weights are in increasing order, so the first element is the cheapest. Taking the first of each block gives the cheapest road of every pair.

**Check on the tiny example.** The placement gives 6 different places `0..5` to the six edges, as a table of the trace shows, and the places of node 3 are exactly `start[3] = 3` up to `start[4] - 1 = 5`.

### What it costs

The edge list needs `m` triples and builds in `O(m)`. Sorting it costs `O(m log m)`. Converting to compressed rows costs `O(n + m)`, with no log. The table compares lists with a matrix on random graphs of 1,000 nodes, to show what an edge list has to be converted to.

{{code: GR-01/reps.run.md}}

The lists use memory proportional to the number of edges (4,000 entries for 2,000 edges, and an edge list would hold 2,000 triples), while the matrix always uses a million cells. Listing the neighbours of a node costs its degree with lists (4 on average at 2,000 edges, 400 at 200,000) and always 1,000 with a matrix. The edge test is one read with a matrix and a scan of about half a list otherwise: 2.3 steps in the sparse graph, about 200 in the dense one. The edge list on its own is not in the table: it has no way to find the neighbours of a node without reading all the edges.

### Example problem E1: neighbour lists from an edge list

> **Problem.** A directed graph has `n` nodes and `m` edges, given in input order (`1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`). For every node print its out-degree and then its targets in the order the edges were given.
>
> Sample input: `4 6` and the edges `3 1`, `1 2`, `3 4`, `1 3`, `2 4`, `3 2`. Sample output: four lines: `2 2 3`, `1 4`, `3 1 4 2`, `0`.

**Plan.** Build compressed rows by counting sort, then print each node's block. The code is the region shown above.

{{code: GR-01/csr.teach.cpp region=solve}}

The program was compared with a brute-force program that keeps a `vector<vector<int>>` and pushes each edge. The random inputs have 1 to 8 nodes and up to 14 edges, with loops and repeated pairs. The hand-made inputs include one node with no edge and with a loop, three nodes and no edge, repeated edges from one node, four edges all into node 1, all edges leaving node 5, and two nodes with edges in both directions.

**Cost.** `O(n + m)`.

**Contest version.** The same three loops, with `scanf` and one output string.

{{code: GR-01/csr.contest.cpp region=snippet}}

### Example problem E2: the cheapest copy of each road

> **Problem.** `n` towns and `m` roads, road `i` joining `u` and `v` with weight `w` (`1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`, `1 <= w <= 10^9`). Loops are to be ignored. Several roads can join the same pair, in either order of the ends. Print the number of different pairs that have a road, and the total weight of the cheapest road of each of them.
>
> Sample input: `4 5` and the roads `1 2 5`, `2 1 4`, `3 4 7`, `3 4 9`, `4 4 1`. Sample output: `2 11`.

The pair `{1, 2}` has roads of weight 5 and 4, so its cheapest is 4. The pair `{3, 4}` has 7 and 9, so 7. The loop `4 4` is ignored. `4 + 7 = 11`.

**Plan.**
1. **Normalise.** Store each road as `(smaller end, larger end, weight)`, skipping loops.
2. **Sort.** The array sorts by pair first, then by weight.
3. **Take the first of each pair.** An entry is the first of its group when it differs from the previous entry in `(a, b)`.

{{code: GR-01/cheapest.teach.cpp region=solve}}

The program was compared with a brute-force program that, for every pair of towns, scans all the roads. The random inputs have 1 to 6 towns, up to 13 roads, and weights up to 3, up to 20 or up to `10^9`. The hand-made inputs include one town with no road, a loop only, three roads on the pair `{1, 2}` listed in both directions, a triangle of roads of weight `10^9`, repeated roads with loops, and several equal weights.

**Cost.** `O(m log m)`.

**Contest version.** Suppose the first road costs 9. Reading `cheapest[key]` before checking whether the key exists would insert a zero. Taking the minimum of 0 and 9 would then invent a free road. Use `find` first. Store the first price unchanged and minimise only on later visits. With average constant-time hash operations this takes expected linear time. Sorting gives a more predictable worst-case bound.

{{code: GR-01/cheapest.contest.cpp region=snippet}}

Both are fine. The sort keeps the whole list for later use, the map answers faster but is harder to extend, and on adversarial input a hash map can be slow, so sorting is the safer default.

### Where the picture breaks

> [!picture] The organiser can read a ledger at a glance
> She spots patterns by eye. A program sees one line at a time.
>
> | The ledger says | The program must also handle |
> |---|---|
> | each handshake is one line | for an undirected graph the same pair may be listed as `u v` and as `v u`; normalise before comparing |
> | the order of lines tells a story | any order is valid; do not rely on it unless the statement does |
> | copying to cards is quick | it is two passes with a correct `start` array, and one off-by-one ruins every row |
> | one card per guest | a node with no edge still needs an (empty) place: `start[v] == start[v + 1]` |
> | the book fits on a desk | a big ledger of triples (`m` = millions) needs space for all m records, and sorting them takes `O(m log m)` comparisons |

### Mistakes and misconceptions

> [!watch] Off by one in the `start` array
> Counting into `start[u]` instead of `start[u + 1]` shifts every row by one place. Count into `u + 1`, so that after adding up `start[v]` is the beginning of `v`.

> [!watch] Placing without a copy of `start`
> If the placement loop uses `start[u]++` directly, the array no longer holds the starts at the end. Use a separate `next` array, or restore `start` afterwards.

> [!watch] An undirected pair in two orders
> The roads `1 2` and `2 1` are the same pair. Comparing them without `(min, max)` counts them as different.

> [!watch] Sorting by weight only
> If a later step needs the pair order, a sort by `w` alone destroys it. Sort by the key you will use next, or keep the edge index.

> [!watch] Loops hiding in the data
> A road `4 4` is not an edge between two different towns. Decide, per the statement, whether to skip it, and do so before grouping.

> [!watch] `unordered_map` with a poor hash
> On some judges adversarial keys make a hash map slow. A sort of packed 64-bit keys has no such risk.

> [!watch] Losing the input number of a road
> After sorting by weight, the first entry is no longer the first road of the input. If the answer asks for the **numbers** of the chosen roads, you print the places in the sorted list. The total weight is right, and the judge still says no. Store the index in each entry before sorting.

### Check yourself

**1. Rows.** `start = [0, 3, 3, 5, 9]` for four nodes and nine edges. How many edges leave node 2, and which places hold them?

<details class="answer">
<summary>Show answer</summary>

None. Node 2 owns the places from `start[2] = 3` up to `start[3] - 1 = 2`, an empty range. Its out-degree is `start[3] - start[2] = 0`.

</details>

**2. Placement.** With `start = [0, 2, 3, 6, 6]`, where does the next edge leaving node 1 go if one has been placed already?

<details class="answer">
<summary>Show answer</summary>

To place 1. The first edge of node 1 took place 0 (`start[1]`), and the pointer for node 1 is now 1.

</details>

**3. Undirected.** An undirected graph has 5 edges. How many entries does the compressed-rows array have?

<details class="answer">
<summary>Show answer</summary>

10. Each edge is stored in both directions, once in each end's block.

</details>

**4. Group.** A teammate claims to have sorted these triples: `(1,2,4)`, `(1,2,6)`, `(1,3,5)`, `(2,3,7)`, `(2,3,2)`. Is it a valid input for "take the first of each group"?

<details class="answer">
<summary>Show answer</summary>

Not as it stands: the last two entries `(2,3,7)`, `(2,3,2)` are in the wrong weight order, so the first of the group is not the cheapest. A correct sort would give `(2,3,2)` before `(2,3,7)`. The groups themselves are contiguous, which is what the grouping needs; the weight order inside needs the sort to compare the weight as the third key.

</details>

**5. Cost.** For `n = 10^6` and `m = 10^6`, how does building compressed rows compare with building `vector<vector<int>>`?

<details class="answer">
<summary>Show answer</summary>

Both are `O(n + m)`. The rows need two flat arrays and make no allocation per node, so they are faster and use less memory. The `vector<vector<int>>` makes a million small allocations and keeps a 24-byte header for each.

</details>

**6. Pick.** You must sort the roads by weight and process them in order, and never look at neighbours. Which form?

<details class="answer">
<summary>Show answer</summary>

The edge list. A `vector<Edge>` and one `sort` do it. Converting to lists or rows would be wasted work.

</details>

### Variants and extensions

- **Radix or counting sort for weights.** When weights are small integers, a counting sort on the weight avoids the `log`.
- **Edge indices in the rows.** Store the index of the edge at each place of `target`, to find its weight or mark it used. Flow algorithms use this for the "reverse edge" trick.
- **Rows by both ends.** For a directed graph, build one set of rows by tail and another by head, to answer "who points at `v`?".
- **Dynamic graphs.** If edges are added over time, a linked list in arrays (`head`, `next`, `to`) allows `O(1)` insertion at the cost of a slower walk.
- **Deduplication with a set.** For a small graph, a `set` of normalised pairs removes repeats in one line.

### What to practise next

- Continue with [[GR-01.05]]: graphs that are never stored, because a rule produces the neighbours.
- Write the counting-sort build from memory and test it on the six-edge example.
- Read the Kruskal algorithm ([[GR-05]]) when you get there: you have already met its first two steps.

### Quick recap

- An edge list keeps one record per edge, such as `(u, v, w)`. It is convenient when the next operation is sorting all roads by cost.
- In an unsorted list without an index, even certifying that a vertex has no neighbours takes a full scan. Grouping edges by their start and storing offsets avoids repeated scans.
- Compressed rows come from counting: count by tail, add up for starts, place each edge at its node's next free place.
- For the cheapest road per undirected pair, put the smaller endpoint first. Sort by both endpoints and then by increasing weight before taking the first of each group.
- Pick the form by the question: edges (list), neighbours (lists or rows), edge test on a small graph (matrix).
