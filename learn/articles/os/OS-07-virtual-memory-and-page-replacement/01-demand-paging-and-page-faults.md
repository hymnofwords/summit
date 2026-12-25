---
id: OS-07.01
title: "Demand paging, page faults, swap and mmap"
level: L3
hard: false
prereqs: ["OS-06.02"]
cues: ["demand paging", "page fault", "major vs minor page fault", "swap space", "mmap", "memory-mapped file", "zero page", "copy on write fault", "page fault lifecycle"]
---

> [!story] Printing textbook chapters only when a student asks for them
> Instead of photocopying an entire 1,000-page encyclopedia onto your desk before reading a sentence, you start with **blank placeholders**. The first time you flip to Chapter 12, an assistant rushes to the vault, pulls Chapter 12 onto your desk, updates your bookmark, and you continue reading as if it had been there all along.

**Demand paging** brings pages into physical RAM **lazily**—only when a running instruction actually touches them.

![Demand paging page-fault lifecycle (Present=0 trap to OS, load, and retry) alongside a 3-frame LRU eviction timeline.](img/overview.svg)

### Step-by-step page fault lifecycle

Whenever the MMU sees `P (Present) == 0` in a PTE, it raises a **page fault trap** (synchronous exception, [[ARC-03.04]]):

1. **Trap to kernel**: CPU saves faulting `PC` and faulting virtual address (e.g., `CR2` on x86-64, `FAR_EL1` on ARM, `stval` on RISC-V).
2. **Validate address**: OS checks the process's VMA tree (`vm_area_struct`).
   - Invalid address (unmapped / wrong permission like writing `.rodata`) $\implies$ deliver **`SIGSEGV`** (crash!).
   - Valid lazy page $\implies$ continue!
3. **Find a free frame**: pull from the free-frame list. If RAM is full, run the **page replacement algorithm** ([[OS-07.02]]) to pick a victim (writing it back to disk/swap if `Dirty == 1`).
4. **Populate the frame**:
   - **Anonymous zero page** (`malloc`/`.bss`): fill with zeroes (no disk read!).
   - **COW fault** (`fork()`): copy the original shared 4 KiB frame into the new frame and mark writable!
   - **File/executable/swap page**: issue disk read I/O (`BLOCKED`, scheduler runs another process!).
5. **Update PTE + TLB**: set `PFN`, `Present = 1`, permissions, `Accessed = 1`, `Dirty = 0`.
6. **Restart faulting instruction**: return from trap (`iretq`/`eret`) straight to the *exact same instruction*, which retries and now succeeds!

### Minor (soft) vs Major (hard) page faults

| Kind | Disk I/O needed? | Latency | Examples |
|---|:-:|---:|---|
| **Minor (soft) fault** | **No!** | ~0.5–2 µs | First touch of `malloc`/stack page, COW copy after `fork()`, page already in kernel page cache |
| **Major (hard) fault** | **Yes!** | ~50–150 µs (NVMe) to **5–12 ms (HDD)** | Paging in executable code, `mmap` cold file read, retrieving a swapped-out page |

> [!why] Why even 1% major page faults obliterate performance
> Suppose DRAM access takes `100 ns` and an NVMe major fault takes `100,000 ns` (`100 µs`):
> $$\text{EAT} = 0.99(100) + 0.01(100{,}100) = \mathbf{1{,}100\text{ ns}} \quad (\mathbf{11\times\text{ slower!}})$$
> Against an HDD (`5,000,000 ns`), a 1% fault rate turns `100 ns` into `50,100 ns`—**500× slower!**

### Swap space and `mmap()`

- **Swap space** (swap partition/file): disk area storing **anonymous** pages (heap/stack) evicted when RAM fills up. File-backed code pages (`.text`) don't need swap—they are clean and can simply be dropped and re-read from the binary on disk if needed!
- **`mmap()` (memory-mapped files)**: maps a file directly into a process's virtual address space! Reading bytes reads pages via the OS page cache transparently with zero extra `read()` buffer copies—used for **dynamic libraries**, **loading executables**, **shared memory**, and databases like LMDB/SQLite.

### Common mistakes

> [!watch] Assuming `swap` magically doubles fast RAM
> Swap is an emergency overflow valve—using swap actively for hot working sets slows code by **1,000×–100,000×**!

> [!watch] Assuming `malloc()` immediately consumes physical RAM
> On Linux (lazy allocation / overcommit), `malloc(1 GiB)` only reserves virtual address range; `RSS` (Resident Set Size) stays near zero until your code actually **writes or reads** each page!

### Check yourself

<details class="answer">
<summary>Why do clean executable code (`.text`) pages NOT need to be written out to swap space when evicted?</summary>

They are **read-only and unchanged**—an identical copy already lives permanently inside the executable file on disk, so the OS simply discards the frame and re-reads it from the binary if faulted again!
</details>

<details class="answer">
<summary>Trace why a `write` to a `read-only` page after `fork()` is a *minor* fault, not a `SIGSEGV`.</summary>

The OS records in the process's VMA metadata that the region is legally writable (`COW`). The protection fault lets the kernel allocate a private copy, flip the PTE's `R/W` bit to `1`, and retry the write—all purely in RAM with zero disk I/O!
</details>
