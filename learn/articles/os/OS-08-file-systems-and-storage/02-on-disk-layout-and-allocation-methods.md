---
id: OS-08.02
title: "On-disk layout, inodes, allocation methods and extents"
level: L3
hard: false
prereqs: ["OS-08.01"]
cues: ["superblock", "inode bitmap", "data bitmap", "inode table", "contiguous allocation", "linked allocation", "FAT", "indexed allocation", "indirect pointers", "max file size", "extents"]
---

> [!story] How to track where chapters live inside a warehouse
> Store a single tiny **manifest (`superblock`)** on shelf 0 describing the warehouse size, a checklist of free rooms (**bitmaps**), a card catalog (**inode table**), and shelves holding actual boxes (**data blocks**). Now finding byte `500,000` of a movie doesn't require scanning the warehouse—just divide by 4,096 and follow one card!

A classic Unix-style disk partition (**vsfs**, `ext2`/`ext3`/`ext4` block groups) looks like this:

```text
+------------+--------------+-------------+------------------+-------------------------+
| Superblock | Inode Bitmap | Data Bitmap |   Inode Table    |       Data Blocks       |
| (metadata) | (1 bit/inode)| (1 bit/blk) | (fixed array of  | (file contents & dirs)  |
|            |              |             |  128/256B inodes)|                         |
+------------+--------------+-------------+------------------+-------------------------+
```

- **Superblock**: magic number, filesystem version, block size, total blocks, total inodes, root inode number (replicated in backups in case sector 0 corrupts!).
- **Bitmaps**: one bit per inode/block (`0` = free, `1` = used) for fast allocation scans.
- **Inode table**: stores per-file metadata (size, UID/GID, mode/permissions, timestamps, `link_count`, and block pointers—**never** the filename!).

### Four block-allocation strategies

| Method | Structure | Random Access (`seek`) | External Frag? | Growth? | Example |
|---|---|---|---|---|---|
| **Contiguous** | `(start_block, length)` | **$O(1)$** (blazing!) | **Severe!** | Hard | CD-ROM / read-only ISOs |
| **Linked list** | Each block holds pointer to next | **$O(N)$** (painful!) | None | Easy | Old toy systems |
| **FAT** (File Allocation Table) | Linked list moved into one cached RAM table | Fast *in RAM* (still walks chain) | None | Easy | **FAT32 / exFAT** (USB sticks, SD cards) |
| **Indexed (inode)** | Per-file pointer array + indirect trees | **$O(1)$** (bounded depth!) | None | Easy | **Unix/Linux (`ext2/3/4`, UFS)** |

### Classic Unix inode: exact max file size calculation

Why not put 1,000 pointers directly inside every inode? Most files are tiny (< 16 KiB), so huge inodes would waste space! Unix uses a **skewed multi-level tree**:

```text
  inode:
    [ 12 direct pointers ] ---> 12 data blocks (fast O(1) for files <= 48 KiB!)
    [ 1 single indirect  ] ---> [1024 ptrs] ---> 1024 data blocks
    [ 1 double indirect  ] ---> [1024 ptrs] ---> [1024 ptrs] ---> 1024^2 data blocks
    [ 1 triple indirect  ] ---> [1024 ptrs] ---> [1024 ptrs] ---> [1024 ptrs] ---> 1024^3 blocks
```

#### Worked calculation: `block_size = 4 KiB`, `pointer_size = 4 bytes`

Pointers per indirect block:
$$P = \frac{4096}{4} = 1024 = 2^{10}$$

Count maximum addressable blocks:
- **Direct**: $12$ blocks = $48\text{ KiB}$
- **Single indirect**: $2^{10} = 1{,}024$ blocks = $4\text{ MiB}$
- **Double indirect**: $2^{20} = 1{,}048{,}576$ blocks = $4\text{ GiB}$
- **Triple indirect**: $2^{30} = 1{,}073{,}741{,}824$ blocks = $4\text{ TiB}$

Total maximum file size:
$$\approx 4\text{ TiB} + 4\text{ GiB} + 4\text{ MiB} + 48\text{ KiB} \approx \mathbf{4.004\text{ TiB}}$$

### Modern improvement: **extents** (`ext4`, `XFS`, `APFS`, `Btrfs`)

Listing 1,000,000 individual 4-byte block pointers for a 4 GiB contiguous video file wastes 4 MiB of metadata! An **extent** replaces thousands of pointers with a single tiny descriptor: **`(logical_offset, physical_start_block, length)`**—covering up to **128 MiB** in just 12 bytes (stored inside a compact **extent B-tree** inside the inode)!

### Common mistakes

> [!watch] Forgetting **sparse files**
> Calling `lseek(fd, 1_000_000_000)` and writing 1 byte allocates only **1 data block** (plus indirect pointers)—unwritten holes store `NULL` pointers, occupy **0 disk bytes**, and read back as zeroes!

> [!watch] Using `pointer_size = 4` when a problem specifies 8-byte (64-bit) block addresses
> With 8-byte pointers on 4 KiB blocks, $P = 4096 / 8 = 512 = 2^9$—changing double indirect from 4 GiB to 1 GiB and triple indirect from 4 TiB to **512 GiB**!

### Check yourself

<details class="answer">
<summary>Compute the max file size for `block_size = 2 KiB`, `ptr_size = 4 B`, `10 direct + 1 single + 1 double` (no triple indirect).</summary>

$P = 2048 / 4 = 512$ pointers/block.
- Direct: `10 × 2 KiB = 20 KiB`
- Single indirect: `512 × 2 KiB = 1 MiB`
- Double indirect: `512 × 512 × 2 KiB = 512 MiB`
Total = **`512 MiB + 1 MiB + 20 KiB`**.
</details>

<details class="answer">
<summary>How many disk block reads are needed to fetch **1 byte** at offset `100 MiB` from a cold inode (4 KiB blocks, 4 B ptrs, 12 direct)? (Assume inode already in RAM.)</summary>

`100 MiB` exceeds direct (`48 KiB`) and single indirect (`4 MiB`), so it lives in the **double indirect** tree! Reads needed: (1) double-indirect block, (2) leaf single-indirect block, (3) target data block = **3 block reads**.
</details>
