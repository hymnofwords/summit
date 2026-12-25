---
id: DB-04.02
title: "B-trees and B+trees"
level: L3
hard: true
prereqs: ["DB-04.01"]
cues: ["B-tree", "B+tree", "B+ tree", "branching factor", "fan-out", "page split", "page merge", "leaf linked list", "height of B+tree", "search algorithm", "fill factor"]
---

The **B-tree** (Bayer and McCreight, 1972) and its dominant database variant, the **B+tree**, are self-balancing multi-way search trees expressly designed for block-oriented storage.

### B-tree versus B+tree: one critical difference

- In a classic **B-tree**, every internal node *and* leaf node stores both keys and row payloads (or row pointers).
- In a **B+tree**, **internal nodes store only separator keys and child page pointers**. Every actual value / row pointer lives in the **leaf nodes**, and leaf nodes are linked left-to-right (usually doubly linked) in sorted key order.

Three huge advantages make B+trees the universal choice for relational indexes:
1. **Higher fan-out (shorter trees):** omitting row payloads from internal pages packs far more keys per 8–16 KiB page.
2. **Fast range scans:** to evaluate `BETWEEN 100 AND 500`, descend once to `100` and walk the leaf sibling pointers horizontally—no backtracking up internal nodes!
3. **Predictable latency:** every key lookup traverses the exact same root-to-leaf depth.

### Structure and invariants

Let **order** (maximum branching factor / children per node) be $M$. Every node corresponds to one disk page:
- Every non-root internal node has between $\lceil M/2 \rceil$ and $M$ child pointers (and $k$ pointers have $k - 1$ separator keys).
- Every non-root leaf has between $\lceil (M-1)/2 \rceil$ and $M - 1$ key/pointer entries.
- **All leaves sit at the exact same depth** $h$.

Therefore, with $N$ keys and effective fan-out $B$ (typically 200–1,000 for 8-byte integer keys on an 8–16 KiB page), the height is:

$$h = \lceil \log_B N \rceil$$

| entries $N$ | fan-out $B = 100$ | fan-out $B = 500$ |
|---|---|---|
| $10^4$ | 2 levels | 2 levels |
| $10^6$ | 3 levels | 2–3 levels |
| $10^8$ | 4 levels | 3 levels |
| $10^{10}$ | 5 levels | 4 levels |

Because the root and level-1 pages are touched on every single lookup, they stay pinned in the buffer pool. A 3-level lookup among 100 million rows usually causes **at most 1 physical disk read**!

### Search, insert (split), and delete (borrow/merge)

```pseudo
function bplus_search(root, target_key):
    node = root
    while node is not a leaf:
        // binary search inside the in-memory page
        i = first index where target_key < node.keys[i]  (or node.num_keys)
        node = fetch_page(node.children[i])
    return binary_search_entry(node, target_key)
```

- **Insert:** locate the target leaf. If there is room, insert in sorted order inside the page. If the leaf is full, **split** it into two half-full leaves, allocate a new sibling page, copy the right sibling's smallest key **up** into the parent (notice: *copied*, because all keys must remain in leaves!). If the parent is full, split upward recursively; splitting the root creates a new root and increases tree height by 1.
- **Delete:** remove the entry from the leaf. Many production DBMSs leave slightly underfull leaves (lazy deletion) to avoid expensive rebalance storms, merging or borrowing from a sibling only when a page becomes completely empty or falls below a threshold during background cleanup.

> [!watch] Sequential inserts vs random inserts
> Inserting strictly increasing keys (`1, 2, 3, ...`) always appends to the rightmost leaf, keeping pages ~100% packed and hot in cache. Inserting random keys (like UUIDv4) splits random leaves across the whole tree, producing ~50–69% average page fullness (fragmentation) and heavy random write I/O. Prefer monotonic keys (auto-increment `BIGINT` or time-ordered UUIDv7) for B+tree primary keys!

> [!pause] Pause and check
> Suppose a B+tree uses 16 KiB pages, 8-byte keys, and 8-byte child pointers (ignoring tiny header overhead). Roughly how large is the internal fan-out $B$, and how many leaf entries can a 3-level tree hold (assuming leaves hold 500 entries each)?
> <details class="answer">
> <summary>Reveal answer</summary>
> Each `(key, child_ptr)` slot takes 16 bytes, so $B \approx 16384 / 16 = 1024$ children per internal page. A 3-level tree (root $\to$ internal $\to$ leaf) holds up to $1024 \times 1024 = 1{,}048{,}576$ leaves, or roughly $5 \times 10^8$ (half a billion) entries!
> </details>
