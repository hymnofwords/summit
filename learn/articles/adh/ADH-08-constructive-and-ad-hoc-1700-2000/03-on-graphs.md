---
id: ADH-08.03
title: "On graphs"
level: L5
hard: false
prereqs: [ADH-08.02]
cues: ["print any cycle of length at least k+1", "every vertex has at least k neighbours", "many edges guarantee a structure", "remove weak vertices"]
---

> [!story] A night-watch round
> A campus has `n` buildings joined by footpaths. Every building has at least `k = 3` paths. Find a round that visits at least 4 different buildings and returns to its start, never repeating a building.
>
> Finding the **longest** round is a famously hard problem. You are not asked for the longest. You are asked for one that is long enough, and the degrees hand it to you.

The statement guarantees something about every vertex. A construction on graphs often turns such a local guarantee into a global object.

### The picture

> [!picture] Walking with a ball of string
> You walk a maze and unroll string behind you. You never step into a room that already has string in it. At some point every door leads into a visited room. You then look back along your string and take the door that reaches farthest back.
>
> | In the maze | In the graph |
> |---|---|
> | a room | a vertex |
> | a door | an edge |
> | the string | the current path |
> | stuck | all neighbours of the end are on the path |
> | the door reaching farthest back | the earliest neighbour on the path |
> | string from there to you, plus the door | the cycle |
>
> **Where the picture breaks:** a person would backtrack to explore more. We never backtrack. The first dead end already gives what we need.

### The idea in plain words

Walk forward to any unvisited neighbour until there is none. At that moment the last vertex has at least `k` neighbours, and all of them are behind you on the path. The one farthest back is at least `k` steps away. Close the loop with it.

This is the **extremal** habit from [[ADH-06.05]]: look at something that cannot be extended.

### A tiny example by hand

The graph has seven vertices, A to G. Some have only one path. We first remove any vertex with fewer than 3 surviving neighbours, then walk.

{{trace: ADH-08/03.trace.md}}

A, F and G fall at once. The other four keep three neighbours each, so nothing else falls. The walk from B visits C, D, E. E is stuck, and its earliest neighbour on the path is B.

![A path of five vertices. Two edges lead back from the last vertex, and the longer one closes a cycle of four.](img/03.svg)

*Both back edges make cycles. The one reaching farthest back makes the longer cycle.*

### The precise version

Graph rules: no edge from a vertex to itself, and no repeated edge.

**Theorem.** If every vertex has at least $k \ge 2$ neighbours, there is a cycle with at least $k + 1$ vertices.

```pseudo
path = [any vertex]
while the last vertex v has a neighbour not on the path:
    append that neighbour
i = smallest position on the path among the neighbours of v
return path[i .. end]
```

### Why it works

> [!why] Count the neighbours of the stuck vertex
> The walk ends, because the path grows and the graph is finite. At the end, every neighbour of `v` is on the path, otherwise we would have continued. There are at least `k` of them, all different from `v`. The earliest of them is at least `k` positions before `v`. So the slice from it to `v` holds at least `k + 1` vertices. It is a cycle, because the last step back is an edge.

### When only the total number of edges is given

> **Harder version.** The graph has `n` vertices and **more than** `(k − 1) n` edges. Individual vertices may have tiny degree. Find a cycle with at least `k + 1` vertices.

**Peel first.** Delete any vertex with fewer than `k` neighbours. Deleting it may lower others below `k`, so repeat. Each deletion removes at most `k − 1` edges. If every vertex were deleted, the graph would have had at most `(k − 1) n` edges. It has more. So something survives, and every survivor has at least `k` surviving neighbours. Now walk.

This is a monovariant again: vertices only disappear. It is also a proof by induction in disguise, with the step "a weak vertex can be removed without losing the surplus of edges".

### The proof, walked through the example

The path is B, C, D, E. The stuck vertex E has neighbours D, B and C, three of them, as the peel promised. All three are on the path, or E would have walked on.

Their positions, counting from 0, are D at 2, B at 0 and C at 1. The smallest is 0. The slice from position 0 to the end has 4 vertices, and `k + 1 = 4`. The closing edge E to B exists, because B was listed as a neighbour of E.

Now imagine the walk had visited in another order, say D first. It would get stuck somewhere else and return a possibly different cycle. The theorem does not care. Any walk ends at a vertex whose surviving neighbours are all behind it. That freedom is why a checker, not a fixed expected output, must judge the program: check that the vertices differ, that there are enough of them, and that each neighbouring pair, including last to first, is an edge.

**Where does k ≥ 2 matter?** With `k = 1` the earliest neighbour may be the previous vertex. The "cycle" is then one edge walked twice, which is not a cycle. The argument needs at least two different neighbours behind the end.

### What it costs

Peeling with a queue touches each edge a constant number of times: $O(n + m)$. The walk scans each adjacency list once, because the pointer `next[v]` never goes back: $O(n + m)$. The path can be $10^5$ vertices long, so the walk is a loop, not recursion.

### The code

The peeling uses a queue of doomed vertices, so cascades are handled.

{{code: ADH-08/cycle.hpp region=core}}

{{code: ADH-08/cycle.hpp region=walk}}

### Example problem E1: the committee chain

> **Problem.** `n` people, and `m > 2n` pairs of friends. Seat at least 4 different people at a round table so that each sits next to two friends.

Read the clue: many friendships, nothing about any one person. That is the harder version with `k = 3`. Peel everyone with fewer than three remaining friends, walk, and close. The answer exists because `m > (k − 1) n = 2n`.

With `m` exactly small, say a tree, there is no cycle at all. The edge count is doing real work, and you should write it next to your loop as a comment.

### The same move elsewhere

- **A dead end tells you something.** The end of a longest path in a tree is a leaf.
- **Delete a harmless vertex** and solve the smaller graph. Then put it back. That is how [[ADH-06.05]] built answers on trees.
- **Keep a spanning tree** and work from its leaves upwards, when each vertex has one free choice: its edge to the parent.

### Example problem E2: colour with few colours

> **Problem.** In a network, every group of vertices contains one with at most `d` neighbours inside the group. Colour all vertices with at most `d + 1` colours so that neighbours differ.

**Peel again, and remember the order.** The whole graph has a vertex with at most `d` neighbours. Remove it. What is left is a group too, so it has such a vertex. Remove that. Continue until nothing remains, and write down the order.

**Now rebuild backwards.** Add the vertices back, last removed first. When vertex `v` returns, the neighbours already present are exactly those that were still there when `v` was removed. There are at most `d` of them. They use at most `d` colours, so one of the `d + 1` is free. Give it to `v`.

That is induction, read forwards as a program. The peel finds the order, and the reverse pass colours.

A forest always has a leaf or a lone vertex, so `d = 1` and two colours are enough. A grid map has `d = 2`, because the lowest-right cell of any group has at most two neighbours in it. The method then promises three colours, although two would do. A construction only promises what its argument proves.

To run it, keep vertices grouped by current degree and always take one with the smallest. The queue from the peeling code does the same job when the threshold is `d + 1`.

```pseudo
order = []
while the graph is not empty:
    v = a vertex with at most d remaining neighbours
    append v to order, remove v
for v in order, reversed:
    colour[v] = smallest colour not used by coloured neighbours
```

The cost is $O(n + m)$ with degree buckets. If no vertex with at most `d` neighbours exists at some point, the promise in the statement was broken, and that is a useful assertion to keep while testing.

Two edges per vertex give a ring. Three give a ring with a chord, and so on. If the limit in the statement is a small constant, suspect such a walk, and ask what the last vertex on it must see.

### Where the picture breaks

The string walk finds **a** long cycle, never the longest. In the peeled graph there may be a round through hundreds of buildings, and you return four. If the statement asks for the longest, this method does not apply, and no quick method is known.

### Mistakes and misconceptions

> [!watch] Closing with the latest neighbour
> In the trace graph, closing from E to C, its latest neighbour apart from D, gives only C, D, E. That is 3 vertices instead of 4.

> [!watch] Skipping the peel
> A triangle 1, 2, 3 has a tail from 3 to 4. The walk begins 1, 2, 3 and then takes the edge to 4. There it is stuck, and no edge leads back, so you report no cycle. Remove vertices with too few neighbours first. Then the last vertex of the walk always has an edge back to the path.

> [!watch] Peeling in one pass
> On a path of five vertices with `k = 2`, one pass removes only the two ends. The middle three stay, and you believe that they form a group. But two of them now have only one neighbour. Put each vertex into a queue when its degree falls below `k`, until nothing changes. Here all five go.

> [!watch] Removing degree exactly k
> With `<= k`, the complete graph on 4 vertices loses all four when `k = 3`. Only degrees **below** `k` go.

> [!watch] Counting parallel edges as neighbours
> Two vertices joined by three edges both have degree 3. You conclude that there is a cycle of length at least 4, but only two vertices exist. The proof counts different **neighbours**. Remove repeated edges before you count degrees.

> [!watch] Walking with recursion
> A path of 100,000 vertices means 100,000 nested calls, and the stack may end first. The walk never goes back, so no recursion is needed. A loop that appends the next vertex to a list does the same.

> [!watch] Scanning from the start each time
> A vertex has 100,000 edges, and the walk comes back to it 50,000 times. If each visit looks through the list from the beginning, that is billions of steps. The deleted edges are at the front, and you pass them again and again. Save the position in each list, and go on from there.

### Check yourself

**1. In one sentence,** why are all neighbours of the last vertex on the path?

<details class="answer">
<summary>What stopped the walk?</summary>

The walk stopped there. A neighbour that was not on the path yet would have been appended.

</details>

**2. Every vertex** has degree at least 2. What is guaranteed?

<details class="answer">
<summary>Put k = 2 into the theorem</summary>

A cycle with at least 3 vertices: the last vertex is joined to one that lies at least 2 steps back.

</details>

**3. True or false:** peeling leaves at least k + 1 vertices if anything survives.

<details class="answer">
<summary>Count one survivor's neighbours</summary>

True. A survivor has k different surviving neighbours, plus itself.

</details>

**4. Compute.** `n = 10`, `k = 4`. How many edges force the cycle?

<details class="answer">
<summary>More than (k − 1) n</summary>

At least 31. Peeling removes at most 3 edges with each vertex, together at most 30, so one more is left over.

</details>

**5. What if** the graph is not connected?

<details class="answer">
<summary>Where does the walk live?</summary>

Nothing changes. The walk stays inside one surviving part, whose vertices all keep their k neighbours.

</details>

**6. Find the bug:** the walk marks visited vertices but returns the whole path as the cycle.

<details class="answer">
<summary>Check the closing edge</summary>

The first vertex of the path need not be a neighbour of the last. Return the slice from the earliest neighbour.

</details>

### Change one thing

Make the edges one-way, with every vertex having at least `k` outgoing edges. Walk until stuck again. All out-neighbours of the last vertex are on the path, so the same slice works. Check the direction of the closing edge.

**Book shelf.** [[book:ENG:53|Engel, chapter 3]] proves many graph facts by taking a longest path. [[book:PAPS:289|Sannemo, section 15.7]] works a repair move on a graph.

> [!pause] Before moving on
> Local guarantees plus "walk until stuck" give a global object. Next we meet numbers whose bits can be decided one at a time.
