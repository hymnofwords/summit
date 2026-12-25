---
id: OS-08.04
title: "Log-structured and flash-friendly filesystems"
level: L4
hard: true
prereqs: ["OS-08.03"]
cues: ["LFS", "log-structured filesystem", "imap", "inode map", "checkpoint region", "segment cleaning", "write amplification", "F2FS", "LSM-tree"]
---

> [!story] Writing only on the next blank page of a diary
> Instead of flipping back to erase and update pages scattered across a notebook (slow random seeks!), you **only ever write forward at the end** of the notebook. Every time a note changes, you write the updated page at the end and jot down its new page number in a tiny index card (**`imap`**). When the notebook fills up, a tidy helper copies the few still-valid pages out of messy old chapters into a fresh clean chapter and recycles the old ones!

As RAM grew large enough to serve **most reads straight from the page cache**, Mendel Rosenblum and John Ousterhout asked in 1991: *what if a filesystem optimised entirely for **sequential writes**?* The result was the **Log-Structured File System (LFS)**—whose exact idea now powers **every SSD FTL** ([[ARC-07.04]]), **F2FS**, **RocksDB/LSM-trees**, and **ZFS** write batching!

### How LFS turns random writes into sequential appends

1. **Buffer updates in RAM** until you accumulate a large contiguous **segment** (e.g., 1–4 MiB).
2. **Append the entire segment sequentially** to the tail of the disk log—containing updated data blocks, updated **inodes**, and updated **`imap` pieces**!
3. **Never overwrite anything in place!** Even modifying 1 byte writes a fresh data block **and** a fresh inode right behind it.

#### Finding inodes that keep moving: the `imap`

In `ext4`, inode #42 lives forever at a fixed disk address. In LFS, inode #42 **moves every time the file changes**!
- Solution: add **one level of indirection**, the **inode map (`imap`)**, mapping `inode_num -> latest_disk_addr`.
- Updated `imap` chunks are appended right into the log too!
- A tiny fixed **Checkpoint Region (`CR`)** at the start/end of disk (written atomically on intervals) stores pointers to the latest `imap` chunks—and the entire `imap` fits easily in RAM for $O(1)$ lookup!

### Segment cleaning (garbage collection)

Appending forever eventually consumes the whole disk with **dead (superseded)** versions of overwritten files. Periodically, the **cleaner** reads several partially stale segments, uses each segment's **summary block** to check whether each block is still live (does its inode still point here?), **copies live blocks** into a fresh clean segment, and marks the old segments free!

**The fundamental cost**:
- If a segment is **90% dead**, cleaning reads 1 segment and writes only 0.1 segment (cheap!).
- If a disk is **95% full** with mostly **live** data, cleaning copies 0.9+ segments just to free 0.1 (**severe write amplification!**)—the *exact same* mechanism behind SSD slowdowns near 100% full ([[ARC-07.04]])!

### Modern descendants

- **F2FS (Flash-Friendly File System)**: Linux filesystem explicitly tuned for NAND flash's page/erase-block geometry, separating "hot" frequently overwritten metadata from "cold" static files so cleaners don't mix them together!
- **LSM-trees** (RocksDB, LevelDB, Cassandra, ScyllaDB): database storage engines applying the exact same append-only log + background compaction philosophy!

### Common mistakes

> [!watch] Assuming LFS eliminates all random reads
> If the working set exceeds RAM cache, reading a file that was overwritten piecewise over time can trigger scattered reads across old log segments (unless read-ahead or cleaning groups files together).

> [!watch] Forgetting **why** LFS needed the `imap`
> Without the `imap`, changing one block in a file would create a new inode, forcing you to update the parent directory's inode, *its* parent's inode, all the way up to `/` (**wandering trees**!). The `imap` stops the ripple immediately at one hop!

### Check yourself

<details class="answer">
<summary>How does an LFS cleaner determine in seconds whether block `B` inside an old segment is still "live" (not superseded) without scanning the entire disk?</summary>

Each segment stores a compact **segment summary** recording `(inode_num, block_offset)` for every block inside it. The cleaner checks the current `imap[inode_num]` and verifies whether that file's inode still points to `B`'s disk address!
</details>

<details class="answer">
<summary>Why does separating "hot" (frequently updated) data from "cold" (rarely updated) data drastically improve LFS and SSD garbage collection?</summary>

Hot segments quickly turn almost 100% stale (free to erase with zero live copies!). Cold segments stay nearly 100% live and never need to be rewritten. Mixing them forces the cleaner to repeatedly copy cold live data every time a hot byte nearby changes!
</details>
