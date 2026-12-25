---
id: DS-21.04
title: "B-trees and B+trees"
level: L3
hard: true
prereqs: ["DS-21.02"]
cues: ["B-tree", "B+tree", "branching factor", "minimum degree", "page size", "node split", "node merge", "range scan", "leaf linked list", "database index"]
---

> [!story] Reading one full book shelf instead of walking 25 aisles
> In RAM, chasing a binary tree pointer costs ~50–100 ns. On an SSD or HDD, jumping to a random disk page costs **50,000–10,000,000 ns**—thousands of times slower! Once the storage engine already pays to read an entire **4 KB–16 KB page**, packing just 1 key per node wastes 99.8% of the trip. **B-trees** pack *hundreds* of keys into every page, collapsing a billion-key tree to **3 or 4 page reads**!

Bayer and McCreight introduced **B-trees** in 1972; virtually every relational database (PostgreSQL, MySQL InnoDB, SQLite, Oracle) and filesystem (ext4, NTFS, APFS, Btrfs) runs on B-trees or **B+trees**.

### B-tree invariants and exact height bound

Parameterised by **minimum degree $t \ge 2$** (so maximum branching factor $B = 2t$):
1. Every non-root node holds between **$t - 1$ and $2t - 1$ keys** (and between $t$ and $2t$ child pointers if internal).
2. The root holds between $1$ and $2t - 1$ keys (when non-empty).
3. **Every leaf sits at the exact same depth $h$!**

How tall can an $n$-key B-tree get? The sparsest B-tree has 1 key at the root, 2 children at depth 1, and $t$ children per internal node thereafter, giving at least $2t^{h-1}$ nodes at depth $h$, each holding $t - 1$ keys:

$$n \ge 1 + (t - 1)\sum_{i=0}^{h-1} 2 t^i = 2t^h - 1 \implies h \le \mathbf{\log_t\!\left(\frac{n + 1}{2}\right)}$$

Check real numbers for 16 KB InnoDB pages ($t \approx 500$):
- Height $h = 2$: up to $2 \cdot 500^2 \approx 500{,}000$ keys!
- Height $h = 3$: up to $2 \cdot 500^3 \approx \mathbf{250{,}000{,}000}$ keys!
- Height $h = 4$: up to **125 billion** keys — and the top 2 levels stay permanently pinned in RAM cache!

### Split, borrow and merge

- **Insert (proactive top-down split):** walk down to the target leaf. Whenever you encounter a **full** node ($2t - 1$ keys), **split** it into two nodes of $t - 1$ keys each and push the single **median key** up into its parent! (If the root splits, height grows by +1.)
- **Delete:** if removing a key would leave a node underfull ($< t - 1$ keys):
  1. **Borrow (rotate)** a key from an adjacent sibling with $\ge t$ keys (via the parent separator), OR
  2. **Merge** the underfull node with a sibling (both at $t - 1$ keys) plus the parent separator key into one full node of $2t - 1$ keys!

### B-tree vs B+tree (why databases choose B+trees)

| Feature | B-tree | **B+tree** |
|---|---|---|
| Where do row payloads/values live? | In **both** internal nodes and leaves | **Only in leaves!** (Internal nodes hold only separator keys + child pointers) |
| Internal branching factor | Smaller (values crowd out keys) | **Much larger** (pure keys → shorter tree, more fits in RAM!) |
| Range scan `WHERE k BETWEEN a AND b` | Must bounce up and down internal nodes | Binary-search leaf once, then walk **doubly-linked leaf list** sequentially! |
| Leaf split promotes median | *Moves* median up to parent | *Copies* separator key up (key remains in leaf!) |

> [!why] Why B-trees even win inside RAM
> Modern CPU caches fetch memory in **64-byte cache lines**. A red-black tree chases 25 random heap pointers (25 cache misses). An in-memory B-tree (like Rust's `std::collections::BTreeMap`, node width `B = 6` -> 11 keys per contiguous array node) shrinks pointer hops by $3\times$–$4\times$ and runs linear/SIMD scans inside one cache line!

> [!pause] Pause and check
> Suppose a B+tree has internal page size 4,096 bytes, 8-byte keys, and 8-byte child page IDs (so ~255 entries per internal page). Roughly how many leaf pages can a 3-level B+tree (root → level 1 → level 2 → leaves) address?

<details class="answer">
<summary>Answer</summary>

$255^3 \approx \mathbf{16.6\text{ million}}$ leaf pages! If each leaf holds 100 rows, that is **1.6 billion rows** reachable in just 3–4 page lookups (and usually only 1–2 SSD reads because the root and level 1 live in memory).
</details>
