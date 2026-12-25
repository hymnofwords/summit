---
id: OS-06.04
title: "Multi-level and inverted page tables"
level: L4
hard: true
prereqs: ["OS-06.03"]
cues: ["multi-level page table", "x86-64 4-level paging", "PML4 PDPT PD PT", "5-level paging", "canonical address", "inverted page table", "hashed page table", "COW page sharing"]
---

> [!story] A book index that only prints chapters you actually wrote
> A flat 64-bit page table reserves billions of blank rows for addresses your program will never touch. A **multi-level page table** works like a tree of folders: the top folder only creates sub-folders for active regions (`.text`, heap, stack). The empty 99.999% of address space requires **zero allocated sub-tables**!

A tiny `"hello world"` program touches ~4 pages of code/data/stack—yet sits inside a gigantic 48-bit (256 TiB) virtual address space. **Multi-level (hierarchical) page tables** and **inverted page tables** shrink page-table memory by orders of magnitude.

### Multi-level paging: exact x86-64 4-level walk

On standard **x86-64 (48-bit canonical virtual addresses, 4 KiB pages, 8-byte PTEs)**:
- Each page-table page is `4 KiB / 8 B = 512 = 2^9` entries $\implies$ **exactly 9 index bits per level**!
- `9 + 9 + 9 + 9 + 12 = 48 bits`! (5-level paging adds a 5th 9-bit level for 57-bit / 128 PiB virtual addresses!)

```text
  63     48 47     39 38     30 29     21 20     12 11      0
 [ signext |  PML4   |  PDPT   |   PD    |   PT    |  Offset ]
              9 bits    9 bits    9 bits    9 bits   12 bits
                |         |         |         |         |
      CR3 ---> [PML4]--> [PDPT]--> [PD] ---> [PT] ---> Frame + Offset = PhysAddr
```

*(Bits `63:48` must all copy bit `47`—**canonical addresses**—leaving a huge non-canonical hole in the middle, splitting user space `0x0000...` below from kernel space `0xFFFF...` above!)*

#### Worked memory calculation: tiny 16 KiB program

Suppose a program uses 1 code page (`0x00400000`), 1 heap page (`0x00600000`), and 1 stack page (`0x7FFFFFFF0000`):
- **1** `PML4` page (4 KiB) — root pointed to by `CR3`.
- **2** `PDPT` pages (one for low user addresses, one for high stack near `0x7FFF...`) = 8 KiB.
- **2** `PD` pages = 8 KiB.
- **3** `PT` pages (code, heap, stack — assuming code & heap share PD or sit apart: ~2–3 pages) = 12 KiB.
- **Total = ~32 KiB** instead of **512 GiB**!

*(And **2 MiB huge pages** simply stop walking one level early at `PD` with `PS = 1`, gluing bits `20:0` directly as the 21-bit offset! **1 GiB huge pages** stop at `PDPT`!)*

### Inverted and Hashed Page Tables

Even multi-level tables scale with *virtual* memory and *number of processes*. What if we store **one single table for the entire machine** indexed by **Physical Frame Number (`PFN`)** instead?

- **Inverted Page Table**: size equals `total RAM / page_size`—**regardless of how many processes exist or whether VA is 64 bits!**
  - Each entry stores `(PID/ASID, VPN)`.
  - Searching linearly would be $O(\text{frames})$ (way too slow!), so real architectures (classic PowerPC, Itanium) pair it with a **hash anchor table** giving $O(1)$ average lookup on a TLB miss!
  - *Downside*: makes **sharing** the same physical frame across multiple virtual addresses/processes awkward (each frame only has one slot, requiring chained overflow lists).

### Comparing page-table designs

| Design | Space Complexity | TLB-Miss Walk Cost | Sharing Pages (`COW`/libs) | Real-World Use |
|---|---|---|---|---|
| **Flat (1-level)** | $O(\text{VA size}) \times P$ | 1 RAM read | Trivial | Tiny embedded / textbooks |
| **Multi-level (radix)** | $O(\text{mapped regions}) \times P$ | $L$ reads (cached in page-walk caches!) | Trivial (point two PTEs at same PFN) | **x86-64, ARMv8, RISC-V** |
| **Inverted + hashed** | $O(\text{physical RAM})$ total | Hash + chain probe | Awkward | Classic PowerPC, HP-PA, Itanium |

### Common mistakes

> [!watch] Forgetting page-table pages themselves live in physical RAM and are cached!
> Modern CPUs keep **L1/L2/L3 caches AND dedicated paging-structure caches (PWC)** holding hot `PML4`/`PDPT`/`PD` entries—so a real TLB miss rarely pays 4 full DRAM latencies!

> [!watch] Confusing `CR3` with a virtual pointer
> `CR3` holds the **physical** base address of the top-level `PML4` table—otherwise translating the page table itself would recurse infinitely!

### Check yourself

<details class="answer">
<summary>Given 48-bit VA `0x0000_0000_0040_1234` and 4-level paging (`9+9+9+9+12`), find the hex indices for `PML4`, `PDPT`, `PD`, `PT`, and `Offset`.</summary>

Write low 24 bits: `0x401234` = `0100 0000 0001 0010 0011 0100`.
- **Offset** (`bits 11:0`): `0x234`
- **PT** (`bits 20:12`): `000000001` = **`0x001`** (`1`)
- **PD** (`bits 29:21`): `000000010` = **`0x002`** (`2`)
- **PDPT** (`bits 38:30`): **`0x000`**
- **PML4** (`bits 47:39`): **`0x000`**
</details>

<details class="answer">
<summary>With 4 KiB pages and 8-byte PTEs, what happens to the `PT` level when mapping a 2 MiB huge page?</summary>

It disappears completely! The `PD` entry sets its Page Size (`PS`) bit to `1` and points straight to a 2 MiB-aligned physical frame; bits `20:0` serve directly as the offset.
</details>
