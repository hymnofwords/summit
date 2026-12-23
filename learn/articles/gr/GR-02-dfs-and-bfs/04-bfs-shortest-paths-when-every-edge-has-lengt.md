---
id: GR-02.04
title: "BFS shortest paths when every edge has length 1"
level: L3
hard: false
prereqs: [GR-02.03]
cues: ["breadth-first search", "BFS", "shortest path in an unweighted graph", "fewest edges", "distance array initialised to minus one", "queue", "layers by distance", "distance from the source", "first visit is the shortest", "BFS on a grid", "BFS on an implicit graph", "fewest moves", "unreachable gives minus one", "multi-source BFS", "stop at the target", "DFS does not give shortest paths", "queue as a vector with a head index", "level order"]
---

> [!story] The stone and the pond
> From home you can walk straight to school or take three streets through the park and the market. A recursive depth-first search that tries the park first reaches school in three steps. What would make the **first** route it finds the shortest?
>
> Kofi drops a stone into a still pond. A ring spreads out from the splash. After one second it touches everything one metre away, after two seconds everything two metres away, and a leaf floating three metres off is reached in exactly three seconds. The ring never skips ahead, and it reaches near things before far things. If he wants to know how long the ripple takes to reach the leaf, he only has to note the second at which the leaf first moves. A graph search that spreads in rings does the same: first everything one road away, then everything two roads away, and the ring that first touches a node tells you its distance.

**Breadth-first search**, BFS for short, explores a graph in order of distance. It uses a queue, the first-in first-out line you know from a shop, where depth-first search uses a stack. When every edge has the same length (count every road as 1), the first time BFS reaches a node is the shortest way to it. It is the standard tool for "fewest moves", "fewest roads" and "nearest" questions, and it is easy to get right in a dozen lines.

### The picture: ripples in a pond

> [!picture] A stone, rings and a queue
> The stone is the start. Each ring is a layer of nodes at the same distance. The queue holds the current ring and the beginning of the next one.
>
> | In the pond | In the program |
> |---|---|
> | the splash | the source node, `dist[source] = 0` |
> | the first ring | the nodes one road from the source: `dist = 1` |
> | the ring at second `d` | the nodes at distance exactly `d` |
> | "not yet touched" | `dist[v] == -1` |
> | a ring touches a leaf for the first time | the moment `dist[v]` is set; it never changes afterwards |
> | the waiting line of nodes whose neighbours are not yet looked at | the queue |
> | a leaf the ripple can never reach | a node in another component, `dist` stays `-1` |

![Nodes in columns by distance from node one: column zero holds one, column one holds two and three, column two holds four and five, column three holds six, column four holds seven. Node eight is never reached. After expanding nodes 1, 2 and 3 the queues are 2 then 3, 3 then 4, and 4 then 5.](img/ripples.svg)

The trace spreads the ring over a small graph. The column "queue after" shows the line of nodes waiting to be taken. Look at the distances in the second column from the right: they never decrease down the table.

{{trace: GR-02/bfs.trace.md}}

The node taken from the queue is always the one with the smallest distance among the nodes not yet processed. That is the single property that makes BFS correct, and the proof below rests on it.

### The idea in plain words

**The algorithm.** Put the source in a queue with distance 0. While the queue is not empty, take the node `v` at the front. For each neighbour `w` of `v` that has no distance yet, set `dist[w] = dist[v] + 1` and put `w` at the back of the queue.

**The distance table is also the seen table.** Initialise `dist` to `-1` for "not reached". A node is unreached exactly when its `dist` is `-1`, so no separate `seen` array is needed, and the result is the answer.

**The queue.** In C++ the simplest queue is a `vector` and an index `head`. You push at the back and read at `queue[head]`, then add one to `head`. Nothing is ever deleted, which is fine because every node is pushed at most once. A `std::queue` works too.

**Why the first visit is the shortest.** The queue holds nodes in order of non-decreasing distance, and distances in the queue differ by at most 1. A node is put into the queue by the first node that touches it, and that node is the earliest in the queue, so it has the smallest distance among the nodes adjacent to the new one. The proof is below.

**Layers.** You can think of BFS as a loop over layers: layer 0 is the source, layer `d + 1` is every unreached neighbour of layer `d`. The code with one queue does exactly that without writing the loop explicitly.

**Early stop.** If you want the distance to one target only, stop as soon as the target gets a distance. The target’s distance is final at discovery. Earlier queue entries may still have smaller distances, and some other nodes may remain undiscovered. Continue the search when you need all distances or additional information such as the number of shortest paths.

**On a grid and on implicit graphs.** The neighbours do not have to come from a list. On a grid they are the four directions with a bounds test ([[GR-02.03]]), and on an implicit graph they are computed by a function ([[GR-01.05]]). The elevator problem below is an implicit graph: floors are nodes and the two buttons are the edges.

**Several starts.** Put several nodes in the queue at the start, all with distance 0. The search then spreads from all of them at once and gives each node its distance to the nearest start. This is the usual way to answer "how far is each cell from the nearest one of these".

**Not for weights.** When edges have different lengths, the first visit is no longer the shortest way. Weights 0 and 1 need a small change, and general weights need a different algorithm, in [[GR-03]] and [[GR-04]].

### A tiny example by hand

The graph of the trace: roads `1-2`, `1-3`, `2-4`, `3-4`, `3-5`, `4-6`, `5-6`, `6-7`, and node 8 with no road. Start at 1.

- Queue `[1]`, `dist[1] = 0`. Take 1: neighbours 2 and 3 are new, `dist = 1`. Queue `[2, 3]`.
- Take 2: neighbours 1 (done) and 4 (new, `dist = 2`). Take 3: neighbours 1, 4 (done), 5 (new, `dist = 2`). Queue `[4, 5]`.
- Take 4: neighbours 2, 3 (done), 6 (new, `dist = 3`). Take 5: neighbours 3 and 6 (done). Queue `[6]`.
- Take 6: neighbours 4, 5 (done), 7 (new, `dist = 4`). Take 7: nothing new. The queue is empty.
- Distances, nodes 1 to 8: `0 1 1 2 2 3 4 -1`. Node 8 was never reached.

### The precise version

The core is short. It returns the whole distance table from one source.

{{code: GR-02/snippets.cpp region=bfs-distances}}

Rules to remember:

1. **Set the distance when you push,** not when you pop. Then every node enters the queue at most once.
2. **Initialise to** `-1`. A value of 0 would look like "at distance 0", which is the source only.
3. **Use a** `vector` **and a head index** for speed; do not erase from the front of a vector, which costs `O(n)` each time.
4. **For a grid use a 2D table** (or `r * w + c` in a flat one) and the direction arrays.
5. **Print** `-1` **for unreachable nodes** if the statement asks for it, and do not add 1 to a `-1`.
6. **Do not use depth-first search for shortest paths.** It finds a path, not the shortest one.

### Why it works

**In one breath.** BFS takes nodes from the queue in order of non-decreasing distance, and gives each new node the distance of the node that found it plus one, which is the best possible.

**The full argument.** Let `δ(v)` be the true shortest distance from the source `s` to `v`, counted in edges. We prove that BFS sets `dist[v] = δ(v)` for every reached node, and reaches exactly the nodes with finite `δ`.

*Step 1: once a vertex has been discovered, `dist[v] ≥ δ(v)`.* The initial `-1` means “unknown” and is excluded. The source has a walk of length zero to itself. `dist[w]` is set to `dist[v] + 1` for an edge `v → w`, so by induction on the order in which distances are set, `dist` is the length of an actual walk from `s`, and no walk is shorter than `δ`.

*Step 2: the queue is sorted.* We claim that at every moment the distances of the nodes in the queue, from front to back, are non-decreasing, and the last is at most the first plus 1. At the start the queue holds `s` alone. Suppose it holds when we take `v` from the front with `dist[v] = d`; the nodes behind it have distance `d` or `d + 1`. Each node `v` pushes gets `d + 1`, which is at least the distance of everything already in the queue and no more than the first (`d`) plus one. After removing `v` the front has distance at least `d`, so the claim holds again.

*Step 3: `dist[v] ≤ δ(v)`.* Use induction on `δ(v)`. For `δ(v) = 0`, `v = s` and `dist[s] = 0`. Let `δ(v) = k ≥ 1` and let `u` be the node before `v` on a shortest path, so there is an edge `u → v` and `δ(u) = k - 1`. By induction `dist[u] = k - 1`. When `u` is taken from the queue, one of two things is true. If `v` has no distance yet, it is given `dist[u] + 1 = k` now. If `v` already has one, it was set by a node taken from the queue before `u`, and by Step 2 that node has a distance of at most `dist[u]`, so `dist[v] ≤ k`. Either way `dist[v] ≤ k`, and with Step 1, `dist[v] = k`.

*Reaching exactly the reachable nodes.* This follows as for depth-first search: a node is pushed when a neighbour of a taken node is unreached, and a path from `s` cannot leave the set of reached nodes without pushing the first unreached node on it.

*The cost.* Each reached node is pushed once and taken once in a full search. Taking `v` reads its list once. All lists together hold `2m` entries for undirected edges or `m` for directed edges, so the time is `O(n + m)`.

**Check on the tiny example.** The array for nodes 1 through 8 is `0 1 1 2 2 3 4 -1`. Node 8 is isolated. Node 4 has two roads to it, from 2 and from 3, both at distance 1, and gets distance 2 from the first. Node 6 is reached from 4 and 5 (both distance 2) and gets 3. No node could have been reached in fewer steps, as a hand search of the graph shows.

### What it costs

`O(n + m)` time and `O(n)` memory for one source. For a grid it is `O(hw)`. For an implicit graph it is the number of states times the number of moves. The table below compares the breadth-first distance with the length of the first path that depth-first search finds, from the top left corner of a square grid to the bottom right, with up, down, left, right tried in that order. Some squares are rocks.

{{code: GR-02/search.run.md}}

On an open 400 by 400 grid the shortest way takes 798 moves, which is `2 · 399`. With the stated neighbour order, the first path depth-first search finds takes 159,600 moves, which is 200 times longer: it sweeps up and down every column before it ever turns toward the corner. In the generated 10 per cent rock case in the table, that order still gives a route 107 times longer than the shortest one. These examples show why DFS cannot promise the fewest steps, even when it reaches the goal.

### Example problem E1: distances from the capital

> **Problem.** `n` cities and `m` two-way roads. The capital is city 1. Print, for every city, the fewest roads you must use to travel from the capital to it, or `-1` if it cannot be reached. Loops and repeated roads may appear.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `8 8` and the roads `1 2`, `1 3`, `2 4`, `3 4`, `3 5`, `4 6`, `5 6`, `6 7`. Sample output: `0 1 1 2 2 3 4 -1`.

**Plan.**
1. **Lists** for the two-way roads.
2. **BFS** from city 1 with `dist` starting at `-1`.
3. **Print** the table.

{{code: GR-02/dist.teach.cpp region=solve}}

The program was compared with a brute-force program that does no search. It keeps a table of distances and repeats sweeps over all the roads, shortening a distance whenever a road gives a better one, until a whole sweep changes nothing. The random graphs have 1 to 10 cities and up to 13 roads, with loops and repeated roads. The hand-made inputs include one city with no road or a loop, two cities with no road, two cities joined by one road listed from city 2, a cycle of four cities, a chain of 14 cities, three separate pairs of cities, a graph with a shortcut road from city 1 to city 7, and five cities each with only a loop.

**Cost.** `O(n + m)`.

**Contest version.** The same loop with two arrays.

{{code: GR-02/dist.contest.cpp region=snippet}}

### Example problem E2: the elevator

> **Problem.** A building has floors `1..L`. An elevator stands at floor `a`. One button moves it up `u` floors and the other moves it down `d` floors; a press that would leave the building does nothing. Print the fewest presses needed to reach floor `b`, or `-1` if it cannot.
>
> Limits: `1 <= L <= 10^6`, `1 <= a, b <= L`, `1 <= u, d <= L`.
>
> Sample input: `15 2 14 5 3`. Sample output: `4`.

The route `2 → 7 → 4 → 9 → 14` uses four presses: up, down, up, up. After three presses that change floors, the reachable floors are 1 and 9. Presses that do nothing may leave it at a floor reached earlier, but cannot shorten a route. Thus floor 14 first becomes reachable after four presses.

**Plan.**
1. **The graph is implicit.** The nodes are the floors, and the neighbours of `x` are `x + u` and `x - d` when they stay in `1..L`.
2. **BFS** from `a`, stopping when `b` is taken from the queue.

{{code: GR-02/lift.teach.cpp region=solve}}

The program was compared with a brute-force program that keeps a table of press counts and repeats sweeps over all the floors, shortening any count that a button press improves, until nothing changes. The random buildings have 1 to 30 floors and button sizes from 1 to 7. The hand-made inputs include one floor, ten floors with both buttons of size 1, a start equal to the goal, steps of 3 up and 3 down from floor 1 to floor 10, buttons 3 up and 1 down from floor 1 to floor 2, a 100-floor building crossed in both directions with 7 up and 3 down, steps of 5 up and 5 down from floor 3 to floor 4 (out of reach), 2,000 floors with a long route up, 2,000 floors with a start near the top and a goal near the bottom, a 50-floor building with steps of 50 (out of reach), and steps of 2 up and 2 down from floor 7 to floor 30 (out of reach because of parity).

**Cost.** `O(L)`, since each floor is processed once and has two neighbours.

**Contest version.** A `dist` table and a queue; the loop also stops early once the goal has a distance.

{{code: GR-02/lift.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A ripple has no bookkeeping
> The pond does the spreading for free. A program has to keep the queue and the table honest.
>
> | The pond says | The program must also handle |
> |---|---|
> | the ring touches a leaf once | a node must get its distance once; set it when pushed |
> | all roads take one second | with different lengths the first visit is not the shortest ([[GR-04]]) |
> | the ripple goes in all directions | a directed graph spreads along arrows only, and the distance is not symmetric |
> | water is everywhere | on a grid the spreading stops at walls and at the border, and the bounds test comes first |
> | a leaf out of reach never moves | its distance stays `-1`; do not print or add to it as if it were a number |

### Mistakes and misconceptions

> [!watch] Using a stack instead of a queue
> A stack makes the search depth-first. It still finds every reachable node, but the distances it sets are not the shortest. The FIFO order is the reason that distances are final at first discovery.

> [!watch] Setting the distance when popping
> A node can be pushed several times before it is popped, and its distance is set by a later, longer route. Set `dist` when you push, so the first (shortest) setter wins.

> [!watch] `-1` plus one
> `dist[w] = dist[v] + 1` is safe only when `dist[v]` is a real distance. Nodes taken from the queue always have one, so the trouble comes only from reading an unreached `dist` as a number later.

> [!watch] Erasing from the front of a vector
> `queue.erase(queue.begin())` shifts the whole vector. For `10^5` queued nodes, repeated front erasures can require roughly five billion element shifts in total. Use a head index or `std::queue`.

> [!watch] Counting nodes where the statement counts edges
> A path through `k` nodes has `k - 1` edges. Decide which the answer is, and check against the sample.

> [!watch] Making a one-way street two-way
> There is `1 → 2`, and you also enter `2 → 1` out of habit. A route over it is suddenly 1 long, although the real way takes 5. Read how the edge is described. With directions there is only **one** `push_back`.

> [!watch] Putting all starting points in one after the other
> "Distance to the nearest hospital": you run a search from each of 1,000 hospitals and take the minimum. That is 1,000 times the work. Put **all** hospitals into the queue at the beginning, each with the distance 0. One search then gives the nearest one for every node.

Back at the school example, the first queue expansion discovers both the park and the school at distance 1. Even if the park comes out first, the market is two steps away and cannot improve the school’s distance.

### Check yourself

**1. Distances.** A path graph has the nodes `1 - 2 - 3 - 4 - 5`. What are the BFS distances from node 3?

<details class="answer">
<summary>Show answer</summary>

`2 1 0 1 2` for nodes 1 to 5. The first ring from 3 touches 2 and 4, and the second touches 1 and 5.

</details>

**2. Queue order.** Why is the queue always sorted by distance?

<details class="answer">
<summary>Show answer</summary>

Every node taken from the front has the smallest distance in the queue, and each node it adds gets that distance plus one, which is larger than or equal to everything behind it. So new nodes always join at the back with a distance that fits the order.

</details>

**3. DFS or BFS.** You need the fewest moves in a puzzle with `10^6` states. Which search?

<details class="answer">
<summary>Show answer</summary>

Breadth-first search. The first time it reaches a state is the fewest-move route. Depth-first search would find some route, usually a very long one, as the table above shows.

</details>

**4. Several sources.** How do you compute, for every cell of a grid, the distance to the nearest of several marked cells?

<details class="answer">
<summary>Show answer</summary>

Put all marked cells in the queue at the start with distance 0, then run the same loop. The rings spread from all of them at once, and each cell gets the distance to the nearest.

</details>

**5. Cost.** BFS runs on a graph with `n = 10^5` and `m = 2 · 10^5`. About how many steps?

<details class="answer">
<summary>Show answer</summary>

About `n + 2m = 5 · 10^5` basic steps: each node is taken once, and the lists hold `2m` entries.

</details>

**6. Spot the bug.** A student sets `dist[w] = dist[v] + 1` when `w` is popped, not when it is pushed. What can happen?

<details class="answer">
<summary>Show answer</summary>

Several nodes can push the same `w` before it is popped, so it is in the queue more than once and its distance is overwritten by later (longer or equal) routes. The answer may be wrong, and the queue can grow to `m` entries. Set the distance at the push.

</details>

### Variants and extensions

- **0-1 BFS.** For edges of length 0 and 1, a double-ended queue puts length-0 edges at the front and length-1 edges at the back, and relaxation updates a distance whenever a shorter route is found. The first-discovery mark used here must change ([[GR-03]]).
- **BFS on states with extra information,** for example `(cell, keys held)`: the nodes are pairs, and the distance counts moves in the bigger graph ([[GR-03]]).
- **Bidirectional BFS** explores complete layers from both ends, using reversed edges for the backward search in a directed graph. A valid stopping rule compares the best meeting distance with the unexpanded layers. In a roughly tree-shaped search space of branching factor b and depth d, the work can shrink from about b^d to about 2b^(d/2); the worst-case graph bound remains O(n + m).
- **Counting shortest paths.** Add a second table `ways[v]`, the sum of `ways[u]` over the neighbours `u` one layer closer. The layers from BFS make this one line ([[GR-04]]).
- **Levels of a tree.** BFS from the root visits a tree level by level, which is the "level order" of [[TR-01]].

### What to practise next

- Continue with [[GR-02.05]]: the route itself as well as the distance, by keeping parent links.
- Run BFS on a grid with several rocks and print the distance table as a picture.
- Compare BFS with the Bellman–Ford sweeps on random graphs and watch the number of sweeps needed.

### Quick recap

- Breadth-first search uses a queue and visits nodes in order of distance; the first visit is the shortest, when every edge has length 1.
- Initialise `dist` to `-1`; set `dist[w] = dist[v] + 1` when `w` is pushed; the table is also the seen table.
- It costs `O(n + m)`, or `O(hw)` on a grid, and works on implicit graphs by computing the neighbours.
- Start with several nodes in the queue to measure the distance to the nearest of a set.
- Depth-first search is not a shortest-path method. With the neighbour order in our open-grid example, its first path is 200 times longer; another order can produce a different path.
- With weighted edges the first visit is not enough, and you need the methods of [[GR-03]] and [[GR-04]].
