## The 60-second version

A **tree** is a connected graph with no cycle, and that is the same as a connected graph with exactly `n - 1` edges, or a graph with a unique simple path between every two nodes. Pick a node as the **root** and every other node gets a **parent** (its neighbour towards the root) and the rest of its neighbours are its **children**. One stack search from the root records the parents, the depths and a visiting order. Walking that order backwards adds up anything that depends on a subtree. Everything else in this topic is a use of those two passes.

- A graph is a tree when `m = n - 1` and the search from one node reaches all `n` nodes. Do not look for cycles ([[TR-01.01]]).
- The degrees of a tree on `n >= 2` nodes are all at least 1 and add up to `2(n - 1)`; these two conditions are also enough ([[TR-01.01]]).
- For a non-root node, children = degree - 1; for the root, children = degree. Moving the root changes the parent of only the nodes on the path between the old and the new root ([[TR-01.02]]).
- Root with a stack, skipping the neighbour equal to `parent[v]`. Set the parent when you push. Mark ancestors with a stamp per query to find the first shared boss ([[TR-01.03]]).
- Depth: `depth[w] = depth[v] + 1` going down. Size: add each node's size to its parent, walking the order backwards ([[TR-01.04]]).
- A count per subtree is the size loop with other starting values. The sum of all distances is the sum over edges of `size · (n - size)` ([[TR-01.05]]).
- A binary tree has a left and a right child. Preorder is node, left, right; inorder is left, node, right; postorder is left, right, node. Preorder plus inorder fixes the tree ([[TR-01.06]]).

## Use this when

**The input is a tree** (n nodes, n - 1 edges, connected) and you need depths, parents, subtree sizes, leaves or the number of children ([[TR-01.02]], [[TR-01.03]], [[TR-01.04]]).

**You must test whether a graph is a tree,** or whether a list of degrees can belong to one ([[TR-01.01]]).

**A question asks "how many nodes below** `v`**"** or sums something over a subtree, for many `v` ([[TR-01.05]]).

**A total over all pairs of nodes** can be split into one term per edge ([[TR-01.05]]).

**The input is a binary tree** given by children, or by two of its traversal orders ([[TR-01.06]]).

**Not this article:**
- Searching a general graph: [[GR-02]].
- Longest paths in a tree, dynamic programming that chooses between options at each node, counting paths through a node: [[TR-02]].
- Fast ancestor and lowest common ancestor queries for many queries: [[TR-03]].
- Subtree queries by an entry and exit time: [[TR-04]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Is the input really a tree?** `m = n - 1` and connected. If repeated edges or loops are possible, count every input edge ([[TR-01.01]]).
2. **Is the root fixed by the statement?** If it is, use it. If not, node 1 is the usual choice ([[TR-01.02]]).
3. **Is the search skipping the parent?** The test is `w != parent[v]`, and the parent is set when the node is pushed ([[TR-01.03]]).
4. **Does every parent come before its children in the order?** Then sizes can be finished in one backward loop ([[TR-01.04]]).
5. **Is the sum in 64 bits?** Sums of sizes and distances reach `10^10` to `10^14` ([[TR-01.05]]).
6. **Can the tree be a long chain?** Then use a stack, not recursion ([[TR-01.04]], [[TR-01.06]]).
7. **Does the count for the root differ from the others?** The root has no parent, so its children are its whole degree ([[TR-01.02]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Is it a tree | `m == n - 1`, then a search from node 1 reaches `n` nodes |
| Parents and an order | `parent[w] = v` when pushing; `order.push_back(v)` when popping; skip `w == parent[v]` |
| Depth | `depth[w] = depth[v] + 1` when pushing |
| Subtree size | `size` all 1; `for (i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];` |
| Number of children | `degree[v] - (v != root)` |
| Move the root to `r` | walk up from `r`; save `next = parent[up]`, then set `parent[up] = child` |
| First shared boss | mark the ancestors of `u` with the query number; climb from `v` to the first mark |
| Sum of all distances | `for v != root: total += size[v] * (n - size[v])` with 64-bit numbers |
| Preorder with a stack | push root; pop, list, push right, push left |
| Inorder with a stack | dive left pushing; pop, list, go right |
| Postorder | mirrored preorder (node, right, left), then reverse |
| Rebuild from preorder and inorder | root = first preorder label; its inorder position gives the size of the left part |

**Numbers to remember.** A tree has `n - 1` edges and `n - 1` non-root nodes, and the sum of its degrees is `2(n - 1)`. A search or a pass costs `O(n)`. The sum of all subtree sizes equals the sum of `depth + 1`. A path of `10^5` nodes has height `99999` and a sum of distances near `1.7 · 10^14`. A recursion that deep may crash.

**The three most common bugs.** The root treated like any other node when counting children. A search that does not skip the parent, or that marks the parent too late. A size or distance sum held in 32 bits.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise counting the roads a forest needs (01), depths from the root (02), a subtree size at the root (03) and a size test at every node (04).

**Run your code locally.** Open `learn/work/TR-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Spare roads

Read `n` hamlets (`1 ≤ n ≤ 10^5`) and `m` roads (`0 ≤ m ≤ 2 · 10^5`), then `m` lines `a b`. A road joins two hamlets; loops (`a = b`) and repeated roads may appear. Hamlets that can reach each other by roads form a group. The council may close some roads, as long as every group keeps exactly the same hamlets, so that two hamlets that could reach each other before still can. Print the largest number of roads it can close.

**Sample input**

```input
7 8
1 2
2 3
3 1
4 5
5 4
5 5
1 3
6 7

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 01</summary>

A group of `k` hamlets needs at least `k - 1` roads to stay connected, and `k - 1` roads are enough if they form a tree. So the roads that must stay number `n - c`, where `c` is the number of groups. The answer is `m - (n - c)`. Count the groups with a search or with a union-find. Loops and repeated roads need no special code: they are among the roads that can be closed. In the sample the hamlets split into the groups `{1, 2, 3}`, `{4, 5}` and `{6, 7}`, so `7 - 3 = 4` roads must stay, and `8 - 4 = 4` can be closed.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One hamlet and no road

```input
1 0

```

```output
0
```

**Test 2** — Three hamlets joined in a triangle

```input
3 3
1 2
2 3
3 1

```

```output
1
```

**Test 3** — Loops and repeated roads: a loop at hamlets 1 and 2, and three copies of the road between 3 and 4

```input
4 5
1 1
2 2
3 4
3 4
3 4

```

```output
4
```

**Test 4** — A big input of 100,000 hamlets and 200,000 random roads

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Distance from the chief

Read `n` (`1 ≤ n ≤ 10^5`) and then the `n - 1` roads `a b` of a tree of `n` villages; node 1 is the chief's village. The **distance** of a village is the number of roads on the way from the chief's village to it. Print the distance of village 1, of village 2, and so on up to village `n`, on one line separated by spaces.

**Sample input**

```input
6
2 1
3 1
4 2
5 3
6 4

```

**Sample output**

```output
0 1 1 2 2 3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Search from node 1 with an explicit stack. When a node `v` is taken from the stack, look at its neighbours. Every neighbour other than the one it came from is a child: set `depth[child] = depth[v] + 1`, record `v` as its parent and push it. The tree can be a path of 100,000 villages, so avoid recursion. Print the depths in node order, not in the order in which the search found them. In the sample, village 2 and 3 hang from village 1, village 4 from 2, village 5 from 3, and village 6 from 4, so the distances are `0 1 1 2 2 3`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single village

```input
1

```

```output
0
```

**Test 2** — A chain of five villages whose roads are written starting from the far end

```input
5
5 4
4 3
3 2
2 1

```

```output
0 1 2 3 4
```

**Test 3** — A star of five villages with its centre at village 3, so that village 1 is a leaf

```input
5
3 1
3 2
3 4
3 5

```

```output
0 2 1 2 2
```

**Test 4** — A big long, thin tree of 100,000 villages with shuffled labels, so that village 1 lies somewhere in the middle of it

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · Heaviest branch

Read `n` (`1 ≤ n ≤ 10^5`) and then the `n - 1` edges `a b` of a tree. The tree is rooted at node 1. The **branches** of the root are the pieces that remain when node 1 is removed, one for each neighbour of node 1. Print the number of nodes in the largest branch, or 0 if there is no branch.

**Sample input**

```input
9
1 2
1 3
3 4
3 5
3 6
6 7
2 8
2 9

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 03</summary>

The branch that starts at a neighbour `c` of node 1 is exactly the subtree of `c` when the tree is rooted at 1. Compute the subtree sizes with the two passes: record the order of a stack search that remembers parents, then walk the order backwards adding each size to its parent. Then take the largest `size[c]` over the neighbours of node 1. For `n = 1` the root has no neighbour, and the answer is 0. In the sample, the neighbours of node 1 are 2 and 3, with subtrees `{2, 8, 9}` and `{3, 4, 5, 6, 7}`, so the answer is 5.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single node

```input
1

```

```output
0
```

**Test 2** — A chain of five nodes starting at node 1

```input
5
1 2
2 3
3 4
4 5

```

```output
4
```

**Test 3** — A star with node 1 at its centre and four leaves

```input
5
1 2
1 3
1 4
1 5

```

```output
1
```

**Test 4** — A big random tree of 100,000 nodes with shuffled labels

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Middle of the tree

Read `n` (`1 ≤ n ≤ 10^5`) and then the `n - 1` edges `a b` of a tree. If you remove one node together with its edges, the tree falls into pieces. Print the smallest node number such that none of the pieces has more than `n / 2` nodes, where `n / 2` is rounded down. Such a node always exists.

**Sample input**

```input
8
1 2
2 3
3 4
4 5
3 6
6 7
1 8

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Root the tree at node 1 and compute the subtree sizes. If node `v` is removed, the pieces are the subtrees of its children, of sizes `size[child]`, and the part above it, of size `n - size[v]`. The biggest piece is the maximum of these numbers. Try the nodes from 1 upwards and print the first one whose biggest piece is at most `n / 2`, using integer division. Do not forget the part above `v`: a leaf of the rooted tree can still be the wrong answer if the rest of the tree is on the other side. In the sample, removing node 3 leaves pieces of 3, 2 and 2 nodes, and `n / 2 = 4`; removing node 1 leaves a piece of 6, and removing node 2 leaves a piece of 5.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single node

```input
1

```

```output
1
```

**Test 2** — Two nodes joined by one edge

```input
2
1 2

```

```output
1
```

**Test 3** — A star of five nodes whose centre is node 4

```input
5
4 1
4 2
4 3
4 5

```

```output
4
```

**Test 4** — A big path of 100,000 nodes with shuffled labels

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>
