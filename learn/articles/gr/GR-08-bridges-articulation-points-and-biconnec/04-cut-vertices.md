---
id: GR-08.04
title: "Cut vertices"
level: L5
hard: false
prereqs: [GR-08.03]
cues: ["articulation point", "cut vertex", "router whose failure splits the network", "critical node", "root with two children", "vertex removal disconnects"]
---

> [!story] The post office
> Villages are joined by footpaths, and a village post office passes letters along. If one village closes its office, can every other pair still exchange letters? Villages for which the answer is no are the weak points.

A **cut vertex** (also called an articulation point) is a vertex whose removal, with its edges, increases the number of components among the remaining vertices.

### The picture: a knot that holds two teams apart

> [!picture] Teams that must pass through you
> Stand at vertex `v`. Each child has a team below. If a team's longest arm reaches only to you, or not even that far, then removing you strands the team. The top person, the root, is special: there is nothing above to reach, so only the number of separate teams matters.
>
> | In the picture | In the graph |
> |---|---|
> | you | vertex `v` |
> | a child's team | the subtree of child `c` |
> | arms reaching above you | `low[c] < tin[v]` |
> | a stranded team | `low[c] >= tin[v]` |
> | the root with two teams | root with two or more children |

![The three cut vertices 3, 4 and 6 drawn in red.](img/04.svg)

### The idea in plain words

**You are a weak point if some part below you has no way past you.** For the starting vertex, "above" does not exist, so it is a weak point only if the search had to leave it twice: two children means two parts with no edge between them.

### A tiny example by hand

> [!pause] Before the table: predict
> Vertex 1 is in a triangle. Is it a cut vertex? What about vertex 4?

{{trace: GR-08/cuts.trace.md}}

Vertices 3, 4 and 6 are cut vertices. Each is the only door into something.

Compare vertices 2 and 3. The child of 2 can reach back to vertex 1, above 2. Without 2, it is still connected. The child of 3 gets no higher than 4, so without 3 it is cut off.

Vertex 4 shows why the rule says "at least" and not "larger". Its child 5 can get back **to** 4, but not past it. When 4 is removed, this way back ends in nothing.

### The precise version

For a vertex `v`:
- if `v` is a root of the search: `v` is a cut vertex exactly when it has **at least two** tree children;
- otherwise: `v` is a cut vertex exactly when some child `c` has `low[c] >= tin[v]`.

{{code: GR-08/cuts.teach.cpp region=solve}}

Rules to remember:

1. **Greater or equal** here, strictly greater for bridges.
2. **The root has its own rule.**
3. **Mark, do not append,** since several children can trigger the same vertex.
4. **A leaf is never a cut vertex.**

### Why it works

**In one breath.** Removing `v` leaves a child's subtree attached to the rest only through a back edge that jumps above `v`.

**Proof, non-root.** Every edge from the subtree of child `c` to the outside goes to an ancestor. After deleting `v`, only edges to proper ancestors of `v` remain useful, and one exists exactly when `low[c] < tin[v]`. If every child has such an edge, all parts stay joined to the parent side. If some child does not, its subtree is separated from the parent of `v`, which still exists.

**Proof, root.** With no cross edges, subtrees of different children have no edges between them, so two children give at least two components after removal. With one child, the rest is that one subtree, which is connected by its tree edges. With no children the root is alone, and removing it creates nothing new.

**Check on the tiny example.** Vertex 4 has child 5 with `low = 4 >= 4`. Vertex 1 is the root with one child. ✓

### What it costs

`O(n + m)`, in the same walk as bridges.

The extra work is one comparison per child and a counter for the children of the root. The slow way removes each vertex in turn and walks again. For 100,000 vertices and as many edges that is about 2·10^10 steps.

### Example problem E1: the post offices

> **Problem.** Print the number of cut vertices and the list in increasing order.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: a path `1-2-3` has one cut vertex, `2`.

**Plan.** One walk, two rules.

**Testing.** The program was compared with deleting every vertex in turn. Note the care needed in that test: deleting an isolated vertex lowers the component count, which must not be read as anything.

**Contest version,** iterative. It counts children afterwards from the parent links.

{{code: GR-08/cuts.contest.cpp region=snippet}}

**The root test** uses only the number of children. Applying the `low` test to the root would mark every root that has any child, because nothing can reach above number 1.

### Cut vertices and bridges

The two are related but neither implies the other.

| graph | bridges | cut vertices |
|:---|:---|:---|
| single edge | the edge | none |
| two triangles sharing a vertex | none | the shared vertex |
| path of three | both edges | the middle |
| cycle | none | none |

An end of a bridge is a cut vertex unless it has no other neighbour. A cut vertex need not touch any bridge, as the two triangles show.

### Worked example: how many pieces

How many components does removing `v` leave, within its own component? For a root: the number of children. For another vertex: the number of children with `low[c] >= tin[v]`, plus one for the side containing the parent. In the sample, removing vertex 4 leaves `{5, 6, 7}` and `{1, 2, 3}`: one stranded child plus the parent side.

### Worked example: pairs cut off by a village

With subtree sizes, sum the sizes of the stranded children, and let the parent side hold the rest of the component. The number of pairs disconnected is found by multiplying each part with the total of the parts before it. For vertex 4: parts of size 3 and 3, giving 9 pairs, not counting pairs that involve vertex 4 itself.

### A trap: two-connected does not mean robust

A graph with no cut vertex survives any single village failure. It may still fail when two villages close: in a ring, closing two non-adjacent villages splits it. Testing robustness against two failures needs a different theory, or brute force over one of the two villages with this method for the other, at cost `O(n (n + m))`.

### Worked example: a mistake that passes the bridge test

Many write one line for both cases: `low[v] = min(low[v], low[to])`, also for back edges. For bridges this gives correct answers. For cut vertices it does not. Here is a small graph that shows it.

Two triangles share vertex 3: `1-2, 2-3, 3-1, 3-4, 4-5, 5-3`. The walk goes `1, 2, 3`. Vertex 3 sees 1 first, so `low[3] = 1`. Then it goes on to 4 and 5. Vertex 5 has a back edge to 3.

- **Right:** `low[5] = tin[3] = 3`, so `low[4] = 3`. Test at 3: `3 ≥ 3`, vertex 3 is a cut vertex. ✓
- **Wrong:** `low[5] = low[3] = 1`, so `low[4] = 1`. Test: `1 ≥ 3` is false. Vertex 3 is overlooked.

The wrong line lets vertex 5 climb to 3 and then **on** to 1. But if 3 is removed, that way is gone. For bridges it does not matter, since there only edges disappear, and vertex 3 is still there.

Keep this graph as a test case. It has five vertices and finds the error at once.

### Worked example: cutting an island

A grid shows one island of land cells, joined by sides. What is the smallest number of cells to flood so that the land falls apart?

The answer is never more than 2, as long as there are at least three cells. Look at the topmost land cell, the leftmost one in its row. It has no land above and none to the left, so at most two neighbours. Flood these, and it stands alone.

So only three cases remain. The land is already in two pieces: 0. Some cell is a cut vertex: 1. Otherwise: 2. One DFS decides it, in time proportional to the grid. Testing each cell by a search of its own would be `(rows · columns)²`.

With only one or two land cells the land cannot fall apart. Then read in the statement whether "no land left" counts too.

The pattern is common: **first find a bound that shows how small the answer must be, then test the few cases.**

### Where the picture breaks

> [!picture] Where the stranded team stops helping
> The rule is about one vertex and connectivity only.
>
> | The picture says | What to remember |
> |---|---|
> | removing you strands a team | the team stays connected within itself |
> | the root is special | the choice of root changes which vertex uses the special rule, not the answer |
> | arms above you suffice | arms to you are useless once you leave |
> | one failure | two failures need more work |

### Mistakes and misconceptions

> [!watch] Using `>` instead of `>=`
> Two triangles share vertex 3. The child 4 has `low[4] = 3 = tin[3]`: it reaches 3 itself, but nothing above. If 3 disappears, that way is gone too. With `>` the vertex is missed. For a vertex, equality already means trouble.

> [!watch] Applying the low test to the root
> On the single edge `1-2` the root 1 has `low[2] = 2 >= tin[1] = 1`, and the test marks it. But removing 1 leaves one vertex, in one piece. No vertex has a number below the root's, so the test is always true there. For the root, count tree children: it needs two.

> [!watch] Counting the neighbours of the root
> In a ring, the root has two neighbours, so "degree at least 2" calls it a cut vertex. The walk leaves it only once and comes back over the last edge: one tree child, no cut vertex. Raise the counter only when the edge leads to an unvisited vertex.

> [!watch] Listing a vertex once per stranded child
> A walk through a star that starts at a leaf finds four stranded children at the centre. Printing at each one writes the centre four times, and the count is 4 instead of 1. Set a flag `cut[v] = true` and collect the vertices at the end.

> [!watch] Taking `low` of a back-edge target
> With two triangles sharing vertex 3, `low[3]` is 1. If 5 takes `low[3]` over the back edge `5-3`, it seems to get above 3, and 3 is not reported. The way from 5 to 1 runs **through** 3, the very vertex you remove. Use `tin[3]`.

> [!watch] Confusing cut vertex with bridge end
> In the sample graph, 6–7 is a bridge, and you mark both ends. But 7 is a leaf. If it is removed, all others stay connected, so it is not a cut vertex. Only 6 is one. The end of a bridge is a cut vertex only if it has another neighbour. Use the vertex test, not the bridge test.

> [!watch] Expecting exactly two pieces
> Removing the centre of a star with five leaves gives five pieces. The number for a vertex that is not the root is one (the part above) plus the number of children with `low[to] >= tin[v]`. For the root it is the number of children. Count them instead of assuming two.

### Check yourself

**1. Predict.** Cut vertices of a star with five leaves?

<details class="answer">
<summary>Only the centre</summary>

One: the centre. Removing a leaf leaves the others joined.

</details>

**2. True or false.** A graph with a bridge and at least three vertices in that component has a cut vertex.

<details class="answer">
<summary>Some end has another neighbour</summary>

True. At least one end of the bridge has another neighbour. Removing that end separates the neighbour from the other side.

</details>

**3. Find the bug.** `if (low[to] >= tin[v]) cut[v] = 1;` with no root condition.

<details class="answer">
<summary>Root</summary>

The root always passes this test, even when it has one child. It needs its own rule: at least two tree children.

</details>

**4. What changes if...** the sample search starts at vertex 4?

<details class="answer">
<summary>Same answer</summary>

4 is now judged by the root rule. It has two tree children, one on each side, so the set is still 3, 4, 6.

</details>

**5. Compute by hand.** Pieces left by removing vertex 6.

<details class="answer">
<summary>Tail and the rest</summary>

Two: `{1, 2, 3, 4, 5}` and `{7}`. The edge `4-5` keeps the first group together.

</details>

**6. Explain it back.** Why is equality enough for cut vertices and not for bridges?

<details class="answer">
<summary>What is removed</summary>

An arm ending at `v` survives when only the edge goes, and disappears when `v` goes.

</details>

### Worked example: the root changes, the answer does not

Run the sample from vertex 3. Vertex 3 is now the root. Its list is `2, 1, 4`. The walk goes to 2, then 1, which has a back edge to 3. Then, from 3 again, it goes to 4. So the root has two tree children, 2 and 4, and is a cut vertex by the root rule. Vertex 4 is judged by the low rule, as before.

Now start at vertex 7, a leaf. It has one child, 6, so it is not a cut vertex, and vertex 6 is judged by its child 4 or 5. Every starting point reports the same set, `3, 4, 6`. Testing your program with several roots, by renaming vertices, is a cheap and strong check.

### Recognising a cut vertex question

1. "A server whose failure splits the network."
2. "A city that every route between two regions passes."
3. "How many pairs lose contact if this station closes?"

The last one needs the sizes of the stranded parts, not just the yes or no answer. Compute subtree sizes in the same walk, and add each stranded child's size to a running total as it returns. The parent side is whatever remains of the component.

### Why the order of updates matters

The cut test for child `c` must use the final `low[c]`, so it comes after the recursive call. It must not be placed in the back edge branch. A back edge tells nothing about cut vertices by itself: it only lowers `low`. Likewise, the root test must run after the loop over neighbours, when all children have been counted.

### Change one thing

Ask which vertices separate vertex `a` from vertex `b`. Predict the method. They are the cut vertices on the path between them in the block-cut tree, the last section of this topic.

### Variants and extensions

- **Component counts after removal** for every vertex at once.
- **Many questions of the type "does `c` separate `a` and `b`?".** Build the block-cut tree and look at the path ([[GR-08.09]]).
- **Two failures.** Remove one vertex and look for cut vertices in the rest. That costs `n·(n + m)`.
- **Directed graphs.** "Which vertices must every route from `s` pass?" is answered by the dominator tree ([[RARE-02.01]]).

### What to practise next

- Draw two squares sharing a corner and find the low values.
- Add the piece counter to the code.
- Continue with 2-edge-connected components.

### Quick recap

- Non-root: some child with `low[c] >= tin[v]`.
- Root: two or more children.
- Same walk as bridges.
- Children counts give the number of pieces.
