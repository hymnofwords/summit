---
id: DS-21.03
title: "Treaps and splay trees"
level: L3
hard: false
prereqs: ["DS-21.01"]
cues: ["treap", "randomized BST", "split and merge", "splay tree", "zig", "zig-zig", "zig-zag", "amortized O(log n)", "working-set property", "dynamic optimality"]
---

> [!story] Skipping balance rules via dice or recency
> AVL and red-black trees spend pages of code tracking heights or colours. Two brilliant alternatives throw away all balance bookkeeping: **treaps** flip random coins (assigning random heap priorities so the tree *looks like a randomly inserted BST*!), while **splay trees** ruthlessly drag every accessed key straight to the root—turning hot keys into $O(1)$ hits while guaranteeing amortized $O(\log n)$!

### 1. Randomized Treaps (`tree` + `heap`)

Each node stores a BST `key` and a uniformly random `priority` (e.g. random 64-bit int). The tree satisfies two invariants simultaneously:
- **BST order** on `key` (left `<` node `<` right)
- **Max-heap (or min-heap) order** on `priority` (parent `priority` $\ge$ children's priorities)

Because the structure is *uniquely determined* by sorting keys in priority order (identical to inserting keys in random permutation order!), the expected height is **$\approx 2 \ln n$**, and all operations run in **expected $O(\log n)$** with zero adversarial input able to break it!

Better still, **all** treap operations reduce to two tiny ~8-line primitives (covered with full templates in [[DS-15]]):
- **`split(T, k)`:** partitions `T` into `(L, R)` where all keys in `L <= k` and all keys in `R > k`.
- **`merge(L, R)`:** joins two trees where `max(L) <= min(R)` by picking the higher-priority root!

### 2. Splay trees (Sleator & Tarjan, 1985)

A **splay tree** stores **zero balance bits**—not even a colour or priority! Every time you access (search, insert, or delete) node `x`, you **splay `x` all the way to the root** using three local rotation cases:

1. **Zig** (`x`'s parent `p` is the root): 1 single rotation bringing `x` to the root.
2. **Zig-Zig** (`x` and `p` are both *left* children, or both *right* children): rotate **grandparent `g` first**, *then* rotate parent `p`!
   - *(Crucial! Rotating `p` first instead of `g` does NOT achieve amortized $O(\log n)$!)*
3. **Zig-Zag** (`x` and `p` go opposite directions—LR or RL): rotate **`p` first**, then rotate **`g`** (identical to AVL's double rotation!).

```text
Zig-zig (both left):       g                p                x
                          / \              / \              / \
                         p   D   --->     x   g    --->    A   p
                        / \      rot(g)  / \ / \   rot(p)     / \
                       x   C            A  B C  D            B   g
                      / \                                       / \
                     A   B                                     C   D
```

### Amortized analysis and the working-set property

A single splay access can take $O(n)$ worst-case time (say, walking down a chain). Yet using the **potential method** $\Phi = \sum_{u} \lfloor \log_2 \text{size}(u) \rfloor$, Sleator and Tarjan proved the **Access Lemma**:
- Any sequence of $m$ operations on an $n$-node splay tree takes **$O((m + n) \log n)$ total time**—i.e. **amortized $O(\log n)$** per operation!
- **Static optimality:** total cost matches the *optimal static BST* for any fixed access frequency distribution (within a constant factor)!
- **Working-set property:** accessing an item last touched $t$ operations ago takes amortized **$O(\log t)$** time! Hot recently-used keys automatically float near the root.
- **Sequential access theorem:** scanning keys `1, 2, ..., n` in sorted order takes only **$O(n)$ total time** ($O(1)$ amortized per key!).

> [!watch] Watch out: when NOT to use splay trees
> Splay trees **mutate pointers on every read**, which breaks lock-free concurrent readers and hurts multi-threaded CPU caches! Also, avoid them for strict real-time latency SLAs where one $O(n)$ spike is unacceptable. They shine in single-threaded adaptive workloads (GCC symbol lookups, Windows virtual-memory trees, Link-Cut Trees in [[DS-18]]).

> [!pause] Pause and check
> Why does the **zig-zig** step rotate the **grandparent `g` first** instead of naively calling `zig(x)` twice?

<details class="answer">
<summary>Answer</summary>

Rotating `g` first halves the depths of *other* deep nodes along the path (causing the potential function $\Phi = \sum \log s(u)$ to drop sharply enough to pay for the traversal). Naive repeated single rotations leave the chain almost intact, allowing an alternating access sequence to cost $\Theta(n)$ per operation forever!
</details>
