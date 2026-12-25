---
id: DB-04.01
title: "Storage pages and why scans are slow"
level: L2
hard: false
prereqs: ["DB-01", "ARC-01"]
cues: ["disk page", "slotted page", "heap file", "buffer pool", "sequential scan", "random IO", "page cache", "dirty page", "clock eviction", "LRU", "tuple ID", "RID", "CTID"]
---

To understand why database indexes are shaped the way they are—wide, shallow trees instead of binary search trees—you have to start with how databases talk to disks.

![B+Tree index structure with a root node, internal routing nodes, and horizontally linked leaf pages holding sorted keys and row pointers, highlighting the 3-page lookup path for key 48.](img/overview.svg)

### Everything moves in fixed-size pages

Operating systems and SSDs do not read a single 40-byte row from storage. Databases divide every table file (often called a **heap file**) into fixed-size blocks called **pages** (commonly 4 KiB in SQLite, 8 KiB in PostgreSQL, 16 KiB in MySQL InnoDB).

When a query needs one row inside page #412, the engine must fetch the entire 8 KiB page into memory. Reading 100 bytes costs roughly the same as reading 8,192 bytes.

Inside a heap page, most relational engines use a **slotted page** layout:

```text
+------------------------------------------------------------+
| Page Header (LSN, free space ptr, slot count)              |
+------------------------------------------------------------+
| Slot 0 -> offset | Slot 1 -> offset | Slot 2 -> offset ... |
|                     --- free space ---                     |
| ... [Tuple 2]   [Tuple 1]   [Tuple 0]   (grows backward)   |
+------------------------------------------------------------+
```

Because each row is addressed by a **`(page_id, slot_index)`** tuple identifier (called `RID`, or `ctid` in PostgreSQL), the database can compact free space *inside* a page without invalidating any external index pointers pointing to that slot!

### The buffer pool: RAM as a staging area

Reading from RAM takes ~100 nanoseconds; an NVMe SSD read takes ~50–100 microseconds (~1,000× slower); a spinning hard disk seek takes ~5–10 milliseconds (~100,000× slower). Therefore, DBMS engines manage a dedicated RAM cache called the **buffer pool** containing fixed-size page frames:

- When a page is requested and is already in RAM (**buffer hit**), zero disk I/O occurs.
- When missing (**buffer miss**), the engine picks a victim frame (using Clock, LRU-K, or 2Q eviction—*not* naive LRU, because one sequential scan would evict hot index pages!), flushes it if marked **dirty** (modified), and reads the needed page from disk.
- Pages currently in use are **pinned** so they cannot be evicted mid-operation.

> [!why] Why binary search trees fail on disk
> A balanced binary tree (like an AVL or red-black tree) holding $N = 10^8$ keys has height $\log_2(10^8) \approx 27$. If each node sits on a separate disk page, one lookup requires 27 random page reads! Grouping hundreds of keys into a single page reduces tree height from 27 down to **3 or 4**.

### Sequential scans versus random index lookups

Suppose a table holds 10 million rows (~100 bytes each = 1 GiB $\approx$ 131,072 pages of 8 KiB).

- A **sequential scan** reads all 131,072 pages in order. On modern SSDs delivering 1–3 GiB/s sequentially, that still takes hundreds of milliseconds to seconds—and pollutes the buffer pool.
- A point lookup via an index reads 3–4 pages (and only 1 if upper levels are cached), taking **under 0.2 milliseconds**.

Yet there is a **crossover point**: if a query matches 30% of rows spread uniformly across every page, following index pointers fetches almost every table page *randomly* (plus reading the index itself!). In that regime, a sequential scan wins easily.

> [!pause] Pause and check
> Why do databases prefer eviction policies like Clock or LRU-2 over plain LRU in the buffer pool?
> <details class="answer">
> <summary>Reveal answer</summary>
> Plain LRU suffers from **sequential flooding**: a single large table scan reads thousands of cold pages once, pushing frequently reused hot index root pages and active working-set pages out of RAM. Policies like LRU-2 or Clock-Pro distinguish pages accessed repeatedly from pages touched only once during a scan.
> </details>
