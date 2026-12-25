---
id: GR-08.02
title: "Low-link values"
level: L5
hard: false
prereqs: [GR-08.01]
cues: ["low-link", "low values", "how high can a subtree reach", "tin and low", "Tarjan low array", "one back edge"]
---

> [!story] The climbing rope and the escape routes
> Back in the cave. The caver asks, for each chamber: "If I stand below the rope here, how close to the entrance can I get **without** climbing back up the rope?" You may go further down, and then take one other tunnel.
>
> A chamber with a tunnel from deep below to near the entrance has an escape route. A dead-end branch has none.

The **low value** of a vertex answers that question with a single number. From it, both bridges and cut vertices drop out in one line each.

### The picture: the highest rung a team can grab

> [!picture] A team hanging on a ladder
> Picture the tree hanging downwards. Each person and everyone below them form a team. A back edge is a long arm reaching up. The low value is the highest rung that any arm in the team can reach.
>
> | On the ladder | In the search |
> |---|---|
> | rung number, top is 1 | the entry number `tin` |
> | a long arm upwards | a back edge |
> | the team of `v` | the subtree of `v` |
> | highest rung reached by any arm | `low[v]` |
> | no arm reaching past yourself | `low[v] >= tin[v]` |

![Each vertex labelled with its entry number and low value.](img/02.svg)

### The idea in plain words

**The best a team can do is the best anyone in it can do.** A vertex starts with its own rung. Each of its back edges may improve it. Each child's team reports its best, and the parent takes the minimum of all of these.

Smaller numbers are higher, nearer the root.

### A tiny example by hand

In the sample graph the walk numbers vertices `1` to `7` in order, so entry numbers equal labels.

> [!pause] Before the table: predict
> What is the low value of vertex 5? Of vertex 7?

{{trace: GR-08/low.trace.md}}

Vertex 3 has a back edge to 1, so the first triangle reaches rung 1. Vertex 6 has a back edge to 4, so 4, 5 and 6 reach rung 4 but no higher. Vertex 7 has nothing and keeps its own number.

### The precise version

`low[v]` is the smallest of:
1. `tin[v]`;
2. `tin[a]` for every back edge from `v` to `a`;
3. `low[c]` for every child `c` of `v`.

It is computed during the same walk: set `low[v] = tin[v]` on entry, update with `tin` on a back edge, and update with `low[c]` after returning from child `c`.

{{code: GR-08/low.teach.cpp region=solve}}

Rules to remember:

1. **A back edge uses** `tin` of the other end, not its `low`.
2. **A child uses** `low` of the child.
3. **The edge to the parent is skipped,** by id.
4. **Update after the recursive call,** when the child's value is final.

### Why it works

**In one breath.** Any route that goes down the subtree and then uses one back edge is either a back edge from `v` itself or such a route from a child.

**Proof.** By induction from the leaves. For a leaf, the only options are its own number and its back edges, which the rule covers. For an inner vertex `v`, a route leaves from some vertex of the subtree of `v`: either `v`, covered by rule 2, or a vertex in the subtree of a child `c`, covered by `low[c]`, which is correct by induction. The minimum over these is the minimum over all routes.

**Check on the tiny example.** `low[4] = min(4, low[5]) = 4`, and `low[5] = low[6] = tin[4] = 4`. ✓

**Why** `tin` **and not** `low` **on a back edge.** The definition allows one back edge. Using the target's `low` would chain a second one. For bridges this happens to give the same answers, but for cut vertices it gives wrong ones, so do not rely on it.

### What it costs

`O(n + m)` in one walk. Two arrays of integers.

Each edge is looked at twice, once from each end, and the low values are filled in during the same walk. A graph with 400,000 edges needs under a million looks. On a long path the recursion goes `n` levels deep, so check your stack limit.

### Example problem E1: the escape report

> **Problem.** For a graph searched from vertex 1 upwards, taking neighbours in input order, print `tin` and `low` of every vertex.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: a triangle gives `1 1`, `2 1`, `3 1`.

**Plan.** One walk with the three rules.

**Testing.** The program was compared with a brute force that applies the definition literally: for each vertex, scan its whole subtree and every back edge leaving it.

**Contest version,** iterative, updating the parent when a child is popped:

{{code: GR-08/low.contest.cpp region=snippet}}

**The one subtle line** is in the pop: the parent is now on top of the stack, so it takes the child's finished value. That is the same moment as "after the recursive call".

### Reading low values

Compare a child `c` with its parent `p`:

| relation | meaning |
|:---|:---|
| `low[c] > tin[p]` | the team of `c` cannot even reach `p` except by the tree edge |
| `low[c] == tin[p]` | the team can reach `p` again, but nothing above |
| `low[c] < tin[p]` | the team reaches strictly above `p` |

The first line describes a bridge. The first two lines together describe a cut vertex. The next two sections are these two readings.

In the sample: child 4 of 3 has `low = 4 > 3`, the first case. Child 5 of 4 has `low = 4 = 4`, the second. Child 3 of 2 has `low = 1 < 2`, the third.

### Worked example: adding one edge

Add the edge `7-2` to the sample graph. At vertex 7 there is now a back edge to 2, so `low[7] = 2`. It travels up: `low[6] = 2`, `low[5] = 2`, `low[4] = 2`. Vertex 3 takes the minimum of its own back edge to 1 and its child, giving `1`.

One edge changed six of the seven readings. The relations above now say that neither `3-4` nor `6-7` is a bridge: the new tunnel gives a way round.

### Worked example: parallel edges

Take two vertices with two edges between them. Entering 2 uses edge 1. The other edge is not skipped, so it is a back edge to vertex 1, and `low[2] = 1`. With a single edge, `low[2] = 2`. The difference between these two cases is exactly the difference between a bridge and a doubled road, and it is why edge ids matter.

### A second way to see it: counting covering edges

Each back edge covers the tree edges between its ends. A tree edge `p-c` is covered when some back edge starts inside the subtree of `c` and ends at `p` or above. The statement `low[c] <= tin[p]` says the same thing. Some programs instead add `+1` at the lower end of every back edge and `-1` at the upper end, then sum up the tree; a tree edge with sum zero is uncovered. It is a little longer, but it counts **how many** loops pass through each edge, which is useful when a problem asks for edges on exactly one cycle.

### Worked example: low values without recursion

On a path of 200,000 vertices a recursive walk may use up the stack. Here is a way that needs only loops, once the walk itself has been done with a stack of your own.

Keep the vertices in a list in the order of entry, together with the parent edge. Then go through the list **backwards**. When a vertex is reached, all its descendants have been finished, because they entered later. So for each vertex `v`:

1. Take the smallest `tin` among its neighbours, leaving out the parent edge.
2. Take the `low` its children have already handed up.
3. Hand the result up to the parent.

For the sample, backwards from 7: vertex 7 has only its parent edge, so `low = 7`. Vertex 6 sees 4: `low = 4`. Vertex 5 gets 4 from its child. Vertex 4 sees 5 and 6 below it and gets 4. Vertex 3 sees 1: `low = 1`, and 2 and 1 receive 1. ✓

In step 1 a child's own `tin` may be looked at too. It does no harm, since it is larger than `tin[v]`. One thing must be right: the list must come from a true depth-first walk. The order in which vertices are pushed onto a stack is not the same.

### Where the picture breaks

> [!picture] Where the ladder stops helping
> One number records only the highest reach.
>
> | The picture says | What to remember |
> |---|---|
> | one arm is enough | the low value says nothing about how many arms there are |
> | rungs are ordered | numbers from different search trees are not comparable in meaning |
> | teams are fixed | adding or removing an edge can change many values |
> | arms reach upward | in directed graphs the rule needs an extra condition |

### Mistakes and misconceptions

> [!watch] Taking `low` of a back-edge target
> Two triangles share vertex 3: `1-2-3` and `3-4-5`. The back edge `5-3` should give `low[5] = tin[3] = 3`. With `low[3] = 1` you get `low[5] = 1`, and vertex 3 no longer looks like a cut vertex, although it is one. A back edge offers `tin[to]`; only a tree child offers `low[to]`.

> [!watch] Updating before the child returns
> If the line `low[v] = min(low[v], low[to])` stands before the recursive call, `low[to]` is still its initial value. In a triangle, vertex 1 is reached from 3, but 2 never hears of it, and the edge `1-2` is reported as a bridge. Call first, then take the minimum.

> [!watch] Starting `low` at 0
> On the single edge `1-2`, `low[2]` stays 0, which is smaller than `tin[1] = 1`. The program believes that 2 can climb above the root and finds no bridge. Start with `low[v] = tin[v]`: without back edges a vertex reaches only itself.

> [!watch] Skipping the parent as a vertex
> Two parallel cables join 1 and 2. If the walk ignores every edge to the parent vertex, `low[2]` stays 2 and the cable is called a bridge. The second cable is a way back. Skip only the edge **id** by which you came.

> [!watch] Resetting the timer per component
> The graph has the parts {1, 2} and {3, 4}. If the timer starts again at 1, the vertices 1 and 3 both have the entry number 1. The bridge test never compares them and stays right. But code that uses `tin` as an index overwrites one with the other. Start the timer once, before the loop over all vertices.

> [!watch] Comparing `low` with `low`
> Two triangles share vertex 3. Here `low[3] = 1` and `low[4] = 3`, so the test `low[4] > low[3]` calls `3-4` a bridge, although it lies on a triangle. The question is whether the child can reach `v` itself or higher. Compare with `tin[v]`.

> [!watch] Reading `low` as "the highest vertex I can reach"
> In the sample graph 6 can walk to 4, on to 3, and by the edge `3-1` up to 1. Still `low[6] = 4`. The value allows a way **down the tree and then one back edge**, never a climb over tree edges. That limit is what makes it useful: it tells which part hangs on which vertex.

### Check yourself

**1. Predict.** In a cycle `1-2-3-4-1`, what is `low` of every vertex?

<details class="answer">
<summary>One back edge to the root</summary>

All `1`. The back edge `4-1` gives vertex 4 the value 1, and each parent takes over the value of its child.

</details>

**2. True or false.** `low[v] <= tin[v]` always.

<details class="answer">
<summary>Starts equal</summary>

True. It starts at `tin[v]` and afterwards only minimums are taken, so it can fall but never rise.

</details>

**3. Find the bug.** After the child returns: `low[v] = min(low[v], tin[to])`.

<details class="answer">
<summary>Which array?</summary>

A child must contribute `low[to]`, the best of its whole team. `tin[to]` is always larger than `tin[v]`, so this line never changes anything.

</details>

**4. What changes if...** the graph is a tree?

<details class="answer">
<summary>No back edges</summary>

`low[v] = tin[v]` for all, because there is no back edge. Then every edge passes the bridge test, as it should.

</details>

**5. Compute by hand.** `low` of vertex 4 in the sample after adding the edge `5-1`.

<details class="answer">
<summary>Through child 5</summary>

`1`. Vertex 5 now sees vertex 1 directly, and 4 takes over the value of its child 5.

</details>

**6. Explain it back.** Why may only one back edge be used?

<details class="answer">
<summary>Definition</summary>

It measures escape without climbing the rope, and a second back edge would start from a vertex above, which is already outside the team.

</details>

### Worked example: two squares sharing a corner

Vertices 1 to 7 with edges `1-2, 2-3, 3-4, 4-1` and `3-5, 5-6, 6-7, 7-3`. The walk from 1 goes `1, 2, 3, 4`. At 4 the edge to 1 is a back edge, so `low[4] = 1`. Back at 3, the walk enters 5, 6 and 7. At 7 the edge to 3 is a back edge. The entry number of 3 is 3, so `low[7] = 3`, and it passes up unchanged to 6 and 5.

| vertex | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| `tin` | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| `low` | 1 | 1 | 1 | 1 | 3 | 3 | 3 |

Read the table with the relations. The child 5 of vertex 3 has `low = tin[3]`: the lower square can get back to 3 and no higher. So 3 is a cut vertex. No child has a `low` larger than its parent's entry number, so there is no bridge. Both conclusions match the drawing.

### How to debug a low-link program

Print one line per vertex with `tin`, `low` and the parent. Then check three things by eye on a graph of five or six vertices. First, `low[v]` is never larger than `tin[v]`. Second, a vertex with no back edge and no child has `low` equal to `tin`. Third, along any tree path downward, `low` of a child is at least the smallest entry number on the path above it. A failure of any of these points straight at the line that is wrong.

The most common single error is a swapped array in one of the two update lines. Writing the two lines side by side, with a comment saying "back edge: entry number" and "child: low value", prevents it.

### Change one thing

Ask for the second-highest rung too. Predict the storage. Keep the two smallest reaches, merging pairs from children. This tells whether a tree edge is covered by exactly one back edge.

### Variants and extensions

- **Counting back edges over an edge.** Add 1 at the lower end and −1 at the upper end of each back edge. The sum in a subtree tells how many pass over its parent edge.
- **Strongly connected components** use a similar value with a stack.
- **Large inputs.** Write the walk with an own stack ([[TR-02.05]]).
- **Graphs that change.** If edges come and go, use offline methods ([[DS-14.03]]). The low values themselves cannot be repaired cheaply.

### What to practise next

- Compute `tin` and `low` by hand for two squares sharing a vertex.
- Write the walk from memory.
- Continue with bridges.

### Quick recap

- `low` is the minimum of own number, back-edge targets and children's `low`.
- Back edges use `tin`; children use `low`.
- One walk, linear time.
- Compare a child's `low` with the parent's `tin`.
