## The 60-second version

Disks and SSDs know only numbered flat blocks (LBAs). A **file system** turns those blocks into named files, folders, permissions, and crash-safe persistence.

- **VFS & links**: programs interact via integer **file descriptors** pointing into an open-file table (seek offset + inode pointer). **Hard links** point multiple directory names at one inode; **symlinks** store a pathname string ([[OS-08.01]]).
- **On-disk layout**: superblock + allocation bitmaps + **inode table** + data blocks. Classic Unix inodes combine direct + single/double/triple indirect pointers; modern filesystems (`ext4`, `XFS`, `NTFS`) use **extents** (compact `(start, length)` ranges!) ([[OS-08.02]]).
- **Crash consistency**: power loss mid-write corrupts multi-block updates. **Journaling (WAL)** writes intent to a log before checkpointing; **CoW B-trees** (`ZFS`, `Btrfs`, `APFS`) write updated blocks to fresh locations and atomically flip the root pointer! ([[OS-08.03]]).
- **Log-structured FS (LFS)** turns all random writes into fast sequential appends with an `imap`, trading background **segment cleaning** (the exact ancestor of SSD FTLs!) ([[OS-08.04]]).
- **Caching, permissions & RAID**: the page cache absorbs writes asynchronously (use `fsync()` for durability); Unix `rwx`/setuid/sticky control access; **RAID 0/1/5/6/10** trade capacity, redundancy, and write penalty ([[OS-08.05]]).

## Use this when

**You wonder why deleting a huge open log file didn't free any disk space.** The directory entry disappeared, yet the running process still holds an open file descriptor—the kernel frees blocks only when **both** link count and open-FD count reach `0`! ([[OS-08.01]]).

**You need to calculate max file size from an inode layout.** Sum `direct + indirect + double_indirect + triple_indirect`, where each block holds `block_size / ptr_size` pointers! ([[OS-08.02]]).

**You are writing durable config saves or database storage.** Write to a temp file, call `fsync(tmp)`, atomically `rename(tmp, target)`, and `fsync(dir)`! ([[OS-08.03]]).

**You are choosing a RAID level for a server or NAS.** Balance fault tolerance, rebuild risk, usable capacity, and write amplification ([[OS-08.05]]).

**Not this topic:** SSD NAND/FTL hardware and HDD seek mechanics live in [[ARC-07.04]]; database B-trees and ACID recovery live in [[DB-04]] and [[DB-06]].

### A file with two names

On a Unix file system you create a hard link named draft to a file named notes. Edit draft and the new words appear in notes. What happens if you remove draft?

Each directory entry points to the same underlying file. Removing draft takes away one route to it. The notes entry still works and still shows your edits. Even after the last name disappears, an open file descriptor can keep the data available until the program closes it.

## When you're stuck on a problem like this

1. **Distinguish `inode` from `filename`.** A file's **name** lives inside its parent **directory**—not inside its inode! ([[OS-08.01]]).
2. **Remember `write()` returns when bytes hit RAM (page cache), NOT disk!** Power loss loses dirty cached writes unless `fsync()`/`fdatasync()` flushes them ([[OS-08.03]], [[OS-08.05]]).
3. **In inode math, check whether pointers are 4 B or 8 B and whether blocks are 4 KiB.** `4096 / 4 = 1024 = 2^10` pointers/block makes powers of two crystal clear ([[OS-08.02]]).
4. **Never confuse RAID with a backup!** RAID protects against *drive hardware failure*, NOT accidental `rm -rf`, ransomware, fire, or filesystem bugs ([[OS-08.05]]).

### Three small cases

**A server reports `No space left on device`, yet `df -h` shows 40% free!** It ran out of **inodes** (`df -i`) from millions of tiny 100-byte cache/session files!

**A `symlink` breaks after moving its target file, while a `hard link` keeps working.** Hard links share the exact inode number; symlinks store only the text path string.

**A power outage leaves a half-written JSON config file of 0 bytes.** The app truncated the file in place without write-temp + `fsync` + atomic `rename`.

### Which lesson to open

- File descriptors, open file table, hard vs soft links, directories, VFS: [[OS-08.01]].
- Superblock, bitmaps, allocation methods, inode max size, extents: [[OS-08.02]].
- Crash consistency, `fsck`, journaling modes, `fsync`, CoW FS: [[OS-08.03]].
- Log-structured filesystems (`LFS`), `imap`, segment cleaning: [[OS-08.04]].
- Page cache, POSIX permissions/setuid/sticky, RAID 0/1/5/6/10: [[OS-08.05]].

## Cheat card

| Topic | Key Fact |
|---|---|
| Hard link vs Symlink | Same inode (same FS only, no dir cycles) vs path string (can cross FS & dangle) |
| Classic 4 KiB inode (`4B` ptr) | `12 direct + 1024 + 1024^2 + 1024^3` blocks ($\approx$ **4 TiB**) |
| Journaling modes | Metadata-only (`ordered` default on ext4) vs full `data` journaling vs `writeback` |
| Durable file replace | Write temp → `fsync(tmp)` → `rename(tmp, final)` → `fsync(dir)` |
| RAID 0 / 1 / 5 / 6 / 10 | Stripe (0 fault) / Mirror (`N/2`) / 1 parity (`N-1`) / 2 parity (`N-2`) / Mirror+Stripe (`N/2`, fast writes) |

**One sentence:** Good filesystems solve two hard problems simultaneously: finding any byte in a file fast, and surviving sudden power loss cleanly.
