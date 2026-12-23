---
id: GR-02.05
title: "Rebuilding the path from parent links"
level: L3
hard: false
prereqs: [GR-02.04]
cues: ["parent array", "parent links", "reconstruct the path", "print the route", "walk back from the target and reverse", "predecessor array", "BFS tree", "search tree", "path in a tree by climbing parents", "lexicographically smallest shortest path", "route as well as the distance", "the start is its own parent", "unreachable target", "shortest path with printed nodes", "path between two nodes of a tree", "depth array and parent array", "meeting node of two climbs"]
---

> [!story] The breadcrumbs
> Hansel walks through a forest and drops a crumb at every fork he reaches for the first time. Each crumb says where he came from: "I got here from the oak", "I got here from the stream". Suppose he explores forks in breadth-first layers, so his first arrival at each fork uses the fewest steps. Later he wants to recover that shortest way from the cottage to the mill. He does not remember the walk, but he does not need to. At the mill there is a crumb saying "from the bridge". At the bridge, a crumb says "from the stream". At the stream, "from the cottage". He follows the crumbs backwards and gets to the cottage, then reads his own list in reverse: cottage, stream, bridge, mill. The crumbs are **parent links**. They let a search that only measured distances also tell you the route.

A distance is often not enough. The problem may ask you to print the route, the moves, or the nodes along the way. The method is always the same: while searching, remember for each node the node that found it. Afterwards, walk from the target back to the start, collecting nodes, and reverse the list. This article does that for a graph search, and then uses the same trick on a tree, where the route between any two nodes is unique.

### The picture: breadcrumbs in a forest

> [!picture] A crumb at every first visit
> The crumb is written once, when the fork is first reached. Reading them backwards from the mill gives the route home, and reading that list in reverse gives the route there.
>
> | In the forest | In the program |
> |---|---|
> | a fork | a node |
> | the crumb "I came from the stream" | `parent[node] = stream` |
> | the first time Hansel reaches a fork | the moment the search sets `parent` (never changed after) |
> | the cottage, where there is no earlier fork | the source, whose parent is itself (or a marker) |
> | following the crumbs from the mill | `for (v = target; v != source; v = parent[v])` |
> | reading the list the other way round | `reverse(path)` |
> | a fork with no crumb | a node the search never reached: `parent == 0` |

![The elevator route from floor two to floor fourteen: parent links point backwards from fourteen to nine, four, seven and two. The walk back gives fourteen, nine, four, seven, two; reversed it is two, seven, four, nine, fourteen.](img/breadcrumbs.svg)

The trace runs a breadth-first search for an elevator that stands on floor 2 and must reach floor 14. The up button moves 5 floors and the down button 3. In each row the middle column shows which floors were found from the floor taken out of the queue.

{{trace: GR-02/path.trace.md}}

The search stops when floor 14 gets a parent: it was found from 9. The walk back reads the crumbs: 14, from 9, from 4, from 7, from 2. Reversed, the route is `2 > 7 > 4 > 9 > 14`: up, down, up, up. The number of presses is one less than the number of floors on the route.

### The idea in plain words

**Store the parent.** In the search, when node `w` is first reached from `v`, write `parent[w] = v`. A node's parent is the node that discovered it, and it is written once. For a breadth-first search the first discoverer lies on a shortest path, so the parent links give shortest routes.

**The source needs a marker.** The source has no discoverer. Either set `parent[source] = source` (a node that is its own parent), or use a special value such as `-1`. A common trick for nodes numbered from 1 is to let `0` mean "not reached" and to set `parent[source] = source`, so that "has a parent" and "has been reached" are the same test.

**Walk back, then reverse.** Start at the target `t`. Add `t` to a list, move to `parent[t]`, and repeat until you are at the source. Add the source. The list runs from `t` to `s`; reverse it.

**The route is the search tree.** The parent links form a tree rooted at the source, the *BFS tree*. Every node in it has exactly one route to the root, and that is a shortest route.

**Which route, if several are shortest?** The parent links give one of them, and it depends on the order in which neighbours are tried. If the statement wants a particular one, it will say so. The common choice is "the smallest when compared node by node". Breadth-first search gives exactly that if every list is tried in increasing order, as the proof below shows.

**If the target was not reached.** `parent[target]` is still the "unreached" value. Print `-1` (or whatever the statement says) and do not start the walk back: following links from an unreached node would never get to the source.

**One search, many routes.** The parent array describes the route to *every* reached node. If the questions have the same source, run the search once and rebuild each route in time proportional to its length.

**Paths in a tree.** In a tree there is exactly one route between two nodes, so any search gives the same route, and no tie-break is needed. Root the tree anywhere (breadth-first search gives a parent and a depth for every node), then climb from both ends: whichever of the two current nodes is deeper steps to its parent, until the two climbs meet. The left half of the route is the nodes of the first climb, and the right half is the nodes of the second, reversed. The meeting node belongs to the route once.

### A tiny example by hand

The elevator route of the trace, step by step.

- Queue `[2]`, `parent[2] = 2`. Take 2: down gives `-1` (outside), up gives 7: `parent[7] = 2`. Take 7: down gives 4 and up gives 12: `parent[4] = 7`, `parent[12] = 7`.
- Take 4: down gives 1 (`parent[1] = 4`), up gives 9 (`parent[9] = 4`). Take 12: down 9 (already has a parent), up 17 (outside). Take 1: up gives 6 (`parent[6] = 1`).
- Take 9: down 6 (already has a parent), up 14: `parent[14] = 9`. The goal has a parent: stop.
- Walk back: 14, then `parent[14] = 9`, then `parent[9] = 4`, `parent[4] = 7`, `parent[7] = 2`. The walk stops at 2, the source, and 2 is added.
- Reverse: `2 7 4 9 14`. Four presses.

### The precise version

The search that stops as soon as the target has a parent, and the walk back. It returns an empty list when the target cannot be reached.

{{code: GR-02/snippets.cpp region=path-rebuild}}

Rules to remember:

1. **Set** `parent` **when you push,** exactly where you would set `dist`; it is the same first-visit rule.
2. `0` **means unreached** for nodes `1..n`, and the source is its own parent. For nodes numbered from 0 use `-1`.
3. **Stop the loop at the source,** not at node 0 or 1, and add the source after the loop.
4. **Reverse at the end** if the route must run from the source to the target.
5. **The number of edges is the length of the list minus one.** Check against the sample.
6. **Try the neighbours in increasing order** when the statement asks for the smallest route.

### Why it works

**In one breath.** Each parent link goes to a node that was reached earlier, and one step closer to the source; so following the links must end at the source in exactly `dist[target]` steps.

**The full argument.** We prove three things about breadth-first search with parent links.

*The walk back reaches the source.* When `parent[w] = v` is written, `dist[w] = dist[v] + 1`. So each step of the walk back lowers `dist` by exactly 1. The target has distance `D`, so after `D` steps the walk is at a node with distance 0, which is the source, and it stops there. The route has `D + 1` nodes, `D` edges, and uses real edges, because `parent[w] = v` was written only along an edge `v → w`. So the route has the shortest possible length.

*Tie-break.* Suppose every list is read in increasing order. We claim that the route that the parent links give to a node `x` is the smallest of all shortest routes to `x`, comparing the routes node by node from the source. We prove it by induction on the distance, together with the statement: *the nodes in the queue come out in increasing order of their own best route.* At distance 0 there is one route. Suppose the claim holds for all nodes at distance `d` and the nodes of distance `d` leave the queue in the order of their best routes, from smallest to largest. A node `x` at distance `d + 1` is found by the first node of distance `d` that has an edge to it. For each predecessor `u` with an edge `u → x` and distance `d`, the smallest candidate route is the best route to `u` followed by `x` (the best prefix is always the right prefix, since a smaller prefix of the same length gives a smaller route). The first neighbour out of the queue has the smallest best route, so it gives the smallest route to `x`. And the new nodes enter the queue in the order of their discoverer first and their own label second, which is exactly the order of their best routes, so the statement carries over to distance `d + 1`.

*In a tree the route is unique.* There is exactly one simple path between two nodes. The climbing method gives one: each step moves a node to its parent, so the nodes on each climb really are connected. The climbs stop when they meet, at a node that is an ancestor of both. Because each step moves the deeper node, they cannot pass each other, and they meet exactly at the lowest common ancestor. The route is the first climb, the meeting node, and the second climb reversed.

**Check on the tiny example.** Read `parent[7] = 2` aloud as “we reached 7 from 2”. Following parents takes us **backwards**, `14 → 9 → 4 → 7 → 2`. Reverse that list to travel **forwards**, `2 → 7 → 4 → 9 → 14`. Five floors mean four presses. Could we also take `2 → 7 → 12 → 9 → 14`? Yes. Both routes take four presses. The first difference is 4 versus 12. Floor 4 enters the queue first, so it claims 9 before 12 can.

### What it costs

The search costs what the search costs: `O(n + m)`, or the number of states times moves. The walk back costs the length of the route, at most `n`. Memory is one extra array. The output can be long: a route of `10^5` nodes printed `q` times for `q` questions can be a lot of output, so check the statement for a limit.

### Example problem E1: the route of the elevator

> **Problem.** The elevator problem of [[GR-02.04]]: floors `1..L`, start `a`, goal `b`, the up button moves `u` floors, the down button `d`. If the goal cannot be reached, print `-1`. Otherwise print the fewest presses `k` on the first line and the `k + 1` floors visited, from `a` to `b`, on the second. If several shortest routes exist, print the one that is smallest when compared floor by floor.
>
> Limits: `1 <= L <= 10^6`.
>
> Sample input: `15 2 14 5 3`. Sample output: `4` and `2 7 4 9 14`.

**Plan.**
1. **Search** from `a`, trying the down button first (the smaller floor), recording the parent of every floor.
2. **Stop** when the goal has a parent, or when the queue is empty.
3. **Walk back** from the goal, add the start, and reverse.

{{code: GR-02/route.teach.cpp region=solve}}

The program was compared with a brute-force program that works differently. It first computes, for every floor, the number of presses to *reach the goal* by repeating sweeps until nothing changes. Then it walks forward from the start and at every floor takes the smallest next floor whose own count is exactly one less. The random buildings have 1 to 30 floors and button sizes from 1 to 7. The hand-made inputs include one floor, ten floors with buttons of size 1, a start equal to the goal, steps of 3 up and 3 down from floor 1 to floor 10, buttons 3 up and 1 down from floor 1 to floor 2, a 100-floor building crossed in both directions, steps of 5 up and 5 down from floor 3 to floor 4 (out of reach), a 2,000-floor building with a long route, a goal reached by a start equal to the goal with steps of 1, a 12-floor building with 2 up and 1 down from floor 1 to floor 12, and a start at floor 9 with the goal at floor 1 and steps of 4.

**Cost.** `O(L)`, plus the length of the route to print.

**Contest version.** The same arrays; the loop over the two moves is written as a braced list.

{{code: GR-02/route.contest.cpp region=snippet}}

### Example problem E2: the route between two nodes of a tree

> **Problem.** A tree has `n` nodes and `n - 1` edges. For each of `q` questions `u v`, print the nodes on the route from `u` to `v`, in order, separated by spaces. If `u = v` print that single node.
>
> Limits: `1 <= n <= 10^5`, `1 <= q <= 10^5`, and the sum of the lengths of all the printed routes is at most `10^6`.
>
> Sample input: `7 3`, the edges `1 2`, `1 3`, `2 4`, `2 5`, `3 6`, `3 7`, and the questions `4 5`, `4 7`, `6 6`. Sample output: `4 2 5`, `4 2 1 3 7`, `6`.

**Plan.**
1. **One breadth-first search** from node 1 gives `parent` and `depth` for every node.
2. **Per question** climb from `u` and `v` as described: the deeper node steps up, until the two meet. Collect the left climb, the meeting node, and the right climb reversed.

{{code: GR-02/treepath.teach.cpp region=solve}}

The program was compared with a brute-force program that uses neither parents nor depths. For every question it runs a recursive search from `u` over a matrix, keeping the path it has taken in a vector, and stops when it arrives at `v`. The random trees have 1 to 9 nodes, with labels shuffled, and are a path, a star or a random tree, with 1 to 6 questions. The hand-made inputs include one node with one question, two nodes with questions in both directions, three nodes with edges given backwards, a chain of 14 nodes with questions between its ends, a star of eight nodes, and a binary tree of seven nodes.

**Cost.** `O(n + q + total route length)`, because a climb never takes more steps than the route is long.

**Contest version.** The same arrays and a small lambda for the climb.

{{code: GR-02/treepath.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Hansel's crumbs are in the forest
> The crumbs stay where they are. A program has one array, and it can be misread.
>
> | The forest says | The program must also handle |
> |---|---|
> | each fork has a crumb | a node never reached has no crumb: check before you walk back |
> | the cottage is where the walk ends | the source must be marked (own parent, or `-1`), or the loop does not stop |
> | the crumbs show one route | several shortest routes may exist; the statement decides which to print |
> | the walk back is natural | it gives the route in reverse; reverse it before printing |
> | the forest has a few forks | a route of `10^5` nodes printed `10^5` times contains `10^10` node labels, plus separators: check the output limit |

### Mistakes and misconceptions

> [!watch] Walking back from an unreached target
> If `parent[target]` was never set, the loop `v = parent[v]` goes to 0 (or garbage) and never reaches the source. Test reachability first.

> [!watch] Leaving out the start
> `while (v != source)` ends when the start is reached, before it is written down. The route 1–4–7 is printed as `4 7`, and its length is wrong as well. Add the start after the loop.

> [!watch] Printing the route backwards
> The parent links lead from the goal to the start: 7, 4, 1. In an undirected graph many judges even accept that at first sight, but the statement demands a route **from 1**. Reverse the list before printing.

> [!watch] Setting `parent` more than once
> If you write `parent[w] = v` every time an edge to `w` is seen, the last writer wins, and the route may be longer than the shortest. Write it once, when `w` is first reached.

> [!watch] Parents from depth-first search
> Parent links from a depth-first search form a route, but not a shortest one. Use them for tree structure, not for the fewest moves.

> [!watch] Counting nodes for edges
> A route with `k + 1` nodes has `k` moves. Print `k`, not the length of the list.

> [!watch] Expecting one particular shortest route
> There are two routes with 3 moves, and the sample shows the other one. If the statement says "any", yours is right. If it asks for the smallest in dictionary order, visiting the neighbours in sorted order is only half of it: search from the **target**, and then always walk to the smallest neighbour that is one step closer.

### Check yourself

**1. Walk back.** The parents are `parent[5] = 5`, `parent[3] = 5`, `parent[8] = 3`, `parent[2] = 8`. What is the route from 5 to 2?

<details class="answer">
<summary>Show answer</summary>

Walk back from 2: `2, 8, 3, 5`. The source 5 is its own parent, so the walk ends there. Reversed: `5 3 8 2`, three moves.

</details>

**2. Unreached.** The target has `parent = 0` after the search. What should the program print for a request of the route?

<details class="answer">
<summary>Show answer</summary>

What the statement asks for an impossible route, usually `-1` or "IMPOSSIBLE". It must not run the walk back.

</details>

**3. Tie-break.** Two shortest routes from 1 to 5 are `1 2 5` and `1 3 5`. Which one does breadth-first search with increasing lists give?

<details class="answer">
<summary>Show answer</summary>

`1 2 5`. Node 2 comes before node 3 in the list of node 1, so 2 enters the queue first and is the first to reach 5.

</details>

**4. Tree climb.** In a rooted tree, `u` is at depth 5 and `v` at depth 2. Which node moves first?

<details class="answer">
<summary>Show answer</summary>

`u`, the deeper one, steps to its parent. This continues until the depths are equal. Then, if the nodes differ, both step up together until they meet.

</details>

**5. Output size.** `n = 10^5` in a path graph and `q = 10^5` questions from one end to the other. Why does the walk-back method not fit?

<details class="answer">
<summary>Show answer</summary>

Each route has `10^5` nodes, so the output alone is `10^10` numbers. The method is fine; the output limit is the problem. Statements either bound the total output or ask for the length only.

</details>

**6. Spot the bug.** The code writes `parent[w] = v` for every edge `v → w` it examines, even if `w` already has a parent. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

A node's parent is overwritten by later discoverers, which are no closer to the source. The walk back can then follow a longer route, or even a cycle of parents. Write the parent only when the node is first reached.

</details>

### Variants and extensions

- **Printing the moves, not the nodes.** Store the move that led to each node (`U`, `D`, `L`, `R`, or the button name) and walk back along those.
- **Routes through a required node.** For the shortest walk from s through a required node x to t in a unit-edge graph, join shortest s-to-x and x-to-t routes, omitting one duplicate x. The walk may revisit vertices. Requiring a simple path adds a different constraint, so adding the two distances alone is insufficient.
- **Parent links from depth-first search** give the search tree, which later algorithms use for structure rather than distance ([[GR-06]], [[GR-08]]).
- **Binary lifting** answers "the `k`-th ancestor of a node" and "lowest common ancestor" in `O(log n)` per question when climbing step by step is too slow ([[TR-03]]).
- **Counting the routes** instead of printing one is a second table over the layers of the search ([[GR-04]]).

### What to practise next

**Try assignment 05 without the example code.** Open `05.cpp` in the GR-02 Practice folder and run `node check.mjs 05`. Predict the sample result before compiling.

<details class="answer">
<summary>Check your program by hand</summary>

Expect `1 2 5`. Reading neighbours in input order can give `1 3 5`, which is just as short but loses the tie. Test 2 removes both edges to 5, so expect `-1`. For test 3, compare `1 2 6 7` with `1 3 4 7`. The choice at 2 versus 3 settles the tie before 6 versus 4 matters. On input `1 0`, print `1`. The route has one vertex even though it has no edges.

</details>

- Continue with [[GR-02.06]]: colouring a graph with two colours, the last search idea in this article.
- Modify the elevator route to print the buttons (`U` or `D`) instead of the floors.
- Run the tree-path program on a path of `10^5` nodes and measure the climbing cost.

### Quick recap

- Remember who found each node: `parent[w] = v`, written once, when `w` is first reached.
- Walk back from the target until the source, adding each node, then reverse the list.
- The source is its own parent (or `-1`); an unreached target has no parent, and nothing should be walked back.
- A breadth-first search with lists in increasing order gives the smallest of the shortest routes.
- In a tree the route is unique: with a parent and depth array, climb the deeper end until the two climbs meet.
- Check the length of the output before printing many long routes.
