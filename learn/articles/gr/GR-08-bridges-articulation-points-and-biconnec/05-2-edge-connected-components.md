---
id: GR-08.05
title: "2-edge-connected components"
level: L5
hard: false
prereqs: [GR-08.04]
cues: ["2-edge-connected components", "bridge tree", "compress cycles", "add edges to remove all bridges", "zones that survive any one cable cut", "condense the graph"]
---

> [!story] The power grid zones
> An engineer colours a grid. Two stations get the same colour if no single broken cable can separate them. The coloured zones are sturdy inside, and the only fragile links left are the cables **between** zones.
>
> Draw each zone as one dot. What remains is a tree.

A **2-edge-connected component** is a maximal set of vertices that stay connected after the removal of any single edge.

### The picture: islands of loops

> [!picture] Roundabouts joined by single roads
> Remove every bridge. What is left falls into pieces, each held together by loops. Shrink each piece to a dot and put the bridges back: you get a tree, because a loop among the dots would have made those roads safe.
>
> | On the road map | In the graph |
> |---|---|
> | a single road between districts | a bridge |
> | a district with alternative routes | a 2-edge-connected component |
> | the shrunken map | the bridge tree |
> | a dead-end district | a leaf of the tree |
> | a ring road added between districts | a new edge that removes bridges on a tree path |

![Three components of the sample graph joined by the two bridges.](img/05.svg)

### The idea in plain words

**Delete the bridges, then flood.** Each flood collects one component. Every vertex belongs to exactly one, unlike the blocks of the next section, where cut vertices are shared.

### A tiny example by hand

> [!pause] Before the table: predict
> How many components does the sample graph have, and which vertex is alone?

{{trace: GR-08/twoecc.trace.md}}

The two triangles are one component each. Vertex 7 hangs on a bridge and forms its own.

Take the two bridges away and see what still hangs together. Inside a triangle there are two ways between any two vertices, so losing one edge does no harm. Between 3 and 4 there is only one way.

Now shrink each component to a single point. Three points and two bridges remain: a path. In general this always gives a tree for a connected graph, because an edge on a cycle is never a bridge.

### The precise version

1. Find the bridges.
2. Run a flood fill that never crosses a bridge; give each flood a new label.
3. For the bridge tree, add an edge between the labels of the two ends of every bridge.

{{code: GR-08/twoecc.teach.cpp region=solve}}

The part named `twoEdge` is the new idea; the rest is the walk of the earlier sections.

Rules to remember:

1. **Flood by edge id,** so that a bridge is blocked but a parallel pair is not.
2. **Every vertex gets a label,** including isolated ones.
3. **Labels are arbitrary.** Compare partitions, not numbers.
4. **The bridge tree of a connected graph** has one node more than it has edges.

### Why it works

**In one breath.** Two vertices can be separated by one edge exactly when a bridge lies between them on every route.

**Proof.** If removing edge `e` separates `a` and `b`, then `e` is a bridge, since it disconnects the graph. So vertices joined by a bridge-free route cannot be separated by removing an edge **outside** that route. For an edge `e` on the route, `e` is not a bridge, so its ends remain joined another way, and `a` still reaches `b`. Conversely, if every route from `a` to `b` uses some bridge, then all routes use the same bridges, because the bridge tree is a tree, and removing one of them separates the two.

**The shrunken graph is a tree.** It is connected if the graph is. If it had a cycle, the bridges on that cycle would have another way round, which contradicts being bridges.

### What it costs

`O(n + m)`: one walk for bridges and one flood.

The flood looks at each edge at most twice and skips the marked bridges. After that, "are these two in the same component?" is one comparison of two stored numbers.

### Example problem E1: the zones

> **Problem.** Label each vertex with the smallest vertex number in its 2-edge-connected component.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: the sample gives `1 1 1 4 4 4 7`.

**Plan.** Bridges, flood, then rename each label by its first vertex.

**Testing.** The program was compared with deleting each edge to find bridges, then joining the other edges with a disjoint-set structure.

**Contest version** uses no flood at all. Vertices in entry order: a vertex starts a new component if it is a root or if `low[v] == tin[v]`; otherwise it takes its parent's label.

{{code: GR-08/twoecc.contest.cpp region=snippet}}

**Why that is right.** `low[v] == tin[v]` says the edge above `v` is a bridge. Parents are labelled before children in entry order.

### The bridge tree as a tool

Once the graph is a tree, tree techniques apply.

**Fewest bridges to cross.** The number of bridges every route from `a` to `b` must use is the distance between their labels in the tree. That is a lowest-common-ancestor query, see [[TR-03.04]].

**Worked example: making the grid sturdy.** How many cables must be added so that no bridge remains? Let `L` be the number of leaves of the bridge tree. One new cable removes the bridges on the tree path between its ends, and it can touch at most two leaves, so at least `(L + 1) / 2` cables are needed, rounding down. That many always suffice, by pairing leaves whose paths cross the middle of the tree. A tree with a single node needs none.

For the sample the tree is a path `A - B - C`: two leaves, so one cable. Indeed the edge `7-1` removes both bridges.

**Worked example: the longest chain of weak links.** The diameter of the bridge tree is the largest number of unavoidable bridges between any two places. Two walks over the tree find it. To cut that number as far as possible with one new cable, join the ends of the diameter.

### Directed and weighted relatives

For directed graphs the analogous idea is the strongly connected component, and the shrunken graph is an acyclic graph rather than a tree. For vertex failures, the analogous idea is the block of the next section, and there vertices can belong to several pieces.

### Worked example: one new cable, as many bridges gone as possible

You may lay one cable between any two vertices. How many bridges can you remove with it?

A cable between two components closes a cycle through all bridges on the path between them in the bridge tree. All of these stop being bridges. So the best cable joins the ends of the **longest path** in the bridge tree. That is its diameter ([[TR-02.01]]). Two searches find it, so the whole answer costs no more than finding the bridges.

In the sample the bridge tree is the path `A - B - C` with two bridges. A cable from 1 to 7 removes both, and none is left.

A larger case: a bridge tree with centre `X`, and three arms of lengths 3, 2 and 1. That makes 6 bridges. The longest path takes the arms of 3 and 2, so 5 bridges disappear and one remains. In one line: `answer = number of bridges - diameter`.

Compare this with the question "how many cables until there are no bridges at all?" There the leaves count, `(leaves + 1) / 2`. The tree above has three leaves, so two cables. Two similar questions, two different tree quantities. Read carefully which one is asked.

### Worked example: which pairs are safe?

Two vertices are safe if they stay connected after **any** single road is lost. That holds exactly when they lie in the same component. So the number of safe pairs is the sum of `s(s-1)/2` over the component sizes. In the sample: `3 + 3 + 0 = 6` of 21 pairs.

If a question asks for the pairs that need **exactly one** bridge, multiply the sizes at the two ends of each tree edge: `3·3 + 3·1 = 12`. The remaining `3 · 1 = 3` pairs need two. Together `6 + 12 + 3 = 21`. ✓

For whole tables of such counts, run an ordinary tree DP over the bridge tree with the component sizes as weights. After the shrinking step, forget that there ever was a graph. Only the two ends of each bridge still have to be remembered, in case the answer asks for them.

### Where the picture breaks

> [!picture] Where the districts stop helping
> Districts protect against one broken road.
>
> | The picture says | What to remember |
> |---|---|
> | districts are sturdy | a village closing can still split one |
> | each vertex has one colour | blocks, for vertex failures, share vertices |
> | the small map is a tree | it is a forest when the graph is disconnected |
> | one new road fixes a path | it fixes only the bridges on that path |

### Mistakes and misconceptions

> [!watch] Confusing them with biconnected components
> Two triangles share vertex 3. No single **edge** failure separates anything, so they form one 2-edge-connected component. The failure of **vertex** 3 does separate them, so there are two blocks. Read whether roads or towns fail.

> [!watch] Blocking a pair of vertices instead of an edge
> If the flood refuses to pass "from u to v" whenever a bridge joins such a pair, it may also refuse a parallel edge. Store `isBridge[id]` for each edge, and test the id.

> [!watch] Forgetting isolated vertices
> A vertex without edges is a component of its own. A loop over the **edges** never meets it, and the count is one too small for each. Start the flood from every vertex that has no label.

> [!watch] Counting the only node of a tree as a leaf
> A ring shrinks to a single node of degree 0. If your test is "degree at most 1", it counts one leaf and asks for `(1 + 1) / 2 = 1` new cable. The ring needs none. Count the nodes with degree exactly 1.

> [!watch] Rounding `L / 2` down
> A star with three leaves becomes safe only when every leaf gets another cable. One cable serves two leaves, so three leaves need two cables. `3 / 2` gives 1. Use `(L + 1) / 2`.

> [!watch] Adding a tree edge for every original edge
> The three edges of a triangle lie inside one component and would become self-loops in the bridge tree. The degrees are then wrong, and no node looks like a leaf. Add an edge only for each bridge, between the labels of its two ends.

> [!watch] Using equal `low` values as labels
> Two triangles share vertex 3. The first has the low value 1, the vertices 4 and 5 have 3. By this rule there would be two components, but there is only one. Close a component when `low[v] == tin[v]` and pop a stack, or remove the bridges and flood.

### Check yourself

**1. Predict.** Components of a path of five vertices?

<details class="answer">
<summary>All bridges</summary>

Five, each a single vertex. Every edge of a path is a bridge, and removing all of them leaves nothing joined.

</details>

**2. True or false.** A 2-edge-connected component can contain a cut vertex.

<details class="answer">
<summary>Shared corner</summary>

True. Two triangles sharing a vertex are one component, and the shared vertex is a cut vertex.

</details>

**3. Find the bug.** The flood skips every edge to a vertex with a different `low`.

<details class="answer">
<summary>Not the criterion</summary>

Vertices in one component may have different low values. Block bridges only.

</details>

**4. What changes if...** there are no bridges?

<details class="answer">
<summary>One node per component</summary>

Each connected component is a single 2-edge-connected component.

</details>

**5. Compute by hand.** Cables needed for a star with five leaves.

<details class="answer">
<summary>(5 + 1) / 2</summary>

`3`. Each of the five leaves needs a new cable, and one cable serves two of them: `(5 + 1) / 2 = 3`.

</details>

**6. Explain it back.** Why is the shrunken map a tree?

<details class="answer">
<summary>No loop of bridges</summary>

A loop would give each of its roads an alternative.

</details>

### Worked example: building the bridge tree

The sample gives component labels `A` for `{1,2,3}`, `B` for `{4,5,6}` and `C` for `{7}`. The bridges are `3-4` and `6-7`. Replace each end by its label: `A-B` and `B-C`. The tree is a path of three nodes.

Distances in this tree answer questions about unavoidable roads. From vertex 2 to vertex 5 the labels are `A` and `B`, distance 1: one bridge must be crossed. From 1 to 7, distance 2.

### Worked example: a larger augmentation

Suppose the bridge tree is a star with a centre and four leaves. Four leaves need two new cables: join leaf 1 to leaf 3 and leaf 2 to leaf 4. Each cable removes the two bridges on its path, and all four bridges are gone. With five leaves, three cables are needed, and the third joins the fifth leaf to any other leaf.

The pairing is not arbitrary on deeper trees. List the leaves in the order a depth-first walk of the tree visits them, and join leaf `i` to leaf `i + L/2`. Each cable then spans a different half of the walk, so every tree edge is covered.

### Recognising the pattern

Words to watch for: "after closing any one road, can you still get from here to there", "group cities that are doubly connected", "add the fewest roads so that no single closure disconnects". Each of these is the bridge tree in disguise. When the statement speaks of closing a **city**, move to blocks instead.

### Change one thing

Each cable has a cost to duplicate, and every bridge must get a second copy. Predict the answer. Duplicating a cable removes exactly that bridge, so the cost is the sum of the costs of all bridges. Allowing new cables between any stations is where the leaf formula applies.

### Variants and extensions

- **Bridges on a path.** Their number is a distance in the bridge tree, found with an LCA ([[TR-03.04]]).
- **Making the graph safe.** A bridge tree with `L ≥ 2` leaves needs `⌈L/2⌉` new edges.
- **Directions.** Inside a component, all edges can be directed so that everybody reaches everybody ([[GR-08.07]]).
- **Directed graphs.** The matching idea there is the strongly connected component ([[GR-07.02]]).

### What to practise next

- Build the bridge tree of a ten-vertex graph.
- Count its leaves and add edges to test the formula.
- Continue with biconnected components.

### Quick recap

- Delete bridges and flood.
- Each vertex has one label.
- The result is a tree of components.
- `(leaves + 1) / 2` new edges remove all bridges.
