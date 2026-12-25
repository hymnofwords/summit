---
id: DIS-01.01
title: "Concurrency, parallelism, Flynn's taxonomy and metrics"
level: L1
hard: false
prereqs: ["ARC-01"]
cues: ["concurrency vs parallelism", "Flynn taxonomy", "SIMD", "MIMD", "speedup", "efficiency", "superlinear speedup", "ILP", "TLP", "DLP"]
---

People often treat **concurrency** and **parallelism** as synonyms, yet Rob Pike's crisp distinction captures the difference:
- **Concurrency** is about **structure** — composing independently executing tasks (timers, I/O handlers, UI threads) that *can* make progress in overlapping time periods, even on a single CPU core via time-slicing.
- **Parallelism** is about **execution** — physically running multiple calculations at the exact same instant across multiple execution units to finish work faster.

### Forms of hardware parallelism and Flynn's taxonomy

![Amdahl's Law speedup curves for parallel fractions p = 0.50, 0.90, 0.95, and 0.99 versus number of CPU cores N](img/overview.svg)

Modern machines stack four layers of parallelism:
1. **ILP (Instruction-Level Parallelism):** Pipelining, superscalar issue, and out-of-order execution inside one core ([[ARC-01]]).
2. **DLP (Data-Level Parallelism):** One instruction operating across a vector of values simultaneously (AVX-512, GPU warps).
3. **TLP (Thread-Level Parallelism):** Multiple cores sharing coherent RAM (OpenMP, pthreads, Java/Rust threads).
4. **Distributed / cluster parallelism:** Separate machines connected by a network communicating via messages (MPI, Spark, RPC).

**Flynn's taxonomy (1966)** classifies architectures by instruction and data streams:

| Class | Meaning | Classic example |
|---|---|---|
| **SISD** | Single Instruction, Single Data | Classic sequential CPU |
| **SIMD** | Single Instruction, Multiple Data | CPU vector registers (SSE/AVX), GPU warps (SIMT) |
| **MISD** | Multiple Instruction, Single Data | Rare; fault-tolerant redundant flight computers |
| **MIMD** | Multiple Instruction, Multiple Data | Multicore CPUs, distributed clusters |

### Speedup, efficiency and cost

Let $T_{\text{seq}}$ be the runtime of the **best known sequential algorithm** (not merely the parallel code run on 1 thread!), and let $T_P$ be the runtime on $P$ processors:

- **Speedup:** $S(P) = \frac{T_{\text{seq}}}{T_P}$
- **Efficiency:** $E(P) = \frac{S(P)}{P} = \frac{T_{\text{seq}}}{P \cdot T_P}$ (fraction of hardware actively doing useful work; ideal is $1.0$ = 100%)
- **Cost (total processor-time):** $C(P) = P \cdot T_P$. An algorithm is **cost-optimal** (or **work-efficient**) if $C(P) = \Theta(T_{\text{seq}})$.

> [!watch] Can speedup exceed $P$ (superlinear speedup)?
> Normally $S(P) \le P$, because a single core could simulate all $P$ cores in time at most $P \cdot T_P$. Occasionally real benchmarks measure **$S(P) > P$** — almost always because splitting a large dataset across $P$ cores lets each chunk fit inside **faster L2/L3 caches** (or RAM instead of disk), turning cache misses into hits!

<details class="answer">
<summary>Check: A parallel algorithm runs in 12 s on 1 core and 3 s on 8 cores, while the best sequential algorithm takes 6 s. What are its true speedup and efficiency?</summary>

Using the best sequential baseline ($T_{\text{seq}} = 6\text{ s}$): **true speedup** $S(8) = 6 / 3 = \mathbf{2.0\times}$ (not $4.0\times$!), and **efficiency** $E(8) = 2 / 8 = \mathbf{25\%}$. Always measure against the best sequential baseline.
</details>
