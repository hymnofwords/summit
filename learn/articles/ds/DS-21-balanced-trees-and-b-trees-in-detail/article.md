## The 60-second version

An unbalanced Binary Search Tree degrades into an $O(n)$ linked list on sorted input. Balanced trees enforce local height or structural rules using $O(1)$ **rotations** (or node splits) to keep every operation logarithmic—in RAM or on disk.

- **AVL trees** keep every node's subtree heights within $\pm 1$ using LL/RR/LR/RL rotations—tightest height bound ($h < 1.44\log_2(n+2)$), fastest lookups, slightly more rotations on delete ([[DS-21.01]]).
- **Red-black trees** enforce 5 coloring invariants equivalent to a **2-3-4 tree**—slightly taller ($h \le 2\log_2(n+1)$), **at most 2 rotations on insert and 3 on delete**, making them the standard for `std::map`, Java `TreeMap`, and Linux kernels ([[DS-21.02]]).
- **Treaps** pair BST keys with random heap priorities for simple `split`/`merge` trees; **splay trees** move every accessed node to the root (zig, zig-zig, zig-zag), guaranteeing amortized $O(\log n)$ plus the **working-set property** ([[DS-21.03]]).
- **B-trees and B+trees** widen branching factor to fit an entire **4–16 KB page** per node—shrinking 100 million keys to height **3–4 disk/cache reads**, with B+tree linked leaves accelerating range scans ([[DS-21.04]]).
- **LSM-trees** turn random disk writes into sequential appends (memtable → WAL → immutable SSTables → compaction), trading read/space amplification for massive write throughput (the **RUM conjecture**) ([[DS-21.05]]).

## Use this when

**In-memory ordered map is read-heavy (rare mutations).** Prefer **AVL** (or cache-friendly in-memory B-tree like Rust `BTreeMap`!) ([[DS-21.01]], [[DS-21.04]]).

**In-memory ordered map sees heavy inserts and deletes.** **Red-black trees** bound structural rotations tightly ([[DS-21.02]]).

**You need order-statistic queries or fast repeated access to a small hot working set.** Randomized **treaps** (with subtree sizes) or **splay trees** excel ([[DS-21.03]], [[DS-15]]).

**You are indexing billions of rows on SSD/disk.** Choose **B+tree** for balanced read/write/range scans, or **LSM-tree** for write-heavy logging/time-series ingestion ([[DS-21.04]], [[DS-21.05]]).

**Not this topic:** basic heap/BST introductions are in [[DS-04]]; competitive-programming treap code templates are in [[DS-15]]; SQL query execution is in [[DB-01]].

## When you're stuck on a problem like this

1. **Draw the in-order sequence before and after a rotation.** A valid rotation *never* changes the sorted order of keys—only heights! ([[DS-21.01]])
2. **Understand red-black rules via 2-3-4 trees.** A red child simply glues onto its black parent to form a wider 3-node or 4-node ([[DS-21.02]]).
3. **Never skip the zig-zig rotation in a splay tree.** Doing two naive single rotations instead of zig-zig *breaks* amortized $O(\log n)$! ([[DS-21.03]])
4. **Match node size to memory hierarchy.** Even in RAM, B-trees with node width matching 1–4 cache lines (64–256 B) routinely beat red-black trees by 2–5× ([[DS-21.04]]).

### Three small cases

**Inserting `1, 2, 3, ..., 100000` into a plain BST crashes with stack overflow.** Height hits `100000`; adding AVL or RB balancing caps height at `17`–`34` ([[DS-21.01]], [[DS-21.02]]).

**A database B+tree stores 1 billion 8-byte keys in 16 KB pages.** With branching factor ~1,000, height is just $\lceil \log_{1000}(10^9) \rceil = 3$—meaning 3 page reads locate any key! ([[DS-21.04]])

**A time-series database saturates random IOPS updating secondary B+tree indexes.** Switching to an LSM-tree converts scattered page updates into sequential SSTable flushes ([[DS-21.05]]).

## Cheat card

| Structure | Height bound | Worst-case op | Strengths | Typical home |
|---|---|---|---|---|
| **AVL** | $< 1.44\log_2(n+2)$ | $O(\log n)$ | Strictest height, fast lookup | Read-heavy maps |
| **Red-Black** | $\le 2\log_2(n+1)$ | $O(\log n)$ | $\le 2$ ins / $\le 3$ del rotations | C++ `std::map`, Linux CFS/VMA |
| **Treap** | $O(\log n)$ expected | $O(\log n)$ exp. | Simple `split`/`merge`, aug stats | CP ordered sets ([[DS-15]]) |
| **Splay** | $O(n)$ worst | $O(\log n)$ amort. | Zero balance metadata, hot-key adaptive | GCC, caches, LCT ([[DS-18]]) |
| **B+tree** | $\le \log_t((n+1)/2)$ | $O(\log_B n)$ I/O | Page-aligned, linked leaf scans | PostgreSQL, MySQL InnoDB, SQLite |
| **LSM-tree** | $O(\log_k N)$ levels | Sequential writes | Huge write throughput, compression | RocksDB, Cassandra, LevelDB |

**The one sentence.** Balanced trees buy logarithmic worst-case performance through cheap local restructuring—and B+trees/LSM-trees reshape that same idea around cache lines, SSD pages, and sequential writes.
