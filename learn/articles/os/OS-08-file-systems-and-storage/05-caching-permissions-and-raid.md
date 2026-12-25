---
id: OS-08.05
title: "Page cache, POSIX permissions and RAID"
level: L3
hard: false
prereqs: ["OS-08.01", "ARC-07.04"]
cues: ["page cache", "writeback", "dirty pages", "POSIX permissions", "chmod", "rwx", "setuid", "sticky bit", "ACL", "RAID", "RAID 0", "RAID 1", "RAID 5", "RAID 6", "RAID 10", "write hole", "small write penalty"]
---

> [!story] Keeping spare keys and extra notebooks
> Every file system adds three practical layers on top of raw blocks: a **loading dock buffer (`page cache`)** so reads and writes run at RAM speed, **door locks (`rwx` permissions)** so Alice can't erase Bob's homework, and **backup drives (`RAID`)** so one dead hard drive doesn't wipe the company!

### 1. The Page Cache and dirty writeback

When you call `read()` or `write()`, the kernel hits the **page cache** (in RAM) first:
- **Reads**: served at DRAM speed on a cache hit (plus **read-ahead** automatically prefetches sequential blocks!).
- **Writes** (buffered I/O): bytes copy straight into a RAM page marked **dirty**, and `write()` returns immediately in microseconds! Background kernel threads (`pdflush`/`flush`) write dirty pages out to disk seconds later—coalescing many tiny writes and absorbing bursts.
- **Bypassing the cache**: databases managing their own buffer pools (like PostgreSQL/InnoDB/MySQL) sometimes open files with **`O_DIRECT`** to avoid double-caching and unpredictable kernel writeback stalls.

### 2. Unix / POSIX Permissions

Every inode stores 12 classic permission bits (octal, e.g., `0755` = `rwxr-xr-x`):
- **Three triads**: **Owner (`u`)**, **Group (`g`)**, **Others (`o`)** — each with `r` (`4`), `w` (`2`), `x` (`1`).
- **On directories**, meanings shift subtly:
  - `r`: list filenames (`ls`).
  - `w`: create/delete/rename entries inside (requires `x` too!).
  - `x`: **traverse / enter** the directory to reach files inside it!
- **Three special bits**:
  - **`setuid` (`4000`)**: executing this binary runs with the **file owner's** privileges (e.g., `/usr/bin/passwd` runs as `root` so users can update `/etc/shadow`).
  - **`setgid` (`2000`)**: runs with file group (or on directories, new files inherit parent directory's group!).
  - **`sticky bit` (`1000`)**: on shared dirs like `/tmp`, only the **file owner** (or dir owner/root) can delete or rename their own files!
- For richer rules (multiple specific users/groups), systems layer **POSIX ACLs** (`getfacl`/`setfacl`).

### 3. RAID (Redundant Array of Independent Disks)

RAID combines $N$ physical drives (each capacity $C$) to improve **capacity/bandwidth** (striping), **fault tolerance** (mirroring/parity), or both:

| Level | Technique | Usable Capacity | Disk Failures Survived | Random Read | Random Write Penalty | Notes |
|---|---|---:|---:|---|---|---|
| **RAID 0** | Striping only | $N \cdot C$ | **0** *(any dead disk wipes all!)* | Fast ($N\times$) | Fast ($N\times$) | Scratch/temp only |
| **RAID 1** | Mirroring | $N / 2 \cdot C$ | 1 per mirror pair | Fast ($2\times$ per pair) | `2×` writes | Simple, fast rebuild |
| **RAID 5** | Striping + 1 distributed **XOR parity** | $(N - 1) \cdot C$ | **1** | Fast ($(N-1)\times$) | **`4×`** (read old data+parity, write new!) | Min 3 disks; risky rebuild on huge HDDs! |
| **RAID 6** | Striping + 2 independent parities (`P` + `Q`) | $(N - 2) \cdot C$ | **2** | Fast ($(N-2)\times$) | **`6×`** | Min 4 disks; safer for large NAS arrays |
| **RAID 10** (`1+0`) | Mirrored pairs, then striped | $N / 2 \cdot C$ | 1 per pair (up to $N/2$ lucky) | Very fast | **`2×`** (no parity math!) | **Gold standard for databases!** |

#### Why RAID 5 has a **4× small-write penalty** (and the **write hole**)

Updating **one** small block `D1` on a RAID 5 stripe (`D1, D2, D3, P = D1 ⊕ D2 ⊕ D3`) cannot compute new parity `P'` without knowing what changed! It does a read-modify-write:
1. Read old `D1`.
2. Read old `P`.
3. Compute `P' = P ⊕ D1 ⊕ D1'`.
4. Write new `D1'` and write new `P'` (**2 reads + 2 writes = 4 I/Os**!).

*(And the **write hole**: losing power after `D1'` lands but before `P'` lands leaves parity out of sync until scrubbed! Modern software RAID like **ZFS RAID-Z** eliminates the write hole via CoW full-stripe writes!)*

### Common mistakes

> [!watch] Treating RAID 5 or RAID 1 as a backup
> Delete a database table or catch ransomware and RAID faithfully **mirrors the deletion onto every drive instantaneously**! Always keep **offline/versioned backups** (3-2-1 rule).

> [!watch] Setting `chmod 644` on a directory expecting users to read files inside
> Without the **`x` (execute/traverse)** bit (`755`), non-owners cannot traverse into the directory to open *any* file inside!

### Check yourself

<details class="answer">
<summary>You have six 10 TB drives. What is the usable raw capacity under RAID 0, RAID 5, RAID 6, and RAID 10?</summary>

- RAID 0: **60 TB** (0 fault tolerance)
- RAID 5: **50 TB** (1 failure)
- RAID 6: **40 TB** (2 failures)
- RAID 10: **30 TB** (1 per mirror pair, best random writes!)
</details>

<details class="answer">
<summary>If `/tmp` is `drwxrwxrwt` (`1777`), Alice creates `/tmp/notes`, and Bob runs `rm /tmp/notes`, why does it fail?</summary>

The trailing **`t`** is the **sticky bit** (`1000`). Even though `/tmp` is world-writable, the sticky bit blocks anyone except the file owner (`Alice`), directory owner, or `root` from unlinking `/tmp/notes`.
</details>
