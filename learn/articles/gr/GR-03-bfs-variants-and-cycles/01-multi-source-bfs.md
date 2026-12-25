---
id: GR-03.01
title: "Multi-source BFS"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["multi-source BFS", "multi source breadth first search", "BFS from several sources", "all sources in the queue at distance 0", "distance to the nearest source", "super source node", "virtual source", "nearest of many starting points", "wave from every source", "start the queue with every source", "which source reaches a node first", "owner label spreads with the wave", "farthest cell from all sources", "count nodes within distance d of some source", "reverse the search from the targets", "one search instead of k searches"]
---

> [!story] Lamps at dusk
> A park keeper switches on all the lamps at the same moment. Each lamp lights its own spot, and the light creeps outwards one step every minute. A bench is lit when the first light reaches it, and it does not matter whose light it is. If the keeper wanted to know when the last dark corner would be lit, she would not walk from lamp to lamp with a stopwatch, once for each lamp. She would stand back and watch all the lamps at once, because the waves from every lamp grow together and the first wave to arrive at a bench is the one from the nearest lamp.

You know how breadth-first search finds the distance from one start node to every other node. A common task asks for the distance to the *nearest* of several special nodes: the nearest well, the nearest exit, the nearest lamp. The slow way is to run one search from each special node and keep the smallest distance for every node. With `k` special nodes that costs `k` full searches. The fast way is to run **one** search that starts from all of them together. This is **multi-source BFS**.

The change is tiny, and that is the point. You put every source in the queue at distance 0 before the search begins, and then run the ordinary loop. Everything else you know about BFS stays true. This section shows why it works, how to use the same idea to find out which source owns each node, how to hide it behind a single extra node, and how to turn a "reverse" problem into a multi-source one.

### The picture: lamps lit together

> [!picture] Lamps switched on at the same moment
> All the lamps start at minute 0, and the light moves one step per minute.
>
> | In the park | In the program |
> |---|---|
> | a lamp | a source; `dist = 0`, placed in the queue before the loop starts |
> | one minute of spreading | one layer of the queue: all nodes at distance `d` become the nodes at distance `d + 1` |
> | a bench lit by the nearest lamp | `dist[v]`, the smallest distance over all sources |
> | whose light reached it first | `owner[v]`, a label copied from the node that discovered `v` |
> | a wall the light cannot cross | a cell or edge that is not part of the graph |
> | a corner that is never lit | a node in a component with no source: `dist` stays `-1` |
> | the keeper counting the lit benches | the size of the queue at the end |

![A grid of three rows and six columns with two lamps, one top left and one bottom right, and two wall cells. Each cell shows the minutes the light needs from the nearer lamp: zero at both lamps, growing outwards to four, and the two waves meet in the middle.](img/lamps.svg)

The picture shows the distance of every cell from the nearer lamp. The numbers rise from both lamps and meet in the middle. Nothing in it was computed lamp by lamp. It came from one queue that held both lamps at the start.

The trace runs the search on that room and lists, for each minute, the cells that light up. Watch the two columns of the table: the second one grows from both ends at once, and the number of lit cells never counts a cell twice.

{{trace: GR-03/lamps.trace.md}}

### The idea in plain words

**Start the queue with every source.** Set `dist[s] = 0` for each source `s` and push all of them. Then run the usual loop: take a node from the front, give every unvisited neighbour the distance plus one, and push it. There is no other change.

**Why the first visit is still the shortest.** In a normal BFS the queue is sorted by distance: first the nodes at distance 0, then those at 1, and so on. The same holds here. All sources are at distance 0, and they stand together at the front of the queue. Every node pushed after them has a distance one more than the node that pushed it. So the order of the queue stays sorted, and the first time a node is reached, it is reached by a shortest path from the nearest source.

**Think of it as one source.** Imagine a new node 0 joined by a free road to each real source. A BFS from node 0 would put all the sources at distance 1 and then behave as described above. This is the **super source** trick. It is useful when the graph is already stored in adjacency lists and you do not want to touch the search code: add one node, join it to every source, search from it, and subtract 1 from the distances.

**Keep a label with each node.** If you also want to know *which* source is nearest, store `owner[s] = s` for each source and let a node copy the owner of the node that discovered it. The label travels with the wave. Because the first discovery decides, ties between two equally near sources go to the one that came first in the queue.

**Reverse the problem.** Many problems say "from every node, go to a target". It is easier to search from the targets outwards along reversed roads, with all targets as sources. The answer for node `v` is then `dist[v]` from that single search. In an undirected graph, no reversal is needed.

**Stop early when a limit is given.** If you only care about nodes within `d` steps, do not push the neighbours of nodes at distance `d`. The number of queued nodes at the end is the number of nodes within `d` of some source.

**What multi-source BFS cannot do.** It answers the *nearest* source question. It does not answer "the distance to a particular source", nor "the sum of distances to all sources". Those still need one search per source, or another idea.

### A tiny example by hand

Take the room of the trace, three rows and six columns. Rows are written top to bottom, `L` is a lamp and `#` is a wall:

| row | column 1 | 2 | 3 | 4 | 5 | 6 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | L | . | . | # | . | . |
| 2 | . | # | . | . | # | . |
| 3 | . | . | . | # | . | L |

The queue starts with the two lamps, cell (1,1) and cell (3,6).

1. **Minute 0.** Lit: (1,1) and (3,6). Two cells.
2. **Minute 1.** The lamp at (1,1) lights (2,1) and (1,2). The lamp at (3,6) lights (2,6) and (3,5). Now six cells are lit.
3. **Minute 2.** From (2,1) the light reaches (3,1). From (1,2) it reaches (1,3). From (2,6) it reaches (1,6). From (3,5) the other neighbours are walls, so nothing new.
4. **Minute 3.** (3,2), (2,3) and (1,5) light up. Twelve cells are lit.
5. **Minute 4.** (3,3) and (2,4) light up. Fourteen cells in all.

The largest distance is 4, and no open cell stays dark. The two waves never fought over a cell: each open cell was queued by whichever wave arrived first.

### The precise version

For a graph in adjacency lists, with a list of sources, the search below returns both the distance and the owner of every node. The owner array costs nothing extra: it is copied at the same line where the distance is set.

{{code: GR-03/snippets.cpp region=multi-source-bfs}}

A source that appears twice in the list is handled by the `if (r.dist[s] == -1)` test, so duplicates do no harm.

Here is the super-source version. It needs a free node number: the nodes are numbered from 1 and node 0 is the extra one.

{{code: GR-03/snippets.cpp region=super-source}}

On a grid the same loop looks like this, where `L` marks a lamp. This is the search that the first example problem uses.

{{code: GR-03/dark.teach.cpp region=solve}}

The next run counts cell visits on an open 400 by 400 grid. It compares one search from all lamps with a separate search from each lamp.

{{code: GR-03/multi.run.md}}

Rules to remember:

1. **Push every source before the loop**, each with distance 0.
2. **Mark a node when you push it**, not when you take it out, so that it is never pushed twice.
3. **Do not search once per source** when only the nearest source matters.
4. **Copy the label** along with the distance if the nearest source itself is needed.
5. **Search from the targets** when the question is "to the nearest target from everywhere".
6. **Unreached nodes keep** `-1`. Decide what to print for them before you write the output code.

### Why it works

**In one breath.** The queue always holds nodes in order of distance from their nearest source, so the first time a node is taken it has its smallest possible distance.

**The full argument.** Define `D(v)` as the smallest distance from `v` to any source (infinity if none). We show that the search sets `dist[v] = D(v)` for every reachable `v`, by induction on `D(v)`.

*Base case.* The nodes with `D(v) = 0` are exactly the sources, and the search sets their distance to 0 before the loop.

*Step.* Take a node `w` with `D(w) = d ≥ 1`, and a shortest path from a source to `w`. The node `v` right before `w` on it has `D(v) = d - 1`, so by the induction assumption `v` receives `dist[v] = d - 1` and is queued. Now look at the moment `w` is marked. Two facts pin its value to `d`:

- *It is at least `d`.* Whatever value `w` gets equals the length of a real walk from some source to `w`, so it cannot be below the shortest length `D(w) = d`.
- *It is at most `d`.* `w` is marked at the latest when `v` is taken from the queue, giving `d`. If it was marked earlier, the marker `x` was taken before `v`, and the queue is sorted, so `dist[x] ≤ dist[v] = d - 1` and the value is at most `d`.

So `dist[w] = d`.

*Sorted queue.* Pushes happen at the back with value (front value) + 1. The front value never decreases because the queue is sorted, so the pushed values never decrease either, and the queue stays sorted.

**Why the owner label is right.** The owner of `w` is the owner of the node that marked it. That node had distance `d - 1` and a source at that distance, namely its owner. So the owner is a nearest source of `w`. If two sources are equally near, the label of the first one found wins.

**Check on the tiny example.** The distances in the picture are the smallest of the two lamp distances for every cell. For instance, cell (2,4) has distance 4 from the left lamp (path (1,1), (1,2), (1,3), (2,3), (2,4)) and a longer path from the right lamp, so the table shows 4. The stress tests compare the single search against a plain program that runs one search per lamp and takes the minimum, on a thousand random grids and a thousand random graphs.

### What it costs

One search visits each node and edge once: `O(V + E)` time, whatever the number of sources. The separate searches cost `O(k (V + E))` for `k` sources. The run shows the ratio equal to `k`. For a grid of `10^6` cells and a thousand lamps that is the difference between a fraction of a second and a thousand seconds.

Memory is one distance array (and one owner array if needed) plus the queue.

### Example problem E1: dark corners

> **Problem.** A room is a grid of `h` rows and `w` columns. Each cell is a wall `#`, open floor `.`, or a lamp `L` (also open floor). When the lamps are switched on, the light spreads one step each minute to the four neighbouring cells that are open. Print two numbers: the number of minutes after which the last lit cell is lit, and the number of open cells that the light never reaches. If there are no lamps, print `0` and the number of open cells.
>
> Limits: `1 ≤ h, w ≤ 1000`.
>
> Example: for the room in the trace, the answer is `4 0`.

**Plan.**
1. **Queue every lamp** with distance 0.
2. **Run the loop** over the four neighbours of each cell, skipping walls and cells that already have a distance.
3. **Read the answers** off the distance array: the largest value among open cells, and the number of open cells that still have `-1`.

{{code: GR-03/dark.teach.cpp region=solve}}

The function returns the whole distance array, and the caller takes the maximum and counts the `-1` entries among open cells. A wall keeps `-1` as well, so the caller must skip walls when counting the dark cells.

The program was compared with a plain one that runs a separate search from each lamp and keeps the smaller distance. The random inputs are grids up to 6 by 6 with up to half the cells as walls and a few lamps. The hand-made inputs include one open cell, one lamp alone, one wall alone, a row with lamps at both ends, a room split by walls so that one half has no lamp, and a grid with no lamp at all.

**Cost.** `O(h w)` time and memory.

**Contest version.**

{{code: GR-03/dark.contest.cpp region=snippet}}

### Example problem E2: wells and villages

> **Problem.** There are `n` villages joined by `m` two-way paths. `k` of the villages have a well. A village is *served* if some well is at most `d` paths away from it. Count the served villages (the villages that have a well are served).
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`, `0 ≤ d ≤ 10^9`.
>
> Example: villages 1 to 4 on a line 1-2-3-4, one well at village 1 and `d = 2`. Villages 1, 2 and 3 are served, so the answer is 3.

**Plan.**
1. **Queue the wells** with distance 0.
2. **Spread**, but do not take the neighbours of a node whose distance already equals `d`.
3. **Count** the nodes that were queued: each of them has distance at most `d`.

{{code: GR-03/wells.teach.cpp region=solve}}

The limit `d` can be up to `10^9`, far larger than any distance in the graph, so the stop test `dist[v] == limit` is never true for most inputs. It must be a `long long` in the signature to match the input size, and the distances themselves fit in `int`.

The contest version uses the super-source trick instead: it adds node 0, joins it to every well, and runs an ordinary BFS from node 0. Every distance is one too large, so the final test is `dist[v] - 1 <= d`.

The program was compared with a plain one that computes all-pairs distances with Floyd–Warshall and takes, for each village, the smallest distance to a well. The random inputs have up to 9 villages, up to 13 paths (loops and repeated paths allowed), and `d` either small or `10^9`. The hand-made inputs include one village with and without a path, a line of four villages, two wells at the two ends, a path graph with `d = 10^9`, every village a well with `d = 0`, a graph of two pieces with the well in one, and repeated paths.

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-03/wells.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the lamps stop helping
> The lamps explain the nearest-source idea. They leave out some things.
>
> | The lamps say | What to remember |
> |---|---|
> | light spreads the same way in every direction | only when every step has the same length. With weighted edges you need Dijkstra's algorithm with several sources, which works the same way ([[GR-04]]) |
> | each lamp is a different colour | the labels only exist if you store them. Plain `dist` tells you how far, not whose light |
> | the keeper sees all lamps | the algorithm still looks at one node at a time; it is only that the queue was filled before the start |
> | lamps shine in all directions | on a directed graph, search along the arrows that go *away* from the sources, or along reversed arrows if you start from targets |
> | a bench is lit at once | the distance is measured in steps. If something else limits the speed, such as walls that take two minutes to cross, you need a different model |
> | more lamps, more work | the work does not depend on the number of lamps, except for reading them in |

### Mistakes and misconceptions

> [!watch] Running one search per source
> With `k` sources that is `k` times the work. The run shows the ratio equal to `k`. One queue with all sources gives the same answer in one pass.

> [!watch] Marking when taking out of the queue instead of when pushing
> A node can then be pushed once for each neighbour that finds it. With many sources the queue can grow far beyond `V`. Set the distance at the moment you push.

> [!watch] Forgetting that unreached nodes stay at -1
> A node with no source in its component keeps `-1`. A maximum taken over all nodes then looks fine, but the answer is wrong. Skip `-1` values, or print a special answer for them.

> [!watch] Counting walls as dark cells
> The room in the example has 4 walls and 14 open cells, and at the end all open cells are lit. But the walls keep the distance −1, just like cells that were never reached. A loop that counts every −1 reports 4 dark cells instead of 0. Count a cell only if it is open **and** has −1.

> [!watch] Using the super source without shifting the distances
> A search from the extra node gives every distance one too large. Compare with `d + 1`, or subtract 1 from each value, and do not count node 0 itself.

> [!watch] Expecting the label to be unique
> When two sources are equally near, the label goes to one of them, and which one depends on the order of the queue. A problem that asks for a specific tie-break needs a different rule, for example putting the sources in the queue in the required order.

> [!watch] Following one-way streets in the wrong direction
> There is one street, from house 1 to exit 2. The person in house 1 needs one step. A search that starts at the exit and follows the arrows never reaches house 1 and says `-1`. If everybody walks **to** a source, run the search on the reversed arrows.

### Check yourself

**1. The queue at the start.** A grid has three lamps. What is in the queue before the first cell is taken out?

<details class="answer">
<summary>Show answer</summary>

The three lamp cells, each with distance 0. The loop then runs exactly as in an ordinary BFS.

</details>

**2. Hand run.** A path of five nodes `1-2-3-4-5` has sources 1 and 5. What are the distances?

<details class="answer">
<summary>Show answer</summary>

`0, 1, 2, 1, 0` for nodes 1 to 5. Node 3 is two steps from either end, and the owner of node 3 is whichever source's wave came first in the queue.

</details>

**3. Super source.** For the same path and sources, a search from an extra node 0 that is joined to nodes 1 and 5 gives which distances before you subtract 1?

<details class="answer">
<summary>Show answer</summary>

Node 0 gets 0, the two sources get 1, nodes 2 and 4 get 2, and node 3 gets 3. Subtracting 1 from every real node gives `0, 1, 2, 1, 0`.

</details>

**4. The cost.** Why is one multi-source search faster than `k` searches?

<details class="answer">
<summary>Show answer</summary>

Each node is queued once in the single search, so the work is `O(V + E)`. The `k` searches each touch the whole graph, so the work is `O(k (V + E))`.

</details>

**5. Reverse.** Every house must walk to the nearest of several exits along one-way streets. How do you compute the walking distance of every house with one search?

<details class="answer">
<summary>Show answer</summary>

Reverse every street and run a multi-source search from all exits. The distance of a house in the reversed graph is the walking distance in the original one.

</details>

**6. Spot the bug.** A student pushes each source and sets `dist[s] = 0` *after* the loop starts, inside the loop. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

Some sources may be reached by a neighbouring wave first and receive a distance larger than 0, or the order of the queue may stop being sorted. All sources must be queued with distance 0 before the first cell is taken out.

</details>

### Variants and extensions

- **Which source owns each node.** Keep `owner[v]` as in the snippet. It splits the graph into territories, one per source.
- **Largest nearest distance.** The largest value of `dist` over all nodes tells where to place one more source so that it helps the most ([[GR-03.06]] uses this idea in a different frame).
- **Sources that start at different times.** If source `i` starts at time `t_i`, the problem becomes a shortest-path problem with different starting distances. For small times, a BFS that adds a source to the queue when its time arrives works; in general use Dijkstra with a priority queue ([[GR-04]]).
- **Multi-source DFS.** Depth-first search from many starts is a loop over the starts, as in connected components ([[GR-02.02]]). BFS is special because the *order* of the queue gives distances.
- **Multi-target shortest path with weights 0 and 1.** Combine this section with [[GR-03.02]]: put the sources at the front of the deque.

### What to practise next

- Go on to [[GR-03.02]] to let some steps cost nothing.
- Solve one grid problem two ways: with one search per lamp and with a multi-source search, and compare the running times on a 1000 by 1000 grid.
- Write the owner version and check that each owner is really one of the nearest sources.

### Quick recap

- Multi-source BFS queues every source at distance 0 and then runs the ordinary loop.
- The queue stays sorted, so the first visit gives the distance to the nearest source.
- The cost is `O(V + E)`, the same as one search, however many sources there are.
- A super source node, or an owner array, handles the common variations.
- Searching from the targets along reversed arrows answers "nearest target from everywhere".
- Unreached nodes keep `-1`; decide what to print for them.
