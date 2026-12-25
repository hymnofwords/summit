---
id: GR-08.07
title: "Orienting edges to make a graph strongly connected"
level: L5
hard: false
prereqs: [GR-08.06]
cues: ["make all roads one-way", "strongly connected orientation", "Robbins theorem", "direct every edge", "one-way streets everywhere reachable", "orient undirected graph"]
---

> [!story] The one-way plan
> A mayor wants every street to be one-way, to calm traffic, and still wants every corner to be reachable from every other. A clerk tries arrows street by street and keeps trapping cars in dead ends.
>
> There is a clean answer: it can be done exactly when the town has no bridge, and one depth-first walk paints all the arrows.

An **orientation** gives each undirected edge a direction. It is **strong** if every vertex can reach every other along the arrows.

### The picture: down the rope, up the arms

> [!picture] Traffic goes down the tree and back up the back edges
> Point every tree edge away from the root. Point every back edge from the lower vertex up to its ancestor. You can then go down to any vertex, and from any vertex go down and take an arm back up.
>
> | In the town | In the graph |
> |---|---|
> | main streets leading outward | tree edges, parent to child |
> | return streets | back edges, to the ancestor |
> | the town square | the root |
> | a street with no alternative | a bridge |
> | no plan possible | the graph has a bridge or is disconnected |

![A five-vertex graph with arrows from the walk.](img/07.svg)

### The idea in plain words

**Out along the tree, home along the arms.** From the root you reach everyone by tree edges. To get home, a vertex needs a way to climb: in a bridgeless graph, every subtree has an arm above it, so it can descend to the start of that arm, climb, and repeat until it reaches the root.

### A tiny example by hand

The graph has five vertices and edges `1-2, 2-3, 3-1, 3-4, 4-5, 5-2`.

> [!pause] Before the table: predict
> Which way does the walk point the edge `3-1`?

{{trace: GR-08/orient.trace.md}}

The walk goes `1, 2, 3, 4, 5`. The edges `3-1` and `5-2` point back up.

Test the result. From 1 you follow the numbers down to 5. From 5 you go up to 2, then to 3, and from 3 back to 1. So every vertex can reach every other one.

The pattern behind it: tree edges point down, all others point back up. If some edge were a bridge, nothing below it could come back up, and no way of pointing the edges would help.

### The precise version

1. Walk depth-first from any vertex.
2. The first time an edge is examined, direct it from the current vertex to the other end.
3. The result is strong if and only if the graph is connected and has no bridge.

{{code: GR-08/orient.teach.cpp region=solve}}

Rules to remember:

1. **Mark edges used,** not vertices, when choosing directions.
2. **Each edge gets exactly one direction,** the first time it is seen.
3. **Verify by two walks** from one vertex: along arrows and against them.
4. **The answer is not unique.** A checker must verify, not compare.

### Why it works

**In one breath.** A bridge can be crossed in only one direction once oriented, and without bridges every subtree has a way back up.

**Necessity.** A disconnected graph cannot become strongly connected. If `e` is a bridge between parts `A` and `B` and points from `A` to `B`, nothing returns from `B` to `A`.

**Sufficiency.** The root reaches every vertex along tree edges. Now take any non-root `v` with parent `p`. The edge `p-v` is not a bridge, so `low[v] <= tin[p]`: some vertex in the subtree of `v` has a back edge to an ancestor `a` of `v`. From `v` walk down tree edges to that vertex, then follow the back edge to `a`. We have moved strictly upwards. Repeating reaches the root.

**Check on the tiny example.** From 4: down to 5, back edge to 2, then down to 3 and back to 1. ✓

This is **Robbins' theorem**: a graph has a strong orientation exactly when it is 2-edge-connected.

### What it costs

`O(n + m)`.

Each edge gets its direction at the moment the walk first uses it, and the bridge test runs along in the same walk. Printing takes `m` lines, so use fast output for large graphs.

### Example problem E1: the one-way plan

> **Problem.** Decide whether the edges can be oriented so that the graph becomes strongly connected. Print `YES` or `NO`.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: a triangle gives `YES`; a path gives `NO`.

**Plan.** Build the orientation and check it, or check connectivity and bridges.

**Testing.** The program was compared with trying all `2^m` orientations on small graphs.

**Contest version** tests the condition directly: no bridges and one search tree.

{{code: GR-08/orient.contest.cpp region=snippet}}

**Both forms are useful.** When the statement asks for the directions, output those chosen by the walk. When it asks only for existence, the bridge count is enough.

### When there are bridges

**Best possible strength.** Keep bridges two-way, or orient each 2-edge-connected component strongly and orient the bridge tree any way you like. Then the strongly connected components of the result are exactly the 2-edge-connected components, the largest possible: no orientation can do better, since a bridge can never be on a directed cycle.

**Worked example: most one-way pairs.** To maximise the number of ordered pairs `(a, b)` with `a` able to reach `b`, orient inside the components by the walk and then choose a root in the bridge tree with all bridges pointing towards it, or away from it, comparing the sums over possible roots. Subtree sizes make each root computable in constant time.

**Worked example: a mixed town.** Some streets are already one-way and the rest must be chosen so the whole is strong. Bridges are no longer the only obstacle. The rule becomes: the mixed graph, treating undirected edges as usable both ways, must be strongly connected, and no undirected edge may be a bridge of the underlying shape. Finding the directions needs a more careful walk, and it is a good challenge after this topic.

### Balanced orientations are a different question

Orienting so that each vertex has in-degree close to out-degree uses Euler circuits, not depth-first trees: pair up odd vertices, find the circuit, and direct edges along it. Each vertex then differs by at most one. If the graph is 2-edge-connected, an Euler circuit orientation of an all-even graph is also strong.

### Worked example: how many strong parts with bridges?

If there are bridges, no orientation makes everything strongly connected. How good can it get? Each bridge, whichever way you point it, separates the two sides: there is no way back. Inside a 2-edge-connected component everything can be made strong. So the smallest number of strong parts is the number of these components, or `bridges + components of the graph`.

For the topic's sample graph with bridges `3-4` and `6-7` that is 3 parts: `{1,2,3}`, `{4,5,6}` and `{7}`. The orientation of the DFS walk reaches this automatically. You need not treat bridges specially.

A related question: point the bridges so that as many vertices as possible reach one chosen vertex `t`. Point every bridge **towards** `t`. Then all of them do.

### Worked example: some streets are one-way already

Now a few edges have a fixed direction and the rest is free. When can the graph still become strongly connected? There are two conditions, and together they are enough:

1. If every free edge is counted in both directions, the graph is strongly connected.
2. No **free** edge is a bridge of the graph without directions.

The first is needed because directing edges only takes ways away. The second is needed because a bridge lets you pass in one direction only.

Example: a square with the fixed arrows `1 to 2` and `3 to 4`, and the free edges `2-3` and `4-1`. Both conditions hold. Choose `2 to 3` and `4 to 1`, and the round is closed. If the second arrow were `4 to 3`, condition 1 would fail: from 3 you can go only to 2, and from 2 only back to 3. No choice of directions can repair that.

To find the directions, decide one free edge after the other: choose the direction that keeps condition 1 true. For small graphs that is a search per edge.

### The opposite wish: no cycle at all

Sometimes the free edges shall be directed so that **no** cycle appears. That is always possible if the fixed arrows have none. Take a topological order of the fixed arrows ([[GR-06.01]]) and point each free edge from the earlier vertex to the later one. Strong connection needs bridgeless graphs. Freedom from cycles needs nothing at all.

### Where the picture breaks

> [!picture] Where the one-way plan stops helping
> Reachability is all that was promised.
>
> | The picture says | What to remember |
> |---|---|
> | everyone can get everywhere | the detour may be very long |
> | one plan | many plans exist, with different distances |
> | streets are free to flip | fixed directions change the condition |
> | traffic volume is ignored | balance needs Euler methods |

### Mistakes and misconceptions

> [!watch] Directing by entry number only
> In the triangle 1, 2, 3, every edge points from the smaller to the larger number: 1→2, 2→3 and 1→3. From 3, no way leads out. You have built a graph without any cycle, the opposite of strong. Only the tree edges point downwards. The back edge must point **up**, here 3→1.

> [!watch] Pointing a back edge downwards
> Orient the triangle as `1→2`, `2→3`, `1→3`. Everything leads away from 1 and nothing back. The rule: tree edges point down, back edges point **up**. Then each part of the tree has a way home.

> [!watch] Marking vertices instead of edges
> If the walk skips every visited vertex, the edge `3-1` of the triangle is never handled and gets no direction. Mark the **edge** as used when you meet it first, give it a direction at that moment, and skip it from the other end.

> [!watch] Checking bridges but not connectivity
> Two separate triangles have no bridge, and the program prints an orientation. But no arrow leads from one to the other, so the result is not strongly connected. After the first walk, check that all vertices were reached.

> [!watch] Comparing your output with the sample
> The triangle can run clockwise or the other way round; both are right. If the judge accepts any valid answer, a text comparison at home tells you nothing. Write a checker: each edge used once, and all vertices reachable from 1 forwards and backwards.

> [!watch] Rejecting a single vertex
> For `n = 1` and no edges, the program finds no way out and back, and prints "impossible". Strong connectivity asks about pairs of vertices, and the only pair is the vertex with itself. The empty orientation is correct.

> [!watch] Giving up when there is a bridge
> "No strong orientation exists" is right for the whole graph. But the question may be: orient it so that as **few** strong groups as possible appear. Then use the same walk. Each component without bridges becomes one group, so the number is bridges plus 1 in a connected graph.

### Check yourself

**1. Predict.** Can a ring of six be oriented strongly?

<details class="answer">
<summary>Round the ring</summary>

Yes: point all six edges the same way round, and you can walk from any vertex to any other.

</details>

**2. True or false.** A graph with a cut vertex but no bridge can be oriented strongly.

<details class="answer">
<summary>Only bridges matter</summary>

True. Each block without a bridge can be oriented alone. At the cut vertex you change from one block to the next, in both directions.

</details>

**3. Find the bug.** `out[id] = {to, v}` for tree edges.

<details class="answer">
<summary>Direction</summary>

Tree edges point away from the root, back edges from descendant to ancestor. Both are "from the current vertex".

</details>

**4. What changes if...** you orient every back edge downward?

<details class="answer">
<summary>Acyclic</summary>

Nothing can return to the root, because every edge then leads away from it. The orientation has as many strong groups as vertices.

</details>

**5. Compute by hand.** Strong components after the best orientation of the sample graph.

<details class="answer">
<summary>Components</summary>

Three: the two triangles, and vertex 7 alone. No orientation gives a way back over a bridge.

</details>

**6. Explain it back.** Why does no bridge guarantee a way up?

<details class="answer">
<summary>Low value</summary>

Each tree edge is covered by some back edge from below.

</details>

### Worked example: checking an orientation

The arrows found above are `1 to 2`, `2 to 3`, `3 to 1`, `3 to 4`, `4 to 5` and `5 to 2`. Walk forward from 1: `1, 2, 3, 4, 5`, everything. Walk against the arrows from 1: the arrow into 1 comes from 3, into 3 from 2, into 2 from 1 and 5, into 5 from 4, into 4 from 3. Everything again. Both walks succeed, so from any vertex you can reach 1, and from 1 any vertex.

This two-walk check is the standard test for strong connectivity when only a yes or no is needed. It is far cheaper than testing all pairs, and it is what a checker for this problem does: first confirm that each printed arrow matches an input edge used once, then run the two walks.

### Worked example: why the walk order matters

Suppose an edge is first directed when seen from the **later** vertex, instead of from the current one. On a triangle walked `1, 2, 3`, the edge `1-3` seen from 1 after returning would point `1 to 3`. The arrows would be `1 to 2`, `2 to 3`, `1 to 3`, and nothing returns to 1. The code avoids this because vertex 3 examines the edge first, while it is still the current vertex, and marks it used.

### Recognising the problem

"Make every road one-way" or "assign directions so that the network stays fully reachable" points here at once. If the statement allows some roads to remain two-way and asks to minimise how many, the answer is the number of bridges.

### Change one thing

The mayor wants every corner reachable from the town square only. Predict the condition. Any connected graph works: point the tree edges outward.

### Variants and extensions

- **With bridges.** Keep them two-way. Everything else becomes one-way, and everybody can still travel everywhere.
- **Balance.** Walk along Euler circuits. Then in and out differ by at most 1 at every vertex ([[GR-09.01]]).
- **Some directions are fixed.** If the graph can be finished at all, a rule similar to Robbins' theorem holds: no undirected bridge, and everybody reachable.
- **Short ways.** Choosing the directions so that the longest distance is smallest is NP-hard in general.

### What to practise next

- Orient two squares sharing an edge and check by walking.
- Write the checker.
- Continue with even subgraphs.

### Quick recap

- Strong orientation exists iff connected and bridgeless.
- Tree edges down, back edges up.
- Verify, do not compare.
- With bridges, components are the 2-edge-connected ones.
