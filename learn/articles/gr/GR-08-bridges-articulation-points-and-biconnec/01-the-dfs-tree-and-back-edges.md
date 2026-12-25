---
id: GR-08.01
title: "The DFS tree and back edges"
level: L5
hard: false
prereqs: [GR-03]
cues: ["DFS tree", "back edge", "tree edge", "ancestor and descendant", "cycle in undirected graph", "why there are no cross edges"]
---

> [!story] The cave explorer
> A caver maps a system of chambers joined by tunnels. They walk forward into any tunnel that leads somewhere new, trailing a rope. When every tunnel from a chamber leads only to places already seen, they follow the rope back.
>
> At the end the rope has been laid along some tunnels and not others. The roped tunnels form a tree. Every other tunnel, the caver notices, joins a chamber to one **further back along the rope**, never to a chamber off on a side branch.

That observation is the whole of this topic. A depth-first search of an undirected graph sorts the edges into two kinds, and the second kind behaves very well.

### The picture: a family tree with a few extra strings

> [!picture] Strings tied only up the family line
> Draw the tree the search built, root at the top. Every unused edge is a string from a person to one of their own ancestors. No string ever joins two cousins.
>
> | In the drawing | In the search |
> |---|---|
> | a parent-child line | a **tree edge**, the one that discovered the child |
> | a string upwards | a **back edge** to an ancestor |
> | cousins, never tied | there are no cross edges |
> | the eldest ancestor | the root, where the search started |
> | the order people were added | the entry numbers |

![The sample graph with tree edges solid and two back edges highlighted.](img/01.svg)

### The idea in plain words

**Walk as deep as you can, and label each edge by what it did.** If following an edge reaches a vertex for the first time, it is a tree edge. If it leads to a vertex already visited, it is a back edge, and that vertex is an ancestor of where you stand.

Cycles come from back edges. Each back edge closes exactly one loop: the back edge itself plus the tree path between its two ends.

### A tiny example by hand

The sample graph has seven vertices and the edges `1-2, 2-3, 3-1, 3-4, 4-5, 5-6, 6-4, 6-7`. It is two triangles joined by a single edge, with one tail. The whole topic uses it.

> [!pause] Before the table: predict
> Starting at 1 and taking edges in the order listed, which two edges will be back edges?

{{trace: GR-08/tree.trace.md}}

The walk goes `1, 2, 3, 4, 5, 6, 7`. At 3 the edge to 1 finds a visited vertex. At 6 the edge to 4 does too. Both point up the current path.

### The precise version

Run a depth-first search from each unvisited vertex. Give every vertex an **entry number** `tin[v]`, counting upwards from 1 in order of discovery.

For an edge `{u, v}`, seen from `u`:
- if `v` has no entry number, it is a **tree edge** and `v` becomes a child of `u`;
- otherwise, if it is not the edge used to enter `u`, it is a **back edge**.

A forest appears when the graph is disconnected: one tree per component.

{{code: GR-08/tree.teach.cpp region=solve}}

The code above keeps the graph with an **edge id** on every adjacency entry, so that the search can recognise the edge it came in by. It also defines the low values of the next section; here only the entry numbers and the parent structure matter.

Rules to remember:

1. **Skip the edge you came by, not the vertex.** With two parallel edges, the second one is a real back edge.
2. **Start a new search** from every vertex still unvisited.
3. **A self-loop** is a back edge from a vertex to itself and never affects connectivity.
4. **A tree on** `n` **vertices has** `n - 1` **edges,** so a connected graph has `m - n + 1` back edges.

### Why it works

**In one breath.** The search finishes everything reachable from a vertex before leaving it, so a non-tree edge can only join that vertex to someone still waiting above.

**Proof that there are no cross edges.** Take any edge `{u, v}` and suppose `u` is entered first. The search does not finish `u` until it has looked at every edge of `u`. If `v` is still unvisited when the search reaches this edge, `v` becomes a child of `u`. If `v` has been visited by then, it was visited after `u` and before `u` finished, so it lies in the subtree of `u`. In both cases one end is an ancestor of the other.

**Check on the tiny example.** `6-4`: 4 was entered first, and 6 is in its subtree. ✓

This fails for directed graphs, where edges to finished, unrelated vertices can exist. That is why the methods of this topic are for undirected graphs.

### What it costs

Time and memory are `O(n + m)`. The only risk is recursion depth: a path of `2 * 10^5` vertices can overflow the call stack on some systems, and then the walk needs an explicit stack.

| `n` and `m` | work | notes |
|:---|:---|:---|
| 1,000 | trivial | recursion is fine |
| 100,000 | a few milliseconds | recursion usually fine |
| 1,000,000 | tens of milliseconds | prefer an explicit stack |

### Example problem E1: the cave survey

> **Problem.** Given an undirected graph, print the number of components, the number of tree edges and the number of back edges of a depth-first search.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`.
>
> Example: the sample graph gives `1 6 2`.

**Plan.** Count components with a walk. Tree edges number `n` minus components. The rest are back edges.

**Testing.** The program was compared with a disjoint-set count on random graphs, including parallel edges and isolated vertices.

**Contest version,** with an explicit stack:

{{code: GR-08/tree.contest.cpp region=snippet}}

**Reading the iterative walk.** `at[v]` remembers how far through `v`'s list we are. A vertex stays on the stack until that position reaches the end. This is exactly the recursion, written out. `order` records vertices in entry order, which later sections use.

### Entry and exit times

Alongside `tin`, record `tout[v]`: the largest entry number in the subtree of `v`. Then `u` is in the subtree of `v` exactly when `tin[v] <= tin[u] <= tout[v]`. This constant-time ancestor test is used by almost every tree algorithm, and it is how the brute force for the next section finds subtrees.

For the sample: `tout[4] = 7`, so vertices with entry numbers 4 to 7 are below 4. `tout[1] = 7`, everything.

### Why not breadth-first search?

A breadth-first search also builds a tree, but its non-tree edges join vertices on the same or neighbouring levels, often on different branches. Those are exactly the cross edges that depth-first search never produces. The clean "up only" structure is what makes the next eight sections work.

### Worked example: the same graph, different order

Suppose the list of vertex 1 had `3` before `2`. The walk would go `1, 3, 2`, then from 3 onwards to `4`. Now `1-2` is found at vertex 2, pointing back at vertex 1, so it becomes the back edge, and `2-3` is a tree edge. The names of the edges changed. The number of back edges, two, did not, and every back edge still points from a vertex to an ancestor.

This is worth holding on to. The tree is not a property of the graph. It is a tool that depends on the order of the lists. The facts we will derive from it, bridges and cut vertices, are properties of the graph, so every order must agree on them.

### Worked example: finding one cycle

To print a cycle, keep the parent of each vertex. When a back edge from `u` to `a` appears, walk from `u` up the parents until you reach `a`. Those vertices, plus the back edge, form the cycle. For the back edge `6-4`: from 6 go to 5, then 4. The cycle is `4, 5, 6`.

A graph has a cycle exactly when some search finds a back edge. That is the standard cycle test for undirected graphs, and it is one line added to the walk.

### Worked example: two teams without a second search

Can the vertices be split into two teams so that every edge joins different teams? Give each vertex the parity of its depth in the DFS tree. Tree edges are then fine by themselves. Only back edges can fail: one whose ends have the same parity closes a cycle of odd length. In the sample, `3-1` joins depths 2 and 0. Same parity, so the triangle is odd and no split exists.

### Where the picture breaks

> [!picture] Where the family tree stops helping
> The strings go only upward because the walk was depth-first on an undirected graph.
>
> | The picture says | What to remember |
> |---|---|
> | no strings between cousins | directed graphs have cross and forward edges |
> | one eldest ancestor | disconnected graphs give a forest |
> | strings are single | parallel edges make a string beside a family line |
> | the drawing is unique | another neighbour order gives another tree |

### Mistakes and misconceptions

> [!watch] Skipping the parent vertex instead of the parent edge
> With the two parallel edges `1-2, 1-2`, skipping the vertex hides the second edge, and the pair looks like a tree.

> [!watch] Counting each back edge twice
> It is seen once from the lower end and once from the upper end. Count it from one side, for instance when the other end has a smaller entry number.

> [!watch] Forgetting the other components
> For the edges `1-2` and `3-4`, a single walk from 1 never sees 3 and 4. Their numbers stay 0, and the edge `3-4` is neither tree nor back edge. Loop over all vertices and start a new walk at each unvisited one.

> [!watch] Using "visited" as "is my ancestor"
> In a star with centre 1 and leaves 2 and 3, vertex 2 is visited and finished when the walk stands on 3. The flag says "visited", but 2 is not above 3. Store entry and exit times: `u` is an ancestor of `v` exactly if `tin[u] <= tin[v]` and `tout[v] <= tout[u]`.

> [!watch] Recursing along a path of 200,000 vertices
> Each nested call takes perhaps 100 bytes, so the path needs about 20 MB of stack. Many systems give 1 to 8 MB, and the program dies without output. A random test does not show it; a path does. Keep your own stack in a vector, or raise the limit where the judge allows it.

> [!watch] Assuming the tree is the same for any order
> In a triangle, the walk from 1 may go to 2 first or to 3 first. In the first case 1–3 is the back edge, in the second 1–2. If one function walks in another order than the next, their tree edges do not fit together. Do one walk, and store parent and entry number for all later steps.

> [!watch] Expecting edges between two branches
> You may look for a third kind of edge that joins two finished branches. In the graph `1-2, 1-3, 2-3`, the walk goes from 2 straight on to 3, so 3 lies **below** 2, not beside it. In an undirected graph each edge joins a vertex with its ancestor. Directed graphs do have cross edges.

### Check yourself

**1. Predict.** How many back edges does a connected graph with 10 vertices and 14 edges have?

<details class="answer">
<summary>m - n + 1</summary>

`5`. The tree uses `10 - 1 = 9` edges, and each of the other 5 closes a loop.

</details>

**2. True or false.** In a DFS of an undirected graph, two children of the root can be joined by an edge.

<details class="answer">
<summary>Cousins</summary>

False. The search from the first child would have reached the second.

</details>

**3. Find the bug.** `if (to == parent) continue;` on a graph with repeated edges.

<details class="answer">
<summary>Which edge?</summary>

With two edges between the same vertices, the second one is a real way back, but this test skips both. Pass the **id** of the edge you came by, and skip only that id.

</details>

**4. What changes if...** the graph is a single cycle?

<details class="answer">
<summary>Count</summary>

`n - 1` tree edges and one back edge. The search runs round the cycle, and the last edge returns to the start.

</details>

**5. Compute by hand.** Components and back edges of the graph `1-2, 2-3, 4-5` on six vertices.

<details class="answer">
<summary>No cycles</summary>

Three components, {1, 2, 3}, {4, 5} and {6}, and no back edges. Three trees on six vertices use `6 - 3 = 3` edges, which are all there are.

</details>

**6. Explain it back.** Why is each back edge a cycle?

<details class="answer">
<summary>Path plus edge</summary>

Its ends are already joined by the tree path, so adding it closes a loop.

</details>

### How this topic fits together

Keep one picture in mind as you go on. The walk produces a tree and some arms reaching upward. A tree edge is fragile unless an arm jumps over it. A vertex is fragile unless every team below it has an arm jumping past it. Components are what remains after cutting at the fragile places. Orientation sends traffic down the tree and up the arms. Parity is settled on the tree once the arms are chosen. Every later section is a reading of this one drawing.

### Change one thing

The graph is directed. Predict which claim fails first. An edge can point from a vertex to one in an already finished, unrelated branch, so "one end is always an ancestor" is false.

### Variants and extensions

- **Cycle detection and printing** from the parent array.
- **Bipartiteness** by checking the parity of each back edge's cycle.
- **Deep graphs.** Keep a stack of pairs (vertex, next edge), so that long paths do not break the call stack ([[TR-02.05]]).
- **Directed classification** into four kinds, in the strongly connected components topic.

### What to practise next

- Draw the tree for a graph of your own and check that no edge crosses branches.
- Change the list order and draw it again.
- Continue with low-link values.

### Quick recap

- Tree edges discover; back edges return to an ancestor.
- Undirected depth-first search has no cross edges.
- `m - n + components` back edges.
- Remember the edge you came by.
