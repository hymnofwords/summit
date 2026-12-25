## The 60-second version

CPUs can execute billions of operations per second, while reading main RAM takes ~60–100 nanoseconds—hundreds of wasted cycles. **Caches** hide that gap by keeping small, fast SRAM copies of recently and nearby accessed bytes right next to the core.

- **Locality makes caches work**: **temporal** (reuse what you just touched) and **spatial** (touch neighbours on the same **64-byte cache line**) ([[ARC-06.01]]).
- **Cache address split**: `[ Tag | Index | Offset ]`. Offset picks a byte inside the line; Index picks a set; Tag confirms whether the stored line matches ([[ARC-06.02]]).
- **Associativity** trades hit rate against hardware cost: direct-mapped (1 way) suffers conflict misses; $k$-way set-associative balances speed and conflicts; fully associative eliminates conflicts at high lookup cost ([[ARC-06.02]], [[ARC-06.03]]).
- **Write policies & 3 Cs**: write-back cuts RAM bandwidth using dirty bits; misses are **compulsory** (cold), **capacity** (working set too big), or **conflict** (set collision), plus **coherence** on multicore ([[ARC-06.03]]).
- **Software impact**: sequential array traversal, Struct-of-Arrays (SoA), and cache blocking/tiling regularly yield **5×–50× speedups** with zero algorithmic big-O change ([[ARC-06.05]]).

## Use this when

**Two $O(N^2)$ or $O(N^3)$ loops run at vastly different speeds.** Check row-major vs column-major access order and working-set fit in L1/L2/L3 ([[ARC-06.01]], [[ARC-06.05]]).

**You are sizing a cache or splitting address bits on an exam.** Compute `offset = log2(line_size)`, `num_sets = cache_size / (line_size * ways)`, `index = log2(num_sets)`, `tag = addr_bits - index - offset` ([[ARC-06.02]]).

**You need to calculate average memory latency (AMAT).** Recurse level by level: $\text{AMAT} = \text{HitTime}_1 + \text{MissRate}_1 \times (\text{HitTime}_2 + \text{MissRate}_2 \times \text{MissPenalty}_2)$ ([[ARC-06.01]], [[ARC-06.04]]).

**A multithreaded counter scales worse on 8 cores than on 1.** Check **false sharing**—two threads writing different variables on the same 64-byte cache line ([[ARC-06.05]], [[ARC-08.01]]).

**Not this topic:** OS paging and disk swap live in [[OS-06]] and [[OS-07]]; MESI cache coherence between cores lives in [[ARC-08.01]].

### Why neighbours matter

Imagine an empty cache that fetches 64 bytes at a time. Your array starts at the beginning of one such block and each number occupies four bytes. You read the first number. What else came along?

The block holds sixteen numbers, so the next fifteen are already nearby. Reading them in order can give fifteen cache hits after one miss. Jump forward sixteen numbers each time and every read lands in a fresh block. The same number of additions can now involve many more waits.

## When you're stuck on a problem like this

1. **Confirm units!** Cache capacity is usually in **bytes** (`32 KiB = 2^15`), addresses in **bits** (`32` or `64`), and line size in **bytes** (`64 B = 2^6`). Never divide bytes by bits! ([[ARC-06.02]]).
2. **Distinguish *local* vs *global* miss rate.** In multi-level AMAT, multiply by the **local** miss rate of L2 (misses out of accesses *that reached L2*), not global miss rate ([[ARC-06.04]]).
3. **Count tag/metadata overhead separately from data capacity.** "32 KiB cache" always means 32 KiB of **data** payload; tags, valid, dirty, and LRU bits sit on top ([[ARC-06.02]]).
4. **Watch power-of-two array strides!** Stepping through memory by `4096` bytes can map every access to the exact same cache set, triggering catastrophic **conflict misses** even when 98% of the cache sits empty ([[ARC-06.03]], [[ARC-06.05]]).

### Three small cases

**Transposing or summing a matrix column-by-column is 10× slower than row-by-row.** In C/Python/row-major arrays, consecutive elements in a column lie `N * sizeof(T)` bytes apart—each read pulls a full 64-byte cache line, uses 4 or 8 bytes, and discards the rest.

**A `linked list` traversal gets crushed by a `vector` of the same size.** Vector elements sit contiguously, triggering spatial locality and hardware stride prefetching; linked list nodes scatter across the heap (**pointer chasing**).

**Adding 64-byte padding between two atomic counters makes a parallel loop 8× faster.** They stopped bouncing the same cache line back and forth between CPU cores (false sharing).

### Which lesson to open

- Locality, SRAM vs DRAM, latency ladder, AMAT: [[ARC-06.01]].
- Cache lines, offset/index/tag bit math, associativity, overhead: [[ARC-06.02]].
- Replacement policies, write-through/back, the 3 Cs: [[ARC-06.03]].
- L1/L2/L3 multi-level AMAT, inclusion, prefetching, VIPT, TLBs: [[ARC-06.04]].
- Matrix order, AoS vs SoA, tiling/blocking, false sharing: [[ARC-06.05]].

## Cheat card

| Parameter / Concept | Formula / Typical Value |
|---|---|
| Offset bits | $\log_2(\text{block size in bytes})$ (64 B → 6 bits) |
| Number of sets $S$ | $\text{Data capacity} / (\text{block size} \times \text{ways } k)$ |
| Index bits | $\log_2(S)$ (0 bits for fully associative) |
| Tag bits | $\text{Address bits} - \text{Index bits} - \text{Offset bits}$ |
| AMAT (single level) | $\text{HitTime} + \text{MissRate} \times \text{MissPenalty}$ |
| Typical latencies | L1: ~1 ns (4 cyc), L2: ~4 ns, L3: ~15 ns, DRAM: ~70 ns |
| Cache line size | 64 bytes (x86-64, most ARM); 128 bytes (Apple Silicon) |
| Write-back vs through | Write-back writes RAM only on eviction (needs dirty bit) |
| 3 Cs (+1) | Compulsory (cold), Capacity (too small), Conflict (set clash), Coherence |

**One sentence:** Fast memory is small and big memory is slow—caches bridge the gap whenever your data layout respects temporal and spatial locality.
