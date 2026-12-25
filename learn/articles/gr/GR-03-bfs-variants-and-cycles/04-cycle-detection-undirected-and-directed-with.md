---
id: GR-03.04
title: "Cycle detection (undirected, and directed with three colours)"
level: L4
hard: false
prereqs: [GR-03.03]
cues: ["cycle detection", "detect a cycle", "does the graph contain a cycle", "cycle in an undirected graph", "cycle in a directed graph", "three colours white grey black", "back edge", "parent edge not parent node", "multiple edges form a cycle", "self loop is a cycle", "forest check", "deadlock detection", "circular dependency", "DFS on the current path", "an edge to a grey node", "edges equal vertices minus components"]
---

> [!story] Chalk on the corridors
> Imogen is the night guard of a museum with a maze of corridors. To avoid walking in circles she carries chalk. When she walks into a room for the first time she draws a grey cross on its door. When she has explored everything behind that room and walks back out, she turns the cross black. If she ever finds a corridor that leads to a room with a **grey** cross, she knows she has walked in a circle: that room is still open behind her, so following the corridors from it led back to it. A **black** cross means nothing of the kind. That room is finished, and everything beyond it was checked. Reaching a black room by a second route is no circle at all.

Does this graph contain a cycle? It is one of the oldest questions about graphs, and it appears in many costumes. Can a set of tasks with "A needs B" rules be done in some order? Can a group of processes that wait for each other get stuck? Is this network of cables a tree, or does it have a loop? All of them ask whether following the arrows or the edges can bring you back to where you started.

Depth-first search answers it in linear time, but the rule is different for the two kinds of graph. In an **undirected** graph, seeing a node again through an edge other than the one you arrived by means a cycle. In a **directed** graph that is not enough: you need the three colours of the museum guard. This section explains both, and the one detail in the undirected case that trips people up: parallel edges.

### The picture: chalk marks on one-way corridors

> [!picture] White, grey and black rooms
> The colours of the chalk marks tell where each room stands in the search.
>
> | In the museum | In the program |
> |---|---|
> | a room with no cross | `WHITE`: not visited yet |
> | a grey cross | `GREY`: visited, and the search is still inside it or behind it; it is on the current path |
> | a black cross | `BLACK`: finished; all its corridors have been explored |
> | the chain of grey rooms from the entrance to where Imogen stands | the recursion stack, the current path |
> | a corridor into a grey room | a **back edge**: it closes a cycle |
> | a corridor into a black room | a forward or cross edge: harmless |
> | the corridor she came through | the parent edge in an undirected graph: it must be skipped |
> | two corridors between the same pair of rooms | parallel edges: a cycle of length two |

![Five numbered nodes. The nodes one, two, four and five are in a row joined by arrows and are drawn as grey nodes, the current path. Node three hangs below, black and finished, with arrows into it from one and two. An arrow goes back from five to four and is drawn in red as a back edge closing a cycle. Node six stands apart and is white, not yet visited.](img/colours.svg)

The picture shows a search in the middle of its work. The grey nodes form the path from the start to the current node. The red arrow from 5 goes back to the grey node 4: that arrow, together with the grey path from 4 to 5, is a cycle. The arrows into the black node 3 look like "a second way in", but they do not close a cycle.

The trace runs the three-colour search on a graph with six nodes. Read the colours column from left to right and watch the grey nodes pile up and then turn black.

{{trace: GR-03/colours.trace.md}}

### The idea in plain words

**Undirected graph.** Run a DFS. When you stand at `v` and look at a neighbour `w`, there are three cases. If the edge is the one you came by, ignore it. If `w` is new, go into it. If `w` has been seen before and the edge is a different one, you have found a cycle: there is a path from `w` to `v` along the search tree, and this edge closes it.

**Skip the edge, not the node.** The edge you arrived by must be skipped, and the right way to identify it is by its **number**, not by the node at its other end. If two edges join the same pair of rooms, the second one is a different edge to the same parent node, and it makes a cycle of length 2. Store an id with each edge in the adjacency list, as the code below does.

**Self-loops.** An edge from a node to itself is a cycle of length 1. In the adjacency lists it appears at the node, and `w == v` has been seen, so the rule finds it without a special case.

**Directed graph.** Remembering "seen" is not enough: in `1 → 2`, `1 → 3`, `2 → 3`, node 3 is reached twice, and there is no cycle. Instead keep three colours. `WHITE` is new. `GREY` means the node is on the current path: you have entered it and not yet left. `BLACK` means finished. An edge `v → w` into a grey `w` closes a cycle (the grey path from `w` to `v` plus this edge). An edge into a black `w` does not, because `w` has finished and never found a way back to the path.

**Several components.** Start a search from every node that is still white. A cycle may live in any component.

**Count method for undirected graphs.** A graph with `n` nodes, `m` edges and `c` connected components is a forest exactly when `m = n - c`. If `m > n - c`, there is a cycle. This needs the number of components ([[GR-02.02]]) and no search for the cycle itself. It does not tell you *where* the cycle is.

**Other tools.** A union-find structure detects a cycle in an undirected graph as edges arrive ([[DS-06]]). A topological sort detects a cycle in a directed graph: if it cannot remove all nodes, a cycle remains ([[GR-06]]). The DFS methods here also give the cycle itself, which is the subject of [[GR-03.05]].

### A tiny example by hand

**Undirected.** Cables join rooms: 1-2, 2-3, 3-1. Start at room 1 with no parent edge.

1. Enter room 1 (seen). Look at cable 0 (1-2): room 2 is new. Go in, with parent cable 0.
2. In room 2: cable 0 is the parent, skip it. Cable 1 (2-3): room 3 is new. Go in, with parent cable 1.
3. In room 3: cable 1 is the parent, skip it. Cable 2 (3-1): room 1 has been seen, and cable 2 is not the parent. **Cycle found.**

Now change the cables to 1-2 and 1-2 (two cables between the same rooms). Enter room 1, take cable 0 to room 2. In room 2, cable 0 is the parent and is skipped, but cable 1 goes to room 1, which is seen. A cycle. If the rule had been "skip the parent *room*", the second cable would have been skipped too.

**Directed.** Arrows `1→2`, `2→3`, `3→1`. Enter 1 (grey), 2 (grey), 3 (grey). From 3 the arrow goes to 1, which is grey: a cycle. With arrows `1→2`, `1→3`, `2→3` instead: enter 1 (grey), go to 2 (grey), go to 3 (grey), 3 has no arrows so it turns black, 2 turns black. Back at 1, look at the arrow to 3: black, no cycle. Then 1 turns black. No cycle anywhere.

### The precise version

Undirected: the adjacency list stores `(neighbour, edge id)`. The search is told the id of the edge it came by and skips only that one:

{{code: GR-03/snippets.cpp region=cycle-undirected}}

Directed: three colours. The function returns true as soon as it finds a grey neighbour:

{{code: GR-03/snippets.cpp region=cycle-directed}}

In both, the main program loops over all nodes and starts a search from each white one, for example `if (colour[v] == WHITE) found = hasCycle(v, adj, colour);`, and stops as soon as `found` becomes true.

The run below tests three versions of the undirected check on random cable networks with repeated cables. One counts any node seen again, but skips the parent room. One counts only grey nodes and skips the parent room. One counts only grey nodes and skips the parent cable by its id:

{{code: GR-03/cables.run.md}}

Rules to remember:

1. **Undirected:** skip the parent *edge* (by id), never the parent node.
2. **Directed:** use three colours; only an edge into a grey node closes a cycle.
3. **Start from every white node,** since a cycle may be in any component.
4. **Self-loops and repeated edges** are cycles; do not filter them out unless the problem says so.
5. **Mark a node grey on entry and black on exit,** in that order, at the right place in the code.
6. **For deep graphs use an explicit stack,** because recursion may overflow at about `10^5` levels.

### Why it works

**In one breath.** A DFS keeps the current path as its grey nodes, and a cycle means some edge leaves the path from below and lands back on it.

**The undirected case.** Suppose the DFS finishes without ever meeting a seen node by a different edge. Then every edge of the graph is either a tree edge (it discovered a new node) or the parent edge seen from the child side. So the edges are exactly the tree edges, and a graph made only of tree edges is a forest. Conversely, if the DFS meets a seen node `w` from `v` by an edge other than the parent edge, then `w` is on the path from the root to `v`, or the edge would have been found earlier from the other side. The tree path from `w` to `v` plus this edge is a cycle.

**The directed case.** *If the search finds a grey node:* the grey nodes form a directed path from the root to the current node, since each was entered from the previous one. An arrow from `v` back to a grey `w` gives the path `w → ... → v` and the arrow `v → w`: a cycle. *If the graph has a cycle:* take the first node `x` of a cycle that the search enters. All other nodes of the cycle are white then and reachable from `x` along the cycle, so they will all be entered while `x` is still grey, before `x` finishes. When the search reaches the node `y` on the cycle right before `x`, the arrow `y → x` goes to a grey node. The search finds it. *Why black is safe:* a black node finished without finding a grey node among everything reachable from it, so an arrow from the current path into it creates no new cycle.

**Check on the tiny example.** In the three-cable triangle the search meets room 1 again at the third cable. In the double-cable graph it meets room 1 at the second cable of room 2. In the directed triangle it meets the grey node 1 from node 3, and in the three-arrow graph the arrow into black node 3 is ignored. The stress tests compare each check with a plain program: removal of each cable and a connectivity test for undirected graphs, and a transitive closure for directed graphs, on a thousand random graphs each.

### What it costs

Each node is entered once and each edge is looked at once from each end (undirected) or from one end (directed): `O(V + E)` time and `O(V)` memory for the colours and the recursion. The recursion depth can be `V`, which is why long chains may need an explicit stack, or a larger stack limit set by the judge.

### Example problem E1: is the cable network a forest?

> **Problem.** There are `n` rooms and `m` two-way cables. A cable may join a room to itself, and two rooms may have several cables. Print `YES` if some cables form a closed loop, and `NO` if the network is a forest.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: cables 1-2, 2-3, 3-1 give `YES`; cables 1-2, 3-4 give `NO`.

**Plan.**
1. **Adjacency lists** of `(neighbour, id)`.
2. **DFS** from each unvisited room with the id of the arrival cable (`-1` at the start).
3. **Return true** when a seen room is met by a cable other than the arrival cable.

{{code: GR-03/forest.teach.cpp region=solve}}

Each cable is stored twice, once at each end, with the same id. A self-loop is stored twice at the same room. When the search arrives at room `v` through cable `c`, the arrival copy of `c` is skipped; the other copy of a self-loop (at `v` itself) is not the arrival cable, and the room is seen, so the loop is found.

The program was compared with a plain one that tests every cable: a cable lies on a loop exactly when its ends stay connected after it is removed. The random inputs have up to 8 rooms and either random cables (loops and repeats allowed), a random forest, or a forest with one extra cable. The hand-made inputs include no cables, a self-loop, one cable, two cables between the same rooms, a path, a triangle, two separate pieces, a loop away from room 1, a star and a star with an extra cable.

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-03/forest.contest.cpp region=snippet}}

### Example problem E2: deadlock check

> **Problem.** `n` processes and `m` waiting rules `a b`, each meaning "process `a` waits for process `b`" (a process may wait for itself). A deadlock is a group of processes that wait for each other in a circle. Print `YES` if a deadlock is possible and `NO` otherwise.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: rules 1 2, 2 3, 3 1 give `YES`; rules 1 2, 1 3, 2 3 give `NO`.

**Plan.**
1. **Directed adjacency lists.**
2. **Three colours.** Search from every white process.
3. **Return true** when a rule leads to a grey process.

{{code: GR-03/deadlock.teach.cpp region=solve}}

The colour is set to grey when the function starts and to black right before it returns false. A path that ends in a dead end (no rules) turns black at once. The self-wait `a a` is a rule from `a` to a grey `a`, found immediately.

The program was compared with a plain one that computes the transitive closure of the rules and asks whether some process can reach itself. The random inputs have up to 8 processes, either random rules, or rules that all point from a lower to a higher random rank (acyclic), sometimes with the first rule turned round. The hand-made inputs include no rules, a self-wait, a rule between two processes, two processes waiting for each other, a diamond, a triangle, a cycle behind a chain, a cycle in one of two pieces, and a long reversed chain.

**Cost.** `O(n + m)`.

**Contest version.**

{{code: GR-03/deadlock.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the chalk stops helping
> The three colours explain the directed case. They leave out some things.
>
> | The chalk says | What to remember |
> |---|---|
> | the grey cross shows a cycle in any graph | in an undirected graph there are no black-versus-grey distinctions to make; the question is only whether the edge is the arrival edge |
> | black rooms are never visited again | true, and that is what makes the search linear. A black room may still be *looked at* from many places |
> | the grey rooms are a chain | only along tree edges. A grey node reached from a different path is still on the current path |
> | the guard can see which corridor she came through | the code must store the edge id, or a loop of length 2 is missed |
> | one corridor system | there may be several separate pieces, and each needs its own start |
> | a cycle found means a cycle printed | the search stops with `true`; printing the cycle needs parent pointers, which is the next section |

### Mistakes and misconceptions

> [!watch] Skipping the parent node in an undirected graph
> A second cable between the same two rooms is then missed, because the search skips every edge to the parent room. Identify the arrival edge by its id.

> [!watch] Using only "seen" in a directed graph
> The arrows `1→2`, `1→3`, `2→3` reach node 3 twice, and the graph has no cycle. Without the grey and black distinction the program says `YES`. The question is whether the node is on the *current path*.

> [!watch] Forgetting to turn a node black
> If a node stays grey after it finishes, a later search from another branch meets it and reports a cycle that is not there. Set black right before leaving the function.

> [!watch] Starting only from node 1
> Nodes 1 and 2 are joined by one road, and 3, 4, 5 form a triangle. A search from node 1 sees two nodes and reports "no cycle". The triangle was never visited. The sample is often connected and does not show this. Loop over all nodes, and start a search at each unvisited one.

> [!watch] Recursion depth on a long path
> A chain of `2 * 10^5` nodes may overflow the call stack. Use an explicit stack with a pointer per node (as in [[GR-02.01]]), or ask for a bigger stack.

> [!watch] Counting a node's own parent as a cycle
> In an undirected graph every edge appears twice. Without the arrival test the search sees the way back to its parent and says `YES` for every graph that has an edge.

> [!watch] Comparing `m` with `n` in a graph with several pieces
> "A cycle needs at least `n` edges" is true only for a connected graph. A triangle and two single rooms have `n = 5` and `m = 3`, and there is a loop. For an undirected graph with `c` components, the right test is `m > n - c`.

### Check yourself

**1. Which colour?** In a directed DFS you reach an arrow `v → w` where `w` is black. Is there a cycle through this arrow?

<details class="answer">
<summary>Show answer</summary>

No. A black node has finished, and nothing reachable from it is on the current path, so it cannot lead back to `v`. The arrow is a forward or cross edge.

</details>

**2. Hand run.** Directed arrows `1→2`, `2→3`, `3→2`. Does the search from node 1 find a cycle, and when?

<details class="answer">
<summary>Show answer</summary>

Yes. Path 1, 2, 3 is grey when the arrow `3→2` is examined, and node 2 is grey. The cycle is 2, 3.

</details>

**3. Parallel cables.** Rooms 1 and 2 have two cables. Why does skipping by edge id find the loop but skipping by parent room does not?

<details class="answer">
<summary>Show answer</summary>

The search goes from room 1 to room 2 by cable 0. In room 2 the cable 1 leads to room 1. By id, cable 1 is not the arrival cable, and room 1 is seen: a loop. By parent room, cable 1 also leads to the parent and would be skipped.

</details>

**4. Counting.** A graph has 10 nodes, 12 edges and 3 connected components. Is there a cycle?

<details class="answer">
<summary>Show answer</summary>

Yes. A forest with 3 components has `10 - 3 = 7` edges. With 12 edges there are `12 - 7 = 5` edges too many, and each extra edge closes a cycle.

</details>

**5. Self-loop.** In a directed graph, `a → a` is a rule. Does the three-colour search find it?

<details class="answer">
<summary>Show answer</summary>

Yes. `a` is grey when its own arrow is examined, and the arrow leads to a grey node.

</details>

**6. Spot the bug.** A student writes the directed check with a single `seen` array, setting `seen[v] = 1` on entry, and `return true` if a neighbour is seen. What happens on `1→2`, `1→3`, `2→3`?

<details class="answer">
<summary>Show answer</summary>

It answers `YES`. Node 3 is seen through node 2 and then seen again from node 1. The arrow `1→3` leads to a visited node, but one that is already finished, so no cycle exists. The program needs the grey and black colours.

</details>

### Variants and extensions

- **Number of cycles and cycle rank.** For an undirected graph, `m - n + c` is the number of independent cycles. It is 0 for a forest and 1 for a graph with exactly one cycle, the case of [[GR-03.05]].
- **Cycle through a given node.** Search from that node and look for an arrow back to it.
- **Bipartite check.** A graph has no odd cycle exactly when it can be two-coloured ([[GR-02.06]]).
- **Directed cycles and order.** A directed graph without cycles has a topological order, and the order can be found with a queue of nodes with no incoming arrows ([[GR-06]]).
- **Strongly connected components.** If you need every node that lies on some cycle, the tool is strongly connected components ([[GR-07]]).

### What to practise next

- Go on to [[GR-03.05]] to print a cycle.
- Write the iterative version of the three-colour search with an explicit stack and a pointer per node.
- Take a project plan with 10 tasks and some "needs" rules and check by hand whether the rules contain a cycle.

### Quick recap

- A cycle means following edges or arrows can lead back to the start.
- Undirected: DFS, skip only the arrival edge by id; a seen node met by another edge is a cycle.
- Directed: three colours; an arrow into a grey node closes a cycle, an arrow into a black node does not.
- Start a search from every white node, and handle self-loops and repeated edges as cycles.
- The cost is `O(V + E)`; deep graphs need an explicit stack.
- `m > n - c` also shows a cycle in an undirected graph.
