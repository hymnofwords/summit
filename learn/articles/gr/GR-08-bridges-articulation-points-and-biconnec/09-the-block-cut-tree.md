---
id: GR-08.09
title: "The block-cut tree"
level: L8
hard: true
prereqs: [GR-08.06]
cues: ["block-cut tree", "which vertices lie on every path", "round-square tree", "tree of blocks and cut vertices", "queries about mandatory vertices", "compress biconnected components"]
---

> [!story] The inspector's question
> An inspector asks, thousands of times: "A parcel goes from depot `a` to depot `b` by some route. Which depots must it pass through, whatever route is chosen?" Searching the map per question is far too slow.
>
> Turn the map into a tree, once, and every answer is a tree path.

The **block-cut tree** has one node for every vertex and one node for every block. A vertex node is joined to a block node when the vertex belongs to the block.

### The picture: hubs and hoops

> [!picture] Draw each hoop as a hub
> Put a new marker in the middle of every block and draw spokes from it to the block's vertices. Erase the original edges. No loop can remain, so what you have is a tree.
>
> | On the map | In the tree |
> |---|---|
> | a depot | a vertex node |
> | a sturdy district | a block node |
> | a depot on the edge of a district | a spoke |
> | a depot shared by districts | a cut vertex, degree two or more |
> | every route passes it | a vertex node inside the tree path |

![Four block nodes joined to seven vertex nodes, forming a tree.](img/09.svg)

### The idea in plain words

**Inside a block you have a choice; between blocks you do not.** A route from `a` to `b` must pass through the same blocks in the same order, and through the cut vertices where they join. Those are exactly the nodes on the tree path.

### A tiny example by hand

> [!pause] Before the table: predict
> How many block nodes does the sample graph produce?

{{trace: GR-08/bct.trace.md}}

Four blocks. From 1 to 7 the tree path passes through vertex nodes 3, 4 and 6.

Draw it: each block node is joined to every vertex in its block. The way from 1 to 7 is `1, B11, 3, B10, 4, B9, 6, B8, 7`. Vertex nodes and block nodes take turns.

The inner vertex nodes on this way are 3, 4 and 6. Those are exactly the vertices that **every** route from 1 to 7 must pass. A question about all routes in the graph has become a question about one path in a tree.

### The precise version

1. Find blocks, keeping a stack of **vertices**: after returning from child `c`, if `low[c] >= tin[v]`, pop down to `c`, and join those vertices and `v` to a new block node.
2. The result has at most `2n` nodes.
3. A vertex `x` lies on every path from `a` to `b` exactly when `x` is on the tree path between the nodes of `a` and `b`.

{{code: GR-08/bct.teach.cpp region=solve}}

Rules to remember:

1. `v` **is not popped** with its block; it stays for the block above.
2. **Block nodes are numbered after** `n`**,** so `x <= n` tells the kind.
3. **The graph is assumed connected** here; otherwise the result is a forest.
4. **An isolated vertex** has no block node.

### Why it works

**In one breath.** Deleting a cut vertex splits the graph exactly as deleting its node splits the tree.

**Proof.** The structure is connected if the graph is. A cycle in it would be a ring of blocks, each sharing a vertex with the next, and then their edges would lie on a common simple cycle, merging them into one block. So it is a tree. For a vertex `x` other than `a` and `b`: if `x` is inside the tree path, removing it separates the neighbouring blocks, and with them `a` from `b`. If `x` is not on the path, every block along the path stays connected after removing `x`, by 2-connectivity, so a route survives.

**Check on the tiny example.** Path: `1 - B - 3 - B - 4 - B - 6 - B - 7`. ✓

### What it costs

Building is `O(n + m)`. A query by searching the tree is `O(n)`. With an ancestor table it is `O(log n)`, see [[TR-03.03]], and counting vertex nodes on a path uses a prefix count from the root.

| queries | method | per query |
|:---|:---|:---|
| few | search the tree | `O(n)` |
| many | LCA with prefix counts | `O(log n)` |
| all offline | Tarjan's offline LCA | nearly constant |

### Example problem E1: the inspector

> **Problem.** Connected graph. For each query print how many vertices other than `a` and `b` lie on every path from `a` to `b`.
>
> Limits for the simple version: `n, q ≤ 2,000`.
>
> Example: in the sample, `1 7` gives `3`.

**Plan.** Build the tree; walk the tree path; count vertex nodes strictly between.

**Testing.** The program was compared with deleting each other vertex and testing whether `a` still reaches `b`.

**Contest version** roots the tree once and walks both ends up to where they meet:

{{code: GR-08/bct.contest.cpp region=snippet}}

**For large limits,** replace the climbing loop by an ancestor table and store in each node the number of vertex nodes above it. The count between `a` and `b` is then a few subtractions, taking care whether the meeting node is a vertex.

### Problems it unlocks

**Which vertex failures separate** `a` **and** `b`**?** The vertex nodes inside the path.

**Is there a simple path from** `a` **to** `b` **through** `c`**?** Yes exactly when `c` belongs to some block on the tree path between `a` and `b`. Inside a block you can always detour through any chosen vertex.

**Smallest value on any simple path.** Give each block node the smallest value among its vertices. The best route can reach that value, so the answer is the minimum over the tree path, a job for a jump table or heavy-light decomposition with updates, see [[TR-07]].

**Worked example.** In the sample, is there a simple route from 1 to 5 that visits 2? The path of blocks is first triangle, bridge, second triangle. Vertex 2 lies in the first triangle, so yes: `1, 2, 3, 4, 5`. A route from 1 to 5 through 7 does not exist, since block `6-7` is off the path.

### Updates need one trick

If vertex values change, a cut vertex belongs to many blocks, and updating each is slow. Store in a block node only the values of its **children** in the rooted tree, in a multiset. A change then touches one block. At query time, if the meeting node is a block, also include its parent vertex.

> [!pause] Before you go on, predict
> A tourist walks from `a` to `b` without visiting any city twice. Must the cheapest city of a block on the way be on the tree path itself?

### Worked example: the cheapest souvenir

Each city sells a souvenir at some price. A tourist goes from `a` to `b` without visiting a city twice, and buys at the cheapest place on the way. What is the lowest price possible?

Inside a block you can always arrange a path from the entrance to the exit that passes **any** third vertex you like. So the tourist can reach every city of every block along the way, not only the cut vertices. Give each block node the lowest price in its block. The answer is the minimum over the tree path.

Prices in the sample: `1: 8, 2: 3, 3: 9, 4: 7, 5: 2, 6: 6, 7: 5`. From 1 to 4 the tree path is `1, block {1,2,3}, 3, block {3,4}, 4`. The first block offers 3, in city 2. Route: `1, 2, 3, 4`. The answer is 3. City 5 with price 2 cannot be used: to come back from it to 4 you would pass 4 twice.

**When a price changes,** city 4 lies in two blocks here, and in a star it may lie in thousands. So let each block node store only the prices of its **children** in the rooted tree. Then each city belongs to one block node, its parent, and a change touches one place. The price of the city above is added separately, if the topmost node of the path is a block.

### Worked example: what happens when a city closes?

Remove vertex 4 from the sample. In the block-cut tree its node has two neighbours, so the graph falls into two parts. To get their sizes, count the vertex nodes in the two subtrees: `{1, 2, 3}` and `{5, 6, 7}`. The number of pairs that lose their connection is `3 · 3 = 9`.

This works for any city: the number of parts is the degree of its node. A city that is no cut vertex has degree 1, and nothing breaks.

> [!watch] Letting a changed price run through all blocks
> **Input:** a star with 200,000 leaves, and the price of the centre changes again and again. **What happens:** every change touches 200,000 block nodes, and the program is too slow. **Why:** the centre belongs to every block. **Repair:** store in a block only the prices of its children, and look at its parent when the block is the top of the path.

**7. Predict.** How many parts remain when vertex 3 is removed from the sample?

<details class="answer">
<summary>Look at the degree of its node</summary>

Two: `{1, 2}` and `{4, 5, 6, 7}`. Vertex 3 lies in the triangle and in the bridge block, so its node has degree 2.

</details>

### Where the picture breaks

> [!picture] Where hubs and spokes stop helping
> The tree answers questions about vertices and connectivity.
>
> | The picture says | What to remember |
> |---|---|
> | a hub is a simple point | a block can be a large tangle with its own structure |
> | routes are tree paths | the route's length inside a block is lost |
> | vertex failures | for cable failures use the bridge tree |
> | the map is fixed | new edges merge blocks along a whole path |

### Mistakes and misconceptions

> [!watch] Popping `v` together with the block
> Vertex 3 closes the block below it and still belongs to the block above, the first triangle. If it leaves the stack with the lower block, the triangle later has no 3, and the tree falls into two parts. Pop down to the child `to`, then link `v` without removing it.

> [!watch] Joining two blocks directly
> The blocks `3-4` and the second triangle meet at vertex 4. If you link the two block nodes, vertex 4 vanishes from the path, and "which vertex must I pass?" cannot be answered. Block nodes have only vertex nodes as neighbours.

> [!watch] Arrays for `n` nodes
> A path of `n` vertices has `n - 1` blocks, so the tree has `2n - 1` nodes. With arrays of size `n`, the program writes outside for half of them. Reserve `2n`.

> [!watch] Counting the two ends as well
> From 1 to 7 the tree path passes the vertex nodes 1, 3, 4, 6, 7. "How many **other** towns must you pass?" is 3, not 5. If the statement includes the ends, it is 5. Decide this before you subtract anything from the distances.

> [!watch] Using the bridge tree for failing vertices
> Two triangles share vertex 3. In the bridge tree they are a single node, so no vertex seems to matter between 1 and 5. In truth every way passes 3. Failing edges need the bridge tree, failing vertices the block-cut tree.

> [!watch] Forgetting `a = b`
> A formula such as "distance / 2 - 1" gives -1 for the distance 0. From a town to itself you pass no other one, so the answer is 0. Handle the case before the formula.

### Check yourself

**1. Predict.** Nodes in the block-cut tree of a single cycle of five?

<details class="answer">
<summary>One block</summary>

Six: five vertex nodes and one block node, since a cycle is a single block.

</details>

**2. True or false.** A vertex node that is a leaf is never a cut vertex.

<details class="answer">
<summary>One block only</summary>

True. A leaf has one neighbour, so the vertex lies in only one block. A cut vertex lies in at least two.

</details>

**3. Find the bug.** `do { x = st.back(); ... } while (x != v);`

<details class="answer">
<summary>Stop at the child</summary>

Pop down to `to`, then link `v` separately. `v` may belong to further blocks and must stay on the stack.

</details>

**4. What changes if...** an edge `1-7` is added to the sample?

<details class="answer">
<summary>One hub</summary>

One block node joined to all seven vertices. The new ring binds all old blocks into one.

</details>

**5. Compute by hand.** Mandatory vertices from 2 to 5.

<details class="answer">
<summary>Path</summary>

`3` and `4`. The two triangles are joined by the edge `3-4`, and every way crosses it.

</details>

**6. Explain it back.** Why is there no cycle in the block-cut tree?

<details class="answer">
<summary>Maximality</summary>

Blocks in a ring could reach each other in two ways. Then no single vertex would separate them, and they would be one larger block, not several.

</details>

### Worked example: building the tree by hand

Follow the sample with a stack of vertices. The walk pushes `1, 2, 3, 4, 5, 6, 7`. Returning from 7 to 6, `low[7] >= tin[6]`, so pop down to 7 and join `7` and `6` to a new block node. Returning from 5 to 4, `low[5] >= tin[4]`: pop `6` and `5`, join them and 4. Returning from 4 to 3: pop `4`, join with 3. Returning from 2 to 1: pop `3` and `2`, join with 1.

Vertex 6 was popped in the second step even though it already had one block. That is intended: a vertex is popped once, as a member of the block above it, and it is added again to each block below as the parent `v`.

### Worked example: counting with prefix sums

Root the tree at vertex 1 and let `up[x]` be the number of vertex nodes strictly above `x`. For vertex 7 the path to the root is `7, B, 6, B, 4, B, 3, B, 1`, so `up[7] = 4`: vertices 6, 4, 3 and 1. To count mandatory vertices from 1 to 7 subtract the end vertex 1, giving 3.

For two ends in different branches, add `up[a]` and `up[b]`, subtract twice `up[c]` for the meeting node `c`, then correct for the ends and for `c` itself: add one if `c` is a vertex node other than `a` and `b`, and remove the ends if they were counted. Writing the climbing loop first and testing the formula against it is the safe order of work.

### Change one thing

Ask for mandatory **edges** instead. Predict the structure. That is the set of bridges on the path, found in the bridge tree of the 2-edge-connected components.

### Variants and extensions

- **Round-square tree** is another name for the same structure.
- **Dynamic programming** over cacti.
- **Heavy-light decomposition** for path minima with updates.
- **SPQR trees** describe the inside of blocks; rarely needed.

### What to practise next

- Draw the tree for your own map and answer five queries by eye.
- Add the ancestor table from the tree topic.
- Then try the practice pack.

### Quick recap

- One node per vertex and per block; spokes for membership.
- Always a forest, at most `2n` nodes.
- Mandatory vertices are those inside the tree path.
- Use it for vertex failures; bridge tree for edge failures.
