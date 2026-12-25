---
id: GR-01.03
title: "Adjacency matrices"
level: L3
hard: false
prereqs: [GR-01.01]
cues: ["adjacency matrix", "two dimensional array for a graph", "n by n table of edges", "edge test in constant time", "matrix of weights", "infinity for no edge", "dense graph", "bitset rows", "bitset adjacency", "count triangles", "common neighbours", "transitive closure", "reachability matrix", "Warshall", "who can reach whom", "n up to a few thousand", "memory n squared"]
---

> [!story] The departure board
> The station has a big board on the wall, with the towns written along the top and again down the side. A tick in a box means there is a direct train from the town on the left to the town at the top. To find out whether there is a direct train from Bristol to Leeds, you find the Bristol row, run along to the Leeds column, and look at one box. To list every town you can reach from Bristol, you have to read the whole Bristol row, tick or no tick. The board answers "is there a link?" at a glance and takes a lot of wall. For a small country with many links it is perfect. For a big country with few links, most of the wall is blank. That wall is an adjacency matrix.

An **adjacency matrix** stores a graph as a two-dimensional table with one row and one column for each node. The cell `a[u][v]` says whether there is an edge from `u` to `v`, or holds the weight of the edge. It is the opposite of the list in [[GR-01.02]]: the edge test is instant, but the table has `n²` cells whatever the number of edges, and listing the neighbours of a node costs `n`. This article shows when it is the right tool, and how bitsets make it fast.

### The picture: a departure board

> [!picture] Rows, columns and ticks
> One look answers "is there a direct link?". One row is the neighbour list of a town, with all the blanks included.
>
> | On the board | In the program |
> |---|---|
> | the board | `a[n + 1][n + 1]` or `vector<vector<char>>` |
> | row `u`, column `v` | the cell `a[u][v]` |
> | a tick | `1`, or the weight of the edge |
> | an empty box | `0`, or a large "infinity" for a weighted graph |
> | a two-way link | ticks at `a[u][v]` and `a[v][u]`: the board is a mirror image of itself |
> | count the ticks in a row | the degree of the node |
> | read a whole row to list a town's links | `O(n)` to enumerate the neighbours |
> | the wall space | `n²` memory |

![A five by five table of zeros and ones for the graph with roads one-two, one-three, two-three, three-four and four-five. Row three is highlighted.](img/grid.svg)

The trace shows the matrix of the five-node graph from the previous article, with the row sums.

{{trace: GR-01/matrix.trace.md}}

The table equals its own mirror image, because every road runs both ways, and its diagonal is all zeros, because there is no loop. The row sums are the degrees: 2, 2, 3, 2, 1.

### The idea in plain words

**The structure.** A square table `a` of size `(n + 1) × (n + 1)` for nodes `1..n`. For an unweighted graph the cells are `0` or `1`, and `char` or `bool` is enough. For a weighted graph the cell holds the weight, and a special value means "no edge": a very large number for shortest paths, or `-1` or `0` when weights are positive.

**Adding an edge.** Set `a[u][v] = 1` (and `a[v][u] = 1` for an undirected edge). For several roads between the same pair, keep the smallest weight, or the count, according to what the problem needs.

**The questions it answers well.**

- *Is there an edge `u - v`?* One read, `O(1)`.
- *What is the weight of `u - v`?* The same single read.
- *Combine two nodes' neighbourhoods.* Two rows can be compared cell by cell, or, with bitsets, AND-ed 64 columns at a time.

**The questions it answers badly.**

- *List the neighbours of `v`.* Scan the whole row: `O(n)`, even for a node with two neighbours. A traversal that visits every node costs `O(n²)`, against `O(n + m)` for lists.
- *Memory.* `n²` cells. For `n = 5000` that is 25 million bytes as `char`, comfortable. For `n = 10^5` it is `10^10`: impossible.

**When to choose it.**

1. `n` is a few thousand or less, so `n²` memory fits.
2. The graph is dense, or the problem asks for edge tests, matrix-style operations (powers, closure, products) or an all-pairs result such as Floyd–Warshall ([[GR-04]]).
3. The nodes are few and the queries many.

**Bitsets.** Store a yes-or-no row in a `bitset<N>`. To find the common neighbours of u and v, keep columns where both rows have a one. On a library using 64-bit blocks, 3,000 columns occupy 47 blocks because 46 blocks hold only 2,944 bits. The last block has 56 useful bits. Combining blocks can replace many separate cell checks. C++ leaves the storage layout and instruction choice to the implementation.

### A tiny example by hand

Take the matrix above. To count triangles by hand, look for triples of nodes that are all joined.

- Triangle `{1, 2, 3}`: the cells `a[1][2]`, `a[1][3]` and `a[2][3]` are all `1`. Yes.
- Triple `{2, 3, 4}`: `a[2][4]` is `0`. No.
- Triple `{3, 4, 5}`: `a[3][5]` is `0`. No.
- The graph has one triangle, `{1, 2, 3}`.

Now use rows instead. For the edge `1-2`, the common neighbours are the positions where row 1 and row 2 both have a tick: row 1 is `0 1 1 0 0`, row 2 is `1 0 1 0 0`. Only column 3 is ticked in both, so one common neighbour, node 3, and so one triangle contains the edge `1-2`.

### The precise version

Building the matrix and answering an edge test:

{{code: GR-01/snippets.cpp region=adj-matrix}}

Rules to remember:

1. **Size** `(n + 1) × (n + 1)` for 1-based nodes. A `char` cell is one byte; `vector<bool>` is smaller but slower.
2. **Decide what a diagonal entry means.** A simple graph has no self-loops, so its adjacency diagonal is zero. If a journey of zero steps counts, set the reachability diagonal to one. If at least one step is required, start with actual edges and let cycles establish self-reachability.
3. **For weights, choose "no edge" carefully.** Use `INF = 1e18` (or `1e9` with care about overflow when adding two of them) when you will take minima. Use `0` only if weights are positive and you will not take minima.
4. **Repeated edges.** Decide: keep the minimum weight, add the counts, or keep one.
5. **A global matrix is zeroed once.** Between test cases, clear the `n + 1` rows and columns you used, not the whole array.
6. **Use** `bitset` **rows** when the loop is over columns. `row[u] & row[v]` is the common neighbourhood, `.count()` its size.

### Why it works

**In one breath.** A matrix is the complete answer to every "is there an edge" question, laid out in advance, so the answer is a read and not a search.

**The full argument.** Two facts need a proof.

*Triangles from edges.* For an edge `u - v`, the number of nodes `w` joined to both is `|N(u) ∩ N(v)|`. Each such `w` closes a triangle `{u, v, w}` that contains the edge `u - v`. Conversely each triangle containing `u - v` has exactly one third node. So `|N(u) ∩ N(v)|` is the number of triangles through that edge. A triangle has three edges, so summing `|N(u) ∩ N(v)|` over all edges counts every triangle three times. Divide by 3.

*Closure by stopovers (Warshall).* Let `R_k[i][j]` mean "there is a walk from `i` to `j` whose intermediate nodes all have numbers below `k`" (with `R_0[i][j]` meaning "`i = j` or there is an edge `i → j`"). Then `R_{k+1}[i][j] = R_k[i][j] or (R_k[i][k] and R_k[k][j])`. For the walk that uses the node `k` as an intermediate stopover, split it at the first visit to `k`: the part before reaches `k` using stopovers below `k`, the part after leaves `k` the same way. (A walk that visits `k` several times can be cut to the first and last visits without losing anything.) By induction on `k`, after the outer loop over `k = 0..n-1` the cell says whether any walk exists. The loop over `k` must be the outermost, so that each pass has the previous stopovers ready.

*The bitset version.* The inner loop over `j` does `reach[i][j] |= reach[k][j]` for every `j`, exactly when `reach[i][k]` is true. That is the OR of row `k` into row `i`. With bitset rows, one OR is `n / 64` word operations.

**Check on the tiny example.** The edge `1-2` has one common neighbour, edge `1-3` has one (node 2), `2-3` has one (node 1), and the edges `3-4`, `4-5` have none. The sum is 3, and `3 / 3 = 1` triangle.

### What it costs

A plain matrix stores n² cells. Initialising it and reading the edges costs `O(n² + m)`. Testing a single edge takes constant time. Listing neighbours can require scanning n cells.

For packed rows, call the number of machine words per row B. With a width chosen for n columns, B is n divided by the word size, rounded up. Intersecting rows for m edges costs `O(mB)` word operations and the closure loop takes `O(n²B)` in the worst case. The triangle program below fixes its width at 3,000 even on small inputs, so budget for that full row. Packing changes how many columns you process together. With a fixed word size, the worst-case dense closure is still cubic.

{{code: GR-01/tri.run.md}}

For 300 nodes the triple loop reads 2.7 million cells and the bitset version touches 66,840 words, about forty times fewer, and both find the same 117,933 triangles.

{{code: GR-01/closure.run.md}}

For 200 nodes the triple loop does 8 million cell tests whatever the graph, while the bitset version does at most one row OR per pair `(k, i)` with a tick, from 434 to 14,913 ORs of four words each, and the answers agree.

### Example problem E1: counting triangles

> **Problem.** An undirected graph has `n` nodes and `m` edges (`3 <= n <= 300`; no loops, no repeated pairs). Count the triples of nodes that are all joined to each other.
>
> Sample input: `5 7` and the edges `1 2`, `1 3`, `2 3`, `3 4`, `3 5`, `4 5`, `1 5`. Sample output: `3`.

The triangles are `{1, 2, 3}`, `{3, 4, 5}` and `{1, 3, 5}`.

**Plan.**
1. **Matrix.** Mark both `a[u][v]` and `a[v][u]`.
2. **Triple loop.** For `i < j < k`, count the triple if all three cells are set. To save time, look for `k` only when `a[i][j]` is set.

{{code: GR-01/triangles.teach.cpp region=solve}}

The program was compared with a brute-force program that stores the edges in a set and tests every triple. The random inputs have 3 to 10 nodes and an edge density from 0 to 100 per cent. The hand-made inputs include three nodes with no edge, a triangle, a four-cycle, the complete graph on four nodes, two triangles that share a node, the complete graph on 300 nodes (4,455,100 triangles), a path of 300 nodes and a random graph of 300 nodes with about 30 per cent of the edges.

**Cost.** `O(n³)` in the worst case. For `n = 300` that is a few million steps.

**Contest version.** Store each row as a bitset. For every edge `(u, v)`, the common neighbours are `row[u] & row[v]`. Add up their counts, and divide the total by 3. This handles `n` of a few thousand.

{{code: GR-01/triangles.contest.cpp region=snippet}}

### Example problem E2: who can reach whom

> **Problem.** A directed graph has `n` nodes and `m` one-way roads (`1 <= n <= 200`, loops allowed). Answer `q` queries `a b` (`q <= 10^5`): can you get from `a` to `b` by following roads? A node can always reach itself.
>
> Sample input: `5 6 4`, the roads `1 2`, `2 3`, `3 4`, `4 5`, `5 3`, `1 1`, and the queries `1 4`, `4 3`, `5 1`, `2 1`. Sample output: `YES`, `YES`, `NO`, `NO`.

Node 1 reaches 4 through 2 and 3. Node 4 reaches 3 through 5. Nobody reaches node 1 except itself.

**Plan.**
1. **Matrix of one-step links**, with the diagonal set (a node reaches itself).
2. **Stopovers.** For `k` from 1 to `n`, for every `i` and `j`: if `i` reaches `k` and `k` reaches `j`, set `i` reaches `j`.
3. **Answer each query by one look.**

{{code: GR-01/closure.teach.cpp region=solve}}

The program was compared with a brute-force program that runs a depth-first search for every query. The random inputs have 1 to 8 nodes, up to 40 per cent of the possible one-way roads and up to 12 queries. The hand-made inputs include one node with and without a loop, a three-node line with queries in both directions, a three-cycle, a graph with no edge, a path of five nodes with queries against the direction of the roads, a chain of 200 nodes and a random graph of 200 nodes with 60 queries.

**Cost.** `O(n³) = 8 · 10^6` for `n = 200`, then `O(1)` per query.

**Contest version.** Rows as bitsets. For each stopover `k`, every node `i` that reaches `k` ORs the row of `k` into its own row.

{{code: GR-01/closure.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The board is as wide as the country
> The wall is only as large as the number of towns squared. A program has a fixed budget of memory, and one big country is enough to break it.
>
> | The board says | The program must also handle |
> |---|---|
> | a tick is a tick | a weighted graph needs a value for "no edge" that survives `min` and addition |
> | the board is symmetric because the trains run both ways | a directed graph makes it asymmetric: both `a[u][v]` and `a[v][u]` are separate facts |
> | any town can be added | `n` is fixed at the start; the size is `n²` however few links exist |
> | reading a row is quick | for 10^5 towns even one row is 10^5 cells, and the table cannot exist |
> | blanks cost nothing | blanks cost the same as ticks: one cell each |

### Mistakes and misconceptions

> [!watch] A matrix for `n = 10^5`
> The table needs `10^10` cells. Count `n²` before choosing the matrix, and use lists when `n` is large.

> [!watch] Setting only one half
> `a[u][v] = 1` without `a[v][u] = 1` gives a directed graph. The row sums are then out-degrees, and the mirror property is lost.

> [!watch] An infinity that overflows
> With `INF = INT_MAX`, `INF + INF` overflows and turns negative, which then wins a minimum. Use `1e9` and cap sums, or `long long` with `1e18`.

> [!watch] The loop order of the stopover method
> The stopover `k` must be the *outer* loop. With `i` or `j` outside, the method misses walks that need several stopovers in a particular order.

> [!watch] Forgetting the diagonal
> If a node must reach itself, set `a[v][v] = 1` before the closure. For degrees and triangles, leave it at `0`.

> [!watch] Stale entries between test cases
> The first test has the road 1–2, the second one has no roads. A global matrix still contains the 1 from before, and the second test reports a road. Your sample has one test, so all looks well. At the start of each test, set the first `n + 1` rows and columns to zero.

> [!watch] Writing 0 for "no road" in a table of weights
> The roads 1-2 (weight 5) and 2-3 (weight 4) give the distance 9 from 1 to 3. If the empty cell `d[1][3]` contains 0, the minimum keeps this 0, as if there were a free road. Fill the table with a large value first, and put 0 only on the diagonal.

### Check yourself

**Which road did the matrix forget?** Two buses run from 1 to 2, taking 9 and 4 minutes. A third goes from 2 to 3 in 0 minutes. A matrix starts at zero and stores the last time read. Reverse the first two input lines. Should the best trip change?

<details class="answer">
<summary>Show the reasoning</summary>

It still takes 4 minutes, yet the last entry for the first leg now says 9. For minimum travel time, keep the smaller time and reserve a separate value for “no road”. Zero is a valid travel time here. If the question asks how many services run, even the minimum loses information. Decide what a cell must remember before writing the input loop.

</details>

**1. Memory.** How much memory does a `char` matrix for `n = 4000` use, and a bitset matrix?

<details class="answer">
<summary>Show answer</summary>

`4000² = 16 · 10^6` bytes, 16 MB, for `char`. As bitsets, one bit per cell: `16 · 10^6 / 8 = 2 · 10^6` bytes, 2 MB.

</details>

**2. Degree.** How do you read the degree of node 7 from the matrix, and how does that change for a directed graph?

<details class="answer">
<summary>Show answer</summary>

Add up row 7. For an undirected graph that is the degree. For a directed graph row 7 gives the out-degree and column 7 the in-degree.

</details>

**3. The cube.** The triple loop for triangles runs `i < j < k`. How many triples is that for `n = 300`?

<details class="answer">
<summary>Show answer</summary>

`C(300, 3) = 4,455,100`. That is why the loop is cheap for 300 nodes, and why it is hopeless for 30,000.

</details>

**4. Why divide by 3?** The bitset version adds `|row[u] & row[v]|` over all edges and divides by 3. Why 3?

<details class="answer">
<summary>Show answer</summary>

A triangle has three edges, and each edge sees the third node as a common neighbour. So every triangle is counted once for each of its three edges.

</details>

**5. Closure order.** In the stopover method, what happens with the loop order `i`, `j`, `k`, with `k` innermost?

<details class="answer">
<summary>Show answer</summary>

It computes only one step: whether some `k` links `i` to `j` through the *original* edges. Longer walks need the table to be updated for earlier stopovers before the later ones are tried, so `k` must be outermost.

</details>

**6. Choose.** `n = 10^5`, `m = 2 · 10^5`, and `10^5` edge queries. Lists or matrix?

<details class="answer">
<summary>Show answer</summary>

Lists, since the matrix would need `10^10` cells. For the edge queries, sort each list and use binary search, or keep the edges in a hash set. Each query then costs `O(log n)` or `O(1)`.

</details>

### Variants and extensions

- **Matrix power.** The cell `(u, v)` of `A^k` counts walks of length `k` from `u` to `v`. Fast exponentiation of the matrix answers "how many walks" questions for small `n` and huge `k`.
- **Weighted matrix and Floyd–Warshall.** Replace OR by `min` and AND by `+`, and the same three loops give all shortest distances ([[GR-04]]).
- **Complement.** In a dense graph, store the *missing* edges instead of the present ones when the missing ones are few.
- **Bitset speed-ups** also help counting common neighbours, finding cliques of small graphs and similar all-pairs jobs.
- **Row as a mask.** For `n <= 20` or so, a row is a single integer, and subsets of nodes are masks, as in [[BITS-02]].

### What to practise next

- Continue with [[GR-01.04]]: the edge list, the simplest storage of all, and how to turn it into the other forms.
- Time the triple loop against the bitset version on a random graph of 1500 nodes.
- Read a Floyd–Warshall implementation and spot the stopover loop that you have seen.

### Quick recap

- The matrix `a[u][v]` holds the edge (or its weight); the edge test is one read.
- It costs `n²` memory, and listing neighbours costs `O(n)`; choose it when `n` is a few thousand or less.
- For a simple undirected graph the binary matrix is symmetric and its row sums give degrees. A single bit cannot count repeated edges or the two ends of a self-loop.
- Packed rows can compare many columns in one operation. Include the final partial word when estimating work.
- Common neighbours of an edge close triangles; the stopover loop (outermost `k`) gives reachability.
- Use a safe "infinity" for missing weights and clear the part you used between test cases.
