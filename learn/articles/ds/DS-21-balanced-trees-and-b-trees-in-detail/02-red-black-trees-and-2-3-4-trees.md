---
id: DS-21.02
title: "Red-black trees and 2-3-4 trees"
level: L3
hard: true
prereqs: ["DS-21.01"]
cues: ["red-black tree", "black-height", "2-3-4 tree", "isometry", "LLRB", "left-leaning red-black", "recoloring", "rotation bound"]
---

> [!story] The secret identity hiding behind red and black paint
> Textbooks introduce red-black trees with five mysterious painting rules that feel totally arbitrary. Here is the secret that makes every rule click in 10 seconds: a red-black tree is literally a **2-3-4 tree** (a perfectly balanced multi-way tree where every leaf sits at the exact same depth!) disguised as a binary tree by painting horizontal "glue" edges **red**.

### The five red-black invariants

Every node is coloured **Red** or **Black** (missing/null leaves count as Black `NIL` sentinels):
1. Every node is either Red or Black.
2. The **root** is Black.
3. Every `NIL` leaf is Black.
4. **No red-red parent/child:** a Red node has only Black children.
5. **Uniform black-height ($\mathrm{bh}$):** every root-to-`NIL` path contains the **exact same number of Black nodes**.

### Exact height bound: $h \le 2 \log_2(n + 1)$

By invariants 4 and 5:
- A subtree with black-height $b$ contains **at least $2^b - 1$ internal nodes** (easily proved by induction: merging two subtrees of black-height $b-1$ with a black root gives $\ge 1 + 2(2^{b-1}-1) = 2^b - 1$; a red root leaves $b$ unchanged).
- Therefore $n \ge 2^{\mathrm{bh}} - 1 \implies \mathrm{bh} \le \log_2(n + 1)$.
- Because no two Red nodes may be adjacent, *at most half* the nodes on any root-to-leaf path can be Red, so:
  $$h \le 2\,\mathrm{bh} \le \mathbf{2 \log_2(n + 1)}$$

(Slightly looser than AVL's $1.44\log_2 n$, yet still strictly $O(\log n)$!)

### The 2-3-4 tree isometry

Collapse every Red child upward into its Black parent:
- A Black node with 2 Black children = **2-node** (1 key, 2 subtrees).
- A Black node with 1 Red + 1 Black child = **3-node** (2 keys, 3 subtrees).
- A Black node with 2 Red children = **4-node** (3 keys, 4 subtrees).

Suddenly invariant 5 ("equal black-height") simply says **every leaf of the 2-3-4 tree is at the exact same depth!**

### Insertion cases (always insert new node as **Red**)

Inserting Red preserves invariant 5 automatically; only invariant 4 (red-red violation between node `z` and parent `p`, with grandparent `g` and uncle `u`) can break:
1. **Uncle `u` is Red** (splitting a full **4-node**!): **recolor** `p` and `u` Black, `g` Red, and move `z = g` up to continue fixing! *(Zero rotations!)*
2. **Uncle `u` is Black, `z` is inner child (triangle / LR or RL):** rotate `p` to straighten into an outer line → reduces to Case 3.
3. **Uncle `u` is Black, `z` is outer child (line / LL or RR):** rotate `g`, recolor `p` Black and `g` Red → **DONE!**

Notice the payoff: **at most 2 rotations per insert** (and **at most 3 rotations per delete**), compared to AVL's worst-case $O(\log n)$ rotations on delete! That makes red-black trees ideal for write-heavy kernel structures (Linux CFS scheduler, virtual memory VMAs), C++ `std::map`/`std::set`, and Java `TreeMap` (and `HashMap` bucket fallback!).

*(Robert Sedgewick's **Left-Leaning Red-Black (LLRB)** variant restricts Red children to lean **left** only, cutting implementation code roughly in half at a small constant cost in extra rotations during split/flip.)*

> [!pause] Pause and check
> Why does a new node always start **Red** rather than **Black** when inserted into a red-black tree?

<details class="answer">
<summary>Answer</summary>

Inserting a Black node would immediately increase the black-height of *one* root-to-leaf path, violating invariant 5 globally. Inserting a Red node preserves black-height everywhere and can at worst create a single local red-red violation (invariant 4), fixed easily by recolouring and at most 2 rotations.
</details>
