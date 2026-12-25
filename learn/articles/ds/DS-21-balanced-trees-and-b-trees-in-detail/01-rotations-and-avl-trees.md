---
id: DS-21.01
title: "Rotations and AVL trees"
level: L3
hard: false
prereqs: ["DS-04"]
cues: ["AVL tree", "tree rotation", "LL RR LR RL rotation", "balance factor", "Fibonacci height proof", "height-balanced BST"]
---

> [!story] Keeping a mobile balanced from the ceiling
> Hang two weights off a coat hanger: if the left side sinks two inches below the right side, shift the pivot one notch left. An **AVL tree** (Adelson-Velsky & Landis, 1962—the *very first* self-balancing BST!) enforces that rule at **every single node** in the tree simultaneously.

![Single right rotation in a balanced binary search tree preserving the in-order traversal A < x < B < y < C](img/overview.svg)

### Tree rotations preserve BST order in $O(1)$

A **rotation** rearranges 2 nodes and 3 subtrees (`A`, `B`, `C`) in $O(1)$ pointer updates while preserving the **exact same in-order sequence** (`A < x < B < y < C`):

```text
      y                        x
     / \    rightRotate(y)    / \
    x   C   ------------->   A   y
   / \      <-------------      / \
  A   B     leftRotate(x)      B   C
```

Notice the invariant: `A < x < B < y < C` holds identically before and after! Only the heights of `x` and `y` change.

### The AVL balance invariant and four rebalancing cases

Every node stores its `height` (empty child has height `0`, leaf has height `1`) and maintains **balance factor**:

$$\mathrm{bf}(u) = \mathrm{height}(u.\text{left}) - \mathrm{height}(u.\text{right}) \in \{-1, 0, +1\}$$

After inserting or deleting a key, walk back *up* the ancestor path updating heights. Whenever a node hits `bf = +2` or `-2`, apply one of four symmetric fixes:

| Imbalance at `z` | Heavy grandchild | Fix | Rotations |
|---|---|---|---|
| **LL** (`bf(z) = +2`, `bf(z.left) >= 0`) | Left-Left | `rightRotate(z)` | 1 |
| **RR** (`bf(z) = -2`, `bf(z.right) <= 0`) | Right-Right | `leftRotate(z)` | 1 |
| **LR** (`bf(z) = +2`, `bf(z.left) < 0`) | Left-Right | `leftRotate(z.left)`, then `rightRotate(z)` | 2 |
| **RL** (`bf(z) = -2`, `bf(z.right) > 0`) | Right-Left | `rightRotate(z.right)`, then `leftRotate(z)` | 2 |

On **insert**, the *first* rebalance stops height growth completely (so **at most 1 single or double rotation** per insert!). On **delete**, shortening a subtree can trigger imbalance further up—so up to **$O(\log n)$ rotations** may propagate to the root.

### Exact Fibonacci height bound proof

What is the *sparsest* (fewest nodes) AVL tree of height $h$? Let $N(h)$ be the minimum number of nodes in an AVL tree of height $h$:
- $N(0) = 0$, $N(1) = 1$, $N(2) = 2$.
- To minimise nodes while forcing height $h$, attach a minimum tree of height $h - 1$ on one side and $h - 2$ on the other:
  $$N(h) = 1 + N(h - 1) + N(h - 2)$$
- Add $1$ to both sides: $N(h) + 1 = (N(h-1)+1) + (N(h-2)+1)$, which is the **Fibonacci recurrence**! Specifically, $N(h) = F_{h+2} - 1$.
- Using Binet's bound $F_{h+2} \ge \frac{\varphi^{h+2}}{\sqrt{5}}$ where $\varphi = \frac{1+\sqrt{5}}{2} \approx 1.618$:
  $$n + 1 \ge \frac{\varphi^{h+2}}{\sqrt{5}} \implies h < \frac{\log_2(n + 2)}{\log_2 \varphi} \approx \mathbf{1.4404 \log_2(n + 2)}$$

For $n = 1{,}000{,}000$ keys, an AVL tree is guaranteed height **at most 28** (compared to a perfect binary tree's 20)!

> [!pause] Pause and check
> Suppose we insert `30`, then `10`, then `20` into an empty AVL tree. Which rotation case triggers at the root `30`, and what is the resulting tree?

<details class="answer">
<summary>Answer</summary>

**LR case** (`bf(30) = +2`, `bf(10) = -1`). First `leftRotate(10)` makes `20` the left child of `30` (with `10` as left child of `20`). Then `rightRotate(30)` yields balanced root `20` with children `10` (left) and `30` (right).
</details>
