---
id: DS-21.05
title: "LSM-trees and choosing the right index"
level: L3
hard: false
prereqs: ["DS-21.04"]
cues: ["LSM-tree", "Log-Structured Merge-Tree", "SSTable", "memtable", "WAL", "compaction", "write amplification", "read amplification", "space amplification", "RUM conjecture"]
---

> [!story] Jotting notes on a scratch pad vs rewriting an encyclopedia
> Every time you insert a random key into a B+tree on disk, you must read a 16 KB page, modify 100 bytes, and rewrite the entire 16 KB page (plus WAL!). **LSM-trees** refuse random updates: jot every write sequentially into memory and an append-only log, flush sorted immutable files to disk when full, and merge them gently in the background.

### Anatomy of an LSM-tree (RocksDB, LevelDB, Cassandra, Pebble)

1. **Write path (blazing sequential speed!):**
   - Append the mutation (including **tombstones** for deletes!) sequentially to an on-disk **Write-Ahead Log (WAL)** for crash durability.
   - Insert into an in-memory sorted **memtable** (usually a skip list or red-black tree).
   - Return `OK` immediately—zero random disk seeks!
2. **Flush:** when the memtable reaches a threshold (e.g. 64 MB), freeze it and write it sequentially to disk as an immutable, sorted **SSTable** (Sorted String Table) in Level 0—paired with a sparse block index and a **Bloom filter** ([[DS-22.01]]).
3. **Read path:** check the active memtable → frozen memtables → Level 0 SSTables (newest first, as ranges can overlap!) → Levels 1, 2, ... (non-overlapping sorted runs, binary-searched per level). **Bloom filters** skip ~99% of SSTables that definitely do not contain the key!
4. **Compaction:** background threads periodically **merge-sort** overlapping SSTables into larger levels below, deduplicating overwritten keys and dropping expired tombstones.

### The RUM conjecture (Read, Update/Write, Memory/Space)

Athanassoulis et al. (2016) articulated the fundamental storage-engine trade-off: **no index structure can simultaneously minimise all three overheads**:

| Metric | Definition | B+tree (in-place update) | LSM-tree (append + compact) |
|---|---|---|---|
| **Write amplification** | Disk bytes written ÷ logical bytes inserted | **Higher** (rewrites whole 16 KB page per random insert) | **Lower** (sequential flushes; leveled vs tiered compaction tunes this) |
| **Read amplification** | Disk reads per point lookup | **Lower** (1 path down fixed height) | **Higher** (checks memtable + multiple levels; Bloom filters soften!) |
| **Space amplification** | Disk size ÷ logical dataset size | ~1.3–1.5× (internal page slack from splits) | **Lower** after compaction (1.1× for leveled; higher for tiered/stale overwrites) |

### Compaction strategies inside LSM-trees

- **Size-tiered compaction** (Cassandra): merges similarly-sized SSTables → *lowest* write amplification, higher read/space amplification.
- **Leveled compaction** (RocksDB / LevelDB default): Level $i$ is $10\times$ larger than Level $i-1$ with **strictly non-overlapping key ranges** → *better* reads and tighter space amplification, higher write amplification.

### Practical decision table: choosing your structure

| Scenario | Best choice |
|---|---|
| Unordered key-value lookup in RAM | Hash table (SwissTable / Robin Hood, [[DS-20]]) |
| Ordered map in RAM (heavy reads & iteration) | B-tree (`BTreeMap`) or AVL tree |
| Ordered map in RAM (heavy random inserts/deletes) | Red-black tree |
| Dynamic sequence / order statistics / split-merge | Treap ([[DS-15]], [[DS-21.03]]) |
| Skewed hot working set (single-threaded) | Splay tree |
| General OLTP database on SSD (reads + updates + ranges) | **B+tree** |
| Write-heavy logs, metrics, time-series, KV store | **LSM-tree** (with Bloom filters!) |

> [!pause] Pause and check
> How does an LSM-tree delete a key if all existing SSTables on disk are **immutable**?

<details class="answer">
<summary>Answer</summary>

It writes a special **tombstone** marker record for that key into the memtable/WAL. Reads stop and return `NOT_FOUND` the instant they hit the newer tombstone (before seeing older versions in lower levels). Eventually, background **compaction** merges the tombstone with the older entry and discards both permanently.
</details>
