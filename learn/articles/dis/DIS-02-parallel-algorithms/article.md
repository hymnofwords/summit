## The 60-second version

Good parallel algorithms are both **work-efficient** ($T_1 = O(T_{\text{seq}})$) and **low-span** ($T_\infty = O(\log^k n)$), while respecting real CPU caches and memory bandwidth.

- **Map, Reduce, and Scan:** Embarrassingly parallel **map** has $O(1)$ span; **tree reduction** folds associative ops in $O(n)$ work, $O(\log n)$ span. **Blelloch's exclusive scan (prefix sum)** runs an upsweep + downsweep tree pass in **$O(n)$ work and $O(\log n)$ span**, unlocking parallel stream compaction, quicksort partitioning, and radix sort ([[DIS-02.01]]).
- **Parallel sorting:** Binary-search splitting lets **parallel merge** run in $O(\log^2 n)$ span (so mergesort runs in $O(n \log n)$ work, $O(\log^2 n)$ span). **Bitonic sort** is a GPU/FPGA-friendly oblivious sorting network; **sample sort** excels on distributed clusters ([[DIS-02.02]]).
- **Parallel graphs:** **Level-synchronous BFS** expands whole frontiers in parallel, **direction-optimizing BFS** switches top-down ↔ bottom-up for power-law graphs, and **Shiloach–Vishkin** / pointer jumping find connected components in $O(\log n)$ rounds ([[DIS-02.03]]).
- **Runtimes and hardware:** **Work-stealing deques (Chase–Lev)** schedule fork-join DAGs efficiently. Real speed hinges on avoiding **false sharing** (MESI cache-line bouncing), preserving **NUMA locality**, and knowing whether your kernel is **memory-bound or compute-bound** on the **Roofline model** ([[DIS-02.04]]).

## Use this when

**A loop looks sequential because iteration $i$ depends on `sum` or `pos`.** Rewrite it using **reduce** or **prefix sum (scan)** — any associative operator unlocks $O(\log n)$ depth! ([[DIS-02.01]]).

**Adding threads actually makes a tight counter loop *slower*.** Suspect **false sharing** — two threads mutating distinct variables inside the same 64-byte cache line ([[DIS-02.04]]).

**Optimizing a GPU or HPC kernel.** Plot its **arithmetic intensity** (FLOPs / byte) on the **Roofline curve** to check whether vectorizing math or cutting RAM reads actually helps ([[DIS-02.04]]).

**Not this topic:** Amdahl's/Gustafson's laws and Brent's theorem live in [[DIS-01]]; cluster-scale MapReduce/Spark lives in [[DIS-08]].

### Adding in pairs

Write eight numbers on cards. Four people can each add a pair at the same time. That leaves four totals, then two, then one. Did the group do less arithmetic?

Count the additions. Four plus two plus one still makes seven, just as in a running sum. What shrank was the longest chain of dependent steps, from seven down to three. This distinction between total work and the time along a chain explains why parallel algorithms need both measures.

## When you're stuck on a problem like this

Walk down from algorithmic depth to microarchitectural reality.

1. **Check associativity.** Reductions and scans require $(a \oplus b) \oplus c = a \oplus (b \oplus c)$. Note IEEE 754 floating-point addition is *not* strictly associative — parallel reduction order can slightly shift rounding bits ([[DIS-02.01]]).
2. **Avoid fine-grained atomics on hot addresses.** Replace one global atomic counter with per-thread local accumulators merged via tree reduction or scan ([[DIS-02.01]], [[DIS-02.04]]).
3. **Check cache-line padding.** Pad per-thread struct counters to 64 bytes (`alignas(64)`) to kill MESI invalidation ping-pong ([[DIS-02.04]]).
4. **Coarsen recursion.** Stop spawning parallel tasks once subproblem size falls below a grain threshold (e.g., 1,000–4,000 items) ([[DIS-02.02]], [[DIS-02.04]]).

### Three small cases

**Parallel filter ("keep all even numbers in order") seems impossible without a shared output index.** Compute a `0/1` flag array, run **exclusive prefix sum** to get every kept element's exact output index, then scatter in $O(1)$ parallel span!

**Parallel BFS crawls on a social-network graph.** A single celebrity hub expands 10 million duplicate edges in top-down mode. Switch to **bottom-up** frontier pulling when the active frontier grows large.

**A matrix operation runs at only 5% of peak CPU FLOPs.** Its arithmetic intensity is below the Roofline ridge point — it is **memory-bandwidth bound**. Apply cache blocking (tiling) to reuse loaded bytes.

## Cheat card

- **Blelloch scan:** Upsweep (reduce into root), set root = identity `0`, Downsweep (swap left/right + add). Work $O(n)$, Span $O(\log n)$.
- **Parallel sorting work/span:**
  - Mergesort (with parallel merge): $O(n \log n)$ work, $O(\log^2 n)$ span (or $O(\log^3 n)$ naive).
  - Bitonic network: $O(n \log^2 n)$ work, $O(\log^2 n)$ span (not work-efficient, data-oblivious).
  - Sample sort: low communication on clusters (`1` shuffle round).
- **Work-stealing deque (Chase–Lev):** Owner pushes/pops **bottom (LIFO, hot cache)**; thieves steal **top (FIFO, big chunks)**.
- **Cache line size:** 64 bytes on x86-64 / ARM64 (Apple Silicon uses 128 B).
- **Roofline bound:** $\text{Perf} \le \min(\text{Peak FLOP/s}, \; \text{BW} \times \text{Arithmetic Intensity})$.
