---
id: OS-06.03
title: "The TLB and fast address translation"
level: L3
hard: false
prereqs: ["OS-06.02"]
cues: ["TLB", "translation lookaside buffer", "EAT", "effective access time", "ASID", "PCID", "TLB flush", "TLB shootdown", "huge pages", "TLB reach"]
---

> [!story] Keeping the top 64 page-numbers on a sticky note
> If looking up a word in a library required walking to the basement card catalog (**page table in RAM**) *before* walking to the shelf (**actual data in RAM**), every single lookup would take **twice as long** (or **five times as long** with a 4-level table!). Taping the 64 rooms you visit most often onto a sticky note beside your hand (**TLB**) skips the basement trip **99.5% of the time**!

The **Translation Lookaside Buffer (TLB)** is a small, ultra-fast, usually **fully or highly associative hardware cache** inside the MMU that stores recent **`VPN -> PFN` (+ permission bits)** translations.

### Lookup flow and Effective Access Time (EAT)

1. **TLB hit** (99%+ of accesses, ~1 cycle, overlapped with VIPT L1 indexing in [[ARC-06.04]]!): check permission bits (`R/W/U/X`); immediately form `PFN + Offset`!
2. **TLB miss**: hardware **page-table walker** (x86/ARM) or OS trap handler walks the page table in memory (costing **$L$ extra memory reads** for an $L$-level table!), inserts the translation into the TLB, and retries the access.

With TLB lookup time $T_{\text{TLB}}$, memory/cache access time $T_m$, hit rate $h$, and page-table depth $L$:
$$\text{EAT} = h(T_{\text{TLB}} + T_m) + (1 - h)\bigl(T_{\text{TLB}} + (L + 1) T_m\bigr)$$

#### Worked example: why the TLB is life-or-death

Suppose $T_{\text{TLB}} = 1\text{ ns}$, $T_m = 50\text{ ns}$, flat table ($L = 1$):
- **No TLB** (every access hits page table + data): $2 \times 50 = \mathbf{100\text{ ns}}$.
- **TLB 90% hit rate**: $0.90(51) + 0.10(101) = 45.9 + 10.1 = \mathbf{56\text{ ns}}$.
- **TLB 99% hit rate**: $0.99(51) + 0.01(101) = 50.49 + 1.01 = \mathbf{51.5\text{ ns}}$ (almost zero overhead!).

### Context switches: TLB flushes vs ASID / PCID

Because Process A and Process B both map virtual address `0x00400000` to **different** physical frames, Process B must *never* accidentally hit A's stale TLB entry!
- **Old approach**: flush the entire TLB whenever `CR3` changes on context switch (**huge cold-start penalty!**).
- **Modern approach — ASID (ARM/RISC-V) / PCID (x86-64)**: tag every TLB entry with a short **Address Space ID** (e.g., 12-bit PCID). Entries from Processes A and B peacefully coexist in the TLB with zero flushes on context switch!
- **TLB Shootdown (multicore)**: when one thread calls `munmap()` or changes permissions (`mprotect`), other CPU cores running sibling threads might hold stale TLB entries! The kernel sends an **Inter-Processor Interrupt (IPI)** telling those cores to invalidate that entry and waits for acknowledgement—a surprisingly expensive operation at scale!

### Huge pages (`2 MiB` / `1 GiB`) and TLB reach

**TLB reach** = $\text{number of entries} \times \text{page size}$.
Suppose an L2 TLB holds **1,536 entries**:
- With **4 KiB pages**: TLB reach $= 1536 \times 4\text{ KiB} = \mathbf{6\text{ MiB}}$! Any random scan over a 1 GiB database buffer misses the TLB **constantly**!
- With **2 MiB huge pages**: TLB reach $= 1536 \times 2\text{ MiB} = \mathbf{3\text{ GiB}}$ (**512× wider coverage** with the exact same silicon!).
- *Trade-offs*: larger internal fragmentation, harder contiguous physical allocation, and slower COW/page-fault latency (copying 2 MiB instead of 4 KiB).

### Common mistakes

> [!watch] Forgetting `T_TLB` applies to *both* hits and misses (or miscounting $L+1$)
> You only discover it's a miss *after* checking the TLB! And on a miss, you read **$L$** page-table levels **plus 1** final data access (assuming no page-walk cache hit).

> [!watch] Thinking increasing L1/L2 cache size increases TLB reach
> Caches store *data bytes*; the **TLB** stores *address translations*. A random pointer-chasing workload across 2 GiB can thrash the TLB even while hitting the shared L3 cache!

### Check yourself

<details class="answer">
<summary>On a 4-level page table ($L = 4$) with $T_{\text{TLB}} = 0$ (overlapped), $T_m = 100\text{ ns}$, and TLB hit rate 98%, what is EAT?</summary>

$0.98(100) + 0.02(5 \times 100) = 98 + 10 = \mathbf{108\text{ ns}}$. (Only 8% overhead—imagine if hit rate fell to 80%: `80 + 100 = 180 ns`!)
</details>

<details class="answer">
<summary>Why are Linux **global** kernel page-table mappings marked with a `G` bit in the TLB?</summary>

Every process maps the exact same kernel virtual addresses identically; marking them `G` (global) keeps them pinned across TLB flushes even without PCID/ASID!
</details>
