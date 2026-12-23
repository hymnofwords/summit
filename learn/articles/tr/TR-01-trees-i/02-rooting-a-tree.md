---
id: TR-01.02
title: "Rooting a tree"
level: L3
hard: false
prereqs: [TR-01.01]
cues: ["rooted tree", "choose a root", "root of a tree", "children of a node", "parent and child", "leaf of a rooted tree", "ancestor and descendant", "subtree", "depth and height", "sibling", "re-root a tree", "change the root", "children equal degree minus one", "number of leaves", "maximum number of children", "tree as a hanging mobile", "direction in a tree", "rooted versus unrooted"]
---

> [!story] The fishing net
> A fishing net lies on the deck: knots joined by strings, no loops, one piece. You pick it up by one knot and hold it high. Everything else hangs below. The knot in your hand is the root. The knots hanging directly from it are its children, and each of those has its own knots below. Now put the net down and pick it up by a different knot. The net is the same, the strings are the same, and every knot still touches the same neighbours. But the picture has turned: knots that hung at the bottom are now near the top, and knots that were your hand's children are now hanging from someone else.

An unrooted tree has no direction. Almost every tree algorithm wants one: "the parent of this node", "everything below this node", "the deepest node". Choosing a root gives it that direction at no cost. This section defines the vocabulary of rooted trees, shows that the only thing that changes when you move the root is the direction along one path, and builds the two small tools you will use constantly: counting children from degrees, and moving the root.

### The picture: the net held by one knot

> [!picture] Hold the net by a knot
> A rooted tree is the same tree with one node chosen as the knot in your hand.
>
> | With the net | In the tree |
> |---|---|
> | a knot | a node |
> | a string between two knots | an edge |
> | the knot in your hand | the **root** |
> | the string that goes up from a knot | the edge to its **parent** |
> | the strings that go down from a knot | the edges to its **children** |
> | a knot with nothing hanging below it | a **leaf** |
> | everything that hangs from a knot, itself included | its **subtree** |
> | knots higher up on the same chain | its **ancestors** |
> | knots lower down on the chain | its **descendants** |
> | the number of strings between a knot and your hand | its **depth** |
> | the depth of the lowest knot | the **height** of the tree |

![The same seven nodes and six edges held by node one on the left and by node five on the right. Left leaves are 4, 5, 6, 7 and the height is 2. Right leaves are 4, 6, 7 and the height is 4.](img/lift.svg)

The trace lists the children of every node for the two roots in the picture. The tree has the edges `1-2`, `1-3`, `2-4`, `2-5`, `3-6`, `3-7`.

{{trace: TR-01/root.trace.md}}

Look at node 2. It has neighbours 1, 4 and 5. With root 1, node 1 is above it, so its children are 4 and 5. With root 5, node 5 hangs below node 2, node 1 is a child of 2 too, and the children are 1 and 4. Only the node that points towards the root is left out. Every node has the same neighbours whichever root you choose; the root decides which one of them is "up".

### The idea in plain words

**Vocabulary.** Fix a root `r`. The *parent* of a node `v` other than `r` is the neighbour of `v` that lies on the path from `v` to `r`. Every other neighbour of `v` is a *child*. The root has no parent. Nodes with the same parent are *siblings*. A node with no child is a *leaf*. Ancestors of `v` are the nodes on the path from `v` up to `r`, `v` included. Descendants of `v` are the nodes that have `v` as an ancestor. The *subtree* of `v` is `v` together with all its descendants. The *depth* of `v` is the number of edges between `v` and `r`, so the root has depth 0. The *height* of the tree is the largest depth.

**Children are neighbours minus one.** Take any node `v` that is not the root. Exactly one of its neighbours is its parent, so the number of children is `degree(v) - 1`. For the root, every neighbour is a child, so the number of children is `degree(r)`. With these two rules you can find the number of children, the leaves and the widest branching of a rooted tree from the degrees alone, with no search at all.

**Leaves depend on the root.** In the unrooted tree, a leaf is a node of degree 1. In the rooted tree, a leaf is a node with no children. A non-root node of degree 1 is a leaf in both senses. The root is a leaf in the rooted sense only when the tree has a single node. But the root can have degree 1, and then it is a leaf in the unrooted sense but not in the rooted one. So when you move the root, the set of leaves changes in exactly two places: the old root may become a leaf, and the new root may stop being one.

**Moving the root changes one path.** Suppose the tree is rooted at node 1 and you want it rooted at node `r`. Only the nodes on the path from `r` up to node 1 get a new parent. Each of them takes as its new parent the node directly below it on that path. Everyone else keeps their parent. That is the **rerooting trick**, and it costs one walk of length equal to the depth of `r`.

**Depth and height both depend on the root.** The same tree can be short or tall depending on where you hold it. A path of `n` nodes held by an end has height `n - 1`. Held by the middle it has height about `n/2`. This matters for recursion: the deepest recursion of a depth-first search is the height, so a root at the end of a long path is the worst choice. The run table shows this on trees with 100000 nodes.

**Rooted does not mean binary.** A node can have any number of children. The special case with at most two children, each marked left or right, is a **binary tree**, and it is treated at the end of this article ([[TR-01.06]]).

### A tiny example by hand

The tree: edges `1-2`, `1-3`, `2-4`, `2-5`, `3-6`, `3-7`.

- **Root 1.** Degrees: node 1 has 2, nodes 2 and 3 have 3, the rest have 1. Children counts: node 1 has 2, nodes 2 and 3 have `3 - 1 = 2`, nodes 4, 5, 6, 7 have `1 - 1 = 0`. So four leaves (4, 5, 6, 7) and at most two children for any node.
- **Root 5.** Node 5 is the root: its children count is its degree, which is 1. Node 2 has degree 3 and is not the root, so 2 children. Node 1 has degree 2, so one child. The leaves are the nodes whose count is 0: 4, 6 and 7.
- **Reroot.** The parents with root 1 are: 2 under 1, 3 under 1, 4 and 5 under 2, 6 and 7 under 3. Move the root to 5. The path from 5 up to 1 is `5, 2, 1`. Node 5 loses its parent. Node 2 now takes 5 as its parent, and node 1 takes 2. The others stay: 3 is still under 1, 4 still under 2, and 6, 7 under 3.

### The precise version

The first tool computes the number of children of every node from the degrees. It treats node 1 as the root.

{{code: TR-01/snippets.cpp region=children-count}}

The second tool takes the parent array of a tree rooted at node 1 and returns the parent array for another root.

{{code: TR-01/snippets.cpp region=reroot}}

Rules to remember:

1. **The root has no parent.** Keep a marker for it, such as 0, if nodes are numbered from 1.
2. **Children of a non-root node = degree - 1.** For the root, children = degree.
3. **A node can be a leaf with respect to one root and not with respect to another.** Say which root you mean.
4. **When rerooting, walk up from the new root.** Take the parent first, then change the node, then step to the saved parent. Doing it in a different order loses the old link.
5. **Nodes off the path keep their parent.** Do not rebuild the whole array unless you must.
6. **After rerooting, depth and subtree size change too.** If you need them for the new root, compute them again ([[TR-01.04]]).

### Why it works

**In one breath.** Direction in a tree comes from the unique path to the root, and moving the root only reverses the part of that path that the two roots share, which is the path between them.

**The full argument.** We prove the two claims the tools rely on.

*Claim 1: a non-root node has exactly one parent.* The parent of `v` is the neighbour of `v` that lies on the unique path from `v` to the root `r`. That path leaves `v` through exactly one edge, so there is exactly one such neighbour. Every other neighbour is a child. This gives `children(v) = degree(v) - 1` for `v != r`, and `children(r) = degree(r)`.

*Claim 2: moving the root from `1` to `r` changes the parent only of the nodes on the path between them.* Let `P` be the path from `r` to `1`. We look at two kinds of node.

First, a node `u` on `P`. With root 1 its parent is its neighbour on the way to 1, which is the next node of `P` above it. With root `r` its parent is its neighbour on the way to `r`, which is the next node of `P` below it. The two are different (unless `u` is an end of `P`, where one of the two directions does not exist), so the parent changes: for `u = r` it disappears, and for `u = 1` it appears.

Second, a node `x` not on `P`. Follow the unique path from `x` to 1, and let `y` be the first node on it that belongs to `P`. The part of this path from `x` to `y` touches `P` only at `y`. Now join it with the part of `P` from `y` down to `r`. The result is a simple path from `x` to `r`, so it is the unique one. Both paths, to 1 and to `r`, start with the same step from `x` to its neighbour on the way to `y`. So the parent of `x` is the same for both roots.

*The loop in the code.* Start with `child = r` and `up = parent[r]`. Set `parent[r] = 0`. While `up` exists, save its old parent in `next`, set `parent[up] = child`, then move one step up: `child = up`, `up = next`. Each iteration turns one edge of `P` round. The loop ends when it has handled node 1, whose old parent was 0.

**Check on the tiny example.** Parents with root 1, for nodes 1 to 7: `[0, 1, 1, 2, 2, 3, 3]`. Reroot at 5: `child = 5, up = 2`; set `parent[5] = 0`. Iteration 1: `next = 1`, `parent[2] = 5`, `child = 2`, `up = 1`. Iteration 2: `next = 0`, `parent[1] = 2`, `child = 1`, `up = 0`. Stop. The result is `parent = [2, 5, 1, 2, 0, 3, 3]` for nodes 1 to 7. That matches the right-hand tree of the picture.

### What it costs

Counting children is `O(n + m) = O(n)` for the degrees. Rerooting costs the depth of the new root: at most `n - 1` steps, usually far fewer. Memory is one array.

How tall can a tree get? The run measures 100000-node trees from five different families. For each it gives the height with the root at node 1, the smallest height over all possible roots, and the largest.

{{code: TR-01/heights.run.md}}

A path held by one end is as tall as a tree can be, `99999`, while held by its middle it needs only `50000`. A random tree is much flatter, with a height near 25, and a complete binary tree has height about `log₂ n`, which is 16. Which root you choose matters: in all five examples the best root gives about half the height of the worst root.

### Example problem E1: shape of a rooted tree

> **Problem.** A tree has `n` nodes and is rooted at node 1. Print the number of leaves (nodes with no children) and the largest number of children of any node.
>
> Limits: `1 <= n <= 10^5`. The input is `n` and the `n - 1` edges.
>
> Sample input: `8` and the edges `4 1`, `4 2`, `4 3`, `1 5`, `5 6`, `5 7`, `7 8`. Sample output: `4 2`.

In the sample, node 1 has neighbours 4 and 5, so two children. Node 4 has neighbours 1, 2, 3: two children, 2 and 3. Node 5 has neighbours 1, 6, 7: two children. Node 7 has neighbours 5 and 8: one child. Nodes 2, 3, 6 and 8 have degree 1, so no children. That makes 4 leaves, and the largest number of children is 2.

**Plan.**
1. **Count the degrees.**
2. **Children** are `degree - 1`, except for node 1 where children are `degree`.
3. **Leaves** are the nodes with 0 children; the widest node has the largest count.

{{code: TR-01/leaves.teach.cpp region=solve}}

The single-node tree has degree 0 at the root and so 0 children, which makes the root a leaf: the program prints `1 0`.

The program was compared with a slow one that does not use the degree rule. It runs a breadth-first search from node 1, records each node's parent when it is discovered, and counts the children one by one. The random inputs have 1 to 9 nodes, drawn from four families of shape (a path, a star, a random tree and a long thin tree) with the labels shuffled and each edge written in a random direction and order. The hand-made inputs include one node, two nodes with the edge written in either direction, three nodes with the root at one end, a star whose centre is node 3, a chain of six, a complete binary tree of seven, and the sample.

**Cost.** `O(n)`.

**Contest version.** Count the degrees while reading, then subtract one for each non-root node.

{{code: TR-01/leaves.contest.cpp region=snippet}}

### Example problem E2: change the root

> **Problem.** A tree on `n` nodes is given as a parent array when rooted at node 1: `p₂ … p_n`. A new root `r` is given. Print the parent of every node other than `r` when the tree is rooted at `r`, in increasing order of node.
>
> Limits: `1 <= n <= 10^5`.
>
> Sample input: `8 4` and `1 1 2 2 3 4 5`. Sample output: `2 4 1 2 3 4 5`.

The path from 4 up to 1 is `4, 2, 1`. Node 2 gets parent 4 and node 1 gets parent 2. Nodes 3, 5, 6, 7 and 8 keep the parents 1, 2, 3, 4 and 5. The root 4 is left out of the output. In node order: node 1 has parent 2, node 2 has parent 4, node 3 has 1, node 5 has 2, node 6 has 3, node 7 has 4, node 8 has 5.

**Plan.**
1. **Walk up** from `r` along the old parents.
2. **Turn each edge round** as in the loop above.
3. **Print** all parents except the one for `r`, which is 0.

{{code: TR-01/reroot.teach.cpp region=solve}}

When `n = 1` and `r = 1` there is nothing to print except an empty line, and the program does exactly that.

The program was compared with a slow one that forgets the parent array's shape: it joins each node to its parent as an undirected edge and runs a breadth-first search from `r`, which fixes every parent in the new tree from scratch. The random inputs have 1 to 9 nodes, with a random shape, node 1 as the root of the shape, and a random new root. The hand-made inputs include one node, two nodes with the new root being each of them, a chain of five rooted at its far end and at its start, a star at node 1 with the new root 3, a complete binary tree of seven with a leaf as the new root, and the sample.

**Cost.** The walk takes at most `depth(r)` steps; reading and printing take `O(n)`.

**Contest version.** The same loop, with a space-separated print that skips `r`.

{{code: TR-01/reroot.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A net can be turned over; an array cannot
> The net picture is easy to rotate in your head. A program needs more care.
>
> | The net says | The program must also handle |
> |---|---|
> | you see which knot is on top | the input is a list of unordered pairs; the program must derive the direction by search |
> | one string goes up from each knot | for the root there is no string up; code needs a marker for "no parent" |
> | every knot hangs from exactly one string | in a parent array it is true, but the array is only correct for the root it was built for |
> | picking the net up by another knot is free | rerooting the parent array is cheap, but depth, subtree sizes and any other value computed for the old root must be recomputed |
> | the net has a natural bottom | with no root, "leaf" means degree 1. With a root it means no children. They differ at the root |

### Mistakes and misconceptions

> [!watch] Thinking that the root has to be node 1
> A problem may give the root as a number, or let you choose. If the statement says "rooted at node r", use that. When the statement is silent about a root, you choose, and node 1 is the usual choice.

> [!watch] Subtracting a parent from the root
> A vertex with 3 neighbours has 2 children, since one neighbour is its parent. The root has none: with 3 neighbours it has 3 children. With `degree − 1` for everybody, one child is missing at the root.

> [!watch] Calling the root a leaf because its degree is 1
> A root of degree 1 has one child. In a rooted tree it is not a leaf. In the unrooted tree it is. Use the definition that fits the question.

> [!watch] Losing the old parent while rerooting
> Setting `parent[up] = child` before saving `parent[up]` throws away the link you need for the next step. Save `next` first, then overwrite.

> [!watch] Assuming the parent of a node is always smaller
> Many inputs give `p_i < i`, but a general tree does not have this property, and rerooting breaks it. Never use "parent has a smaller number" as a processing order unless the statement guarantees it.

> [!watch] Forgetting that rerooting changes depths
> A parent array for the new root is correct, but the depth and subtree size arrays computed earlier belong to the old root. Recompute them.

> [!watch] Taking the longest way down from the root for the longest path
> From the root the deepest node is 3 steps away, and you report 3. But two nodes in different branches are 5 apart. The depth depends on the root; the longest path of the tree does not. Combine the two deepest branches at each node, or search twice.

### Check yourself

**1. Children.** A tree rooted at node 1 has a node of degree 4 that is not the root. How many children does it have? What if it were the root?

<details class="answer">
<summary>Show answer</summary>

Three children if it is not the root, because one of the four neighbours is its parent. Four children if it is the root.

</details>

**2. Leaves.** A tree has 10 nodes and node 1 has degree 1. Is node 1 a leaf when the tree is rooted at node 1? When it is rooted at another node?

<details class="answer">
<summary>Show answer</summary>

Rooted at node 1, it has one child, so it is not a leaf. Rooted at any other node, it has no children (its only neighbour is its parent), so it is a leaf.

</details>

**3. Height.** What is the height of a path on 9 nodes when it is rooted at its middle node?

<details class="answer">
<summary>Show answer</summary>

Four. The middle node has four nodes on each side, so the deepest nodes are four edges away.

</details>

**4. Rerooting.** In a tree rooted at 1, the path from node 6 up to the root is `6, 3, 1`. After rerooting at 6, what are the parents of 3 and 1?

<details class="answer">
<summary>Show answer</summary>

The parent of 3 is 6, and the parent of 1 is 3. Each node on the path takes the node directly below it as its new parent. The node 6 itself has no parent.

</details>

**5. Which parents change.** A tree has 100000 nodes and node `r` has depth 3. How many entries of the parent array change when the root moves from 1 to `r`?

<details class="answer">
<summary>Show answer</summary>

Four: the four nodes on the path `r`, its parent, its grandparent and node 1. `r` loses its parent, and the other three take a new one. Nothing else changes.

</details>

**6. Spot the bug.** The loop is `while (up != 0) { parent[up] = child; child = up; up = parent[up]; }`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

After `parent[up] = child`, the value `parent[up]` is no longer the old parent, so `up = parent[up]` sets `up` back to `child` and the loop goes on for ever (or walks the wrong way). The old parent must be saved in a variable before the assignment.

</details>

### Variants and extensions

- **Choosing a good root.** To keep recursion shallow or to balance work, root the tree at a node whose height is as small as possible. The centroid is another good choice, since no branch holds more than half of the nodes ([[TR-08]]).
- **Rerooting for every node.** Sometimes you want an answer for every possible root, such as the height from each node. Recomputing for every root takes `O(n²)`; the technique called rerooting dynamic programming gets all answers in `O(n)` ([[TR-05]]).
- **Forests.** Pick one root per component and the same vocabulary applies to every tree of the forest.
- **A virtual root.** To handle a forest as one tree, add a new node connected to the root of each component.
- **Binary trees** fix a left and a right child, which adds order to the picture ([[TR-01.06]]).

### What to practise next

- Go on to [[TR-01.03]]: build the parent array from an edge list, and walk up it.
- Compute the height of a path of 7 nodes for every possible root by hand.
- Check the identity "number of leaves = 1 + sum over nodes of (children - 1)" on a few trees.

### Quick recap

- Rooting a tree means choosing one node as the top. Every other node then has a parent, its neighbour on the way to the root, and children, its other neighbours.
- For a non-root node, children = degree - 1. For the root, children = degree.
- A rooted leaf has no children; an unrooted leaf has degree 1; they differ at the root.
- Moving the root changes the parents of exactly the nodes on the path between the two roots, and nothing else.
- Depth, height and subtree sizes depend on the root and must be recomputed after a change.
- Held by an end, a path is as tall as possible; held by its middle, half as tall.
