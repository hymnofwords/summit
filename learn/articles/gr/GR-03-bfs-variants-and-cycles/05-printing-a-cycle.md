---
id: GR-03.05
title: "Printing a cycle"
level: L4
hard: false
prereqs: [GR-03.04]
cues: ["printing a cycle", "print the cycle itself", "find a cycle and output it", "parent pointers to rebuild a cycle", "walk back from the closing edge", "reverse the collected nodes", "back edge gives the cycle", "path in a forest plus the new edge", "unicyclic graph", "graph with exactly one cycle", "peel leaves to find the cycle", "functional graph tail and cycle", "every node has one outgoing arrow", "rho shape", "first repeated node on the walk", "route between two rooms through parents"]
---

> [!story] The thread in the maze
> Soren walks through a maze trailing a ball of thread, tied at the entrance. Each time he enters a new junction, the thread shows which junction he came from. Suddenly he arrives at a junction that already has his thread through it: he has walked in a circle. To tell his friends exactly which junctions make the circle, he does not need to remember them. He follows the thread backwards from where he stands until he reaches the junction he met a moment ago. Those junctions, in that order, **are** the circle. Turned round, they give the circle in walking order.

Section 04 answered "is there a cycle?" with a yes or no. Many tasks want the cycle itself: print its rooms in order, count them, or find out what lies on it. The method is always the same. Keep a `parent` for every node during the search. When the search finds the edge that closes a cycle, walk backwards through the parents until you reach the other end of that edge. The nodes you collected are the cycle. Reverse them if the order matters.

Three variations of the task are worth knowing, because each has a neat special method. First, the cycle that a new edge closes in a forest is the path between its ends. Second, a connected graph with exactly one cycle can be solved by peeling off leaves. Third, when every node has exactly one outgoing arrow, a plain walk finds the first repeated node and the whole cycle.

### The picture: the thread and the breadcrumbs

> [!picture] Following the thread back
> The parent array is the thread. It says, for every junction, which junction it was reached from.
>
> | In the maze | In the program |
> |---|---|
> | entering a junction for the first time | setting `parent[w] = v` when `w` is discovered from `v` |
> | the thread tied at the entrance | `parent[root]`, never followed |
> | meeting a junction that already has thread | an edge to a visited node that closes a cycle |
> | winding the thread back to that junction | `for (x = v; x != w; x = parent[x]) collect(x)` |
> | reading the junctions in the order collected | the cycle, but backwards; `reverse` fixes it |
> | the new corridor that closes the circle | the one edge that is not in the thread, and it joins the last node to the first |

![A small network of seven rooms. Rooms one to five are joined by solid lines: one to two, two to three, two to four, four to five. Rooms six and seven are joined to each other and stand apart. A red dashed new cable joins room five to room three. The route five, four, two, three, found through the parents, plus the dashed cable is a loop of four rooms.](img/loop.svg)

The picture shows the situation of the first example problem. Cables are laid one after another, and each time a new cable arrives the search asks: are its ends already connected? Here the cable 5-3 arrives when rooms 5 and 3 are already joined through 4 and 2. The route found by the search, together with the new cable, is the loop.

The trace runs that search from room 5. The parent array fills in as rooms are discovered. When room 3 is reached, the parents give the way back: 3, then 2, then 4, then 5.

{{trace: GR-03/route.trace.md}}

### The idea in plain words

**Walk back through the parents.** During the search, record `parent[w] = v` the first time `w` is discovered from `v`. When a closing edge `v → w` is found (`w` is grey in the directed case, or `w` is an ancestor of `v` in the undirected case), the path from `w` down to `v` is `w, ..., parent[parent[v]], parent[v], v`. Collect it by starting at `v` and moving up with `x = parent[x]` until you reach `w`, then add `w`. The list is `v, ..., w`, so reverse it to get `w, ..., v`.

**It works for both kinds of graph.** In a directed graph the closing arrow is `v → w` where `w` is grey. In an undirected graph it is a non-parent edge to a node on the current path. In both, the nodes on the path from `w` to `v` along parent links are all grey, which is why the collected path is a real path.

**Short cycles.** A self-loop gives the cycle `[v]`: the loop `for (x = v; x != w ...)` runs zero times because `v == w`, and `w` is added once. Two parallel edges between `u` and `v` give the cycle `[u, v]`. Whether such short cycles count depends on the problem statement; the code returns them, and you can filter them if the problem wants at least three nodes.

**A forest, plus one edge.** If the graph so far has no cycle (a forest) and a new edge `(a, b)` arrives, there is a cycle exactly when `a` and `b` are already connected. The cycle is the unique path from `a` to `b` plus the new edge. Find the path by a BFS from `a` that stops at `b`, and read it off the parents. A forest has only one path between two nodes, so the answer is unique, and there is no ambiguity about direction.

**A connected graph with one cycle.** A connected graph with `n` nodes and exactly `n` edges has exactly one cycle (a tree plus one edge). Every node outside the cycle hangs off it in a tree. Repeatedly remove a node that has only one edge left, and reduce its neighbour's count. When nothing more can be removed, the nodes that remain are exactly the cycle. This is *leaf peeling*, and it uses a queue, as BFS does.

**One arrow per node.** If every node has exactly one outgoing arrow (`next[v]`), the graph is a collection of "rho shapes": a tail leading into a cycle. Walk from a start node, writing down the step at which each node was first seen. The first node seen a second time is where the cycle begins. The cycle is the nodes from that first visit to the end of the list, and the tail is everything before it. This needs no colours, no recursion and no parents.

**Order and starting point.** A cycle has no natural first node or direction. If the problem needs a particular order, say so in the code (start from the smallest node, or from the node where the search met it) and check it against the statement.

### A tiny example by hand

**A cycle from the parents.** Rooms 1 to 5, cables 1-2, 2-3, 3-4, 4-2, 4-5. Search from 1 with parent cables:

1. Enter 1. Take cable 0 (1-2). Enter 2, `parent[2] = 1`.
2. In 2, take cable 1 (2-3). Enter 3, `parent[3] = 2`.
3. In 3, take cable 2 (3-4). Enter 4, `parent[4] = 3`.
4. In 4, cable 2 is the arrival cable, skip it. Cable 3 (4-2): room 2 is on the path (grey) and the cable is not the arrival one. **Cycle closed at** `v = 4`, `w = 2`.
5. Walk back from 4: collect 4, then `parent[4] = 3`, collect 3, then `parent[3] = 2 = w`, stop. Add 2. The list is `4, 3, 2`. Reversed: `2, 3, 4`. The cycle is 2, 3, 4, and the cable 4-2 joins its last room to its first.

Room 5 is not on the cycle. It hangs off room 4.

**A rho shape.** Nodes 1 to 6, arrows `next = [2, 3, 4, 5, 3, 1]` for nodes 1 to 6 (so 1→2, 2→3, 3→4, 4→5, 5→3, 6→1). Walk from node 6: it is seen at step 0, then 1 (step 1), 2 (step 2), 3 (step 3), 4 (step 4), 5 (step 5), and then `next[5] = 3`, which was seen at step 3. The tail is the 3 steps before node 3 (nodes 6, 1, 2), and the cycle is 3, 4, 5, of length 3.

### The precise version

Directed: the same colour search as before, with a parent array. The function returns the cycle, or an empty list:

{{code: GR-03/snippets.cpp region=find-cycle-directed}}

Undirected: the same, with edge ids, and a node on the current path (state 1) closes the cycle:

{{code: GR-03/snippets.cpp region=find-cycle-undirected}}

The undirected version must use `state == 1` (on the path) and not "seen". A node that is finished (state 2) cannot be an ancestor. The run of the previous section showed what happens when a version of this check is built on parent rooms instead of cable ids: it misses double cables.

Path in a forest: a BFS from the start with parent pointers, stopped when the target is found, then the walk back and a reverse:

{{code: GR-03/loopedge.teach.cpp region=solve}}

One arrow per node: write down the step of each node and stop at the first repeat:

{{code: GR-03/snippets.cpp region=functional-walk}}

Rules to remember:

1. **Record** `parent` **when a node is discovered,** not when it is taken out.
2. **Walk back from the node where the closing edge starts** (`v`) to the node it points to (`w`), collecting nodes, then add `w`.
3. **Reverse the list** if the order along the cycle matters.
4. **In undirected graphs, skip the arrival edge by id,** and test for a node *on the path*.
5. **Remember short cycles:** a loop is `[v]` and a double edge is `[u, v]`.
6. **Choose a special method when the structure allows it:** the path in a forest, leaf peeling for one cycle, a plain walk for one arrow per node.

### Why it works

**In one breath.** Parent links form a tree, so the nodes between `w` and `v` along them are a path, and the closing edge joins its ends.

**The full argument.** *The collected list is a path.* Every grey node was discovered from the grey node before it, and parent links point to that node. So starting at the current node `v` and following `parent` visits the nodes of the current path in reverse, ending at the root. The closing edge goes from `v` to a grey node `w`, and `w` is on that path, so the walk from `v` reaches `w` after finitely many steps, visiting distinct nodes. *It is a cycle.* The list `w, ..., v` is a path whose consecutive nodes are joined by tree edges, and `v` is joined back to `w` by the closing edge. All nodes are different, so it is a simple cycle (for one node, a loop).

*The forest case.* When the edges laid so far form a forest, two nodes are connected exactly when there is a path between them, and the path is unique. The search from `a` follows edges outwards, so the first time `b` is discovered, the parent chain from `b` back to `a` is a path from `a` to `b`, which must be *the* path. The new edge makes it a cycle, and any cycle created by the new edge must contain it, so it is the only one.

*Leaf peeling.* In a connected graph with `n` nodes and `n` edges the cycle is the only part that cannot be taken apart from the outside. A node with degree 1 cannot lie on a cycle, since a node on a cycle has two cycle edges. Removing it leaves the same cycle in a graph with one node and one edge fewer. Repeating this removes everything that is not on the cycle: after removal of all possible leaves, every remaining node has degree at least 2, and a connected graph with `n'` nodes, `n'` edges and all degrees at least 2 has degrees exactly 2 and is a single cycle.

*One arrow per node.* Walking from a start node follows a sequence `v_0, v_1 = next[v_0], ...`. There are finitely many nodes, so some node repeats; take the first repeat, `v_j = v_i` with `i < j`. After that the walk repeats `v_i ... v_{j-1}` for ever, since `next` is a function. Nodes `v_0 ... v_{i-1}` are never seen again (the tail), and `v_i ... v_{j-1}` is the cycle, of length `j - i`.

**Check on the tiny examples.** The cycle found by the parents in the five-room example is 2, 3, 4. The path in the forest example has four rooms, as the trace shows. In the rho shape the first repeat is node 3, giving a tail of 3 and a cycle of length 3. The stress tests compare each method with a plain program on a thousand random cases: all simple paths for the forest, removal of cables and a connectivity test for the one-cycle graph, and the snippets are checked against a validity test (each consecutive pair is joined, all nodes distinct).

### What it costs

Every method is linear: `O(V + E)` for the searches and the peeling, `O(V)` for the arrow walk. The parent array takes `O(V)` memory. In the forest problem each new edge costs one search of the current forest, so a full run costs `O(m * n)`; that is fine for a few thousand edges, and a union-find structure ([[DS-06]]) is the tool for larger inputs.

### Example problem E1: the cable that closes a loop

> **Problem.** Cables are laid one after another between `n` rooms (a cable may join a room to itself, and a pair may repeat). Print `-1` if no cable closes a loop. Otherwise find the first cable that joins two rooms that were already connected, and print two lines: the number `k` of rooms on the loop it closes, and those rooms in order, starting at the first end `a` of the cable and following the earlier cables to the other end `b`.
>
> Limits: `1 ≤ n, m ≤ 2000`.
>
> Example: cables 1-2, 2-3, 2-4, 4-5, 6-7, 5-3. The last cable closes a loop, and the output is `4` and then `5 4 2 3`.

**Plan.**
1. **Process cables in order**, keeping the adjacency lists of the cables laid so far.
2. **For a new cable** `(a, b)`, run a BFS from `a` through the existing cables.
3. **If** `b` **was reached,** walk back through the parents from `b` to `a`, reverse, print and stop.
4. **Otherwise add the cable** and go on.

{{code: GR-03/loopedge.teach.cpp region=solve}}

The existing cables form a forest, because the first cable that closes a loop ends the process. So the route from `a` to `b` is unique, and the output is well defined. For a cable from a room to itself, `a == b`: the BFS starts and finishes at once, the parent of `a` is `a`, and the route is `[a]`, a loop of one room. For a repeated cable the route is `[a, b]`.

The program was compared with a plain one that lists the simple routes between the two rooms by depth-first search. The random inputs have up to 9 rooms and either random cables (loops and repeats allowed), or a tree laid in random order, with or without one extra cable. The hand-made inputs include no cables, a self-loop, a repeated cable written both ways, a triangle, a path with no loop, a square laid in two orders, a star with extra cables and a loop in a piece away from room 1.

**Cost.** `O(m * n)` in the worst case.

**Contest version.**

{{code: GR-03/loopedge.contest.cpp region=snippet}}

### Example problem E2: the one extra cable

> **Problem.** A network of `n` rooms has `n` cables and is connected, so it is a tree with one extra cable (which may join a room to itself or repeat a cable). Print the number of rooms on the loop, and those rooms in increasing order.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: cables 1-2, 2-3, 3-1, 3-4, 4-5. The loop is the triangle 1, 2, 3, so the output is `3` and then `1 2 3`.

**Plan.**
1. **Degrees.** Count the cables at each room (a self-loop counts twice).
2. **Queue every room with degree 1** and remove it: for its neighbours that are not yet removed, reduce the degree, and queue any that reach 1.
3. **The rooms never removed** are the loop. Print them in increasing order.

{{code: GR-03/unicyclic.teach.cpp region=solve}}

The loop rooms keep a degree of at least 2 for ever: two edges of the loop stay in place. A room off the loop ends up with degree 1 once everything hanging below it has been removed, and is removed in turn. Printing in increasing order sidesteps the question of which room to start from and which direction to go round, as the statement allows.

The program was compared with a plain one that removes each cable in turn and tests whether the network stays connected; the ends of the cables that can be removed are the rooms of the loop. The random inputs are random trees (a path, a star, or random) on up to 10 rooms with one extra cable, relabelled at random. The hand-made inputs include one room with a self-loop, two rooms with a double cable, a self-loop at one end, a triangle, a loop with a leaf, a square, a star with an extra cable, a triangle with a tail, a long cycle given backwards, and a loop with two branches.

**Cost.** `O(n)`.

**Contest version.**

{{code: GR-03/unicyclic.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the thread stops helping
> The thread explains parent links. It leaves out some things.
>
> | The thread says | What to remember |
> |---|---|
> | one thread, one maze | a graph may have many pieces; search from each unvisited node until a cycle is found |
> | the circle is unique | a graph may contain many cycles. The method returns the first one the search meets, not the shortest or any other particular one |
> | walking back gives the order | the order is `v` down to `w`; after reversing it is `w` up to `v`. The direction around the cycle is arbitrary in an undirected graph |
> | the thread stays where it was laid | the `parent` array is overwritten if a node is discovered again; a correct search discovers each node once |
> | the new corridor is always the closing one | in the forest problem it is, since the forest has no cycles yet. In a general graph the closing edge is whichever one the search meets |
> | a cycle has at least three rooms | self-loops and double edges give cycles of one or two nodes, and the statement says whether they count |

### Mistakes and misconceptions

> [!watch] Printing the cycle in reverse
> The walk back gives `v, ..., w`. If the statement asks for the nodes in order along the arrows, reverse the list. In a directed graph the order matters, because `w → ... → v → w` is the direction of the arrows.

> [!watch] Forgetting to add the first node
> The loop `for (x = v; x != w; x = parent[x])` stops before `w`. After the loop, add `w` itself, or the cycle is one node short.

> [!watch] Overwriting the parent
> If a node is queued twice and its parent is set both times, the walk back can follow a link that does not belong to the path. Set the parent only at the moment of first discovery.

> [!watch] Peeling nodes whose degree was never 1
> With a self-loop at a room, its degree is 2 for the loop plus the other cables. A program that counts the loop as one cable gives it degree 1 and peels it away. Count a self-loop twice.

> [!watch] Confusing the tail with the cycle
> In the walk with one arrow per node, the nodes before the first repeat are the tail and they are not on the cycle. Start the cycle at the *first repeated node*, not at the start of the walk.

> [!watch] Printing a cycle with the wrong ends
> In the forest problem, the route goes from `a` to `b`, and the new cable joins `b` back to `a`. Printing from `b` to `a`, or including the cable as an extra room, changes the answer.

> [!watch] Not reading how the cycle must be printed
> Some statements want the first node again at the end: `4`, then `1 2 3 1`. Others want each node once: `3`, then `1 2 3`. Both show the same cycle, but only one output is accepted. Compare the count and the last number with the sample.

### Check yourself

**1. Walk back.** The parents are `parent[5] = 4`, `parent[4] = 2`, `parent[2] = 1`, `parent[3] = 2`. The closing edge is `3 → 1` in a directed search where 1, 2, 3 are on the path. What is the cycle?

<details class="answer">
<summary>Show answer</summary>

Start at `v = 3`, walk up: collect 3, then `parent[3] = 2`, collect 2, then `parent[2] = 1 = w`, stop. Add 1. The list is `3, 2, 1`; reversed it is `1, 2, 3`, and the arrow `3 → 1` closes it.

</details>

**2. A self-loop.** What does the cycle-printing code return for a self-loop at room 4?

<details class="answer">
<summary>Show answer</summary>

`[4]`. Here `v = w = 4`, so the walk back collects nothing, and `w` is added once.

</details>

**3. Peeling.** A network has cables 1-2, 2-3, 3-1, 3-4, 4-5, 4-6. Which rooms are peeled, and which remain?

<details class="answer">
<summary>Show answer</summary>

Rooms 5 and 6 have degree 1 and are peeled first. Then room 4 has degree 1 (only the cable to 3) and is peeled. Rooms 1, 2 and 3 keep degree 2 and remain: they are the loop.

</details>

**4. The rho shape.** For `next = [2, 3, 1, 3]` (nodes 1 to 4, so 1→2, 2→3, 3→1, 4→3), start from node 4. What are the tail and the cycle?

<details class="answer">
<summary>Show answer</summary>

The walk is 4, 3, 1, 2, 3. Node 3 is the first repeat, at step 1. The tail is node 4 (length 1), and the cycle is 3, 1, 2 (length 3).

</details>

**5. Why unique.** Why is the loop in the forest problem unique?

<details class="answer">
<summary>Show answer</summary>

The earlier cables form a forest, and a forest has exactly one path between two connected rooms. The new cable can only close a loop together with that path.

</details>

**6. Spot the bug.** A student prints the cycle of the directed search without reversing the list `v, ..., w`. What is wrong with the output?

<details class="answer">
<summary>Show answer</summary>

The nodes come out against the direction of the arrows. For the cycle `1 → 2 → 3 → 1` the code prints `3 2 1`. If the statement asks for the order along the arrows, the list must be reversed.

</details>

### Example problem E3: the shortest loop

Which loop uses the fewest cables? One BFS from a start `s` gives all distances from `s`. A cable `v - u` that is not a tree edge closes a loop through the search tree, with a length of at most `dist[v] + dist[u] + 1`. Take the smallest value over all cables and all starts.

{{code: GR-03/girth.main.cpp region=girth}}

**Why is that right?** For a start that does not lie on the loop, the value may be too large: the two ways can share their first part. But it is never too small, since a real loop is contained in it. And if `s` lies on a shortest loop, the search reaches the loop's far side from both directions, and the value is exact. As every vertex is a start once, the minimum is right.

The cost is `O(V (V + E))`, about 20 million steps for 2,500 nodes and 5,000 cables. For **directed** graphs it is simpler: search from `s` and stop at the first arrow that leads back to `s`. With **weights**, use Dijkstra from each start in the same way, or Floyd–Warshall with a look at `dist[i][j] + w(j, k) + w(k, i)` before `k` is allowed as an intermediate stop ([[GR-04.04]]).

### Variants and extensions

- **Print any cycle of a given length.** Add a depth to the search and stop when the length matches; more difficult, and it needs care for cost.
- **The shortest cycle.** Run a BFS from every node and take the shortest way back to the start through a non-tree edge; the cost is `O(V (V + E))`.
- **All nodes on cycles.** In a directed graph these are the nodes of strongly connected components of size above one, or with a loop ([[GR-07]]).
- **Tail and cycle with many starts.** For a functional graph with `10^5` nodes and many queries, the walk is repeated per start; a smarter method colours each node once and shares the work ([[GR-07]]).
- **Union-find for cycle edges.** The first edge that joins two nodes already in the same set is the edge that closes a loop ([[DS-06]]); the path between its ends still needs a search.

### What to practise next

- Go on to [[GR-03.06]] to see how stories turn into graphs.
- Write the undirected cycle finder and test it on a triangle with a pendant node and on a graph of two cables between the same two rooms.
- Take a functional graph on 10 nodes, write the walk from every start, and check that the cycles you find are the same sets.

### Quick recap

- Keep `parent` during the search; when a closing edge is found, walk back from its start to its end, then reverse.
- Directed: the closing arrow goes to a grey node. Undirected: a non-parent edge to a node on the current path.
- A new edge in a forest closes the unique path between its ends into a loop.
- In a connected graph with one cycle, peel leaves; what remains is the cycle.
- With one arrow per node, walk and note the step of each node; the first repeat starts the cycle.
- Check short cycles (loops and double edges) against the statement.
