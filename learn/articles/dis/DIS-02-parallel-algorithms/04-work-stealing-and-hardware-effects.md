---
id: DIS-02.04
title: "Work stealing, cache coherence, NUMA and the Roofline model"
level: L3
hard: true
prereqs: ["DIS-01.04", "ARC-01"]
cues: ["work stealing", "Chase-Lev deque", "MESI", "cache coherence", "false sharing", "NUMA", "Roofline model", "arithmetic intensity"]
---

Even a theoretically optimal $O(n)$ work, $O(\log n)$ span algorithm can crawl in practice if the runtime scheduler or CPU memory hierarchy fights against it.

### Work-stealing schedulers (Cilk / Chase–Lev deque)

Fork-join runtimes (Cilk, Intel TBB, Rayon, Java `ForkJoinPool`, Go goroutines) avoid a single locked global task queue. Instead, **every worker thread owns a local double-ended queue (deque)**:
- **Owner thread** pushes and pops tasks at the **bottom** (**LIFO**): executes the smallest, freshest child first — keeping data hot in L1/L2 cache and bounding memory depth!
- **Idle thief thread** picks a random victim and **steals from the top** (**FIFO**): steals the *oldest, largest* unstarted subtree, maximizing work per steal and minimizing contention!

Blumofe & Leiserson (1999) proved that randomized work stealing executes a DAG in expected time:
$$T_P \le \frac{T_1}{P} + O(T_\infty)$$
matching Brent's optimal bound automatically with minimal communication. The **Chase–Lev lock-free deque** uses a single atomic CAS only when thieves contend on the top (or when the last single item sits in the deque).

### Cache coherence (MESI) and false sharing

Each CPU core has private L1/L2 caches holding **64-byte cache lines** (128 B on Apple Silicon). Hardware keeps caches coherent using the **MESI protocol** (`Modified`, `Exclusive`, `Shared`, `Invalid`). Whenever Core 0 writes to *any byte* in a cache line, it broadcasts an invalidation forcing Core 1 to evict that entire 64-byte line from its cache!

**False sharing** occurs when two threads update *completely unrelated variables* that happen to sit side-by-side inside the **same 64-byte cache line** (e.g., `int counts[8]` indexed by `tid`!). Cores ping-pong ownership of the line across the interconnect on every write, running **$10\times$–$50\times$ slower** than single-threaded!

**Fix:** Accumulate in thread-local stack variables and write once at the end, *or* align/pad each slot to a full cache line (64 bytes).

### NUMA locality

Multi-socket servers split RAM into **NUMA (Non-Uniform Memory Access)** nodes: accessing RAM attached to a *remote* socket crosses an inter-socket bus (higher latency, lower bandwidth). Linux uses **first-touch allocation**: a memory page is placed on the NUMA node of the thread that *first writes to it*. Initialize large arrays **in parallel** using the same thread affinity that will later process them!

### The Roofline performance model

Before tuning a kernel, calculate its **Arithmetic Intensity (AI)**:
$$\text{AI} = \frac{\text{FLOPs performed}}{\text{Bytes transferred to/from DRAM}} \quad [\text{FLOP/byte}]$$

The **Roofline model** upper-bounds attainable performance by two ceilings:

$$\text{Perf}_{\max} = \min\bigl(\text{Peak FLOP/s}, \; \text{Memory BW} \times \text{AI}\bigr)$$

- **Below the ridge point** ($\text{AI} < \text{Peak FLOP/s} \div \text{BW}$): **memory-bound**. Adding vector math does nothing; you must cut DRAM traffic via **cache tiling / blocking** or compression.
- **Above the ridge point**: **compute-bound**. Now SIMD, FMA, or extra ALUs pay off directly.

Example: Modern CPU with `1000 GFLOP/s` peak and `100 GB/s` DRAM bandwidth has ridge point `10 FLOP/byte`. Vector dot product (`2 FLOPs` per `16 bytes` read → `AI = 0.125`) is hopelessly memory-bound at `12.5 GFLOP/s` (1.25% of peak!), whereas tiled matrix multiply ($O(n^3)$ FLOPs / $O(n^2)$ bytes) climbs high onto the flat compute roof.

<details class="answer">
<summary>Check: Eight threads each increment `counters[tid]` in a tight loop (`struct { int64_t val; } counters[8]`). Why is it dramatically slower than eight independent local counters?</summary>

All eight 8-byte integers fit inside a **single 64-byte cache line**! Every increment invalidates that line in the other seven cores' caches (**false sharing**), turning L1 hits into costly cross-core MESI coherence bounces. Padding each entry to 64 bytes eliminates the slowdown.
</details>
