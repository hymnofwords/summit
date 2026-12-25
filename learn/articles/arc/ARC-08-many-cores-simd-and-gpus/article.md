## The 60-second version

Once single-core clocks hit the power wall ([[ARC-03.04]]) and ILP wall ([[ARC-05.05]]), hardware gained speed through **explicit parallelism** across three dimensions:

- **Multicore (MIMD)**: multiple independent cores share one coherent address space using **MESI** cache coherence (and directory protocols at scale). Shared writes bounce lines between caches; **NUMA** adds remote-socket latency ([[ARC-08.01]]).
- **Memory consistency & atomics**: store buffers and reordering make cores disagree on when writes become visible—governed by **TSO** (x86) vs **weak ordering** (ARM/RISC-V). Atomic `CAS` / `LL-SC` plus fences make locks possible ([[ARC-08.02]]).
- **SIMD (vectorisation)**: one instruction operates on 4, 8, or 16 array elements in lockstep across wide registers (`SSE`, `AVX-512`, `NEON`, `RVV`). Use the **roofline model** to check whether you are compute-bound or memory-bandwidth-bound ([[ARC-08.03]]).
- **GPUs (SIMT)**: thousands of tiny throughput-oriented threads grouped into **warps** hide memory latency via fast context switching instead of huge caches. Keep warps **convergent** (avoid branching) and memory accesses **coalesced** ([[ARC-08.04]]).

## Use this when

**Adding more CPU threads makes your program slower instead of faster.** Suspect lock contention, **false sharing** on a 64-byte MESI cache line, or remote **NUMA** access ([[ARC-08.01]]).

**A lock-free flag works on x86-64 and silently hangs on ARM/Apple Silicon.** Classic **weak memory ordering** bug—replace plain loads/stores with acquire/release atomics or fences ([[ARC-08.02]]).

**You are optimising numeric loops, image processing, or ML kernels.** Check SIMD vectorisation, alignment, and roofline arithmetic intensity ([[ARC-08.03]]).

**You are deciding whether a workload belongs on a GPU.** GPUs crush massive uniform data-parallel tasks with high arithmetic intensity; CPUs crush branching, pointer chasing, and tiny latency-sensitive jobs ([[ARC-08.04]]).

**Not this topic:** software locks/monitors live in [[OS-04]], and Amdahl's law / distributed algorithms live in [[DIS-01]].

### Which workers can start together?

You need to brighten a million pixels and then report the brightest result. Start by asking whether changing pixel 8 requires the new value of pixel 7.

Each pixel can brighten independently, so many lanes can apply the same instruction to different pixels. Finding the maximum needs coordination. Let each group report its own brightest value, then compare those winners. Every discarded pixel already lost to someone still in the running, so the final winner is safe.

## When you're stuck on a problem like this

1. **Distinguish coherence from consistency.** **Coherence** orders reads/writes to **one** memory location; **consistency** orders visibility across **multiple** locations ([[ARC-08.01]], [[ARC-08.02]]).
2. **Check warp divergence and coalescing first on GPUs.** An `if` inside a warp runs **both** branches sequentially with masked lanes; strided global reads trigger dozens of wasted memory transactions ([[ARC-08.04]]).
3. **Compute arithmetic intensity (`FLOPs / Byte`) before optimising.** If your kernel lies under the sloped memory roof, fancy ALU tricks won't speed it up at all ([[ARC-08.03]]).
4. **Never forget PCIe transfer cost for GPUs.** Copying 100 MiB to the GPU takes milliseconds—only offload if the GPU compute amortises the trip ([[ARC-08.04]]).

### Three small cases

**An `atomic_fetch_add` counter hits a wall at 16 cores.** Every increment demands exclusive (`M`) ownership of the same MESI line, serialising all 16 cores on interconnect invalidations. Shard into per-thread counters and sum once at the end!

**A GPU kernel slows 2× after adding one `if/else` per pixel.** Threads inside the same 32-thread warp took both paths, serialising both branches.

**A `for` loop fails to auto-vectorise.** Either loop iterations have a cross-iteration dependency, a pointer may alias another (add `restrict`), or an unpredictable call/branch blocks SIMD packing.

### Which lesson to open

- Multicore CPUs, MESI coherence, false sharing, NUMA: [[ARC-08.01]].
- Store buffers, memory consistency (SC/TSO/weak), fences, atomics: [[ARC-08.02]].
- Flynn's taxonomy, SIMD lanes, masking, roofline model: [[ARC-08.03]].
- GPU SMs, warps, SIMT divergence, coalescing, memory hierarchy: [[ARC-08.04]].

## Cheat card

| Concept | Summary |
|---|---|
| **MESI states** | **M**odified (dirty, sole copy), **E**xclusive (clean, sole), **S**hared (clean, ≥1 copy), **I**nvalid |
| **Coherence vs Consistency** | One address vs ordering across multiple addresses |
| **x86 TSO** | Allows `Store -> Load` reordering (via store buffer); preserves `Store -> Store`, `Load -> Load`, `Load -> Store` |
| **ARM / RISC-V Weak** | Allows almost any reordering without barriers or acquire/release atomics |
| **Atomic primitives** | `CAS` (compare-and-swap), `LL/SC` (load-linked/store-conditional), `fetch-and-add` |
| **Roofline** | $\text{Perf} \le \min(\text{Peak FLOP/s},\ \text{Intensity} \times \text{Peak GB/s})$ |
| **GPU warp / wavefront** | 32 threads (NVIDIA) / 64 or 32 (AMD) executing same PC in lockstep |
| **GPU rules** | Coalesce global reads; minimise warp divergence; reuse shared memory |

**One sentence:** Modern throughput comes from doing many things at once—across cores, across vector lanes, and across thousands of GPU threads—while keeping data movement and shared writes tiny.
