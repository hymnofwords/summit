---
id: DB-08.02
title: "Key-value stores and LSM-trees"
level: L4
hard: true
prereqs: ["DB-04.02"]
cues: ["key-value store", "LSM-tree", "log-structured merge tree", "SSTable", "memtable", "write-ahead log", "Bloom filter", "compaction", "size-tiered compaction", "leveled compaction", "tombstone", "RUM conjecture"]
---

A **key-value store** offers the simplest possible data model: a giant persistent dictionary supporting `GET(k)`, `PUT(k, v)`, and `DELETE(k)` (plus ordered range scans `SCAN(k1, k2)` in sorted engines). Examples span in-memory caches (**Redis**), embedded storage libraries (**RocksDB**, **LevelDB**), and distributed cloud stores (**DynamoDB**, **etcd**).

### Why B+trees struggle on write-heavy workloads

In a B+tree, every random key insert modifies a scattered 8–16 KiB leaf page on disk (often rewriting an entire page + WAL entry to change 100 bytes). On SSDs and spinning disks alike, **random small updates amplify writes heavily**.

### The LSM-tree (Log-Structured Merge-Tree)

Popularized by Bigtable, Cassandra, RocksDB, and LevelDB, an **LSM-tree** replaces in-place page updates with **append-only sequential writes** merged asynchronously in the background:

```text
Write PUT(k, v)
   |
   +--> 1. Append to WAL on disk (crash durability, sequential!)
   +--> 2. Insert into MemTable (in-RAM sorted tree, e.g., red-black / skip list)

When MemTable fills up (~4-64 MiB):
   +--> Freeze it & flush sequentially as an immutable SSTable (Level 0)

Disk levels (sorted, immutable SSTables):
   L0: [SST] [SST] [SST]   (key ranges may overlap!)
   L1: [ a..f ][ g..m ][ n..z ]        (non-overlapping, larger)
   L2: [ a..c ][ d..f ][ g..j ] ...    (10x larger than L1)
```

An **SSTable** (*Sorted String Table*) is an immutable file of key-value pairs sorted by key, paired with a tiny sparse index block (e.g., every 4 KiB) pointing to byte offsets inside the file.

### Deletions use tombstones

Because SSTables are **immutable**, `DELETE(k)` cannot erase old copies sitting on disk! Instead, it writes a special **`TOMBSTONE`** marker for key `k`. Reads stop as soon as they see the tombstone (returning "not found"); actual bytes are reclaimed only later during background **compaction**.

### Reading from an LSM-tree (and Bloom filters!)

To serve `GET(k)`:
1. Check the active `MemTable` (and any frozen MemTables waiting to flush).
2. Check overlapping `L0` SSTables **newest to oldest**.
3. Check `L1`, `L2`, ... in order (at most *one* SSTable per level, found via binary search on min/max ranges).

Without help, missing keys would check *every* SSTable on disk! LSM engines therefore attach a compact in-RAM **Bloom filter** (probabilistic bit array with ~10 bits/key and ~1% false-positive rate) to every SSTable. Before opening an SSTable file, ask its Bloom filter: "Might `k` be here?" If **NO**, skip the disk read 100% safely!

### Compaction: Size-Tiered versus Leveled

Background **compaction** merge-sorts multiple SSTables together, keeping only the newest value per key and dropping old shadowed updates/tombstones:
- **Size-Tiered Compaction (STCS, e.g., Cassandra default):** merges several similarly sized SSTables into one bigger SSTable. Lower write amplification, **higher space usage** (needs up to 2× temporary free disk) and more overlapping files to check on reads.
- **Leveled Compaction (LCS, e.g., RocksDB / LevelDB default):** divides disk into exponentially growing levels ($L_1, L_2, \dots$, each $10\times$ larger than the previous) with **non-overlapping key ranges** inside each level. Tighter read latency and lower space overhead (~1.1×), at the cost of higher compaction write work.

> [!pause] Pause and check
> Why can a Bloom filter guarantee **zero false negatives** (never skipping an SSTable that actually contains key `k`) while still permitting rare false positives?
> <details class="answer">
> <summary>Reveal answer</summary>
> When inserting `k`, $h$ hash functions set $h$ bits to `1` in the bit array (and bits are never reset to `0`). If `k` was truly inserted, all $h$ of its bits *must* still be `1`. Thus finding even one `0` guarantees `k` is absent; finding all `1`s might happen by coincidence from other keys setting those same bits (false positive).
> </details>
