---
id: DS-18.02
title: "Link-cut trees (access, link, cut, path aggregates)"
level: L7
hard: true
prereqs: [DS-18.01, TR-07.01]
cues: ["link-cut tree", "dynamic tree", "link and cut edges with path queries", "preferred path", "access", "make root", "forest that changes"]
---

> [!story] The pipe network under repair
> A town has pipes that form no loops. Crews remove a pipe here and lay one there. Between jobs, an engineer asks: "what is the widest reading on the route from pump 4 to tank 90?"
>
> Heavy-light decomposition answers path questions fast, but it is built once for a fixed tree. Here the tree itself changes, 200,000 times.

Heavy-light decomposition ([[TR-07.01]]) cuts a tree into chains and puts a segment tree on them. The chains are chosen from subtree sizes, which change with every new pipe. A **link-cut tree** keeps chains too, but lets them move. Each chain is a splay tree, so it can be split and glued cheaply.

This topic has no book source in the Learn shelf. Check the claims against the proof sketch here and the brute-force tests.

### The picture: highlighter paths

> [!picture] The route you walked last
> On a map of a family tree you keep drawing with a highlighter. Each time you look someone up, you trace the line from the founder down to them. At each junction only the newest branch stays highlighted.
>
> | On the map | In the structure |
> |---|---|
> | a highlighted stretch | a **preferred path** |
> | the stretch as a list from top to bottom | one splay tree, ordered by depth |
> | the little note "I hang under Ann" | a **path-parent** pointer |
> | tracing a new route | the `access` operation |
> | the founder of the family | the root of the represented tree |

**Where the picture breaks.** Ink can fork on paper. Here each vertex prefers at most one child, so a path never forks.

### A second picture: trains in a yard

> [!picture] Coupled wagons
> Each path is a train. Uncoupling and recoupling is cheap, wherever the wagons stand in the yard.
>
> | In the yard | In the structure |
> |---|---|
> | a train | a splay tree |
> | front to back | shallow to deep |
> | uncoupling behind wagon y | dropping y's right child |
> | a sign on the engine: "branches from y" | the path-parent of the splay root |
> | coupling another train behind y | setting y's right child |

**Where the picture breaks.** A train has one order for good. A link-cut tree can read a whole path backwards, which `make_root` needs.

### The idea in plain words

There are two trees to keep apart in your head. The **represented tree** is the real one, with pipes. The **splay trees** are only bookkeeping. Each holds one vertical path, keyed by depth: left means nearer the root, right means deeper. The top node of a splay tree remembers which vertex its path hangs from. That vertex does not remember it back.

`access(x)` rebuilds the paths so that one splay tree holds exactly the route from the root to x. Everything else is a short trick on top of `access`.

![A six-vertex tree with the path 1, 2, 4, 6 highlighted, and that path drawn as one splay tree.](img/02.svg)

### A tiny example by hand

The tree has edges 2-1, 3-1, 4-2, 5-2 and 6-4, rooted at 1. Brackets are splay trees, read from the top vertex downwards.

> [!pause] Predict
> After `access(6)`, the list is [1 2 4 6]. You now call `access(5)`. Which vertices leave that list?
>
> <details class="answer">
> <summary>Where do the two routes part?</summary>
>
> The routes part at vertex 2. So 4 and 6 leave together, as their own path under 2, and 5 joins 1 and 2.
>
> </details>

{{trace: DS-18/02.trace.md}}

Look at `make_root(6)`. The same list [1 2 4 6] appears as [6 4 2 1]. No pipe moved. Only the direction of "down" changed.

#### One access, step by step

Take the row for `access(5)` and follow the loop. Before it, the lists are [3], [5] and [1 2 4 6].

| Visit | What happens | Lists afterwards |
|---|---|---|
| y = 5 | splay 5; it is alone; `below` is empty | [5] under 2 |
| y = 2 | splay 2; its right side, 4 and 6, is cut loose; 5 takes that place | [1 2 5], [4 6] under 2 |
| end | 2 is now the top and has no note, so the climb stops | splay 5 |

The piece [4 6] did not move in memory. Its top keeps its pointer to 2. Only 2 stopped listing it as a child, and that turns a splay edge into a note.

> [!pause] Which pointers change when a child becomes a note?
>
> <details class="answer">
> <summary>One pointer, not two</summary>
>
> Only the parent's child pointer. The child keeps pointing up.
>
> </details>

### The precise version

A node is the **top** of its splay tree if its parent pointer is empty or the parent does not list it as a child. That one test separates a real splay edge from a path-parent note.

```pseudo
access(x):
    below = nothing
    for y = x, parent(x), ...:
        splay(y)
        right child of y = below      # old deeper part becomes its own path
        pull(y)
        below = y
    splay(x)

make_root(x):  access(x); reverse x's splay tree
find_root(x):  access(x); walk left to the end; splay that node
link(u, v):    make_root(u); if find_root(v) is not u: parent(u) = v
cut(u, v):     make_root(u); access(v); detach u if it is v's direct neighbour
path(u, v):    make_root(u); access(v)        # v's splay tree is the path
```

Reversing is lazy, as in [[DS-09.01]]: swap the two children and leave a flag for the ones below. Before looking at a node's children, push its flag down. A splay must push flags from the top of the splay tree down to x **before** it rotates.

{{code: DS-18/lct.hpp region=node}}

{{code: DS-18/lct.hpp region=splay}}

The rotation differs from [[DS-18.01]] in one place. If p was the top, x takes over p's path-parent note and gains no new parent link downwards.

{{code: DS-18/lct.hpp region=access}}

{{code: DS-18/lct.hpp region=root}}

{{code: DS-18/lct.hpp region=linkcut}}

{{code: DS-18/lct.hpp region=query}}

The adjacency test in `cut` deserves a slow read. After `make_root(u)` and `access(v)`, the splay tree holds the path u to v, with v on top. The two are neighbours exactly when u is v's left child and u has no right child. A right child of u would be a vertex between them.

### Values on edges

The structure stores values on vertices. For a value on an edge u-v, make a new node for the edge. Link it to u and to v. The vertex nodes keep the value `INT_MIN`, so a maximum always picks an edge. The last two lessons use this.

#### A small edge-value example

Vertices 1, 2 and 3 are joined by an edge of weight 4 from 1 to 2 and one of weight 9 from 2 to 3. Make node 4 for the first edge and node 5 for the second. The structure holds the line 1, 4, 2, 5, 3. The path maximum from 1 to 3 is 9, held by node 5. You know which edge to cut, because node 5 stands for exactly one edge. Cutting it means two cuts: 5 from 2, and 5 from 3.

### Why it works

> [!why] One sentence
> Every operation first arranges that the path you care about is exactly one splay tree.

**Invariant.** Each splay tree holds a vertical path in depth order. Every vertex is in exactly one. The top node of each splay tree points to the represented parent of the path's highest vertex.

`access` keeps it. At vertex y, the old right child is the part of y's path below y. Dropping it leaves a valid path whose top still points to y. Attaching `below` joins the path through y's child towards x. After the loop the path starts at the real root and ends at x.

`make_root` reverses that path, so depth order flips and x becomes highest. Every side path still points to the same vertex, and on paths away from the route "up" has not changed. So the invariant holds for the newly rooted tree.

### What it costs

Each operation is O(log n) amortised. The argument has two parts.

**The splays add up.** Define the size of a node as everything under it in its splay tree **plus** every path hanging there. Turning a note into a child changes no size. By the access lemma, splaying y costs at most 3 times the rank gained to the top of its tree, plus 1. The next node up has a size at least as large as that top. So the rank terms chain together into about 3·log n.

**The number of splays is small on average.** That leaves the +1 per path crossed. Call a child **heavy** if it holds more than half of its parent's subtree. A route has at most log n light edges. So each access creates at most log n preferred light edges. A heavy edge can only become preferred again after something else took its place, and that was a light edge. `make_root`, `link` and `cut` add at most O(log n) new heavy unpreferred edges each. So on average there are O(log n) crossings.

A release build built a random tree on 100,000 vertices and ran 200,000 path queries, with a cut and relink after every fourth. It took about 1.8 seconds here. The constant is large. If the tree never changes, use heavy-light decomposition.

### Worked example: toggling one road

Vertices 1 to 4 with tolls 5, 9, 2, 7 are joined in a line. The largest toll from 1 to 4 is 9. Remove the edge 3-2 and the answer becomes "no route". Join 3 to 4 again: nothing happens, since they are already connected.

### Example problem E1: the changing forest

> n stations, each with a toll. Tracks are laid and removed and never form a loop. Report the largest toll on the route between two stations.

**First attempt.** Walk the route with a search: O(n) per question, so 10^10 steps at 10^5 of each.

**The observation.** The forest changes but stays a forest. Path questions on a changing forest are what a link-cut tree is for. `path(u, v)` returns the top of a splay tree holding exactly the route, and `best` on that node names the largest value.

The second practice task is this problem.

### Mistakes and misconceptions

> [!watch] Splaying without pushing flags first
> After `make_root(6)`, the list [1 2 4 6] is reversed only by a flag at the top. If you rotate below it before the flag is passed on, left and right are exchanged at the wrong nodes. A route that exists is then reported as "apart". Push the flags from the top down to `x`, and rotate only after that.

> [!watch] Passing the flags on from the bottom
> A flag at the top says "everything below is reversed". If you treat the lower node first, you read its children in the old order, and then the flag from above arrives too late. A connected pair is reported as "apart". Collect the way up to the root of the splay tree, and push from the top down.

> [!watch] Testing only for a parent in `is_top`
> A path-parent note looks like a splay parent, and rotations merge two different paths. Two links are enough to lose a route.

> [!watch] Setting a value without `access`
> The ancestors in the splay tree keep old sums. On a six-vertex run the path sum came out -15 instead of -29.

> [!watch] Cutting without the neighbour test
> In the example tree, 3 and 4 are joined only by the route 3, 1, 2, 4. `cut(3, 4)` must do nothing. A loose test cuts whatever hangs on the left of 4, here the edge 4-2, and reports success. Check that the list holds only the two vertices next to each other.

> [!watch] Querying without `make_root`
> `access(u)` then `access(v)` gives the route from the old root, not from u to v. A sum of -5 came out as -2.

> [!watch] Linking u without rooting it first
> Setting `parent(u) = v` after `access(u)` overwrites nothing visible but leaves u with vertices above it. The tree is now broken: a sum of -44 came out as -24.

### Check yourself

**1. Trace.** After `access(x)`, how many children does x keep in the preferred sense?

<details class="answer">
<summary>Where does the path end?</summary>

None. The path ends at x, so x has no right child in its splay tree.

</details>

**2. True or false.** The splay trees are balanced copies of the represented tree.

<details class="answer">
<summary>Two different trees</summary>

False. Each splay tree is a search tree over one path, ordered by depth.

</details>

**3. Predict.** What does `find_root` return right after `make_root(v)`?

<details class="answer">
<summary>Definition</summary>

`v` itself, since it is the root of its tree now.

</details>

**4. Find the bug.** `find_root` walks left and returns without splaying.

<details class="answer">
<summary>Who pays for the walk?</summary>

The answers are right, but the long walk is never paid for. The bound is lost.

</details>

**5. What changes if** you want the number of vertices on the path?

<details class="answer">
<summary>One more field</summary>

Store in each node the size of its splay subtree, and update it in `pull`. After `path`, the splay tree is the path, so the top holds the number.

</details>

**6. Which tool?** The tree is fixed, with path maximums and value updates.

<details class="answer">
<summary>Simpler is faster</summary>

Heavy-light decomposition. The edges never change, so the simpler tool is enough.

</details>

**7. Explain it back.** Why does a vertex not store its path-parent children?

<details class="answer">
<summary>There can be many</summary>

A vertex may have thousands of side paths. Each path stores one upward note, so switching paths costs a constant.

</details>

**Change one thing.** You need the sum of a whole **subtree**, not a path. Predict. Then each node must also total the values hanging by notes, updated in `access` and `link`. The next lesson offers a simpler route.
