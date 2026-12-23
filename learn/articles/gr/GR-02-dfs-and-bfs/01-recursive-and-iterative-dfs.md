---
id: GR-02.01
title: "Recursive and iterative DFS"
level: L3
hard: false
prereqs: [ADH-01, GR-01.02]
cues: ["depth-first search", "DFS", "recursive DFS", "iterative DFS with a stack", "explicit stack", "visited array", "mark on entry", "mark on push", "preorder and postorder", "entry order and finish order", "recursion depth", "stack overflow in DFS", "reachability", "which nodes can I reach", "directed graph reachability", "search tree", "back to the start", "chain of 100000 nodes", "pointer per node for iterative DFS"]
---

> [!story] The cave and the ball of thread
> Mira enters chamber 1, follows a tunnel to 2, then another to 3. The next tunnel brings her back to 1. In the dark all three chambers look alike. What would stop her walking the same triangle all afternoon?
>
> She chalks a cross on each chamber as soon as she enters it. Now she can recognise 1. But back in 3 she has a new problem. If every exit leads to a cross, how does she get back to the last fork?
>
> She ties a thread at the entrance and pays it out whenever she enters a new chamber. At a dead end she winds it back one tunnel and tries the next exit. The cross in 3 stays put even after she leaves. **The chalk remembers everywhere she has been. The thread remembers only the path she is on.**

That is **depth-first search**, usually written DFS. It goes as deep as it can along one road, marks every node it enters, and steps back only when it is stuck. It is the basic way to answer "what can I reach from here?" and it is the first move of almost every graph algorithm that follows in this series. This article shows the search twice, once with recursion and once with a stack of your own, and it explains when the second form is the one you must use.

### The picture: a cave and a ball of thread

> [!picture] Thread and chalk
> The thread is the path from the entrance to where you stand. The chalk is the table of nodes already seen.
>
> | In the cave | In the program |
> |---|---|
> | a chamber | a node |
> | a tunnel | an edge, found in `adj[v]` |
> | a chalk cross on the wall | `seen[v] = 1` |
> | the thread from the entrance to here | the recursion stack, or the explicit stack of your own |
> | "take the first tunnel not tried yet" | the loop over `adj[v]` |
> | stepping back along the thread | returning from the recursive call |
> | a tunnel into a chamber with a cross | an edge to a node that is already seen: skip it |
> | the moment you enter a chamber | the **entry** (preorder) time |
> | the moment you leave it for good | the **finish** (postorder) time |

![A cave of five chambers: the thread goes one, two, four, three, then back to four and on to five. Roads that lead to a chamber already seen are dashed.](img/cave.svg)

The trace runs the search on the five-chamber cave of the picture, smallest tunnel first. The middle column shows the thread, which is the path from the start to the current node.

{{trace: GR-02/dfs.trace.md}}

Look at step 15. The search is back at node 1 and looks at the tunnel to node 3, but node 3 was entered at step 6 from node 4, so the tunnel is skipped. A node is entered once, however many tunnels lead to it. That single rule is what keeps the search finite on a graph with cycles.

### The idea in plain words

**The rule.** To search from a node `v`: mark `v` as seen, then for every neighbour `w` of `v`, if `w` is not seen, search from `w`. That is the whole algorithm.

**Why the mark matters.** Without the chalk cross, a cycle `1 - 2 - 3 - 1` sends the search round and round for ever. With it, each node is entered at most once, so the work is bounded.

**Mark on entry.** Set `seen[v]` as the first thing the call does. If you mark only after the loop, a node on the thread can be entered a second time through a cycle before it finishes.

**The order is decided by the neighbour order.** Different order of the lists gives a different search, and all of them are valid depth-first searches. When a problem asks for "the" order, it says how to order the neighbours (usually smallest label first), and then the answer is unique.

**Entry and finish.** Two moments in the life of a node are worth writing down. *Entry* (preorder) is when the node is first seen, and *finish* (postorder) is when its call returns. Between the two, the search is working on the nodes reachable *through* it. This gives the interval property that later articles use: if `w` is entered while `v` is still open, then `w` finishes before `v`.

**Directed graphs work the same.** In a directed graph the loop is over the edges leaving `v`. The search finds exactly the nodes reachable from the start by following arrows. Nodes that can reach the start, but cannot be reached from it, are never found, as in the first example below.

**Recursive or iterative.** The recursive form is the shortest. Its weakness is the *depth*: the thread can be as long as the longest path the search takes. On a chain of `10^5` nodes the recursion is `10^5` calls deep, and on a system with a stack of a few megabytes that can crash with no message. The iterative form keeps its own stack in a `vector` on the heap. That avoids the call-stack limit, but the vector still uses memory; choose it when a long path is possible and size the graph to fit the memory limit.

**Two ways to write the explicit stack.** The simple one pushes every unseen neighbour and marks it *when pushed*, so each node enters the stack once. It finds the right set of nodes, but the order in which it enters them is not the recursive order, and the stack can hold many nodes at once (a star puts all its leaves in at the same moment). The faithful one keeps a pointer `next[v]` per node, the index of the next neighbour to look at, and works through them one at a time. It enters the nodes in exactly the recursive order, and its stack is the thread itself.

### A tiny example by hand

The same cave as the picture: roads `1-2`, `1-3`, `2-4`, `3-4`, `4-5`, and every list in increasing order.

- Enter 1. First neighbour 2: not seen, so go. Enter 2. Its neighbours are 1 (seen) and 4. Enter 4.
- At 4 the neighbours are 2 (seen), 3, 5. Take 3 first: enter 3. Its neighbours 1 and 4 are both seen. Finish 3.
- Back at 4: next neighbour 5. Enter 5. Its only neighbour 4 is seen. Finish 5. Finish 4.
- Back at 2: no neighbour left. Finish 2. Back at 1: the neighbour 3 is already seen. Finish 1.
- Entry order: `1 2 4 3 5`. Finish order: `3 5 4 2 1`. The thread was never longer than four nodes.

### The precise version

Recursive form. It is the one you write when the depth is small, and the one you read in a textbook.

{{code: GR-02/snippets.cpp region=dfs-recursive}}

Iterative form with a stack of your own. It marks when it pushes, so every node enters the stack once.

{{code: GR-02/snippets.cpp region=dfs-iterative}}

Rules to remember:

1. **Mark before you recurse (or before you push).** The mark is what ends the search on a cycle.
2. **A** `seen` **array of size** `n + 1` for nodes `1..n`, cleared for each test case ([[GR-01.06]]).
3. **Pass the graph by reference.** Passing `adj` by value copies the whole graph at every call.
4. **Decide the depth in advance.** Stack capacity depends on frame size, compiler and runtime. If a long path is possible, use an explicit stack unless you have verified the required recursion depth.
5. **For an order that must match the recursive one, use the pointer form** (second example below), not push-all-neighbours.
6. **Start the search from every node that is still unseen** when the question is about the whole graph ([[GR-02.02]]).

### Why it works

**In one breath.** A node is entered when some node already entered has a road to it, so only reachable nodes are found. And the search does not end while any road out of an entered node leads to an unseen node, so every reachable node is found.

**The full argument.** Let `s` be the start. We show that the set of nodes entered equals the set of nodes reachable from `s`.

*Everything entered is reachable.* The first node entered is `s`. Every other node is entered by a call from a node `v` that was already entered, along an edge `v → w`. By induction on the order of entry, if `v` is reachable from `s` then so is `w`.

*Everything reachable is entered.* Suppose some node reachable from `s` is not entered, and take a path `s = x₀, x₁, …, x_k = t` from `s` to such a node. Let `x_i` be the first node of the path that is never entered. Then `i ≥ 1` since `s` is entered, and `x_{i-1}` is entered. When the call for `x_{i-1}` runs its loop it looks at the edge to `x_i`. At that moment `x_i` is either not seen, and then the call enters it, or already seen, and then it was entered earlier. Both contradict the choice of `x_i`.

*Each node is entered once, so the cost is `O(n + m)`.* A node is entered only when it is unseen, and entering marks it. The loop over `adj[v]` runs once per entered node, so every list is read at most once, and the lists hold `2m` entries (or `m` in a directed graph). Together with `n` marks, the total is `O(n + m)`.

*The finish rule.* Call `w` is made from inside the call for `v`, so it returns before the call for `v` returns: `w` finishes before `v`. This is why the thread behaves like a stack.

**Check on the tiny example.** Five nodes are entered out of five reachable. The loops read the lists of the five nodes once: `2 + 2 + 2 + 3 + 1 = 10` entries for 5 roads. Every call of `visit` that returned did so after all its neighbours were seen.

### What it costs

Time `O(n + m)`, memory `O(n)` for the `seen` table plus the depth of the thread. The depth is what separates the two forms. The table was measured on graphs of 100,000 nodes; the second column is how deep a true depth-first search goes, and the third is the largest the explicit stack gets when it marks nodes on push.

{{code: GR-02/depth.run.md}}

On the path and on the grid the search is as deep as the number of nodes (the grid is snaked through completely), so a recursive version with `10^5` frames is at risk. On the star the true search is only two deep, but a stack that pushes every neighbour holds all 99,999 leaves at once. In these measured random and binary trees the depths were much smaller. This observation gives no guarantee for every tree or runtime stack. The actual DFS depth depends on the starting node and neighbour order as well as the graph, which is why the safe habit is to use the iterative form whenever the graph can be a long path.

### Example problem E1: who can be reached

> **Problem.** A directed graph has `n` nodes and `m` edges `a b`, each a one-way road from `a` to `b`. Loops and repeated edges may appear. Starting at node 1, print how many nodes can be reached (node 1 counts) and the largest label among them.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `6 6` and the edges `1 3`, `3 2`, `2 1`, `3 5`, `4 3`, `6 4`. Sample output: `4 5`.

From 1 we can go to 3, from 3 to 2 and 5, and from 2 back to 1. So nodes 1, 2, 3, 5 are reached, four of them, and the largest is 5. Nodes 4 and 6 have roads *into* the cycle, but no road leads out to them, so they are never found.

**Plan.**
1. **Lists.** Store only the forward direction, `adj[a].push_back(b)`.
2. **Search.** From 1, mark on entry, count each entry, and keep the largest label.

{{code: GR-02/reach.teach.cpp region=solve}}

The program was compared with a brute-force program that builds the full reachability table of the graph with the triple loop of [[GR-01.03]] and then reads row 1. The random inputs have 1 to 9 nodes and up to 16 edges, with loops and repeated edges. The hand-made inputs include one node with no edge, one node with a loop, a chain 1 to 3, a graph where every edge points into node 1, a cycle of four, a graph where node 1 is isolated, a chain of 14 nodes, a mix of repeated edges, loops and a two-cycle, and a chain in which the labels go down from 6 to 2.

**Cost.** `O(n + m)`. The recursive version needs a thread as deep as the longest path.

**Contest version.** An explicit stack that marks when it pushes, because a chain of `10^5` nodes is a likely test.

{{code: GR-02/reach.contest.cpp region=snippet}}

### Example problem E2: the visit order

> **Problem.** An undirected graph has `n` nodes and `m` edges (loops and repeated edges allowed). Start a depth-first search at node 1 and always take the smallest unvisited neighbour first. Print two lines: the nodes in the order they are entered, and the nodes in the order they are finished. Only the nodes reachable from 1 appear.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `5 5` and the edges `1 2`, `1 3`, `2 4`, `3 4`, `4 5`. Sample output: `1 2 4 3 5` and `3 5 4 2 1`.

This is the cave of the trace. The order is unique because the neighbour rule fixes every choice.

**Plan.**
1. **Sort every list** so that "smallest first" is the order of the loop.
2. **Search** and write the node into `entered` when it is entered, and into `finished` when its loop ends.

{{code: GR-02/order.teach.cpp region=solve}}

The program was compared with a brute-force program that does not use recursion or lists at all. It keeps the path in a vector, and at every step scans a matrix row from the smallest label for the first unseen neighbour; if there is none, it pops the path and writes the node into the finish order. The random inputs have 1 to 9 nodes and up to 14 edges. The hand-made inputs include one node with no edge or with a loop, two nodes joined by a single edge, a triangle, a chain 4-1-2-3 whose first edge names node 4 first, five nodes with no edge, a star on nine nodes with its edges listed from the highest label down, a chain of 14 nodes, a graph with a repeated edge, and a graph in which node 1 is joined only to a node with a loop, while three other nodes form a triangle apart.

**Cost.** `O(n + m log m)`, since the sorting dominates.

**Contest version.** The explicit stack with a pointer per node. It enters and finishes the nodes in exactly the recursive order, and needs no recursion at all.

{{code: GR-02/order.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A cave has a person in it
> Mira remembers and sees. A program has a table and a stack, and the table must be told everything.
>
> | The cave says | The program must also handle |
> |---|---|
> | chalk is on the wall for ever | the `seen` table is yours to reset for every test case |
> | the thread is as long as it needs to be | the recursion stack has a limit, and a long chain crosses it |
> | every tunnel is two-way | in a directed graph the search follows arrows only, and some nodes are reachable but cannot come back |
> | Mira picks "the first tunnel" | the order comes from the adjacency list; if the answer depends on it, sort the lists |
> | she explores one cave | a graph may have several parts, and one search from node 1 sees only its own part |

### Mistakes and misconceptions

> [!watch] Marking too late
> If `seen[v]` is set after the loop over the neighbours, a cycle can bring the search back to `v` while it is still open. The call count explodes, or the program never ends. Mark first.

> [!watch] Recursion on a long path
> A path of `10^5` nodes needs `10^5` nested calls. On a judge with a small stack the program crashes with a message that says nothing about depth. Use the iterative form for graphs that can be long and thin.

> [!watch] Pushing a node twice
> A stack version that marks when a node is *popped* lets the same node be pushed many times, once per neighbour that sees it. If the implementation skips an already processed node when popping it, the reachable set is still correct, but the stack can grow to `O(m)`. Without that skip, adjacency lists may be expanded repeatedly. Mark when you push.

> [!watch] Believing the push-all version has the recursive order
> The stack that pushes every neighbour and pops the last one enters the nodes in a different order from the recursive search. For answers that depend on the order (entry order, the smallest label first) use the pointer form.

> [!watch] Treating a directed graph as undirected
> Adding the reverse edge in a reachability problem changes the answer. Read the statement: "road from `a` to `b`" is an arrow.

> [!watch] Forgetting the other parts of the graph
> One search from node 1 finds only the part of the graph that contains node 1. A task about the whole graph needs a loop that starts a search from every unseen node.

> [!watch] Clearing the mark when leaving a node
> In a search for **all** paths, `seen[v] = false` after the loop is right. In an ordinary visit it is a disaster: each node is entered again on every route, and a graph with 40 nodes can keep the program busy for years. For "what can I reach?" a mark stays for ever.

### Check yourself

**1. Order.** For the roads `1-2`, `1-3`, `2-3` with lists in increasing order, what are the entry and finish orders from node 1?

<details class="answer">
<summary>Show answer</summary>

Enter 1, then 2 (the first neighbour of 1). At 2 the neighbours are 1 (seen) and 3, so enter 3. Node 3 has no new neighbour: finish 3, then finish 2, then at 1 the neighbour 3 is seen, so finish 1. Entry: `1 2 3`. Finish: `3 2 1`.

</details>

**2. Cycle.** A directed graph is the cycle `1 → 2 → 3 → 1`. Why does the search from 1 end, and how many calls are made?

<details class="answer">
<summary>Show answer</summary>

Node 1 is marked when it is entered, so when the search comes round from 3 and sees the edge to 1, it skips it. Three calls are made, one per node. Without the mark the search would never end.

</details>

**3. Depth.** What is the recursion depth of a search from node 1 on a star with centre 1 and 99,999 leaves?

<details class="answer">
<summary>Show answer</summary>

Two. The search enters 1, then enters a leaf, which has no new neighbour and returns; then the next leaf, and so on. The thread is never longer than two nodes. A stack that pushes all neighbours at once, on the other hand, holds 99,999 entries.

</details>

**4. Count.** An undirected graph has `n = 10` and `m = 4`. About how many steps does one search take over the whole graph (all nodes)?

<details class="answer">
<summary>Show answer</summary>

`O(n + m)`: the 10 nodes are entered and the lists hold `2m = 8` entries, so about 18 basic steps. A search from every unseen node adds nothing: each node is still entered once.

</details>

**5. Which form?** A graph is a grid of `1000 × 1000` cells where each cell is joined to its neighbours. You search from a corner. Recursive or iterative?

<details class="answer">
<summary>Show answer</summary>

Iterative. A depth-first search on a grid can snake through almost every cell before it returns, so the depth can reach `10^6`, and the table above shows a grid search as deep as the number of cells.

</details>

**6. Spot the bug.** The code marks `seen[w] = 1` inside the loop only after `dfs(w)` returns. What happens on the triangle `1-2-3`?

<details class="answer">
<summary>Show answer</summary>

Node 1 calls 2, which calls 1 again (since 1 is not marked yet) and so on: the calls never stop and the stack overflows. The mark must be set before the recursive call.

</details>

### Variants and extensions

- **Search with a depth limit.** Stop the recursion at depth `k`. Dropping the `seen` table enumerates walks, which may repeat nodes. To enumerate simple paths, mark nodes on the current path and undo each mark when backtracking. It is the building block of iterative deepening ([[SRC-07]]).
- **Parent and depth arrays.** Record `parent[w] = v` when `w` is entered. The parents form the *search tree*, and the thread at any moment is a path in it.
- **Entry and finish times** as numbers, `tin[v]` and `tout[v]`. They tell in constant time whether one node is inside the subtree of another ([[TR-04]]).
- **Counting and summing along the search.** Many tree and graph tasks are a search that returns a value (a size, a sum, a maximum) to its caller.
- **Cycle detection and ordering** use the "open" state of a node, which is the third state between unseen and finished ([[GR-06]], [[GR-07]]).

### What to practise next

- Continue with [[GR-02.02]]: starting a search from every unseen node to find the connected components.
- Write the pointer form from memory and test it against the recursive form on a random graph.
- Compare both forms on a long chain. Record the maximum supported depth in your runtime and check that the explicit-stack form reaches every node.

### Quick recap

- Depth-first search marks a node on entry, then explores each unseen neighbour in turn, and steps back when none is left.
- It finds exactly the nodes reachable from the start, each once, in `O(n + m)` time.
- The thread is the recursion stack; its depth can reach `n`, so use an explicit stack for long thin graphs.
- Mark when you push; use a pointer per node when the visit order matters.
- Entry order is preorder, finish order is postorder; a node finishes after every node entered inside it.
- A directed graph needs the arrows only; an undirected graph stores each edge twice.
