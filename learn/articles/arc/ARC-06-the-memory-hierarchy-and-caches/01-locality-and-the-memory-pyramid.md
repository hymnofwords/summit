---
id: ARC-06.01
title: "Locality and the memory pyramid"
level: L2
hard: false
prereqs: ["ARC-03.01"]
cues: ["memory hierarchy", "SRAM vs DRAM", "temporal locality", "spatial locality", "latency numbers", "working set", "AMAT", "average memory access time", "cache line"]
---

> [!story] The desk, the bookshelf, and the city library
> Keeping every book ever written on your desk is impossible—it won't fit. Walking to the city library every time you need one sentence takes an hour. So you keep the 3 books you are actively reading on your desk (**L1**), a stack of reference volumes on your bookshelf (**L2/L3**), and a bigger pile in the home closet (**RAM**), visiting the library (**SSD/HDD**) only rarely. Even though the desk holds a tiny fraction of all books, 98% of your lookups finish in one arm's reach!

Over the past 40 years, CPU speed grew far faster than DRAM latency shrank—a gap called the **Memory Wall**. Bridging that ~100×–300× speed gulf relies on one empirical property of almost all programs: **locality of reference**.

![Memory hierarchy pyramid from CPU registers through L1, L2, and L3 SRAM caches to DRAM and NVMe SSD with typical capacities and latencies.](img/overview.svg)

### Two kinds of locality

1. **Temporal locality** (time): if a program accesses address `A`, it is very likely to access `A` again *soon* (examples: loop counters, accumulator variables, stack top, hot functions, hash tables).
2. **Spatial locality** (space): if a program accesses address `A`, it is very likely to access addresses *near* `A` soon (examples: array scans, struct fields read together, sequential instruction execution).

To exploit **spatial locality**, caches do **not** transfer single bytes from RAM—they transfer fixed chunks called **cache lines** (or **blocks**), typically **64 bytes** (128 bytes on Apple M-series).

### SRAM vs DRAM vs Flash vs Disk

| Level | Technology | Typical Size | Typical Latency | Volatile? | Why it exists |
|---|---|---:|---:|:-:|---|
| Registers | Flip-flops | ~1–4 KiB | < 0.3 ns (~1 cyc) | Yes | Direct ALU inputs |
| **L1 cache** | 6T SRAM | 32–64 KiB / core | ~1 ns (3–5 cyc) | Yes | Split L1I/L1D, ultra-fast |
| **L2 cache** | SRAM | 256 KiB–2 MiB / core | ~3–5 ns (12–16 cyc) | Yes | Absorbs L1 misses |
| **L3 cache (LLC)** | SRAM | 8–96 MiB (shared) | ~12–20 ns (40–60 cyc) | Yes | Shared across cores, filters RAM |
| **Main RAM** | DRAM (1T+1C) | 8–512 GiB | ~60–100 ns (~200–300 cyc) | Yes | Dense, cheap, needs refresh |
| **NVMe SSD** | NAND Flash | 256 GiB–8 TiB | ~50–150 µs | No | Persistent block storage |
| **HDD** | Magnetic platter | 1–20 TiB | ~5–12 ms | No | Bulk archival storage |

Notice the human-scale analogy! If **1 CPU cycle (0.3 ns)** were **1 second**:
- L1 hit (~4 cyc) = **4 seconds** (reach across the desk)
- L2 hit (~14 cyc) = **14 seconds** (walk to bookshelf)
- L3 hit (~45 cyc) = **45 seconds** (walk down the hall)
- DRAM access (~250 cyc) = **~4 minutes** (walk to the store)
- NVMe SSD (~100 µs) = **~3.8 days** (fly across the continent)
- HDD seek (~10 ms) = **~1 year!**

Why isn't all RAM made of SRAM? Each SRAM bit needs **6 transistors** (fast, no refresh, bulky, expensive, leaky). Each DRAM bit needs only **1 transistor + 1 tiny capacitor** (ultra-dense, cheap, leaks charge so it must be **refreshed** every ~64 ms, destructive reads that must be written back).

### Average Memory Access Time (AMAT)

$$\text{AMAT} = \text{HitTime} + \text{MissRate} \times \text{MissPenalty}$$

- **Hit rate** ($h$): fraction of accesses found in cache. **Miss rate** ($m = 1 - h$).
- **Hit time**: time to check cache and return data on a hit.
- **Miss penalty**: *extra* time paid to fetch the missing line from the lower level.

#### Worked example

L1 hit time is `1 ns`, DRAM miss penalty is `100 ns`. Compare 95% vs 99% hit rate:
- At 95% hit rate (`m = 0.05`): $\text{AMAT} = 1 + 0.05 \times 100 = \mathbf{6\text{ ns}}$.
- At 99% hit rate (`m = 0.01`): $\text{AMAT} = 1 + 0.01 \times 100 = \mathbf{2\text{ ns}}$.

Cutting the miss rate by 4 percentage points made memory **3× faster**! That's why cache performance is always discussed in terms of **miss rate**, never raw hit rate.

### Common mistakes

> [!watch] Saying 98% hit rate vs 99% hit rate is "only a 1% difference"
> A jump from 98% to 99% **cuts misses in half** (from 2% to 1%), slashing miss traffic and often nearly doubling performance on memory-bound code!

> [!watch] Using `HitTime` and `MissPenalty` ambiguously
> Some textbooks define `MissPenalty` as the *total* miss service time (so formula is `h * HitTime + m * MissTime`). Both are equivalent as long as `MissPenalty = MissTime - HitTime`—check which convention a question uses!

### Check yourself

<details class="answer">
<summary>What is the AMAT if L1 hit time is 4 cycles, miss rate is 3%, and miss penalty is 200 cycles?</summary>

$4 + 0.03 \times 200 = 4 + 6 = \mathbf{10\text{ cycles}}$. Even a tiny 3% miss rate more than doubles average latency!
</details>

<details class="answer">
<summary>Give one real code example exhibiting temporal locality only, and one exhibiting spatial locality only.</summary>

- **Temporal only**: reading a single loop variable `sum` or calling a tiny function repeatedly (same address over and over).
- **Spatial only**: streaming sequentially through a giant 1 GiB array once (`for i in 0..N: total += a[i]`)—each element is read once, yet adjacent elements share a 64-byte cache line.
</details>
