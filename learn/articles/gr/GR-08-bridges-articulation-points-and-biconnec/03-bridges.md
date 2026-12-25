---
id: GR-08.03
title: "Bridges"
level: L5
hard: false
prereqs: [GR-08.02]
cues: ["bridge", "critical connection", "edge whose removal disconnects", "single point of failure link", "cut edge", "which cable must not break"]
---

> [!story] The island ferry company
> Islands are joined by ferry lines. The company wants to know which lines are **the only way**: if one closes for repairs, some island becomes unreachable from some other.
>
> Closing each line in turn and checking the map works for twenty islands. For two hundred thousand it takes forever. One walk with low values does the whole job.

A **bridge** is an edge whose removal increases the number of connected components.

### The picture: the only rope holding a team

> [!picture] A team with no other way up
> Look at one tree edge, from parent `p` down to child `c`. If nobody in the team of `c` has an arm reaching `p` or higher, the whole team hangs from that single edge. Cut it and they fall.
>
> | In the picture | In the graph |
> |---|---|
> | the rope from `p` to `c` | the tree edge |
> | the team below | the subtree of `c` |
> | an arm reaching `p` or above | a second route |
> | no such arm | `low[c] > tin[p]` |
> | the team falls | the graph splits |

![The two bridges, 3-4 and 6-7, drawn in red.](img/03.svg)

### The idea in plain words

**An edge on a cycle is safe; an edge on no cycle is a bridge.** If you can get from one end to the other another way, removing the edge disconnects nothing. Back edges are never bridges, since the tree already joins their ends. For tree edges, the low value tells whether a back edge jumps over it.

### A tiny example by hand

> [!pause] Before the table: predict
> Which of the eight edges in the sample graph are bridges?

{{trace: GR-08/bridges.trace.md}}

Only the tree edges are candidates. The edge `3-4` joins the two triangles, and `6-7` is the tail.

Read the row `3-4`. From 4 the walk explores 5, 6 and 7. The furthest back that any of them can reach is 4 itself, over the edge `6-4`. Entry 4 is later than entry 3, so there is no way round, and `3-4` is a bridge.

Now read the row `4-5`. The low of 5 is 4, which is the entry of 4 and not later. So there is a second way from 5 back to 4, and the edge is not a bridge.

### The precise version

A tree edge from `p` to `c` is a bridge exactly when `low[c] > tin[p]`. No back edge is ever a bridge.

{{code: GR-08/bridges.teach.cpp region=solve}}

Rules to remember:

1. **Strictly greater.** With `>=` every edge to a vertex that can only return to `p` would be reported.
2. **Record the edge id,** since the output usually asks which edge.
3. **Parallel edges are never bridges,** and the id-based skip handles them.
4. **Self-loops are never bridges.**

### Why it works

**In one breath.** Removing `p-c` separates the subtree of `c` unless some other edge leaves that subtree, and the only other edges leaving it go up to ancestors.

**Proof.** Because there are no cross edges, every edge from the subtree of `c` to the outside is either the tree edge `p-c` or a back edge ending at an ancestor of `c`, that is, at `p` or above. Such a back edge exists exactly when `low[c] <= tin[p]`. If it exists, the subtree stays connected to `p` without the tree edge. If not, no edge at all leaves the subtree once `p-c` is removed, so it is cut off.

**Check on the tiny example.** `low[4] = 4 > tin[3] = 3`: bridge. `low[5] = 4`, `tin[4] = 4`: not strictly greater, so `4-5` is safe, because `6` reaches back to 4. ✓

### What it costs

`O(n + m)`. The naive method, delete and recount, is `O(m (n + m))`: for `10^5` edges that is about `10^10` steps.

### Example problem E1: the ferry lines

> **Problem.** Print the number of bridges and their edge numbers in increasing order.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: two vertices with one edge give one bridge; with two parallel edges, none.

**Plan.** One walk, mark ids, print the marked ones.

**Testing.** The program was compared with deleting every edge in turn and recounting components.

**Contest version.** In the iterative form there is no moment "after the child returns" to test, so test afterwards: the edge used to reach `v` is a bridge exactly when `low[v] == tin[v]`.

{{code: GR-08/bridges.contest.cpp region=snippet}}

**Why the two tests agree.** `low[v]` is at most `tin[v]`. If it equals `tin[v]`, it is greater than the parent's number. If it is smaller, it is the number of an ancestor, so at most `tin[p]`.

### Using bridges

**Which single closure separates home from work?** Only a bridge can. It separates two particular vertices when exactly one of them is in the subtree below it: test with entry and exit times. So after one walk, "does closing edge `e` separate `a` from `b`" is answered in constant time.

**How many pairs does a bridge separate?** If the subtree below holds `s` of the `N` vertices of its component, the answer is `s * (N - s)`. In the sample, bridge `3-4` separates `4 * 3 = 12` pairs and `6-7` separates `1 * 6 = 6`. Keep subtree sizes during the walk.

**Worked example: the most dangerous line.** The bridge with the largest `s * (N - s)` is the one whose loss hurts most. In the sample that is `3-4`. Both values come from the same walk, with one more array for sizes.

### Worked example: a ladder of squares

Two squares that share one edge form a graph with no bridges. Remove any one edge and the rest still connects. Now join that shape to another by a single line. Only the joining line is a bridge. Adding a second line anywhere between the two shapes removes the bridge, because the two lines form a loop together with paths inside each shape.

So a company that wants no bridges must make sure that every line lies on some loop. How many lines must be added? That question is answered in the section on 2-edge-connected components.

### Bridges in a changing graph

If lines are only **added**, bridges can only disappear, and a disjoint-set structure over the components can track this. If lines are only removed and all removals are known in advance, process them backwards. If both happen online, the known methods are far more involved, and contest problems rarely ask for them.

### Worked example: bridges by random labels

Here is a second method, with quite another idea. Give each **non-tree** edge a random 64-bit number. Give each tree edge the XOR of the numbers of all non-tree edges that cover it. That takes one pass: XOR the number into both ends of each non-tree edge, then add up the subtrees from below.

In the sample let `3-1` have the number `a` and `6-4` the number `b`.

| edge | 1-2 | 2-3 | 3-1 | 3-4 | 4-5 | 5-6 | 6-4 | 6-7 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| label | a | a | a | 0 | b | b | b | 0 |

An edge with label 0 is covered by nothing: it is a bridge. ✓

The labels tell you more. **Two edges with the same label form a pair whose removal cuts the graph.** In each triangle any two of the three edges will do, so there are 3 + 3 = 6 such pairs among the edges that are not bridges. The low-link method does not give you these pairs so easily.

Why does it work? An edge set cuts the graph exactly when it meets every cycle an even number of times. A pair `e, f` does so if each cycle contains both or neither. That is the case when they are covered by the same non-tree edges.

With 64 random bits, two different covering sets get the same XOR with a chance of one in `2^64`. For a million edges there are about `5·10^11` pairs, so a mistake has a chance of about one in 40 million. That is safe. With 32 bits it would not be.

### Worked example: how much does each bridge matter?

A bridge with `s` vertices on its lower side separates `s · (n - s)` pairs. In the sample `3-4` has `s = 4`, so `4 · 3 = 12` pairs of the 21. Bridge `6-7` separates only `1 · 6 = 6`. If the city may double just one road, it should be `3-4`. For the total damage of all bridges, add up these products. If the graph has several components, `n` is the size of the component, not of the whole graph.

### Where the picture breaks

> [!picture] Where the single rope stops helping
> The test speaks about one failure at a time.
>
> | The picture says | What to remember |
> |---|---|
> | one rope is cut | two safe edges together can still disconnect the graph |
> | teams are clear | in directed graphs a one-way bridge needs dominator methods |
> | a second arm saves them | it saves connectivity, not the length of the route |
> | the map is fixed | a new line can remove many bridges at once |

### Mistakes and misconceptions

> [!watch] Writing `>=` instead of `>`
> In the triangle 1, 2, 3 the walk gives `tin[1] = 1` and `low[2] = 1`. With `>=` the edge `1-2` passes the test, although it lies on a cycle. Equality means: the child reaches `v` itself by another way, so this edge can fail. Use `low[to] > tin[v]`. The `>=` belongs to cut vertices.

> [!watch] Skipping the parent vertex
> A town with two parallel roads between 1 and 2 loses nothing when one is closed. Code that skips the parent as a vertex never looks at the second road and reports a bridge. Give each edge an id and skip only the id you came by.

> [!watch] Testing back edges as well
> A back edge joins a vertex with an ancestor, and the tree path between them is a second way. So it is never a bridge, and the formula, which speaks about a child and its parent, has no meaning for it. Put the test after the recursive call, where only tree edges arrive.

> [!watch] Searching from vertex 1 only
> For `1-2` and `3-4` there are two bridges, but a walk from 1 finds one. The loop over all start vertices is easy to forget, because most samples are connected. Test with two separate edges.

> [!watch] Printing endpoints in the wrong order
> The input says `7 6`, and your walk goes from 6 to 7, so you print `6 7`. Some judges compare the text, and the right bridge is rejected. The direction of the walk has nothing to do with the input. Store the edge number, and print the ends as given, or sorted if the statement says so.

> [!watch] Taking "no bridge" for "hard to disconnect"
> A ring of six vertices has no bridge. Cut two of its edges and it falls apart. Bridges answer the question for **one** failure. For two failures you need 3-edge-connectivity, or random labels on the edges.

> [!watch] Counting separated pairs in an `int`
> A bridge in the middle of a path of 200,000 vertices separates 100,000 from 100,000. That is 10^10 pairs, five times the limit of `int`. Convert one factor before multiplying: `1LL * size * (n - size)`.

### Check yourself

**1. Predict.** How many bridges has a tree with `n` vertices?

<details class="answer">
<summary>No cycles</summary>

`n - 1`, all of them. A tree has no cycle, so no edge has a detour.

</details>

**2. True or false.** An edge on a cycle can be a bridge.

<details class="answer">
<summary>Another way round</summary>

False. If you remove it, the rest of the cycle still joins its two ends, so nothing falls apart.

</details>

**3. Find the bug.** `if (low[to] > low[v]) bridge`.

<details class="answer">
<summary>Compare with the entry number</summary>

Compare with `tin[v]`. With `low[v]`, two triangles that share a vertex already give a wrong bridge: `low[4] = 3 > low[3] = 1`.

</details>

**4. What changes if...** one edge `1-7` is added to the sample?

<details class="answer">
<summary>A big loop</summary>

Both bridges disappear. The new edge closes a ring that runs over 3-4 and 6-7, so each of them now has a way round.

</details>

**5. Compute by hand.** Pairs separated by the middle edge of a path of four vertices.

<details class="answer">
<summary>Two and two</summary>

`4`: two vertices on one side times two on the other.

</details>

**6. Explain it back.** Why can a back edge never be a bridge?

<details class="answer">
<summary>Tree path</summary>

Its two ends are joined by tree edges as well. Take it away, and the tree still connects everything.

</details>

### Worked example: tracing the decision for every tree edge

Take two triangles joined by a path of two edges: `1-2, 2-3, 3-1, 3-4, 4-5, 5-6, 6-7, 7-5`. The walk gives entry numbers equal to labels. The low values are `1, 1, 1, 4, 5, 5, 5`.

| tree edge | `tin` of parent | `low` of child | bridge |
|:---:|:---:|:---:|:---:|
| 1-2 | 1 | 1 | no |
| 2-3 | 2 | 1 | no |
| 3-4 | 3 | 4 | yes |
| 4-5 | 4 | 5 | yes |
| 5-6 | 5 | 5 | no |
| 6-7 | 6 | 5 | no |

The middle path gives two bridges, one per edge. Vertex 4 sits between them, alone.

### Recognising a bridge question

Statements rarely use the word. Look for these phrasings.

1. "A road whose closure makes some city unreachable."
2. "A critical connection" between servers.
3. "Edges that belong to **every** spanning tree."
4. "Edges that lie on no cycle."

The third is worth a moment. A spanning tree must include a bridge, since nothing else joins its two sides. A non-bridge can always be left out. So the edges common to all spanning trees are exactly the bridges. For weighted graphs, the edges in every **minimum** spanning tree are found by processing weights in groups and looking for bridges among the components of each group, a well-known harder use.

### Reporting with the input numbering

Keep the edge id as the position in the input. Every adjacency entry carries it, so the marked array can be read in input order with no sorting. If the statement wants vertex pairs instead, look them up from the stored edge list, and sort each pair only if asked.

### Change one thing

Ask for edges whose removal increases the distance between vertex 1 and vertex `n`. Predict the difference. This concerns shortest paths, so it needs the shortest-path graph; bridges of that graph are the answer, not bridges of the original.

### Variants and extensions

- **Bridge tree.** Shrink everything that holds together without bridges. The bridges form a tree ([[GR-08.05]]).
- **How many pairs does a bridge separate?** `s·(n − s)`, with `s` the size of the subtree below the bridge.
- **Edges that only arrive.** Keep the components in a DSU. A new edge inside one tree joins all components on the path between its ends.
- **One-way streets.** A connected graph without bridges can be directed so that everybody reaches everybody ([[GR-08.07]]).

### What to practise next

- Find the bridges of a map you draw with ten islands.
- Add the subtree-size count.
- Continue with cut vertices.

### Quick recap

- Tree edge `p-c` is a bridge when `low[c] > tin[p]`.
- Back and parallel edges are safe.
- Linear time.
- Subtree sizes give the damage.
