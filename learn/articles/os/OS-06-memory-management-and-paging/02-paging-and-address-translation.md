---
id: OS-06.02
title: "Paging and address translation"
level: L3
hard: false
prereqs: ["OS-06.01"]
cues: ["paging", "page frame", "VPN", "PFN", "page offset", "page table", "PTE", "page table entry", "valid bit", "dirty bit", "NX bit", "accessed bit"]
---

> [!story] A novel printed on loose-leaf cards
> Instead of storing a book sequentially, slice it into identical 4 KiB cards numbered Page 0, Page 1, Page 2. Scatter those cards into *any* free slots (frames) anywhere in the filing cabinet—no contiguous space required! A single **index sheet (page table)** simply records: "Page 0 is in Slot 17; Page 1 is in Slot 3; Page 2 is in Slot 44." External fragmentation vanishes completely!

**Paging** divides:
- Each process's **virtual address space** into fixed-size **pages** (commonly **4 KiB**; 16 KiB on Apple Silicon; optional 2 MiB / 1 GiB huge pages).
- Physical RAM into **page frames** of the exact same size.

Any virtual page can map to **any** free physical frame!

### Splitting a virtual address: `[ VPN | Offset ]`

Because page size is a power of two ($2^d$ bytes), the **low $d$ bits** stay completely unchanged during translation:

```text
  Virtual Address:   [  Virtual Page Number (VPN)  |  Offset (d bits)  ]
                                 |                          |
                     (Page Table lookup: PT[VPN])           |  (unchanged!)
                                 v                          v
  Physical Address:  [  Physical Frame Number (PFN)|  Offset (d bits)  ]
```

#### Worked example: 32-bit VA, 4 KiB pages

Translate virtual address `0x0040_3ABC` with `page_size = 4 KiB = 2^12` bytes:
- **Offset** (`bits 11:0`): `0xABC` (byte `2748` inside the page).
- **VPN** (`bits 31:12`): `0x00403` (page #1027).
- Suppose `PT[0x00403]` contains **PFN = `0x0007F`** (with `Present = 1`, `R/W = 1`, `User = 1`).
- Concatenate `PFN` + `Offset` $\implies$ Physical address = **`0x0007_FABC`**!

#### Checking page-table size (why flat tables hurt!)

For a 32-bit system with 4 KiB pages and 4-byte PTEs:
- Number of virtual pages $= 2^{32} / 2^{12} = 2^{20} = 1{,}048{,}576$ entries.
- Flat page table size per process $= 2^{20} \times 4\text{ B} = \mathbf{4\text{ MiB}}$!
- Run 100 tiny processes $\implies$ **400 MiB wasted** purely on page tables—mostly empty zeroes!
- *(On 64-bit with 48-bit VA and 8-byte PTEs: $2^{36} \times 8\text{ B} = \mathbf{512\text{ GiB per process}}$—completely impossible without multi-level tables, [[OS-06.04]]!)*

### Inside a Page Table Entry (PTE)

Every PTE packs the **PFN** plus crucial hardware protection and tracking bits:

| Bit / Flag | Meaning | Used For |
|---|---|---|
| **P (Present / Valid)** | `1` = mapped in RAM; `0` = unmapped or swapped to disk | Triggers **page fault** when `0` ([[OS-07.01]]) |
| **R/W (Read/Write)** | `1` = writable; `0` = read-only | Protects `.text`/`.rodata` & powers **Copy-on-Write (`fork`)**! |
| **U/S (User/Supervisor)** | `1` = user-mode accessible; `0` = kernel-only | Blocks user programs from touching kernel RAM |
| **NX / XD (No-Execute)** | `1` = cannot fetch instructions from this page | Defends stack/heap against shellcode injection (`W^X`) |
| **A (Accessed / Ref)** | Hardware sets to `1` on every read/write | OS reads/clears it for **Clock/LRU replacement** ([[OS-07.02]]) |
| **D (Dirty / Modified)** | Hardware sets to `1` on every write | OS knows whether evicted page must be written back to disk |
| **Cache attrs (PCD/PWT)** | Uncacheable / write-combining flags | Marks **MMIO** device registers ([[ARC-07.01]]) |

### Key benefits of paging beyond avoiding external fragmentation

1. **Effortless sharing**: map two processes' virtual pages to the *same* physical frame (shared libraries like `libc.so`, `shared memory`, **COW `fork()`**!).
2. **Sparse allocations**: a process can use address `0x00400000` (code) and `0x7fffffff0000` (stack) without allocating gigabytes in between.
3. **Fine-grained protection**: per-page `R`/`W`/`X`/`U` bits (plus unmapped `0x0` guard page and stack guard pages).

### Common mistakes

> [!watch] Assuming `VA` and `PA` must have the same number of bits
> Only the **offset** width must match! A 32-bit virtual system with 1 GiB RAM has 20-bit VPNs and 18-bit PFNs; a 64-bit system with 48-bit VAs might expose 40–52-bit physical addresses.

> [!watch] Confusing `Valid` (present) bit in a PTE with `Valid` bit in a CPU cache
> Cache `valid` means the SRAM line holds *something*. PTE `present` means the virtual page is currently resident in **physical RAM** (rather than unmapped or paged out to swap/disk).

### Check yourself

<details class="answer">
<summary>A machine has 32-bit virtual addresses, 16 KiB pages, and 4-byte PTEs. Find offset bits, VPN bits, and flat page-table size.</summary>

- Page size $16\text{ KiB} = 2^{14} \implies$ **14 offset bits**.
- VPN bits $= 32 - 14 = \mathbf{18}$ bits ($2^{18} = 262{,}144$ pages).
- Flat table size $= 262{,}144 \times 4\text{ B} = \mathbf{1\text{ MiB}}$.
</details>

<details class="answer">
<summary>Why is average internal fragmentation in paging only `page_size / 2` per contiguous segment (like `.data` or heap), not per allocation?</summary>

Only the **last** page of each region is partially filled—uniformly anywhere between 1 byte and 4096 bytes used, averaging ~2 KiB wasted per segment!
</details>
