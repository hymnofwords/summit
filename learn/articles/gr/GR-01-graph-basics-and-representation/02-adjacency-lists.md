---
id: GR-01.02
title: "Adjacency lists"
level: L3
hard: false
prereqs: [GR-01.01]
cues: ["adjacency list", "adjacency map", "hash set of neighbours", "vector of vectors", "store a graph", "neighbours of a node", "iterate over neighbours", "weighted adjacency list", "pair of neighbour and weight", "directed adjacency list", "undirected edge stored twice", "sparse graph representation", "O(n + m) memory", "friends of friends", "two steps away", "stamp array instead of clearing", "build a graph from edges", "reverse edge", "adjacency list of pairs"]
---

> [!story] The contact cards
> Dev runs the neighbourhood watch, and he keeps one index card for every house. On each card he writes the numbers of the houses next door that he can phone. To warn the neighbours of house 3 he reads card 3 and starts calling, and he never looks at any other card. The pile of cards is thin because each card holds only the few numbers that matter. If he tried instead to keep a huge sheet with a tick for every pair of houses in the village, most of the sheet would be empty ticks and the sheet would not fit on his desk. A card per node, listing only the neighbours: that is an adjacency list.

An **adjacency list** stores a graph as one list per node, and the list of node `v` holds exactly the neighbours of `v`. It is the default way to store a graph in a contest. It uses memory proportional to `n + m`, it lets you visit the neighbours of a node in time proportional to how many there are, and it is the structure behind every traversal in [[GR-02]]. This article shows how to build it, how to use it with weights and directions, and the one thing it does badly.

### The picture: a card for every node

> [!picture] One card per house
> The pile of cards is the whole graph. A card is the list of its node.
>
> | In the neighbourhood | In the program |
> |---|---|
> | the pile of cards | `vector<vector<int>> adj` |
> | the card of house `v` | `adj[v]` |
> | a number written on the card | one neighbour: an entry in the list |
> | the number of entries on a card | the degree of the node |
> | a road between houses 3 and 5 | `5` on card 3 and `3` on card 5: written twice |
> | "phone the neighbours of 3" | `for (int w : adj[3])` |
> | a note "takes 7 minutes" next to a number | a pair `(neighbour, weight)` |

![Five cards, one per node. Card three lists one, two and four and is highlighted. The total number of entries is ten, twice the five roads.](img/contacts.svg)

The trace builds the cards for a five-node graph one road at a time. Each road is written on two cards.

{{trace: GR-01/adjlist.trace.md}}

After the last edge the cards hold 10 entries for 5 roads. Reading the neighbours of node 3 means reading its card: three entries. No other card is touched.

### The idea in plain words

**The structure.** An array of lists, indexed by node. In C++ it is `vector<vector<int>> adj(n + 1)` for nodes `1..n`. The inner vectors start empty and grow as edges arrive.

**Adding an edge.** For an undirected edge `u - v`, append `v` to `adj[u]` and `u` to `adj[v]`. For a directed edge `u → v`, append `v` to `adj[u]` only. For a weighted graph, append the pair `(v, w)` instead of `v`.

**Visiting the neighbours of** `v`. A loop over `adj[v]`. The cost is `deg(v)`, the number of entries, and nothing else. This is the reason the list wins on sparse graphs: a node with 3 neighbours costs 3, whether the graph has a thousand nodes or a million.

**Memory.** An undirected edge is stored twice, once in each endpoint's list; a directed edge is stored once, at its tail. So the lists contain `2m` entries for an undirected graph and `m` for a directed graph, plus `n + 1` vector objects. Either way the space is `O(n + m)`. For `n = 10^5` and `m = 2 · 10^5`, the undirected lists hold half a million node numbers; a square matrix would need ten billion cells.

**What it does badly.** The list cannot answer "is there an edge between `u` and `v`?" in constant time. You have to scan `adj[u]` (or `adj[v]`, whichever is shorter) until you find it or reach the end. That costs `O(deg)`. If a problem asks this question many times on a dense graph, the matrix of [[GR-01.03]] or a sorted list with binary search is the better tool.

**A middle option: a hash set per node.** If the graph is sparse but you still ask many edge-existence questions, store each node's neighbours in an `unordered_set<int>`. Then `edge(u, v)` is an expected `O(1)` lookup, while listing all neighbours still takes time proportional to the degree. The total number of stored neighbours is `O(n + m)`, but hash tables use more memory than vectors and their lookup can take `O(deg(u))` in the worst case. They also do not keep a useful order. This trade-off is the adjacency-map representation: use it when fast membership matters and its memory and worst-case behavior fit the problem. For ordinary contest graph work, a vector list is usually simpler; for a small dense graph, the matrix is predictable.

**Order.** The neighbours of a node appear in the order the edges were read. If a problem needs them sorted (the lexicographically smallest path, a merge of two lists), call `sort` on each list once after reading. If repeated edges must collapse to one, sort and then `unique`.

**Many tiny passes use the same lists.** A traversal that starts at every node, as [[GR-02.02]] does, visits each list once. The total cost of one such pass over a graph is `O(n + m)`, because the lists have `2m` entries in all.

### A tiny example by hand

Five houses, roads `1-2`, `1-3`, `2-3`, `3-4`, `4-5`.

- After `1-2`: card 1 is `[2]`, card 2 is `[1]`.
- After `1-3`: card 1 is `[2, 3]`, card 3 is `[1]`.
- After `2-3`: card 2 is `[1, 3]`, card 3 is `[1, 2]`.
- After `3-4` and `4-5`: card 3 is `[1, 2, 4]`, card 4 is `[3, 5]`, card 5 is `[4]`.

How many houses are two steps away from house 1? Its neighbours are 2 and 3. House 2's card gives 1 and 3. House 3's card gives 1, 2 and 4. The new houses are only house 4 (house 1 is the start, houses 2 and 3 are direct neighbours). So one house is exactly two steps away.

### The precise version

The code below builds lists for a weighted graph, directed or not. Dropping the weight gives the plain version.

{{code: GR-01/snippets.cpp region=adj-list}}

Rules to remember:

1. **Size** `n + 1` for nodes numbered from 1. Size `n` is a crash waiting at node `n`.
2. **Write the reverse edge** for an undirected graph. Forgetting it is the most common bug, and the symptom is a traversal that reaches half of what it should.
3. **Loop by reference or by value of a small type.** `for (int w : adj[v])` copies an `int`, which is fine. Pass the whole `adj` by `const &` to functions, never by value.
4. **Do not modify** `adj[v]` **while looping over it.** Even if the vector has spare capacity, `push_back` invalidates the end iterator saved by the range-for. Collect new neighbours separately and append them after the loop.
5. **Do not search a list inside a loop** (`find(adj[u]...)`) unless the lists are short. It turns an `O(n + m)` pass into `O(n · deg)`.
6. **Clear or rebuild for every test case.** A global `adj` left from the last case adds old edges to the new graph.

### Why it works

**In one breath.** The lists hold `2m` entries, so any pass that visits every entry of every list costs `O(n + m)`, no matter how the edges are distributed among the nodes.

**The full argument.** The length of list `v` equals the degree of `v`: each edge at `v` put one entry there. By the handshake rule of [[GR-01.01]] the degrees add up to `2m`, so the lengths add up to `2m`.

A pass that, for every node `v`, does constant work per entry of `adj[v]` plus constant work for `v` itself, costs `c₁ · n + c₂ · 2m`, which is `O(n + m)`. The claim holds even when the degrees are very uneven: a star with one node of degree `n - 1` and `n - 1` leaves costs `n - 1` for the centre plus `1` for each leaf, `2(n - 1)` in all, which is the same `2m`.

**Why does one more loop change the cost so much?** Start at each vertex v, visit each neighbour w and scan the list of w. In an undirected graph, how many times do you open the card for w? Once from each of its neighbours. Each time you read the whole card. A card with d entries therefore accounts for d² reads of the innermost loop.

Take a star with one centre and four leaves. Each leaf sends you back to the centre, where you read four entries. That is 16 reads. Starting at the centre adds one read at each leaf, giving 20 in total. A five-vertex chain has the same four edges, but its degrees give only `1 + 4 + 4 + 4 + 1 = 14` reads. **Count how often a list is reopened**, even if the program reports each friend only once.

For a directed graph, a vertex w is reached once per incoming edge and its list contains its outgoing edges. Its contribution is therefore indegree times outdegree. In either version add the work of the outer scans, including vertices with no edges.

**Check on the tiny example.** The cards hold `2 + 2 + 3 + 2 + 1 = 10` entries, and `2m = 10`. The two-steps-from-1 walk read cards 1, 2 and 3 only: `2 + 2 + 3 = 7` entries.

### What it costs

Building: `O(n + m)`. Memory: `O(n + m)`. Visiting the neighbours of one node: `O(deg)`. Asking whether an edge exists: `O(deg)`. The table below compares the friends-of-friends method that clears a table for each node with the one that uses a stamp array, on a sparse graph of 2,000 nodes and 6,000 edges.

{{code: GR-01/twohop.run.md}}

Walking the lists costs about 85,000 steps in both methods. The cleared table costs another 4 million steps, because each of the 2,000 nodes gets a fresh table of 2,001 flags, and the two methods find the same 71,598 pairs. The walk is small because the graph is sparse; the clearing is large because it does not depend on the graph at all. A stamp array removes that cost.

### Example problem E1: friends of friends

> **Problem.** `n` people and `m` friendships (`1 <= n <= 2000`, `0 <= m <= 10^5`; no loops and no repeated pairs). For every person print how many other people are at distance exactly 2: reachable through one middle person, but neither the person themselves nor a direct friend.
>
> Sample input: `6 6` and the friendships `1 2`, `1 3`, `2 4`, `3 4`, `4 5`, `5 6`. Sample output: `1 2 2 2 2 1`.

Person 1 has friends 2 and 3. Both know 4, so only person 4 is at distance 2. Person 4 has friends 2, 3, 5, and their friends outside that set are 1 (through 2 or 3) and 6 (through 5): two people.

**Plan.**
1. **Lists.** Build `adj` for the undirected graph.
2. **For each person** `v`. Mark `v` and the direct friends as blocked. For every friend `m` of `v` and every friend `w` of `m`, count `w` the first time it is seen unblocked, and then block it so it is not counted twice.

{{code: GR-01/twohop.teach.cpp region=solve}}

The program was compared with a brute-force program on an adjacency matrix, which for every pair `(v, w)` that is neither equal nor adjacent looks for a common neighbour. The random inputs have 1 to 9 people and an edge density from 0 to 100 per cent. The hand-made inputs include one person, two friends, a path, a star, a path of five, a complete graph on four, six people with no friendship, two triangles, a cycle of eight, and a random graph of 200 people.

**Cost.** For each person `v`, the work is the sum of the degrees of its friends, plus clearing a table of `n + 1` flags. Over all people the first part is the sum of `deg(w)` over every friendship seen from both sides, at most `2m · n`, which is about `4 · 10^8` simple steps in the very worst case but far less on real data. The clearing adds `n · (n + 1)`, about four million.

**Contest version.** Replace the table that is cleared for every person by a single array of stamps. The entry `stamp[w] == v` means "`w` is blocked or counted in the pass of `v`". No clearing is needed, because the stamp of an earlier person is a different number.

{{code: GR-01/twohop.contest.cpp region=snippet}}

### Example problem E2: the busiest road at each town

> **Problem.** `n` towns and `m` roads (`1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`); road `i` joins towns `u` and `v` (different) and has a weight `w` (`1 <= w <= 10^9`). Several roads may join the same pair. For every town print the total weight of its roads and the town at the far end of its heaviest road (the smallest number if several are tied), or 0 if the town has no road.
>
> Sample input: `4 5` and the roads `1 2 5`, `1 3 5`, `2 3 1`, `3 4 9`, `1 2 2`. Sample output: four lines, `12 2`, `8 1`, `15 4`, `9 3`.

Town 1 has roads of weight 5, 5 and 2, a total of 12. The two heaviest roads are tied at 5, going to towns 2 and 3, so the answer is the smaller, 2.

**Plan.**
1. **Weighted lists.** Store `(neighbour, weight)` pairs at both ends of each road.
2. **One pass per town.** Add every weight. Keep the largest weight seen so far and its town, replacing it when the weight is larger, or equal with a smaller town.

{{code: GR-01/heavy.teach.cpp region=solve}}

The program was compared with a brute-force program that scans all roads for every town. The random inputs have 2 to 8 towns, up to 12 roads and weights up to 3, up to 20 or up to `10^9`. The hand-made inputs include two towns with no road, one road, a triangle of three roads of weight 7, four roads between the same two towns with the largest weight `10^9`, a star with four ties, towns without any road, and several roads of weights 1, 2, 3 and 1 on one pair.

**Cost.** `O(n + m)`. The total can reach `2 · 10^14`, so it is a `long long`.

**Contest version.** The same lists. A pair `(weight, -town)` makes "the larger weight, then the smaller town" a single `max`, and one string collects the output.

{{code: GR-01/heavy.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A neighbour can read a card; a program cannot flip through a pile
> Dev flips to card 3 at once. For a program the pile is an array, so reaching card 3 is as fast as he finds it, but a few other things do not match.
>
> | The cards say | The program must also handle |
> |---|---|
> | each card is a separate sheet | the lists live in memory scattered by the allocator; a million tiny vectors are slow to build and to read |
> | "does house 3 know house 5?" is a glance at card 3 | a scan of the whole list, so many such questions on a big card are slow |
> | cards are tidy | duplicates and loops in the input end up on the cards as they came |
> | a new card is a new sheet | the pile for the next test must be emptied first, or old numbers remain |
> | numbers are written once at each end | both ends must be written in code; leaving one out silently makes the graph directed |

### Mistakes and misconceptions

> [!watch] Missing reverse edge
> Writing `adj[u].push_back(v)` only. The graph becomes directed, and the program sees about half of the connections. If the sample passes by luck, a larger test will not.

> [!watch] Array of size n for 1-based nodes
> `vector<vector<int>> adj(n)` and node `n`: the write goes beyond the end. Use `n + 1`, or subtract one when reading ([[GR-01.06]]).

> [!watch] Not clearing between test cases
> A global `adj` from the first test keeps its edges. Declare it inside the loop, or call `clear()` on exactly the `n + 1` lists the new test uses.

> [!watch] Cost of the double loop
> `for v, for w in adj[v], for x in adj[w]` is not `O(m)`. It is the sum of `deg(w)` over edges, and a star makes it `O(n²)`. Estimate it before running it on `n = 10^5`.

> [!watch] Clearing a table for every node
> A fresh `n`-sized array for each of `n` nodes is `O(n²)`, however sparse the graph. Use a stamp array or undo only the entries you set.

> [!watch] Searching a list for an edge in a loop
> `find(adj[u].begin(), adj[u].end(), v)` costs `deg(u)`. In a loop over all edges of a graph with a big hub it is quadratic. Sort the lists and use `binary_search`, or use a matrix or a hash set.

> [!watch] Using the position in the list as the node
> If `adj[1]` is `4 7`, then `for (int i = 0; i < adj[1].size(); i++)` gives `i = 0` and `1`. Some programs go on with `i` and visit the nodes 0 and 1. The neighbour is `adj[1][i]`. The form `for (int w : adj[v])` avoids the mistake.

### Check yourself

**1. Memory.** A graph has `n = 10^5` nodes and `m = 3 · 10^5` undirected edges. About how many `int` entries do the lists hold?

<details class="answer">
<summary>Show answer</summary>

`2m = 6 · 10^5` entries, plus the `10^5 + 1` list headers. Each edge appears at both ends, so the entries are twice the edges.

</details>

**2. Directed.** For a directed graph with `m` edges, how many entries do the lists hold, and what goes wrong if you also add the reverse?

<details class="answer">
<summary>Show answer</summary>

`m` entries. Adding the reverse makes every edge usable both ways, so the graph is no longer the one in the statement: paths and reachability come out wrong.

</details>

**3. Cost.** A graph is a star: node 1 is joined to the other `n - 1` nodes. How many steps does the friends-of-friends program spend on node 2?

<details class="answer">
<summary>Show answer</summary>

Node 2 has one friend, node 1. The inner loop runs over all `n - 1` friends of node 1, so about `n` steps for node 2. Over all leaves that is about `n²`. This is the case that makes the honest cost larger than `O(n + m)`.

</details>

**4. Edge test.** You must answer `q = 2 · 10^5` queries "are `u` and `v` joined?" on a graph of `n = 10^5` nodes with a node of degree `10^5`. What is wrong with scanning lists, and what can you do?

<details class="answer">
<summary>Show answer</summary>

A query that touches the hub costs `10^5` steps, and `2 · 10^5` of them cost `2 · 10^10`. Sort every list after reading and answer each query by binary search on the shorter list, or keep the edges in a hash set. Each query then costs `O(log n)` or `O(1)`.

</details>

**5. Order.** The statement asks for the smallest-numbered neighbour of every node. How do you get it from the lists?

<details class="answer">
<summary>Show answer</summary>

Either scan the list for its minimum, or sort each list once so that the first entry is the smallest. The scan costs `deg(v)` per node, `O(n + m)` in total, so it is already cheap.

</details>

**6. Spot the bug.** The code reads `n`, `m` and the edges into a global `vector<vector<int>> adj(100005)`, and handles several test cases. The second test prints wrong answers. Why?

<details class="answer">
<summary>Show answer</summary>

The lists were not emptied after the first test. The second test starts with the first test's edges still in place. Clear `adj[1..n]` at the start of each test, or build the lists as a local variable.

</details>

### Variants and extensions

- **Sorted lists and binary search** give an `O(log deg)` edge test and make set operations on neighbourhoods (common friends) a merge of two sorted lists.
- **A hash set per node** gives expected `O(1)` edge tests with `O(n + m)` stored entries, at the cost of larger constants, more memory and a linear worst case.
- **Lists of edge indexes** instead of neighbours. Store the index of the edge, so that you can look up its weight, its other end or a "used" flag. This is the usual trick for flows and Euler paths.
- **Reverse graph.** For a directed graph, build a second list with every edge turned round. It lets you ask "who points to `v`?" cheaply.
- **Flat arrays** (compressed rows) replace the vectors for speed and memory, as in [[GR-01.04]].
- **Linked lists in arrays** (`head`, `next`, `to`) are the older contest form. They are a fixed-size version of the same idea.

### What to practise next

- Continue with [[GR-01.03]]: the adjacency matrix, the opposite trade-off.
- Write a function that, given a directed graph, returns the reversed graph, and test it on a path.
- Use [[GR-02.01]] next to see the lists in action: a depth-first search is a loop over `adj[v]` that calls itself.

### Quick recap

- An adjacency list stores, for each node, the nodes next to it: `adj[v]`.
- Undirected edges are written at both ends, directed at the tail only, weighted as `(to, weight)` pairs.
- Memory and a full pass cost `O(n + m)`; visiting one node's neighbours costs its degree.
- An edge test in a list costs `O(deg)`; sorted lists, hash sets and matrices trade memory, order and worst-case guarantees for faster membership checks.
- A nested loop over neighbours of neighbours costs the sum of degrees, not `m`.
- Size the array `n + 1`, add the reverse edge, and start each test case with empty lists.
