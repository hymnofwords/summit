---
id: TR-01.06
title: "Binary trees and traversals"
level: L3
hard: false
prereqs: [TR-01.05]
cues: ["binary tree", "left child and right child", "preorder", "inorder", "postorder", "tree traversal orders", "traversal with a stack", "iterative inorder", "reverse of modified preorder", "rebuild tree from preorder and inorder", "preorder and postorder are ambiguous", "reconstruct binary tree", "split the inorder at the root", "walk a binary tree without recursion", "node left right", "left node right", "left right node", "binary search tree walk"]
---

> [!story] The museum with two doors
> A museum has rooms that each open into at most two further rooms: one through the left door and one through the right. The curator wants a tour that stamps a card in every room. There are three natural tours. In the first, you stamp the card as you enter a room, then do the whole left wing, then the whole right wing. In the second, you do the left wing first, stamp the card when you come back to the room, then do the right wing. In the third, you do both wings and stamp the card last, as you leave. The same museum gives three different stamp orders. A visitor who sees only the order of stamps from the first tour and from the second can redraw the whole floor plan. A visitor who sees the first and the third cannot always do it.

A **binary tree** is a rooted tree in which every node has at most two children, one marked as the left child and one as the right child. Either may be missing. The three tours are called **preorder**, **inorder** and **postorder**. They are the standard ways to list a binary tree's nodes, and each of them has a use: copying a tree, evaluating an expression, and listing the keys of a search tree in sorted order. This section writes the three walks without recursion, explains why the first two orders together fix the tree, and rebuilds it.

### The picture: three stamps for the same rooms

> [!picture] When do you stamp the card?
> The tour visits the left wing, the right wing and the room itself in some order. The three tours differ only in when the room is stamped.
>
> | In the museum | In the tree |
> |---|---|
> | a room | a node |
> | the left door and the right door | the left child and the right child (either may be missing) |
> | a wing | a subtree |
> | stamp, then left wing, then right wing | **preorder**: node, left, right |
> | left wing, stamp, right wing | **inorder**: left, node, right |
> | left wing, right wing, stamp | **postorder**: left, right, node |
> | a wing with no rooms | an empty subtree: nothing to list |

![A binary tree with root one, children two and three, and leaves four to seven, with the three orders written underneath.](img/bracket.svg)

For the tree of the picture the three orders are

- preorder `1 2 4 5 3 6 7`,
- inorder `4 2 5 1 6 3 7`,
- postorder `4 5 2 6 7 3 1`.

The trace follows the inorder walk with an explicit stack. It dives left as far as it can, takes the node, then moves to the right child.

{{trace: TR-01/orders.trace.md}}

Read the third column from top to bottom: the output grows one node at a time and ends as `4 2 5 1 6 3 7`. Every node waits on the stack until everything on its left has been listed. Nodes with a right child (2, 1 and 3) hand the walk over to that child after they are listed.

### The idea in plain words

**Definition.** A binary tree is either empty or a node with a left subtree and a right subtree, each of which is a binary tree. This recursive definition gives the three walks directly.

**The three walks.**

- **Preorder:** the node, then the preorder of the left subtree, then the preorder of the right subtree.
- **Inorder:** the inorder of the left subtree, then the node, then the inorder of the right subtree.
- **Postorder:** the postorder of the left subtree, then the postorder of the right subtree, then the node.

**Where the root sits.** In preorder the root is first. In postorder it is last. In inorder it is somewhere in the middle, with the whole left subtree before it and the whole right subtree after it.

**Walking without recursion.** A recursive walk on a chain of 100000 nodes goes 100000 calls deep. An explicit stack avoids that.

- *Preorder:* push the root. Repeat: take a node, list it, push its right child, then its left child. The left child is on top, so it is taken next, and the right one waits underneath.
- *Inorder:* from the current node, push it and go to its left child, repeatedly, until there is no left child. Then take the top of the stack, list it, and move to its right child. Continue until both the current node and the stack are empty.
- *Postorder:* do a preorder that visits the right child before the left, which lists *node, right, left*. Reverse the list: it becomes *left, right, node*.

**Rebuilding the tree.** If you know the preorder and the inorder of a binary tree with distinct labels, the tree is unique:

1. The first label of the preorder is the root.
2. Find the root in the inorder. Everything before it is the left subtree, everything after it is the right subtree. Let the left part have `k` labels.
3. The preorder after the root starts with the `k` labels of the left subtree and then holds the right subtree. Repeat on both halves.

Looking up the root's position takes `O(1)` if you store, for each label, its index in the inorder. The whole rebuild takes `O(n)`.

**Preorder and postorder are not enough.** A root with only a left child and a root with only a right child have the same preorder and the same postorder. The two orders do not say which side the child is on. The inorder does, because it places the child before or after the root.

**How many shapes are there?** Binary trees with `n` nodes can have `1, 2, 5, 14, 42, …` shapes (the Catalan numbers). The run below counts them for `n` up to 10 and also counts how many different postorders they can give if the preorder is fixed.

### A tiny example by hand

Take the tree: root 1 with left child 2 and right child 3. Node 2 has children 4 and 5. Node 3 has children 6 and 7.

- **Preorder:** 1, then the preorder of the left part (2, 4, 5), then the right part (3, 6, 7): `1 2 4 5 3 6 7`.
- **Inorder:** the left part is `4 2 5`, then 1, then `6 3 7`: `4 2 5 1 6 3 7`.
- **Postorder:** left part `4 5 2`, right part `6 7 3`, then 1: `4 5 2 6 7 3 1`.
- **Rebuild from the first two:** the root is 1. In the inorder it sits at position 4 (counting from 1), so 3 labels come before it: the left subtree has the 3 labels `4 2 5` and the right subtree has the 3 labels `6 3 7`. In the preorder the labels after 1 are `2 4 5` (left) and `3 6 7` (right). Repeat on the left: root 2; in `4 2 5` it has one label before it and one after, so left child 4, right child 5. The same on the right.

### The precise version

The three walks, each with an explicit stack. Here `left[v]` and `right[v]` are 0 when the child is missing.

{{code: TR-01/snippets.cpp region=walks}}

The rebuild. It takes the preorder, the position of every label in the inorder, and produces the postorder, which is a convenient way to see the shape.

{{code: TR-01/snippets.cpp region=rebuild}}

Rules to remember:

1. **Use 0 for a missing child** when nodes are numbered from 1.
2. **Preorder pushes the right child first,** so that the left is on top.
3. **Inorder keeps a "current node"** that moves left while it can, and goes right once after each node is listed.
4. **Postorder is the reverse of "node, right, left".** Push left before right in that loop, and reverse the result.
5. **To rebuild, split the inorder at the root,** and take as many labels from the preorder as the left part has.
6. **Labels must be distinct** for the rebuild to be unique. With repeated labels the position of the root is ambiguous.

### Why it works

**In one breath.** All three walks list a node and two subtrees; they differ only in the position of the node, and the explicit stacks mimic the call stack of the recursion step by step.

**The full argument.**

*Preorder with a stack.* Claim: the stack version lists the same nodes in the same order as the recursive walk. We use induction on the size of the tree. Taking the root `r` lists `r` first. Then it pushes the right child and the left child, with the left on top. The left child is taken next, and by the induction hypothesis the whole left subtree is listed before the stack reaches the right child again, because everything the left subtree pushes lies above the right child. Then the right child is taken and the same argument holds. So the order is node, left subtree, right subtree.

*Inorder with a stack.* The loop pushes nodes while going left. The first node taken is the leftmost node of the tree, the first in inorder. After a node `x` is listed, the walk goes to its right child and processes the right subtree entirely, since the nodes below it on the stack (the ancestors waiting) are not touched until the subtree is empty. Then the top of the stack is `x`'s nearest ancestor of which `x` was in the left subtree, and its left subtree is complete. It is listed next. This is the order: left, node, right.

*Postorder by reversal.* Let `P(T)` be the list "node, right subtree, left subtree" in this mirrored order, applied recursively. Then `P(T) = [r] + P(R) + P(L)`. The reverse of a concatenation is the concatenation of the reverses in the opposite order: `reverse(P(T)) = reverse(P(L)) + reverse(P(R)) + [r]`. By induction `reverse(P(L))` is the postorder of the left subtree and `reverse(P(R))` that of the right subtree. So the result is left, right, node.

*The rebuild is unique.* We prove by induction on `n` that the preorder and the inorder determine the tree. For `n = 0` the tree is empty. For `n >= 1`, the root is the first label of the preorder. In the inorder, everything before the root is in the left subtree and everything after it in the right subtree, since inorder lists the left subtree, then the root, then the right subtree. Let the left part have `k` labels. Then the left subtree has exactly `k` nodes, and its preorder is the next `k` labels of the preorder, because preorder lists the root, then the left subtree, then the right subtree. The right subtree takes the remaining labels in both lists. Each of the two subtrees now has its own preorder and inorder, and each is determined by the induction hypothesis. So the whole tree is determined.

*The cost of the rebuild.* Each call handles one node (the root of its range) and makes two further calls on smaller ranges, with constant extra work thanks to the stored positions. There are `n` nodes, so the work is `O(n)`.

*Why preorder and postorder cannot do it.* A root `1` with only a left child `2` has preorder `1 2` and postorder `2 1`. The same holds for a root with only a right child. So two different trees give the same pair of orders. The run counts how many shapes share a postorder.

**Check on the tiny example.** The lists in the section on the tiny example give the preorder `1 2 4 5 3 6 7` and the inorder `4 2 5 1 6 3 7`. The root is 1 and `where[1] = 3` (counting positions from 0), so `leftSize = 3`. The left call has the preorder range starting at the second label and the inorder range starting at 0, length 3. It finds the root 2, with `leftSize = 1`, then root 4 with an empty left and right, then root 5. The output postorder is `4 5 2 6 7 3 1`, which agrees with the direct walk.

### What it costs

Each walk visits every node once and pushes it at most once: `O(n)` time. The stack never holds more than about one node per level, so at most roughly the height of the tree. Memory is `O(n)`.

The run builds every binary tree shape with `n` nodes for `n` from 1 to 10, labels the nodes 1 to `n` in preorder, and counts how many different inorders and how many different postorders come out.

{{code: TR-01/catalan.run.md}}

The number of shapes is the number in the second column. The number of different inorders is the same, which is the uniqueness result: with the preorder fixed, each shape has an inorder of its own. The number of different postorders is far smaller, for example 835 against 16796 at `n = 10`, so many shapes share a postorder and the pair (preorder, postorder) cannot tell them apart. These smaller numbers (1, 1, 2, 4, 9, 21, 51, 127, 323, 835) are the Motzkin numbers.

### Example problem E1: the three orders

> **Problem.** A binary tree has `n` nodes, numbered 1 to `n`, with node 1 as the root. For every node `i` you are given its left child `l_i` and its right child `r_i`, with 0 meaning "none". Print the preorder, the inorder and the postorder, one per line.
>
> Limits: `1 <= n <= 10^5`.
>
> Sample input: `7`, then the lines `2 3`, `4 5`, `6 7`, `0 0`, `0 0`, `0 0`, `0 0`. Sample output: `1 2 4 5 3 6 7`, `4 2 5 1 6 3 7`, `4 5 2 6 7 3 1`.

**Plan.**
1. **Preorder:** stack, right pushed first.
2. **Inorder:** current node plus a stack.
3. **Postorder:** a mirrored preorder, reversed.

{{code: TR-01/orders.teach.cpp region=solve}}

The program was compared with a slow one that is the plain recursion. The random inputs have 1 to 9 nodes. Node 1 is the root, the other labels are shuffled, and each new node is placed in a free slot (a missing left or right child) chosen in one of three ways: always the last free slot, which makes a chain down the right side, always the earliest free slot, which makes broad trees, or any free slot at random. The hand-made inputs include a single node, a root with only a left child, with only a right child, and with two children, a chain of four to the left, a chain of four to the right, and the complete tree of seven.

**Cost.** `O(n)`.

**Contest version.** The three walks in one block, with the output printed from the three lists.

{{code: TR-01/orders.contest.cpp region=snippet}}

### Example problem E2: rebuild from preorder and inorder

> **Problem.** A binary tree has `n` nodes with distinct labels `1 … n`. You are given its preorder and its inorder. Print its postorder.
>
> Limits: `1 <= n <= 10^5`.
>
> Sample input: `7`, then `1 2 4 5 3 6 7`, then `4 2 5 1 6 3 7`. Sample output: `4 5 2 6 7 3 1`.

The root is 1. In the inorder it has three labels on its left and three on its right, so the left subtree has `2 4 5` in preorder and `4 2 5` in inorder, and the right subtree has `3 6 7` and `6 3 7`. Repeating the split gives a complete tree, and the postorder is `4 5 2 6 7 3 1`.

**Plan.**
1. **Store** for every label its position in the inorder.
2. **Recurse** on ranges: the root is the first preorder label, and its position gives the size of the left part.
3. **Append** the root after both halves, which gives the postorder.

{{code: TR-01/rebuild.teach.cpp region=solve}}

The teaching version is recursive, which is simple and safe for trees up to a few thousand levels deep. The contest version uses a stack, so that a chain of 100000 nodes does not matter.

The program was compared with a slow one that finds the root in the inorder by a plain linear search and cuts out copies of the lists at every step. The random inputs have 1 to 9 nodes. The labels are shuffled, the shape is built as in the first problem, and the program computes the preorder and the inorder of this tree to give as input. The hand-made inputs include one node, two nodes with the child on the left and with the child on the right, chains of three to the left and to the right, the complete tree of seven, and a six-node tree whose root is 3.

**Cost.** `O(n)` with the position table.

**Contest version.** One pass over the preorder with a stack, which builds the children, followed by an iterative postorder.

{{code: TR-01/rebuild.contest.cpp region=snippet}}

In the contest version the stack holds the nodes that may still receive a child. For each new preorder label, pop the top of the stack while it equals the next inorder label: such a node has nothing more on its left. If something was popped, the new label is the right child of the last node popped. If nothing was popped, it is the left child of the node on top. Then push the new label.

### Where the picture breaks

> [!picture] A museum has a floor plan
> The tour is easy to follow on paper. A program has a few more things to handle.
>
> | The museum says | The program must also handle |
> |---|---|
> | each room has a left and a right door | the input gives children by number and uses 0 for "no door"; the root is not always node 1 in other statements |
> | you can see the whole plan | a program sees only lists of numbers; rebuilding needs distinct labels |
> | the wings are small | a chain of 100000 rooms makes the recursive walk 100000 calls deep |
> | any two lists describe some museum | a pair of lists can be invalid (a preorder and inorder with different labels); the rebuild assumes valid input |
> | the tour order is the only thing that matters | for search trees, the inorder gives the keys in sorted order, which is why this order matters |

### Mistakes and misconceptions

> [!watch] Pushing left before right in the preorder
> The stack hands back the last item pushed. To take the left child first, it must be pushed last. Reversing this gives a mirrored tree.

> [!watch] Forgetting to go right in the inorder
> After a node is listed, the walk moves to its right child, which may be 0. If the line `v = right[v]` is missing, the loop stops early or lists nodes twice.

> [!watch] Reversing the wrong list for the postorder
> The trick needs the mirrored preorder (node, right, left) before the reversal. Reversing an ordinary preorder gives (right, left, node), which is not the postorder.

> [!watch] Using the wrong size for the left part
> The left subtree has `where[root] - inLo` labels. Using the position without subtracting the start of the range works only for the first call.

> [!watch] Trying to rebuild from preorder and postorder
> The two orders leave the side of a single child unknown. Without the inorder, or an extra rule such as "every node has zero or two children", the tree is not determined.

> [!watch] Recursion on a chain
> A search tree built from sorted numbers is a chain of 200,000 vertices. A recursive walk opens as many calls and crashes, although it runs well on balanced trees. Use your own stack in a vector.

> [!watch] Rebuilding from two orders that do not fit together
> Preorder `1 2 3` and inorder `3 1 2`: 1 is the root, 3 stands on the left, 2 on the right. But then the preorder would be `1 3 2`. A program without a check builds something, or reads outside the array. If the input may be wrong, compute the orders of the result again, and compare.

### Check yourself

**1. Three orders.** A root 1 has a left child 2 and a right child 3, and nothing else. What are the three orders?

<details class="answer">
<summary>Show answer</summary>

Preorder `1 2 3`, inorder `2 1 3`, postorder `2 3 1`.

</details>

**2. Where the root is.** In which position of each order does the root appear?

<details class="answer">
<summary>Show answer</summary>

First in the preorder, last in the postorder. In the inorder it sits after the whole left subtree, so at position `size(left) + 1`.

</details>

**3. Ambiguity.** Give two different binary trees with the same preorder and the same postorder.

<details class="answer">
<summary>Show answer</summary>

A root 1 with only a left child 2, and a root 1 with only a right child 2. Both have preorder `1 2` and postorder `2 1`. Their inorders differ: `2 1` and `1 2`.

</details>

**4. Counting shapes.** How many different binary trees have exactly 3 nodes?

<details class="answer">
<summary>Show answer</summary>

Five. The root takes one node, and the other two are split between the left and right subtrees as 2 and 0 (2 shapes), 1 and 1 (1 shape) or 0 and 2 (2 shapes): `2 + 1 + 2 = 5`. The run table lists 5 shapes for `n = 3`.

</details>

**5. Rebuild.** The preorder is `1 2 3` and the inorder is `3 2 1`. Describe the tree.

<details class="answer">
<summary>Show answer</summary>

The root is 1. In the inorder, 1 is last, so everything is in the left subtree. In that subtree the root is 2 (next in preorder), and 3 is before it in the inorder, so 3 is its left child. A chain going left: 1, then 2, then 3.

</details>

**6. Spot the bug.** An inorder loop is written `while (v) { stack.push_back(v); v = left[v]; } v = stack.back(); stack.pop_back(); out.push_back(v);` and ends with `v = left[v]` instead of `v = right[v]`. What happens?

<details class="answer">
<summary>Show answer</summary>

After listing `v`, the walk goes to its left child again, which was already handled. It pushes the same nodes a second time, and the output contains repeats or the loop never ends. After a node is listed the walk must move to the right child.

</details>

### Variants and extensions

- **Binary search trees.** If every node holds a key larger than all keys in its left subtree and smaller than all keys in its right subtree, the inorder is the sorted order of the keys.
- **Expression trees.** A node holds an operator, and its children are the operands. Postorder gives the order for a stack calculator, and preorder gives prefix notation.
- **Level order.** A breadth-first walk with a queue lists the tree level by level, which is a fourth walk ([[GR-02.04]]).
- **Serialising a tree.** To save a tree you can write its preorder with a marker for each empty child; the shape can then be rebuilt without the inorder.
- **Euler tour.** Recording a node on entering and leaving gives the intervals that make subtree queries possible ([[TR-04]]).

### What to practise next

- Finish this topic with the Practice pack at the end of the article.
- Go on to [[TR-02]] for dynamic programming on trees, which builds on the two-pass skeleton of this topic.
- Write the preorder, inorder and postorder of a complete binary tree of 15 nodes and check that the inorder of a binary search tree built from them is sorted.

### Quick recap

- A binary tree has at most two children per node, a left and a right one.
- Preorder lists node, left, right; inorder lists left, node, right; postorder lists left, right, node.
- Each walk has an explicit-stack version: preorder pushes right then left; inorder dives left and then goes right; postorder reverses a mirrored preorder.
- Preorder with inorder, or postorder with inorder, fixes the tree (with distinct labels); preorder with postorder does not.
- The rebuild splits the inorder at the root, takes `k` labels from the preorder for the left part, and costs `O(n)` with a position table.
- Use an explicit stack when the tree can be a long chain.
