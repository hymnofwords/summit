---
id: OS-06.01
title: "Address spaces, contiguous allocation and fragmentation"
level: L2
hard: false
prereqs: ["OS-02.01"]
cues: ["address space", "address translation", "MMU", "base and bounds", "dynamic relocation", "segmentation", "internal fragmentation", "external fragmentation", "first fit", "best fit", "worst fit", "buddy allocator"]
---

> [!story] Moving house every time the family grows
> Imagine placing every family in a single straight row of lots on one street (**contiguous allocation**). When Family B has a baby and needs an extra room, Family C sits right next door—so you have to pack up Family B and haul them down the street to a wider empty lot! Soon the street is littered with tiny 1-lot empty gaps too small for any family (**external fragmentation**).

Every OS wants three things from memory virtualisation:
1. **Transparency**: programs don't know (or care) where they actually live in physical RAM.
2. **Efficiency**: minimal CPU overhead per load/store and minimal wasted RAM.
3. **Protection**: one process must never read or overwrite another process's (or the kernel's) memory!

The CPU hardware unit enforcing this on every single memory access is the **MMU (Memory Management Unit)**.

![Virtual-to-physical address translation splitting a virtual address into VPN and Offset, checking the TLB fast path and Page Table in RAM to produce PFN plus Offset.](img/overview.svg)

### Base-and-Bounds (Dynamic Relocation)

The simplest MMU keeps just two registers per process (saved in its PCB on context switch):
- **`Base`**: physical starting address of the process's single contiguous block.
- **`Bounds` (`Limit`)**: total size of that block.

On every memory reference to virtual address `vaddr`:
- If `0 <= vaddr < Bounds` $\implies$ `paddr = Base + vaddr`
- Else $\implies$ **hardware segmentation fault trap!**

*Weakness*: every process must reserve one huge contiguous chunk including the giant empty gap between its **heap** and **stack**—massive wasted RAM (**internal fragmentation**)!

### Segmentation

Instead of one giant block, **segmentation** gives each logical region (**code**, **heap**, **stack**) its own `(Base, Bounds)` pair! Now code can even be marked read-only and shared, and the unused gap between heap and stack consumes zero RAM.

*Fatal weakness*: variable-sized segments arrive and depart, leaving physical RAM carved into Swiss-cheese holes—plenty of *total* free bytes, yet no single contiguous hole large enough for the next process (**external fragmentation**)!

### Internal vs External fragmentation

| Type | Definition | Where it occurs |
|---|---|---|
| **Internal fragmentation** | Wasted space **inside** an allocated block (allocated more than requested) | Fixed-size **paging** (last page half-empty), **slab/buddy** rounding up to powers of 2 |
| **External fragmentation** | Wasted free space **between** allocated blocks (total free suffices, yet non-contiguous) | Variable-size **segmentation**, `malloc` free lists |

### Classic free-list placement policies (and buddy allocation)

When variable-sized regions must be placed into a free list:
- **First-fit**: grab the first hole large enough (fast, leaves clutter near front).
- **Next-fit**: resume searching from the last allocation (spreads wear evenly).
- **Best-fit**: scan all holes for the tightest fit (slow; creates lots of tiny unusable slivers!).
- **Worst-fit**: pick the largest hole (aims to leave big reusable remainders; often poor in practice).
- **Buddy allocator** (used inside Linux kernel physical frame management): splits free memory recursively in powers of 2 (`2^k` KiB). When a block is freed, if its exact power-of-two neighbour ("buddy", address `addr XOR size`) is also free, they **coalesce in $O(1)$**! Fast and prevents external fragmentation, trading bounded internal fragmentation.

### Common mistakes

> [!watch] Confusing `internal` with `external` fragmentation
> Think of the boundary of the allocation: wasted bytes **inside** your assigned box = **internal**. Useless gaps **outside** all boxes = **external**.

> [!watch] Thinking compaction solves external fragmentation for free
> Copying gigabytes of live RAM to slide segments together stalls the entire system and is fragile for arbitrary raw pointers—fixed-size **paging** ([[OS-06.02]]) eliminates external fragmentation permanently without moving live allocations!

### Check yourself

<details class="answer">
<summary>RAM has three free holes of sizes 10 MB, 22 MB, and 15 MB (in that order). A 12 MB request arrives. Which hole do first-fit, best-fit, and worst-fit each choose?</summary>

- **First-fit**: `22 MB` (first hole ≥ 12 MB).
- **Best-fit**: `15 MB` (smallest hole ≥ 12 MB, leaves 3 MB sliver).
- **Worst-fit**: `22 MB` (largest hole, leaves 10 MB).
</details>

<details class="answer">
<summary>In a buddy allocator managing 64 KiB starting at `0x0000`, if a 16 KiB block at `0x4000` is freed, what is its buddy's address?</summary>

`0x4000 XOR 0x4000 = 0x0000`! (Two 16 KiB buddies always differ solely in the bit corresponding to their block size: `16 KiB = 0x4000`.)
</details>
