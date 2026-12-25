---
id: ARC-06.04
title: "Multi-level caches, prefetching and TLBs"
level: L4
hard: true
prereqs: ["ARC-06.03"]
cues: ["multi-level cache", "L1 L2 L3", "inclusive exclusive cache", "local vs global miss rate", "hardware prefetcher", "stride prefetcher", "VIPT", "virtually indexed physically tagged", "TLB", "cache aliasing"]
---

> [!story] The two-desk office and the messenger
> Your immediate desk (**L1**) must answer in 4 cycles—too tiny to hold big files. Down the hall sits a larger archive (**L2**), and on the ground floor a shared library (**L3**) serves all teams. Meanwhile, a sharp assistant (**hardware prefetcher**) notices you asked for Chapter 1, Chapter 2, and Chapter 3, so she already brings Chapter 4 up the stairs before you even ask!

No single cache can be simultaneously **ultra-fast** (small) and **low-miss-rate** (huge). Real processors stack **two to three SRAM levels**—usually **split L1I/L1D**, **unified private L2**, and **unified shared L3 (Last-Level Cache, LLC)**—plus prefetchers and TLBs.

### Multi-level AMAT (local vs global miss rate)

For a 3-level hierarchy:
$$\text{AMAT} = T_{L1} + m_{L1} \cdot \left(T_{L2} + m_{L2,\text{local}} \cdot \left(T_{L3} + m_{L3,\text{local}} \cdot P_{\text{RAM}}\right)\right)$$

Distinguish the two miss-rate definitions carefully:
- **Local miss rate** of L2 = $\text{misses in L2} / \text{accesses entering L2}$.
- **Global miss rate** of L2 = $\text{misses in L2} / \text{total CPU memory accesses} = m_{L1} \times m_{L2,\text{local}}$.

#### Worked example

Given: `L1`: 4 cyc hit, 5% miss rate. `L2`: 12 cyc hit, **20% local** miss rate. `L3`: 40 cyc hit, **25% local** miss rate. `RAM`: 200 cyc penalty.

- Global L2 miss rate $= 0.05 \times 0.20 = 0.01$ (1%).
- Global L3 miss rate $= 0.01 \times 0.25 = 0.0025$ (0.25%).
- $\text{AMAT} = 4 + 0.05 \times (12 + 0.20 \times (40 + 0.25 \times 200))$
- Inner L3 cost $= 40 + 50 = 90$ cyc.
- Middle L2 cost $= 12 + 0.20 \times 90 = 12 + 18 = 30$ cyc.
- Total $\text{AMAT} = 4 + 0.05 \times 30 = \mathbf{5.5\text{ cycles}}$!

Without caches, average latency was 200 cycles. Three tiny layers cut it by **36×**!

### Inclusion policy: inclusive vs exclusive vs non-inclusive

| Policy | Meaning | Pros | Cons |
|---|---|---|---|
| **Inclusive** | Every line in L1/L2 *must also* exist in L3 | Fast multicore snooping: an L3 miss guarantees no other core has the line! | Wastes L3 capacity duplicating L1/L2; L3 eviction must back-invalidate L1/L2 |
| **Exclusive** (classic AMD) | A line lives in **either** L2 or L3, never both | Maximises effective total capacity ($L2 + L3$) | Slightly more victim-transfer traffic between levels |
| **Non-inclusive / NINE** (modern Intel/AMD) | Neither strict rule enforced | Flexible capacity & clean coherence directory | Needs snoop filter to track which cores hold lines |

### Hardware prefetching

When memory misses occur, **hardware prefetchers** monitor access patterns and speculatively fetch upcoming lines *before* the CPU asks:

- **Next-line prefetcher**: always fetches `line + 1` on sequential accesses.
- **Stride prefetcher**: tracks deltas between consecutive miss addresses per PC (notices `addr, addr+256, addr+512, ...`) and runs ahead by several lines.
- **Hardware limits**: most prefetchers stop at **4 KiB page boundaries** (because the next virtual page might point to a completely different physical frame!).

Software can also issue explicit prefetch hints (`__builtin_prefetch`), though modern hardware prefetchers beat manual hints on regular loops. Manual prefetching helps mainly on irregular pointer chasing or hash-table batches where the address is known a few dozen cycles early.

### Virtual vs physical addresses: VIPT and TLBs

Programs generate **virtual addresses**, whereas RAM uses **physical addresses** ([[OS-06]]). Waiting for virtual-to-physical translation *before* starting an L1 lookup would double L1 latency!

The classic trick used in almost every modern L1 cache is **VIPT (Virtually Indexed, Physically Tagged)**:
- Recall that virtual-to-physical translation **does not change the 12-bit page offset** (for 4 KiB pages)!
- As long as `offset_bits + index_bits <= 12` (meaning `cache_size / associativity <= 4 KiB`, e.g., **32 KiB 8-way** or **64 KiB 16-way**!), the index bits live entirely inside the untranslated page offset!
- Hardware reads the **TLB** (Translation Lookaside Buffer, a tiny cache of recent page mappings) **in parallel** with indexing the L1 cache set! By the time the 8 candidate tags emerge from L1 SRAM, the TLB hands over the physical tag for comparison—zero extra cycle penalty, and zero synonym/aliasing bugs!

### Common mistakes

> [!watch] Plugging *global* L2 miss rate into the nested AMAT formula
> Multiplying $m_{L1} \times m_{L2,\text{global}}$ double-counts $m_{L1}$ and wildly underestimates memory latency. Always check whether a problem states *local* or *global* miss rate.

> [!watch] Believing L1 cache size can grow freely without breaking VIPT
> Growing a 4-way L1D from 16 KiB (`16/4 = 4 KiB`, fits in 12 bits) to 64 KiB (`64/4 = 16 KiB`, needs 14 index bits) pushes index bits into the *translated* virtual page number—requiring either **more ways** (e.g., 16-way for 64 KiB), larger base pages (16 KiB on Apple Silicon), or anti-aliasing hardware.

### Check yourself

<details class="answer">
<summary>On a machine with 4 KiB pages, what is the maximum size of a 8-way VIPT L1 cache whose index bits stay strictly inside the page offset?</summary>

$k \times 4\text{ KiB} = 8 \times 4\text{ KiB} = \mathbf{32\text{ KiB}}$. (That's literally why Intel/AMD/ARM chips sat at 32 KiB 8-way L1D for over a decade, then moved to 48 KiB **12-way**!)
</details>

<details class="answer">
<summary>Why do hardware prefetchers usually pause at a 4 KiB page boundary?</summary>

Virtual page `N` and virtual page `N+1` are typically mapped to unrelated physical frames (or page `N+1` might even be unmapped/faulting). Crossing the boundary without TLB translation could fetch garbage or trigger unnecessary page-table lookups.
</details>
