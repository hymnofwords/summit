---
id: GR-08.06
title: "Biconnected components"
level: L5
hard: false
prereqs: [GR-08.05]
cues: ["biconnected components", "blocks of a graph", "vertex-disjoint paths", "do two edges lie on a common simple cycle", "stack of edges", "survive any one node failure"]
---

> [!story] The relay race teams
> A town's footpaths are split into circuits for a relay. A circuit must survive the closing of any one junction: runners can always go round the other way. Two circuits may touch at a single junction, but no more.
>
> Each path belongs to exactly one circuit. Some junctions belong to several.

A **biconnected component**, or **block**, is a maximal set of edges such that any two of them lie on a common simple cycle. A bridge forms a block by itself.

### The picture: beads of loops on shared knots

> [!picture] Hoops tied together at knots
> Each block is a sturdy hoop, or a bundle of hoops. Hoops are tied to each other at single knots. The knots are the cut vertices. An edge lives in exactly one hoop; a knot lives in all the hoops tied there.
>
> | On the string | In the graph |
> |---|---|
> | a hoop | a block |
> | a knot | a cut vertex |
> | a single thread between knots | a bridge block |
> | every thread in one hoop | each edge in exactly one block |
> | a knot in several hoops | a cut vertex in several blocks |

![The sample graph coloured by block: two triangles and two single edges.](img/06.svg)

### The idea in plain words

**Keep a pile of edges while walking.** Push each edge when you first use it. When a child cannot reach above you, everything pushed since the edge to that child belongs to one block: pop it off together.

Blocks are sets of **edges**, not of vertices. That is what makes the shared knots unambiguous.

### A tiny example by hand

> [!pause] Before the table: predict
> Which block is closed first?

{{trace: GR-08/blocks.trace.md}}

The walk reaches the tail first on its way back, so `6-7` closes before the second triangle. The first triangle, containing the root, closes last.

Look for the vertices that appear twice. Vertex 6 is in blocks 1 and 2, vertex 4 in blocks 2 and 3, and vertex 3 in blocks 3 and 4. Those are the three cut vertices. The edges behave differently: each one stands in exactly one block, `1 + 3 + 1 + 3 = 8`.

### The precise version

During the depth-first walk at `v`:
- on a tree edge to `c`, push the edge, recurse, then update `low[v]`;
- on a back edge to a vertex with a **smaller** entry number, push it;
- after returning from `c`, if `low[c] >= tin[v]`, pop edges until the edge `v-c` has been popped. They form one block.

{{code: GR-08/blocks.teach.cpp region=solve}}

Rules to remember:

1. **Push each edge once.** The test `tin[to] < tin[v]` stops the second view of a back edge.
2. **Close on** `>=`**,** the cut vertex test, but **without** the root exception.
3. **Pop down to and including** the tree edge to the child.
4. **A self-loop** satisfies neither test and gets no block; handle it separately if needed.

### Why it works

**In one breath.** When the subtree of `c` cannot reach above `v`, its edges can only form cycles among themselves and through `v`.

**Proof.** A simple cycle cannot pass through a cut vertex twice, so all of its edges lie on one side. If `low[c] >= tin[v]`, the edges of the subtree of `c`, its back edges and the edge `v-c` cannot share a cycle with anything outside, since every way out goes through `v`. Deeper closed blocks have already been popped, so what remains above the edge `v-c` on the pile are edges in the same block as `v-c`: each tree edge left on the pile belongs to a child that did reach above its parent, which puts it on a cycle with the edge above.

**Check on the tiny example.** At vertex 4, child 5 has `low = 4`, so the three edges of the second triangle come off together. ✓

### What it costs

`O(n + m)`. Every edge is pushed and popped once.

A vertex may be listed in several blocks, but the lists stay short. In a connected graph their total length is at most `2n − 2`. In the sample it is `2 + 3 + 2 + 3 = 10` for 7 vertices.

### Example problem E1: the circuits

> **Problem.** Label each edge with the smallest edge number in its block.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, no self-loops.
>
> Example: the sample gives `1 1 1 4 5 5 5 8`.

**Plan.** The edge stack, then rename.

**Testing.** The program was compared with the definition by deletion: two edges are in the same block when removing any single vertex leaves their remaining ends connected.

**Contest version** without a stack. Vertices are taken in entry order. The tree edge into `v` joins the block of the tree edge into its parent `p` exactly when `low[v] < tin[p]`; otherwise it opens a new block. A back edge belongs with the tree edge into its deeper end.

{{code: GR-08/blocks.contest.cpp region=snippet}}

**Why this short form is right.** `low[v] < tin[p]` means the subtree of `v` reaches above `p`, so the edges `v-p` and `p-parent` lie on a common cycle.

### What a block guarantees

In a block with at least three vertices:

- between any two vertices there are two paths sharing no internal vertex;
- any two edges lie on a common simple cycle;
- any vertex and any edge lie on a common simple cycle;
- removing one vertex leaves the block connected.

These are the classical statements of 2-connectivity, and they let a problem phrased in one form be solved through another.

**Worked example: two disjoint routes.** "Can two messengers travel from `a` to `b` on routes that share no village except the ends?" Yes exactly when `a` and `b` lie in the same block of three or more vertices, or are joined by two parallel edges. In the sample, 1 and 3 qualify; 1 and 5 do not, since everything passes through 3 and 4.

**Worked example: odd cycles.** A vertex lies on an odd simple cycle exactly when it belongs to a block that is not bipartite. So find the blocks, test each for two-colouring, and mark all vertices of the failing ones.

### Counting vertices per block

A block's vertex set is collected from its edges. The sum of block sizes over the whole graph is at most `n` plus the number of blocks, so even listing every block's vertices is linear. An isolated vertex has no edge and therefore no block; problems often want it treated as a block of its own.

### Worked example: a round table for an odd number

Knights shall sit at a round table. Neighbours must be friends, and the number of knights must be odd and at least three. Which knights can never take part in any such round?

Friendships are the edges, and a round is a simple cycle of odd length. A simple cycle always stays inside **one** block, since it cannot pass a cut vertex twice. So look at the blocks one by one. And here a surprising fact helps:

**If a block contains one odd cycle, then every vertex of the block lies on an odd cycle.**

Why? Let `C` be the odd cycle and `v` another vertex of the block. In a block there are two paths from `v` to two different vertices `x` and `y` of `C` which share nothing but `v`. Between `x` and `y` the cycle offers two ways. Their lengths add up to an odd number, so one is even and one is odd. With one of the two, the round through `v` becomes odd.

So for each block test whether it can be split into two teams. If not, all its vertices are fine.

Small example: a square `1-2-3-4-1` with the diagonal `1-3`, and a square `4-5-6-7-4` at vertex 4. The first block contains the triangle `1-2-3`, so 1, 2, 3 and also 4 are fine: `1-3-4` is a triangle too. The second block is an even cycle. Vertices 5, 6 and 7 can never take part. Vertex 4 can, thanks to the first block. So a vertex counts as soon as **one** of its blocks is odd.

### Recognising a cactus by counting

For each block count vertices and edges. There are only three possibilities:

| edges against vertices | block |
|:---|:---|
| one edge, two vertices | a bridge |
| as many edges as vertices | a single cycle |
| more edges than vertices | several cycles overlap |

If the third case never occurs, the graph is a **cactus**. Then many hard questions become easy, such as the longest path or the largest independent set. You run a tree DP, and for each cycle you go round once.

In the sample both triangles have three edges and three vertices, and two blocks are bridges. So it is a cactus. The square with the diagonal has five edges on four vertices, so it is not.

### Worked example: ears

A block can be built up from one cycle by adding **ears**: paths whose two ends lie in the part built so far, and whose inner vertices are new. The square with the diagonal: start with the cycle `1-2-3-1`, then add the ear `1-4-3` with one new vertex. Each ear adds one more edge than vertices. So the number of ears after the first cycle is `m - n`, here `5 - 4 = 1`. ✓

The depth-first walk gives the ears for free: each back edge, together with the part of the tree path that is still unused, forms one. Proofs about blocks often run along the ears: true for a cycle, and stays true when an ear is added.

### Where the picture breaks

> [!picture] Where the hoops stop helping
> Hoops describe single failures and simple cycles.
>
> | The picture says | What to remember |
> |---|---|
> | each thread is in one hoop | each edge yes, each vertex no |
> | knots are cut vertices | a knot in a single hoop is an ordinary vertex |
> | hoops are round | a block can be a dense tangle, not one cycle |
> | hoops form a chain | they form a tree, possibly branching |

### Mistakes and misconceptions

> [!watch] Storing vertices on the pile instead of edges
> In the sample graph, vertex 6 belongs to the block 6–7 and to the second triangle. If the pile holds vertices, 6 is taken off with the first block, and the triangle comes out as {4, 5}. An edge belongs to exactly one block, a vertex may belong to several. Put edges on the pile.

> [!watch] Pushing back edges twice
> The edge `3-1` of a triangle is seen from 3 and later again from 1. If both push it, the second copy comes after the triangle was popped, and it lands in the next block. Push only when `tin[to] < tin[v]`, seen from the lower end.

> [!watch] Keeping the root exception
> For cut vertices the root needs two children. If you copy this condition, a single triangle rooted at 1 never closes, and the output is empty. For blocks, `low[to] >= tin[v]` is right at every vertex, the root included.

> [!watch] Closing with `>`
> In two triangles that share vertex 3, the child 4 has `low[4] = tin[3]`. With `>` nothing is popped at 3, and both triangles leave the stack together as one block. Equality must close the block, because 3 is where it hangs.

> [!watch] Forgetting isolated vertices
> Blocks are collected from edges, so a vertex without edges appears nowhere. If the statement asks for every vertex to be in some block, add it as a block of its own at the end.

> [!watch] Taking a block for a single cycle
> A complete graph on five vertices has ten edges and is **one** block, with many cycles in it. The definition says: no single vertex failure separates it. Do not compute the number of edges from the number of vertices.

> [!watch] Storing one block number per vertex
> Vertex 4 of the sample graph lies in the block of the bridge `3-4` and in the second triangle. An array `block[v]` keeps only the last one written, and the other disappears. Give the numbers to **edges**, or store a list per vertex.

### Check yourself

**1. Predict.** Blocks of a star with four leaves?

<details class="answer">
<summary>Each edge is a bridge</summary>

Four: each edge is a block of its own, and the centre belongs to all of them.

</details>

**2. True or false.** Two blocks can share two vertices.

<details class="answer">
<summary>Then they would merge</summary>

False. With two common vertices, removing either one would leave the two parts joined by the other, so together they would be a single block.

</details>

**3. Find the bug.** Popping until the stack is empty.

<details class="answer">
<summary>Stop at the tree edge</summary>

The lower part of the stack holds edges of blocks that are still open higher up. Pop only down to the edge that leads to this child, and include that edge.

</details>

**4. What changes if...** an edge `1-7` is added to the sample?

<details class="answer">
<summary>One big loop</summary>

Everything becomes one block. The new ring runs over 3, 4, 6 and 7, and the triangles share two vertices with it.

</details>

**5. Compute by hand.** Block labels for the path of edges `1-2, 2-3`.

<details class="answer">
<summary>Two bridges</summary>

`1 2`. Vertex 2 separates the ends, so the two edges belong to different blocks. Which one gets number 1 depends on the walk.

</details>

**6. Explain it back.** Why are blocks defined on edges?

<details class="answer">
<summary>Partition</summary>

Each edge belongs to exactly one block, so the edges are split cleanly. A cut vertex belongs to several blocks.

</details>

### Worked example: the pile, step by step

Follow the sample. The walk pushes `1-2`, `2-3`, then the back edge `3-1`, then `3-4`, `4-5`, `5-6`, the back edge `6-4`, and `6-7`.

| moment | condition | popped | pile afterwards |
|:---|:---|:---|:---|
| return from 7 to 6 | `low[7] = 7 >= tin[6]` | 6-7 | 1-2, 2-3, 3-1, 3-4, 4-5, 5-6, 6-4 |
| return from 6 to 5 | `low[6] = 4 < 5` | nothing | unchanged |
| return from 5 to 4 | `low[5] = 4 >= tin[4]` | 6-4, 5-6, 4-5 | 1-2, 2-3, 3-1, 3-4 |
| return from 4 to 3 | `low[4] = 4 >= tin[3]` | 3-4 | 1-2, 2-3, 3-1 |
| return from 3 to 2 | `low[3] = 1 < 2` | nothing | unchanged |
| return from 2 to 1 | `low[2] = 1 >= tin[1]` | 3-1, 2-3, 1-2 | empty |

The last line shows why there is no root exception: the block that touches the root is closed by the same test.

### Recognising a block question

1. "Two routes with no common intermediate city."
2. "A round trip that visits `a` and `b` without repeating a place."
3. "Which roads lie on some simple cycle through this road?"

All three are questions about membership of one block. A frequent shortcut: label every edge with its block, then for each vertex keep the set of labels of its edges. Two vertices share a block exactly when their sets intersect, and since two vertices can share at most one block unless they are equal, this is cheap to test.

### Change one thing

Ask whether every edge of the graph lies on at most one simple cycle. Predict the test. Such graphs are cacti, and the condition is that every block is either a single edge or has as many edges as vertices.

### Variants and extensions

- **Block-cut tree.** It joins the blocks and the cut vertices to one tree. See [[GR-08.09]].
- **Cactus graphs.** Each edge lies in at most one cycle, so a block is an edge or a cycle. That makes DP over blocks easy.
- **Ear decompositions** build a block loop by loop.
- **More than two separate ways.** For `k` ways without a common vertex, split each vertex and compute a flow ([[GR-10.05]]).

### What to practise next

- List the blocks of two squares joined at a corner with one diagonal.
- Test the cactus condition on it.
- Continue with orientation.

### Quick recap

- Blocks partition the edges.
- Stack of edges; pop when `low[c] >= tin[v]`.
- Cut vertices are shared between blocks.
- Within a block, two disjoint routes exist.
