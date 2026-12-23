---
id: TR-01.01
title: "Properties (n − 1 edges, unique paths)"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["tree definition", "connected and acyclic", "n minus one edges", "unique path between two nodes", "tree has n-1 edges", "is this graph a tree", "leaf of a tree", "degree one node", "removing an edge splits a tree", "adding an edge creates a cycle", "forest", "bridge", "handshake lemma on a tree", "degree sequence of a tree", "every tree has a leaf", "check a tree by counting edges"]
---

> [!story] The village that must stay connected
> A council wants to link seven hamlets by footpaths. Every hamlet must be able to reach every other one. Paths are expensive, so the council asks a simple question: what is the fewest number of paths that does the job? With six paths it can work, for example a spine with a few branches. With five paths some hamlet is cut off, whatever the layout. With seven paths one of them is always wasted, because two hamlets are already joined by another route. Six is the magic number: one fewer than the number of hamlets. A layout with exactly that many paths, and everyone connected, is called a **tree**.

A tree is the cleanest graph there is. It is connected, it has no cycle, and these two facts together decide everything else: the number of edges, the number of paths between two nodes, what happens when you remove an edge or add one. This section collects those facts, proves that they all say the same thing, and turns them into two small checks that contest problems use all the time: "is this graph a tree?" and "can these numbers be the degrees of a tree?".

### The picture: a village with no road to spare

> [!picture] No road to spare
> Think of the nodes as hamlets and the edges as roads. A tree is a village in which every hamlet can reach every other, with no road to spare.
>
> | In the village | In the graph |
> |---|---|
> | a hamlet | a node |
> | a road between two hamlets | an edge |
> | everyone can reach everyone | the graph is connected |
> | a road you could close without cutting anyone off | an edge on a cycle |
> | a hamlet at the end of one road | a leaf: a node of degree 1 |
> | closing a road splits the village in two | removing any edge of a tree gives two components |
> | opening one more road makes a loop | adding any edge to a tree creates exactly one cycle |

![Seven hamlets joined by six solid roads. A dashed seventh road from hamlet six to hamlet one closes a loop through one, three and six.](img/village.svg)

The trace adds the roads of a village one at a time and counts the separate groups. Seven hamlets start as seven groups. A road that joins two different groups lowers the count by one. A road between two hamlets that are already joined closes a cycle and changes nothing.

{{trace: TR-01/props.trace.md}}

The count falls from 7 to 1, one step at a time, and it can only fall when a road joins two groups. So six roads are needed, and any road beyond those six is wasted. The roads `3-1` and `7-1` in the trace are the wasted ones: in each case the two hamlets were already connected.

### The idea in plain words

**Definition.** A **tree** is a graph that is connected and has no cycle. A graph whose components are all trees is a **forest**.

**Four ways to say the same thing.** For a graph with `n` nodes (in this article graphs may contain loops and repeated edges, and the facts below still hold) the following statements are equivalent:

1. The graph is connected and has no cycle.
2. The graph is connected and has exactly `n - 1` edges.
3. The graph has no cycle and has exactly `n - 1` edges.
4. There is exactly one simple path between every two nodes. A path is **simple** when it never visits a node twice.

So to test "is it a tree?" you do not have to look for cycles. It is enough to count the edges and check that the graph is connected, which is something you already know how to do ([[GR-02.02]]).

**What a missing edge and an extra edge do.** Remove any edge of a tree and the graph falls into two components. Add any edge and you create exactly one cycle. Both facts follow from the unique path: the edge you remove was the only route between its ends, and the edge you add runs parallel to the existing path between its ends.

**Leaves.** A **leaf** is a node of degree 1. Every tree with at least two nodes has at least two leaves. Leaves are useful because you can peel them: remove a leaf and what remains is still a tree. This is the key to most proofs about trees, and it is also a way to solve problems by repeatedly stripping leaves.

**Degrees add up to twice the edges.** Every edge has two ends, so the sum of all degrees is `2m`. In a tree `m = n - 1`, so the sum of the degrees is `2(n - 1)`.

**A forest with** `c` **components** has `n - c` edges. Each component is a tree with one fewer edge than nodes, and the "one fewer" is paid once per component.

### A tiny example by hand

The village of the picture has nodes 1 to 7 and the roads `1-2`, `1-3`, `2-4`, `2-5`, `3-6`, `6-7`.

- **Count:** seven nodes and six roads, so `m = n - 1`.
- **Connected:** from 1 we reach 2 and 3, then 4 and 5 from 2, then 6 from 3, then 7 from 6. All seven.
- **Unique path:** the path from 4 to 7 must leave 4 through its only road to 2, go on to 1, then to 3, 6 and 7. There is no other way.
- **Leaves:** nodes 4, 5 and 7 have degree 1. The degrees are 2, 3, 2, 1, 1, 2, 1 and they add up to 12, which is `2 · 6`.
- **Cut:** remove the road `3-6`. The village splits into `{1, 2, 3, 4, 5}` and `{6, 7}`.
- **Add:** put in the road `6-1`. The loop `1-3-6-1` appears, and only that loop.

### The precise version

The check below follows statement 2: count the edges first, then test connectivity with a stack.

{{code: TR-01/snippets.cpp region=is-tree}}

Rules to remember:

1. **Count the edges before anything else.** If `m != n - 1` the answer is no, and you can skip the search.
2. **Then check connectivity from any node.** Node 1 is fine, because a tree contains every node.
3. **Do not look for cycles.** With `n - 1` edges, a connected graph cannot contain one, and the proof is below.
4. **A loop or a repeated edge is a cycle.** They fall under the same count: a loop uses an edge without joining two different groups, so the graph stays disconnected.
5. **A single node with no edges is a tree.** Here `n - 1 = 0`, and the search reaches the one node.
6. **For a forest, count components.** The number of edges that can be removed without disconnecting anything is `m - (n - c)`.

### Why it works

**In one breath.** Each edge can join two groups, and you start with `n` groups, so joining everyone takes at least `n - 1` edges. With exactly `n - 1` edges every edge must do a joining job, so none is left to close a cycle.

**The full argument.** We prove that statements 1, 2, 3 and 4 are equivalent. First two small facts.

*Fact A: a graph with an edge that lies on a cycle stays connected when that edge is removed.* Take the edge `a - b` on a cycle. Any walk that used it can use the rest of the cycle instead, so everything that was reachable still is.

*Fact B: a tree with at least two nodes has a leaf.* Look at the longest simple path in the tree. Its first node has no neighbour outside the path, or the path would be longer. It cannot have a neighbour inside the path other than the next node either, or that would be a cycle. So it has degree 1.

*1 implies 2.* We use induction on `n`. A tree with one node has no edges, and `0 = 1 - 1`. For `n >= 2`, take a leaf (Fact B) and remove it with its edge. What remains is still connected (nothing used the leaf as a stepping stone, because it had only one edge) and still has no cycle. By the induction hypothesis it has `n - 2` edges, so the original had `n - 1`.

*2 implies 1.* Suppose the graph is connected with `n - 1` edges and has a cycle. By Fact A we can remove an edge of the cycle and stay connected. Repeat until no cycle is left. We end with a connected graph with no cycle, which is a tree, and by the previous paragraph it has `n - 1` edges. But we removed at least one edge from the `n - 1` we started with. That is a contradiction, so there was no cycle.

*3 implies 2.* Suppose the graph has no cycle and `n - 1` edges, and that it has `c` components. Each component is connected without a cycle, so it is a tree and has one fewer edge than nodes. The total is `n - c`, and it equals `n - 1`, so `c = 1`: the graph is connected.

*1 implies 4.* Suppose two different simple paths join `u` and `v`. Follow the first path from `u` until it first leaves the second one; follow the second from the same node until the two meet again. The two pieces form a cycle, which contradicts 1.

*4 implies 1.* If every two nodes are joined, the graph is connected. If there were a cycle, any two neighbouring nodes on it would be joined by the edge itself and by the rest of the cycle, two different simple paths, which contradicts 4.

*Why the checker works.* If the search reaches all `n` nodes and `m = n - 1`, the graph is connected with `n - 1` edges, which is statement 2, so it is a tree by 2 implies 1.

**Check on the tiny example.** `m = 6 = 7 - 1`, the search reaches all seven nodes, and the answer is yes. Replace the road `6-7` by a second copy of `1-3` and you still have six roads, but now node 7 is never reached: the graph has a cycle (the two copies) and a separate part, and the search reaches only six of the seven nodes.

### What it costs

The edge count is `O(1)` and the search is `O(n + m)`; since a tree has `m = n - 1`, that is `O(n)`. Memory is the adjacency lists and one flag per node.

One honest warning: `n - 1` edges alone do not make a tree. A random graph with `n - 1` edges is usually not a tree, because the edges often leave some nodes out and double up elsewhere. The run counts how often it works out.

{{code: TR-01/trees.run.md}}

For 12 nodes, fewer than one random graph in seventeen with 11 edges is a tree, so a program that only counts edges would be right very rarely on random inputs. Both conditions matter.

### Example problem E1: is it a tree?

> **Problem.** A graph has `n` nodes and `m` edges `a b`. Loops and repeated edges may appear. Print `YES` if the graph is a tree and `NO` otherwise.
>
> Limits: `1 <= n <= 10^5`, `0 <= m <= 2 · 10^5`.
>
> Sample input: `7 6` and the edges `1 2`, `1 3`, `2 4`, `2 5`, `3 6`, `6 7`. Sample output: `YES`.

Here is a second input with the same `n` and `m`: the edges `1 2`, `2 3`, `3 1`, `4 5`, `5 6`, with `n = 6` and `m = 5`. The edge count is right, but node 4, 5 and 6 are not reachable from node 1, so the answer is `NO`.

**Plan.**
1. **If** `m != n - 1` print `NO`.
2. **Search from node 1** and count the nodes reached.
3. **Print** `YES` if all `n` nodes were reached.

{{code: TR-01/props.teach.cpp region=solve}}

The program was compared with a slow program that works from the definition in a different way: it declares the graph a tree when it is connected and every single edge is a bridge, meaning that taking it out disconnects the graph. A loop or a repeated edge is never a bridge, so those inputs give `NO`. The random inputs have 1 to 8 nodes. Half of them are real trees, and one in four of those has one edge replaced by a random pair; the rest have random edges, up to `n + 1` of them, with loops and repeats allowed. The hand-made inputs include one node with no edge, one node with a loop, two nodes joined by one edge, by two copies of it, and by a loop at one end, a triangle, four nodes with a repeated edge, a star, a chain of 14 nodes, a triangle with a separate pair, a triangle with a separate path, five nodes with only three edges, and three nodes with no edge at all.

**Cost.** `O(n + m)`.

**Contest version.** A queue instead of the stack, and the answer in one boolean.

{{code: TR-01/props.contest.cpp region=snippet}}

### Example problem E2: can these be the degrees of a tree?

> **Problem.** You are given `n` and `n` numbers `d₁ … d_n`. Is there a tree on the nodes `1 … n` in which node `i` has degree `d_i`? If not, print `NO`. If yes, print `YES` and the number of leaves, which are the nodes of degree 1.
>
> Limits: `1 <= n <= 10^5`, `0 <= d_i <= 10^9`.
>
> Sample input: `5` and `2 2 1 1 2`. Sample output: `YES 2`.

The numbers add up to 8, which is `2 · 4`, and all are at least 1. One tree that works is the chain `3 - 1 - 2 - 5 - 4`. It has two leaves, nodes 3 and 4. The input `4` and `2 2 2 0` gives `NO`, because a node of degree 0 cannot belong to a tree with four nodes.

**Plan.**
1. **Special case** `n = 1`: the only node has no edges, so `d₁` must be 0.
2. **For** `n >= 2`: every degree must be at least 1, and the sum must be `2(n - 1)`.
3. **Count the leaves** among the degrees equal to 1.

{{code: TR-01/degseq.teach.cpp region=solve}}

Why are these two conditions enough? The sum of the degrees must be `2(n - 1)` for any tree, and every degree is at least 1 because a tree with two or more nodes is connected. For the other direction use induction on `n`. For `n = 2` the degrees are `1, 1`. For `n >= 3`, the average degree is below 2, so some node `ℓ` has degree 1; the sum is also at least `n + 1` (because it is `2n - 2` and `n >= 3`), so some node `v` has degree at least 2. Take `ℓ` and `v` out of the list, put `d_v - 1` back for `v`, and the `n - 1` numbers still sum to `2(n - 2)` and are all at least 1. Build the tree for them by the induction hypothesis, then hang `ℓ` from `v`. The degree of `v` is restored.

The program was compared with a slow one that uses a different fact: every labelled tree on `n` nodes has exactly one Prüfer sequence, a list of `n - 2` labels in which node `i` appears `d_i - 1` times. The slow program tries all `n^(n-2)` sequences and sees whether any gives the required degrees. The random inputs have 1 to 7 nodes. A third of them are the degrees of a real tree, a third have one degree pushed up and another pulled down, and a third have random degrees from 0 to 3. The hand-made inputs include one node with degree 0 and with degree 1, two nodes with degrees `1 1`, `2 0` and `0 2`, a path of three, three nodes of degree 1, a star on four, four nodes with a zero, a chain of five, a star on seven, a path of seven nodes and a list with six ones.

**Cost.** `O(n)`. Use 64-bit sums, because `n` numbers up to `10^9` can add up beyond what 32 bits hold.

**Contest version.** Read the numbers once, keep the sum, the count of ones and a flag for non-positive values.

{{code: TR-01/degseq.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A village is more forgiving than a graph
> The village picture hides a few cases. Each one is a place where a program can go wrong.
>
> | The village says | The program must also handle |
> |---|---|
> | a road joins two different hamlets | a loop `a a` and a repeated edge `a b`, `a b` can appear in the input. Both are cycles. |
> | everyone can walk to everyone | a graph with `n - 1` edges may still be disconnected, and then it has a cycle somewhere else |
> | the council can see the whole map | the program sees only the list of edges, and must search to learn whether it is connected |
> | a single hamlet needs no road | `n = 1` with `m = 0` is a tree, and `n = 1` with a loop is not |
> | leaves are the ends of roads | with `n = 1` the lone node has degree 0, not 1, so it is not a leaf in the degree sense |

### Mistakes and misconceptions

> [!watch] Believing that n - 1 edges are enough
> Six edges on seven nodes can still leave two nodes cut off, with a cycle somewhere else. You need the graph to be connected as well. The run table shows how rare an accidental tree is.

> [!watch] Searching for cycles when counting is enough
> A cycle search with parent tracking is easy to get wrong, especially with repeated edges. When the graph is connected and `m = n - 1`, no cycle can exist. The edge count does the work.

> [!watch] Forgetting loops and repeated edges
> If the statement says "multiple edges may appear", the edge count includes them. A pair of repeated edges uses up one of the `n - 1` slots and adds nothing new, so the graph cannot be connected. The check handles it for free, as long as you count every input edge.

> [!watch] Dropping the n = 1 case
> A single node with no edge is a tree. The formula for the sum of degrees is `2(n - 1) = 0`, and the degree is 0, not 1. A program that insists on every degree being at least 1 gives the wrong answer for this input.

> [!watch] Counting leaves by degree in a rooted tree
> In a rooted tree the root can have degree 1 and still not be a leaf, because it has a child. The count in this article is by degree, with no root. The next article returns to leaves of a rooted tree ([[TR-01.02]]).

> [!watch] Using 32 bits for the sum of degrees
> With `n = 10^5` and degrees up to `10^9`, the sum is around `10^14`. Use `long long`, or the check wraps around and says yes by accident.

> [!watch] Adding one edge to a tree and still calling it a tree
> On a tree with 5 nodes there are 4 edges. A fifth edge closes exactly one cycle, and removing any edge of this cycle gives a tree again. If a statement says "`n` nodes and `n` edges, connected", tree methods do not work directly: find the cycle first.

### Check yourself

**1. Counting.** A connected graph has 30 nodes and 29 edges. Does it have a cycle?

<details class="answer">
<summary>Show answer</summary>

No. A connected graph with `n - 1` edges is a tree, and trees have no cycle. If it had a cycle, an edge of that cycle could be removed without disconnecting the graph, and a connected graph would then exist with 28 edges on 30 nodes, which is impossible because joining 30 nodes takes at least 29 edges.

</details>

**2. Forest.** A graph has 12 nodes, 9 edges and no cycle. How many components does it have?

<details class="answer">
<summary>Show answer</summary>

Three. A forest with `c` components has `n - c` edges, so `9 = 12 - c` gives `c = 3`.

</details>

**3. Unique path.** In a tree, how many edges does the path from `u` to `v` have if they are 4 steps apart, and how many nodes does it visit?

<details class="answer">
<summary>Show answer</summary>

It has 4 edges and visits 5 nodes, `u` and `v` included. There is only one such path, so "the distance" and "the length of the path" are the same thing.

</details>

**4. Degrees.** Can the degrees `3, 3, 1, 1, 1, 1` belong to a tree?

<details class="answer">
<summary>Show answer</summary>

Yes. There are six numbers, all at least 1, and they sum to 10, which is `2 · 5`. One such tree has two centres of degree 3 joined by an edge, each with two leaves.

</details>

**5. Adding an edge.** You add the edge `u - v` to a tree. How many cycles does the new graph have, and which edges are on it?

<details class="answer">
<summary>Show answer</summary>

Exactly one cycle. It consists of the new edge and the unique tree path from `u` to `v`. Any other cycle would give two different paths between two nodes of the original tree.

</details>

**6. Spot the bug.** A program prints `YES` when `m == n - 1` and the search from node 1 reaches `m` nodes. Why is this wrong?

<details class="answer">
<summary>Show answer</summary>

It compares the reached count with `m` instead of `n`. In a tree these differ by one, and on a graph where the search reaches exactly `n - 1` nodes, a node is missing, but the program says yes. Compare the count of reached nodes with `n`.

</details>

### Variants and extensions

- **Spanning trees.** Every connected graph contains a tree on all its nodes, built by keeping the edges that join two different groups, exactly like the trace. This is the idea behind minimum spanning trees ([[GR-05]]).
- **Removing a leaf repeatedly** solves problems about the "core" of a tree. It is also a way to find the centre of a tree: peel all leaves at once, round after round, until one or two nodes remain.
- **Counting trees.** There are `n^(n-2)` labelled trees on `n` nodes (Cayley's formula), which is what the run table uses.
- **Bridges.** In a general graph an edge whose removal disconnects the graph is called a bridge. Every edge of a tree is a bridge ([[GR-08]]).
- **Union-find** answers "does this new edge close a cycle?" while edges arrive one by one, the same question the trace answers by hand ([[DS-06]]).

### What to practise next

- Go on to [[TR-01.02]] to pick a root and give the tree a direction.
- Write the "peel the leaves" version of the tree check and compare it with the edge-count version on random inputs.
- Find out how the graph `2 2 / 1 2 / 1 2` (two nodes, two edges between them) is handled by your code.

### Quick recap

- A tree is connected and has no cycle; a forest is a graph whose components are trees.
- For `n` nodes: connected and acyclic, connected with `n - 1` edges, acyclic with `n - 1` edges, and a unique path between every two nodes are all the same condition.
- Removing an edge of a tree gives two components; adding an edge gives exactly one cycle.
- A tree with at least two nodes has at least two leaves, and removing a leaf leaves a tree.
- The degrees of a tree on `n >= 2` nodes are all at least 1 and add up to `2(n - 1)`, and these two conditions are also enough.
- Check "is it a tree?" by counting edges, then searching from one node; use 64-bit sums for degrees.
