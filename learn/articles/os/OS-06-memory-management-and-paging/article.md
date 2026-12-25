## The 60-second version

Every process believes it owns a private, contiguous stretch of memory starting near zero. **Virtual memory paging** lets the **MMU** and OS scatter fixed-size **pages** anywhere in physical RAM frames—giving strong isolation, zero external fragmentation, and effortless sharing.

- **Contiguous allocation** (base-and-bounds, segmentation) suffers **external fragmentation** (Swiss-cheese gaps of wasted RAM) ([[OS-06.01]]).
- **Paging** chops virtual space into **pages** (typically **4 KiB**) and RAM into **frames** of the exact same size. Translation swaps **VPN → PFN** via a per-process **page table** while leaving the **offset** untouched! ([[OS-06.02]]).
- **The TLB** caches recent `VPN -> PFN` translations right inside the CPU so paging doesn't double (or quintuple!) every memory access. **ASID/PCID** tags avoid flushing the TLB on context switch; **huge pages** (`2 MiB`, `1 GiB`) stretch TLB reach massively ([[OS-06.03]]).
- **Multi-level page tables** (e.g., x86-64 4-level: `9+9+9+9+12 = 48 bits`) act like sparse trees so small processes don't waste gigabytes on empty page-table entries! **Inverted tables** scale with physical RAM instead of virtual space ([[OS-06.04]]).

## Use this when

**You need to split a virtual address into VPN/offset or compute page-table size.** Remember `offset = log2(page_size)`; every PTE is typically 4 or 8 bytes ([[OS-06.02]], [[OS-06.04]]).

**You are computing Effective Access Time (EAT) with a TLB.** Weight `TLB_hit * (T_tlb + T_mem)` plus `TLB_miss * (T_tlb + (levels + 1) * T_mem)` ([[OS-06.03]]).

**A database or JVM sees massive TLB miss overhead scanning gigabytes of RAM.** Enabling **huge pages (`2 MiB`)** slashes TLB entries needed by **512×**! ([[OS-06.03]]).

**Not this topic:** page faults, swap space, LRU/Clock eviction, and thrashing live in [[OS-07]].

### Finding byte 37

Use tiny pages of 16 bytes and start counting at zero. Addresses 0 through 15 fill page zero. Addresses 16 through 31 fill page one. Where does address 37 land?

Page two starts at 32, so the byte is five places into that page. Suppose the page table points page two to physical frame nine. Frame nine starts at 144, so the byte lives at 149. Translation changes the frame number while keeping your position inside the page.

## When you're stuck on a problem like this

1. **Always check the page size first!** `4 KiB` = 12 offset bits; `16 KiB` (Apple Silicon) = 14 bits; `2 MiB` = 21 bits; `1 GiB` = 30 bits ([[OS-06.02]]).
2. **Don't forget page-walk memory accesses on a TLB miss!** In a 4-level page table, **one** TLB miss costs **4 page-table reads + 1 actual data read = 5 memory accesses** (unless intermediate directories hit L1/L2 caches!) ([[OS-06.03]], [[OS-06.04]]).
3. **Check `internal` vs `external` fragmentation.** Fixed-size paging has **zero external fragmentation** and small **internal fragmentation** (on average **half a page = 2 KiB** per variable segment) ([[OS-06.01]], [[OS-06.02]]).
4. **Verify bit sums on multi-level splits.** For 4 KiB pages with 8-byte PTEs, each page-table page holds $4096 / 8 = 512 = 2^9$ entries $\implies$ **9 bits per level**! ([[OS-06.04]]).

### Three small cases

**A 64-bit process using a flat 4 KiB page table would need 512 GiB just for one empty process's table!** That is why flat tables are dead on 64-bit—4-level paging needs only **4 pages (16 KiB)** to map a tiny program.

**Randomly jumping around a 64 GiB hash table suddenly runs 30% slower on 4 KiB pages than 2 MiB huge pages.** Even a 2,048-entry L2 TLB covers only `2048 * 4 KiB = 8 MiB`! Switching to 2 MiB pages extends TLB coverage to `4 GiB`.

**Two processes print the exact same pointer `0x7fff1234` holding different values.** Not a bug! Same **virtual** address in two separate page tables pointing to two different **physical** frames.

### Which lesson to open

- Base-and-bounds, segmentation, fragmentation, free-list/buddy allocators: [[OS-06.01]].
- Paging basics, VPN/PFN/offset math, PTE permission bits: [[OS-06.02]].
- TLB structure, EAT formula, ASID/PCID, shootdowns, huge pages: [[OS-06.03]].
- Multi-level paging (x86-64 walk), inverted tables, COW page sharing: [[OS-06.04]].

## Cheat card

| Concept | Formula / Fact |
|---|---|
| Virtual address split | `[ VPN | Offset ]` (Offset untouched by translation!) |
| 4 KiB page offset | 12 bits ($2^{12} = 4096$ B) |
| Number of virtual pages | $2^{\text{VA bits} - \text{offset bits}}$ |
| TLB Effective Access Time | $\text{EAT} = h(T_{\text{TLB}} + T_m) + (1-h)(T_{\text{TLB}} + (L+1)T_m)$ |
| x86-64 4-level split (48-bit) | `9 (PML4) + 9 (PDPT) + 9 (PD) + 9 (PT) + 12 (offset)` |
| Entries per 4 KiB PT page | $4096 / 8 = 512 = 2^9$ (8-byte PTE) |
| Fragmentation of paging | Zero external; avg $\approx \text{page size}/2$ internal per segment |

**One sentence:** Paging chops memory into uniform puzzle pieces so every process sees one private contiguous playground while hardware keeps translation blazing fast with the TLB.
