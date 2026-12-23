---
id: TR-01.03
title: "Parent"
level: L3
hard: false
prereqs: [TR-01.02]
cues: ["parent array", "parent of a node", "who is my parent", "build parent array from edges", "root the tree with dfs", "ancestors by climbing", "walk up to the root", "lowest common ancestor naive", "first shared boss", "mark ancestors then climb", "timestamp marks", "p_i is the parent of i", "tree input as parent array", "tree input as edge list", "do not go back to the parent", "w not equal parent", "chain of command", "climb the parent links"]
---

> [!story] The chain of command
> In a company, every employee except the chief has exactly one manager. You do not need a drawing of the company to answer most questions. To find who is above you, ask who your manager is, then who their manager is, and carry on until you reach the chief. To find the first boss two employees share, list one person's bosses on a sheet, then climb from the other until you meet a name on the sheet. All you need is one list: for each person, the name of their manager.

That list is the **parent array**, the most common way to store a rooted tree. One number per node, no adjacency lists, no pointers. This section builds it from an ordinary edge list, shows how to climb it, and uses the climb for the first non-trivial tree question: where do two nodes first meet on their way to the root?

### The picture: a manager for everyone

> [!picture] An arrow up from every node
> Draw an arrow from each node to its parent. The root has no arrow.
>
> | In the company | In the program |
> |---|---|
> | an employee | a node |
> | "my manager is ..." | `parent[v]` |
> | the chief has no manager | `parent[root] = 0` |
> | the people above me | the ancestors: `parent[v]`, `parent[parent[v]]`, ... |
> | asking "who is above me?" repeatedly | climbing the parent links |
> | the sheet on which I write down bosses | a `mark` array |
> | a new sheet for each question | a new stamp, so no clearing is needed |

![A tree of seven nodes with an arrow from each node to its parent. The arrows from seven to three and from three to one are highlighted.](img/chain.svg)

The trace roots a tree with a stack. The edge list is deliberately in a random order and with random directions, as contest inputs are. After each step it shows the stack and the parent array.

{{trace: TR-01/parent.trace.md}}

Step 1 takes node 1 and finds the neighbours 3 and 2. Both are new, so both get parent 1. Step 2 takes node 2, which is on top of the stack. Its neighbours are 1, 5 and 4, but 1 is its parent, so only 5 and 4 get a parent. Nodes 3 and its children wait on the stack until the others are finished. At the end the parent array is `0 1 1 2 2 3 3`, and the last line climbs from node 7: `7 -> 3 -> 1`.

### The idea in plain words

**Two ways to receive a tree.** An input can give a tree as a list of `n - 1` edges, `a b`, with no direction, or as a parent array `p₂ … p_n` for a fixed root. The array form is already what you want. The edge form must be turned into it by a search from the root.

**Edge list to parent array.** Start a search at the root with parent 0. When you take a node `v` off the stack, look at its neighbours. Every neighbour except `parent[v]` is a new node: set its parent to `v` and push it. In a general graph you must also keep a table of seen nodes, because a neighbour might already have been reached by another road. In a tree the one neighbour already seen is the one you came from, so comparing with `parent[v]` is enough.

**The parent array in use.**

- **Ancestors:** `v, parent[v], parent[parent[v]], …` until you reach 0. The number of steps is the depth of `v`.
- **Is** `a` **an ancestor of** `b`**?** Climb from `b`; if you meet `a`, yes. Cost: `O(depth)`.
- **Children lists:** loop over `v = 2 … n` and add `v` to the list of `parent[v]`. This is the way to go down from a node.
- **A processing order.** Any order in which every parent comes before its children lets you compute top-down values (depth) in one forward pass, and bottom-up values (sizes) in one backward pass ([[TR-01.04]]).

**First shared boss.** For two nodes `u` and `v`, the first shared boss is the deepest node that is an ancestor of both (a node counts as its own ancestor). The method: climb from `u` to the root and mark every node on the way. Then climb from `v` and stop at the first marked node. That node is the answer. This is the **lowest common ancestor** (LCA). It costs `O(depth(u) + depth(v))` per question, which is fine for a few queries and too slow for many; faster methods come in [[TR-03]].

**Stamps instead of clearing.** If you answer many queries, you need a fresh set of marks each time. Clearing an array of `n` booleans costs `O(n)` per query. Instead store the query number in `mark[x]`. A node is "marked for this query" when `mark[x]` equals the current number. The array never needs clearing.

### A tiny example by hand

The tree of the trace has the parent array (nodes 2 to 7) `1 1 2 2 3 3`, so node 1 is the root, nodes 2 and 3 are its children, nodes 4 and 5 are under 2, and nodes 6 and 7 are under 3.

- **Ancestors of 5:** `5 -> 2 -> 1`. Depth 2.
- **First shared boss of 4 and 5:** mark `4, 2, 1`. Climb from 5: it is not marked, move to 2, which is marked. Answer 2.
- **First shared boss of 4 and 7:** mark `4, 2, 1`. Climb from 7: not marked; move to 3: not marked; move to 1: marked. Answer 1.
- **First shared boss of 6 and 6:** mark `6, 3, 1`. Climb from 6: already marked. Answer 6.
- **First shared boss of 2 and 5:** mark `2, 1`. Climb from 5: not marked; move to 2: marked. Answer 2, because 2 is an ancestor of 5.

### The precise version

Rooting at node 1 with a stack, and recording the parent of every node:

{{code: TR-01/snippets.cpp region=parents}}

The first shared boss, with a stamp per query:

{{code: TR-01/snippets.cpp region=climb}}

Rules to remember:

1. **Keep 0 for "no parent"** and number the nodes from 1. A root with parent 0 never matches a real neighbour.
2. **Compare the neighbour with** `parent[v]`**, not with a seen table,** and only in a graph that is truly a tree. If repeated edges are possible, check with [[TR-01.01]] first.
3. **Set the parent when you push,** not when you pop. Then a node can never get two parents.
4. **Use an explicit stack for deep trees.** A path of 100000 nodes makes a recursive search 100000 calls deep.
5. **Start stamps at 1** if the mark array starts at 0. Otherwise every node looks marked for stamp 0.
6. **The climb from** `v` **must end:** the root is always marked, because the climb from `u` ends at the root.

### Why it works

**In one breath.** A tree has exactly one path from the root to each node, and the search discovers each node along that path from its neighbour closer to the root, which is its parent.

**The full argument.** First the parent array.

*Claim: the search gives each node `w` the parent that lies on the path from the root to `w`.* We use induction on the depth of `w`. The root has parent 0 and depth 0. Suppose that every node of depth `d` has been given the correct parent, and that nodes of depth `d` are pushed. Take such a node `v`. Its neighbours are its parent (already known, skipped) and its children, which are the nodes of depth `d + 1` adjacent to `v`. Each child `w` gets `parent[w] = v`, which is the neighbour of `w` on the path from the root. So the claim holds for depth `d + 1`.

*Claim: no node is pushed twice.* Suppose `w` is pushed from `v` and again from some `u != v`. Then there are two different paths from the root to `w`: the path to `v` followed by `w`, and the path to `u` followed by `w`. Both are simple. But paths in a tree are unique, so this cannot happen. So each node is handled once and the search takes `O(n)` steps.

*Claim: every node is reached.* The tree is connected, so there is a path from the root to every node, and the search follows it one node at a time.

Now the first shared boss.

*Claim: the first marked node found while climbing from `v` is the deepest common ancestor of `u` and `v`.* After the first loop, the marked nodes are exactly the ancestors of `u` (including `u`). The ancestors of `v` form a chain `v = x₀, x₁, x₂, …, root`. The common ancestors are the members of this chain that are marked. The chain goes from deep to shallow, so the first marked member is the deepest one. The root is on both chains, so the climb always stops.

*Why the stamp works.* In query `i`, only nodes on the climb from `u` get `mark = i`. A mark with an older stamp belongs to an earlier query, and the test `mark[x] != stamp` treats it as unmarked. This is the same as clearing the array.

**Check on the tiny example.** Take the query `(4, 7)` with stamp 2. The climb from 4 marks 4, 2, 1 with the value 2. Now start from 7: `mark[7]` is 0, not 2; `parent[7] = 3`, `mark[3]` is 0; `parent[3] = 1`, `mark[1] = 2`. The answer is 1.

### What it costs

Rooting costs `O(n)`. A query costs the depth of `u` plus the number of steps made from `v`, at most `depth(u) + depth(v) + 1`. So `q` queries cost `O(q · height)`. The run measures the real number of steps on four families of 100000-node trees, with 1000 random queries.

{{code: TR-01/climb.run.md}}

On a path the average is about 67000 steps per query, so 1000 queries cost about `6.7 · 10^7` steps, which is fine. With `10^5` queries it would be `6.7 · 10^9`, which is too slow. On random and balanced trees the cost is tiny, since their height is small. The cost depends on the shape, not on `n`, so the same code can be fast or slow on inputs of the same size. That is the reason for the faster methods later.

### Example problem E1: parents from an edge list

> **Problem.** A tree has `n` nodes, given as `n - 1` edges in any order and direction. Print the parent of every node `2 … n` when the tree is rooted at node 1, on one line.
>
> Limits: `1 <= n <= 10^5`.
>
> Sample input: `7` and the edges `3 1`, `2 5`, `1 2`, `6 3`, `2 4`, `3 7`. Sample output: `1 1 2 2 3 3`.

Node 1 is joined to 3 and 2, so their parent is 1. Node 2 is joined to 5 and 4, so their parent is 2. Node 3 is joined to 6 and 7, so their parent is 3. For `n = 1` there is nothing to print but an empty line.

**Plan.**
1. **Build adjacency lists.**
2. **Search from 1** with a stack, skipping the neighbour equal to the parent.
3. **Print** `parent[2 … n]`.

{{code: TR-01/parents.teach.cpp region=solve}}

The program was compared with a slow one that builds the answer from distances. It computes the distance between every pair of nodes by repeated relaxation (a Floyd–Warshall pass), then names as the parent of `v` the neighbour that is one step closer to node 1. The random inputs have 1 to 9 nodes in four families of shape (a path, a star, a random tree and a long thin tree), with shuffled labels and edges written in a random direction and order. The hand-made inputs include one node, two nodes with the edge written in either direction, three nodes with node 1 at one end, a star centred at node 3, a chain of six, a complete binary tree of seven, and an eight-node tree.

**Cost.** `O(n)`.

**Contest version.** The same loop with a stack of integers.

{{code: TR-01/parents.contest.cpp region=snippet}}

### Example problem E2: the first shared boss

> **Problem.** A tree rooted at node 1 is given by its parent array `p₂ … p_n`. Then come `q` questions `u v`. For each, print the deepest node that is an ancestor of both `u` and `v`. A node is an ancestor of itself.
>
> Limits: `1 <= n <= 10^5`, `1 <= q <= 1000`. The parent of a node may have a larger number than the node.
>
> Sample input: `7`, then `1 1 2 2 3 3`, then `4` questions: `4 5`, `4 7`, `6 7`, `2 5`. Sample output: `2`, `1`, `3`, `2`.

Nodes 4 and 5 are both under 2. Node 4 is under 2 under 1, node 7 is under 3 under 1, so their first shared boss is 1. Nodes 6 and 7 are both children of 3. Node 2 is itself an ancestor of 5, so the answer for `2 5` is 2.

**Plan.**
1. **For each question** write the stamp (the question number) on every ancestor of `u`.
2. **Climb from** `v` until the stamp matches.
3. **Print** the node where the climb stopped.

{{code: TR-01/meet.teach.cpp region=solve}}

The program was compared with a slow one that uses a different idea: it computes the depth of every node by walking to the root, raises the deeper of the two nodes until both have the same depth, and then lifts both together until they meet. The random inputs have 1 to 9 nodes with a random shape rooted at node 1, and 1 to 6 random questions that may repeat a node or ask about a node and its ancestor. The hand-made inputs include a single node asked twice about itself, two nodes, a chain of five, a star of five at node 1, a complete binary tree of seven, an eight-node tree and a six-node tree in which one branch is longer than the others.

**Cost.** `O(q · height)`; for `q = 1000` and `n = 10^5` at most about `2 · 10^8` simple steps.

**Contest version.** Stamps are the question numbers, so the mark array is never cleared.

{{code: TR-01/meet.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A company is smaller than a graph
> The chain of command is easy to follow. A program must still guard against a few things.
>
> | The company says | The program must also handle |
> |---|---|
> | everyone has a manager except the chief | the input may be an edge list with no direction; the manager of each node must be computed |
> | the chief is known | a problem may leave the root to you, and a bad choice makes the climbs long |
> | a manager is a more senior number | a parent can have a larger label than the child; never rely on `p_i < i` unless it is promised |
> | asking one question is quick | `q` questions on a path cost `q · n`; the climb is only a first method |
> | you can write bosses on a sheet | the sheet must be fresh for every question; reuse without stamps gives wrong answers |

### Mistakes and misconceptions

> [!watch] Using 0 as a real node
> If nodes can be numbered 0, then 0 cannot mean "no parent". Use -1, or shift the labels by one.

> [!watch] Comparing with the wrong parent
> The test is `w != parent[v]`, where `v` is the node that was taken from the stack a moment ago. Testing against `parent[w]`, which is not set yet, lets the search go back to the parent and loop for ever.

> [!watch] Setting the parent on pop instead of on push
> The neighbours of `v` are compared with `parent[v]` when `v` is taken from the stack, so `parent[v]` must already be known. Record it at the moment you push the node, not later.

> [!watch] Clearing the mark array for every query
> Filling `n` booleans for each of `q` queries costs `O(n · q)`, even when the climbs themselves are short. Use stamps.

> [!watch] Starting stamps at 0
> With a mark array filled with 0 and the first stamp also 0, every node already looks marked and the climb from `v` stops at once. Start at 1.

> [!watch] Recursion on a path
> A recursive search on a path of 100000 nodes needs 100000 stack frames and may crash. Use an explicit stack, as in the code of this section.

> [!watch] Walking up from both nodes at different speeds
> To find the lowest common manager of a node at depth 6 and one at depth 2, you move both up one step at a time. The second one reaches the root long before they can meet. First lift the deeper one to the same depth, then move both together.

### Check yourself

**1. Reading the array.** A parent array for nodes 2 to 6 is `1 1 2 3 3`. What are the ancestors of node 6, and what is its depth?

<details class="answer">
<summary>Show answer</summary>

`parent[6] = 3`, `parent[3] = 1`, so the ancestors are `6, 3, 1` and the depth is 2.

</details>

**2. Why compare with the parent.** Why is it enough to skip the neighbour `parent[v]` in a tree, when a general graph search needs a seen table?

<details class="answer">
<summary>Show answer</summary>

In a tree, a node's neighbours are its parent and its children, and a child cannot have been reached before from another side, because that would give two paths from the root. So the only neighbour already known is the parent.

</details>

**3. Climbing.** A path of 100000 nodes is rooted at one end. How many steps does one query for the first shared boss of two random nodes take, on average?

<details class="answer">
<summary>Show answer</summary>

About 67000. The mark phase costs the depth of `u`, on average about 50000, and the climb from `v` goes about a sixth of the path on average. The run table in this section measured 67513.

</details>

**4. Edge cases.** What does the method return for `u = v`? For `u` an ancestor of `v`?

<details class="answer">
<summary>Show answer</summary>

For `u = v` it returns `u`: the first node of the climb from `v` is already marked. For `u` an ancestor of `v`, it returns `u`, because the climb from `v` reaches `u`, which is marked, before anything above it.

</details>

**5. Children lists.** How do you get the list of children of every node from the parent array in `O(n)`?

<details class="answer">
<summary>Show answer</summary>

Create `n + 1` empty lists. For `v = 2 … n`, append `v` to the list of `parent[v]`. Every non-root node is added exactly once, to its parent's list.

</details>

**6. Spot the bug.** A solution answers 1000 queries and clears the mark array with `fill(mark.begin(), mark.end(), 0)` before each one, with `n = 10^5`. Why does it run slowly on a balanced tree even though the climbs are short?

<details class="answer">
<summary>Show answer</summary>

The fill costs `10^5` operations per query, so `10^8` in total, regardless of how short the climbs are. Stamps remove this cost: the array is never cleared, and each query costs only its climbs.

</details>

### Variants and extensions

- **Depth in the same pass.** If every parent appears before its children in the search order, `depth[w] = depth[v] + 1` can be set when `w` is pushed ([[TR-01.04]]).
- **Parent arrays with** `p_i < i`. Some inputs promise this. Then `depth[i] = depth[p_i] + 1` can be filled by a single loop from 2 to `n`, with no search.
- **Faster ancestor queries.** To answer many queries, store for each node its ancestors at distances 1, 2, 4, 8, … and jump by powers of two ([[TR-03]]).
- **Ancestor test in** `O(1)`. Record when a search enters and leaves each node; `a` is an ancestor of `b` exactly when the interval of `b` lies inside the interval of `a` ([[TR-04]]).
- **Forests.** Run the rooting search from every unvisited node and give each root parent 0.

### What to practise next

- Go on to [[TR-01.04]]: depth and subtree size for every node.
- Write the recursive version of the rooting search and find the smallest path length at which it crashes on your machine.
- Answer the first-shared-boss queries on the trace tree for all 21 pairs and check that the answers are symmetric.

### Quick recap

- A parent array stores a rooted tree in one number per node; the root's parent is 0.
- An edge list becomes a parent array by a search from the root that skips the neighbour equal to the current node's parent.
- Climbing the parent links gives the ancestors, and the number of steps is the depth.
- The first shared boss of two nodes: mark the ancestors of one, climb from the other until a mark appears.
- Use a stamp per query so the marks never need clearing.
- The naive climb costs `O(height)` per query, which is cheap on shallow trees and slow on paths.
