---
id: OS-08.01
title: "Files, directories, links and the VFS"
level: L2
hard: false
prereqs: ["OS-01.01"]
cues: ["file descriptor", "open file table", "seek offset", "inode", "hard link", "symbolic link", "symlink", "directory", "mount point", "VFS", "virtual file system"]
---

> [!story] Coat-check tickets pointing to one cloakroom
> When you hand your coat to a cloakroom, you get a tiny numbered ticket (**file descriptor `3`**). Two friends might write two different nicknames on sticky tags pointing to the same hanger (**hard links**), or tape a note on another hanger saying "see hanger #42" (**symlink**). The hanger itself holds the coat, its size, and its owner (**inode**)—it doesn't even care what name you call it!

Operating systems separate **naming** (directories & paths) from **file identity** (inodes) and **per-open state** (file descriptors & seek offsets).

![Unix inode layout showing metadata, 12 direct block pointers, and single, double, and triple indirect block trees.](img/overview.svg)

### File descriptors and the three kernel tables

When a process calls `fd = open("/etc/hosts", O_RDONLY)`, the kernel links **three tables**:

```text
  Process FD Table          System Open File Table              Inode Table (in-memory)
  +---+------------+       +-------------------------+         +------------------------+
  | 0 | (stdin)    |       | seek offset = 128       |         | inode #4021            |
  | 1 | (stdout)   |       | mode = O_RDONLY         |-------->| size, perms, owner,    |
  | 2 | (stderr)   |       | refcount = 2 (fork!)    |         | link_count, block ptrs |
  | 3 | ---------->|------>+-------------------------+         +------------------------+
  +---+------------+
```

- **Why three tables?**
  - Calling `open()` twice on the same file creates **two** open-file-table entries with **independent seek offsets** (both pointing to the same inode!).
  - Calling `fork()` or `dup2()` copies the FD slot pointing to the **same** open-file-table entry—so parent and child **share the same seek offset** (which is why `cmd > out 2>&1` merges stdout and stderr neatly without overwriting each other!).
  - **POSIX deletion rule**: `unlink()` removes the directory name and decrements `link_count`. The kernel frees the inode and data blocks **only when `link_count == 0` AND `open_refcount == 0`**!

### Directories, hard links, and symbolic links

A **directory** is simply a special file storing a table of `(filename -> inode_number)` pairs (plus `.` pointing to itself and `..` pointing to its parent!).

| Feature | Hard Link (`ln a b`) | Symbolic / Soft Link (`ln -s a b`) |
|---|---|---|
| What it stores | Another `(name -> same_inode)` entry | A tiny special file containing a **path string** (`"../dir/a"`) |
| Delete original name `a`? | `b` **keeps working!** (`link_count` drops `2 -> 1`) | `b` becomes a **dangling link** (`ENOENT`)! |
| Cross different filesystems? | **No** (inode numbers are per-filesystem!) | **Yes** (just a path string!) |
| Link to directories? | **Forbidden** (prevents reference cycles!) | **Yes** (path lookup limits symlink hops, e.g., 40) |
| Extra inode used? | **No** | **Yes** |

### Mount points and the Virtual File System (VFS)

How can `open()` work identically on `ext4`, `NVMe`, `FAT32` USB drives, `tmpfs` (RAM), `/proc` (virtual kernel stats), and `NFS` (network)?

The **Virtual File System (VFS)** defines a clean object-oriented kernel interface (`super_operations`, `inode_operations`, `file_operations`). Mounting a filesystem attaches its root directory seamlessly onto an existing directory path (**mount point**, e.g., `/mnt/usb`). Every `read(fd, ...)` simply dispatches through `file->f_op->read()` to the right filesystem driver!

### Common mistakes

> [!watch] Assuming `rm big.log` frees space immediately while a daemon keeps writing to it
> Until the daemon closes `fd` (or restarts), the unlinked inode stays alive and keeps consuming disk blocks (`lsof +L1` reveals open deleted files!).

> [!watch] Expecting `open()` inside two unrelated processes to share a seek offset
> Independent `open()` calls get separate open-file-table entries with separate offsets—use `O_APPEND` for atomic append logging!

### Check yourself

<details class="answer">
<summary>File `alpha` has `link_count = 1`. You create hard link `beta`, symlink `gamma -> alpha`, open `alpha`, and then run `rm alpha`. Can you still read via `fd`, via `beta`, and via `gamma`?</summary>

- Via already-open `fd`: **Yes** (inode still alive).
- Via hard link `beta`: **Yes** (`link_count` is still `1`, pointing to the exact inode!).
- Via symlink `gamma`: **No** (`gamma` points to path string `"alpha"`, which no longer exists!).
</details>

<details class="answer">
<summary>Why does Unix forbid creating hard links to directories?</summary>

Allowing arbitrary directory hard links turns the filesystem tree into a general directed graph that could contain **cycles**—breaking tools like `find`, `tar`, and `fsck`, and breaking simple reference-counting garbage collection!
</details>
