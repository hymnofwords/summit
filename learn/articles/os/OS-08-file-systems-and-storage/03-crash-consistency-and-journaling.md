---
id: OS-08.03
title: "Crash consistency, journaling and copy-on-write filesystems"
level: L4
hard: true
prereqs: ["OS-08.02"]
cues: ["crash consistency", "fsck", "journaling", "write-ahead log", "WAL", "metadata journaling", "data journaling", "ordered mode", "checkpointing", "fsync", "atomic rename", "copy-on-write filesystem", "ZFS", "Btrfs"]
---

> [!story] Updating three accounting ledgers during a blackout
> Appending 4 KiB to a file updates **three separate disk blocks**: the **inode**, the **data bitmap**, and the **new data block**. If the power cord trips after only *one* of those writes lands, the bitmap marks a block used that no file points to (**space leak**), or the inode points to an old user's deleted garbage (**security breach & corruption**!).

Disks write one block at a time and aggressively reorder writes for speed. **Crash consistency** guarantees that after a sudden power loss, the filesystem stays internally consistent—never leaking secrets, never pointing into freed space, never losing committed transactions.

### Approach 1: `fsck` (File System Checker — legacy)

Early filesystems (`ext2`) wrote blocks in place and ran `fsck` after a crash to scan the *entire disk* checking bitmaps, inodes, and links.
- **Why it lost**: scanning a 20 TiB array takes **hours**, and `fsck` cannot recover corrupted user data—it only repairs structural sanity!

### Approach 2: Journaling / Write-Ahead Logging (WAL — `ext3`, `ext4`, `XFS`, `NTFS`)

Before modifying the real inode/bitmap blocks in place, record the intended update sequentially inside a dedicated **journal (circular log)**!

```text
  1. Journal Write : write [ TxBegin | Inode' | Bitmap' | Data? ] to journal
  2. Journal Commit: wait (barrier/flush!), then write [ TxEnd (commit block) ]!
  3. Checkpoint    : copy Inode' & Bitmap' (and Data) to final home locations on disk
  4. Free          : mark journal transaction done (safe to reuse log space)
```

**Crash recovery** now takes **seconds** (not hours!):
- **Crash *before* `TxEnd` lands**: transaction is incomplete $\implies$ **ignore it!** Real filesystem on disk is untouched!
- **Crash *after* `TxEnd` lands**: transaction is committed $\implies$ **replay** it idempotently from the journal into final home locations!

#### Three journaling modes

| Mode | What goes into the journal? | Safety / Consistency | Write Speed |
|---|---|---|---|
| **Data journaling** (`journal`) | Metadata **and** file data | Strongest (no garbage data ever!) | Slowest (**writes all data twice!**) |
| **Ordered metadata** (`ordered`, **ext4 default**) | Metadata only — **after** data blocks flush to disk first! | Strong (metadata never points to unwritten garbage!) | **Fast** (data written once!) |
| **Writeback metadata** (`writeback`) | Metadata only (no ordering vs data!) | Structural OK, yet file can hold **stale garbage** after crash! | Fastest |

### Approach 3: Copy-on-Write (CoW) Trees (`ZFS`, `Btrfs`, `APFS`)

Instead of writing twice (journal + checkpoint), **never overwrite live blocks in place!**
1. Write modified data block and *every modified parent node up to the root* into **fresh unused disk space**.
2. Compute checksums along the way (detecting **silent bit rot**!).
3. Once all new blocks sit safely on disk, atomically flip the **single superblock/root pointer** (`uberblock`)!

Bonus superpowers come **nearly free**: instant **O(1) snapshots** (just keep pointing at the old root!), end-to-end **checksumming**, and seamless rollback! *(Trade-off: fragmentation on random overwrites and more complex free-space tracking.)*

### How applications achieve safe durable file updates

Never overwrite a critical config file in place (`open(path, "w")`)! Follow the atomic replace recipe:
1. Write new contents to `path.tmp` (in the **same directory/filesystem**).
2. Call `fsync(tmp_fd)` so bytes and metadata hit durable storage.
3. Call `rename("path.tmp", "path")` (atomic POSIX directory swap!).
4. Call `fsync(dir_fd)` so the directory entry swap itself is durable!

### Common mistakes

> [!watch] Writing `TxBegin`, metadata, and `TxEnd` in one batch without a write barrier
> Drives and OS schedulers reorder writes! If `TxEnd` hits the platter *before* `Inode'`, recovery replays corrupt garbage as a "committed" transaction!

> [!watch] Skipping `fsync()` before `rename()`
> On an `ordered` or CoW filesystem, crashing after `rename()` without `fsync(tmp)` can leave an empty **0-byte file** replacing your good old config!

### Check yourself

<details class="answer">
<summary>In `ext4`'s default `ordered` journaling mode, why must the new **data block** hit disk *before* the metadata commit block `TxEnd`?</summary>

Otherwise, after a crash, replaying the committed metadata would point the inode at a disk block that still held old deleted bytes (possibly belonging to another user's private file!).
</details>

<details class="answer">
<summary>Why are snapshots essentially free in `ZFS` and `Btrfs` compared to `ext4`?</summary>

Because CoW never overwrites existing blocks—creating a snapshot simply pins the current tree root pointer! Subsequent writes allocate new blocks and copy only the modified tree path, leaving the snapshot untouched.
</details>
