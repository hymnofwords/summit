---
id: ARC-08.04
title: "GPU architecture and SIMT execution"
level: L4
hard: true
prereqs: ["ARC-08.03"]
cues: ["GPU architecture", "SIMT", "streaming multiprocessor", "SM", "warp", "wavefront", "warp divergence", "memory coalescing", "shared memory", "occupancy", "PCIe bottleneck", "HBM"]
---

> [!story] A sports car vs a fleet of cargo trains
> A **CPU core** is a Formula 1 race car: huge engine, giant suspension, smart GPS (branch predictor, OoO ROB, huge L1/L2 caches) designed to get *one* passenger from A to B in minimum time (**latency**). A **GPU** is a thousand modest train cars running on parallel tracks: minimal fancy routing per car, tiny caches, yet hauling *millions* of uniform passengers simultaneously (**throughput**).

CPUs dedicate most of their silicon area to **control logic and caches** to make one thread fly. GPUs flip that budget: they spend most of their transistors on **thousands of simple ALUs** plus ultra-wide high-bandwidth memory (**GDDR6 / HBM**, reaching **1–3+ TB/s**!).

### Inside a GPU: SMs, warps, and SIMT

A GPU is organized into dozens or hundreds of **Streaming Multiprocessors (SMs)** (called Compute Units on AMD). Each SM schedules hundreds of lightweight hardware threads grouped into **warps** of **32 threads** (called **wavefronts** of 64 or 32 on AMD).

This model is called **SIMT (Single Instruction, Multiple Threads)**:
- Unlike explicit SIMD where the programmer packs lanes manually, you write scalar code describing **one thread** (`idx = blockIdx.x * blockDim.x + threadIdx.x;`).
- Hardware automatically runs 32 threads together in lockstep, sharing **one** instruction fetch/decode unit!
- **Latency hiding via massive multithreading**: instead of huge caches to avoid a 400-cycle memory miss, an SM keeps **dozens of warps resident** in a gigantic register file. The instant Warp 0 stalls waiting on DRAM, the SM switches to Warp 1 in **zero cycles**!

### The two cardinal GPU performance rules

#### 1. Avoid warp divergence

What happens when threads *inside the same 32-thread warp* disagree on an `if / else`?

```pseudo
if (thread_id % 2 == 0) {
    do_A()          // 16 even lanes active; 16 odd lanes MASKED OFF
} else {
    do_B()          // 16 odd lanes active; 16 even lanes MASKED OFF
}
```

The hardware has **only one instruction stream per warp**, so it must execute `do_A()` first (masking off odd threads), **then** execute `do_B()` (masking off even threads)—paying the sum of *both* branches (**warp divergence**)!
- *Note*: if all 32 threads in a warp take the same path (even if *different* warps disagree), divergence is **zero**!

#### 2. Coalesce global memory accesses

When 32 threads in a warp execute a load from global GPU memory simultaneously, the memory controller checks whether their target addresses lie **contiguously** (fitting into one or two 32/128-byte cache-line transactions).
- **Coalesced** (`a[thread_id]`): all 32 `float`s = 128 bytes $\to$ **1 single memory transaction**!
- **Uncoalesced / strided** (`a[thread_id * 32]`): 32 addresses hit 32 different lines $\to$ **32 separate memory transactions** (wasting **97% of memory bandwidth**!).

### GPU memory hierarchy

| Memory Tier | Scope | Latency | Notes |
|---|---|---|---|
| **Registers** | Private per thread | ~1 cyc | Huge file per SM; too many regs/thread lowers **occupancy** |
| **Shared Memory** (on-chip scratchpad) | Shared inside a thread block | ~20–30 cyc | Software-managed SRAM; watch **bank conflicts** |
| **L1 / L2 Cache** | L1 per SM; L2 chip-wide | ~30 / ~200 cyc | Smaller per thread than CPU |
| **Global Memory** (VRAM / HBM) | All threads + host DMA | ~300–600 cyc | Huge bandwidth (500 GB/s – 3+ TB/s) |

### CPU vs GPU comparison & the PCIe bottleneck

| Property | Multicore CPU | Discrete GPU |
|---|---|---|
| Design goal | **Low latency** for complex serial code | **Peak throughput** for data-parallel kernels |
| Core count | 4–192 fat OoO cores | 1,000s–16,000+ lean in-order SIMT lanes |
| Branch prediction / OoO | Massive | Minimal / none |
| Memory bandwidth | ~50–400 GB/s | ~500–3,350+ GB/s |
| Best workloads | OS, databases, compilers, branching, trees | Graphics, matrix multiply, deep learning, physics, crypto |

For discrete GPUs, **PCIe host-to-device copy overhead** (~15–63 GB/s vs ~1,000+ GB/s on-GPU!) frequently dominates runtime if you copy tiny buffers back and forth every step. Keep data resident on the GPU across many kernels! *(Integrated GPUs and Apple Silicon use **unified memory**, eliminating PCIe copies at the cost of sharing DRAM bandwidth with the CPU.)*

### Common mistakes

> [!watch] Branching across odd/even threads expecting parallel speedup
> Even-vs-odd inside a single warp runs at half speed (or worse for multi-way `switch`), because hardware serialises every taken path across the 32 lanes.

> [!watch] Forgetting occupancy vs register pressure
> Using slightly too many local variables per thread can halve how many warps fit simultaneously on an SM, leaving the GPU unable to hide VRAM latency.

### Check yourself

<details class="answer">
<summary>Suppose a 32-thread warp hits an `if (x) { A; } else { B; }` where 31 threads take `A` and 1 thread takes `B`. How many branch bodies does the warp execute?</summary>

**Both `A` and `B`!** Even a single divergent thread forces the whole warp to execute `B` with 31 lanes masked off, wasting ~97% of the ALU slots during `B`.
</details>

<details class="answer">
<summary>Why can GPUs stay fast with much smaller L1/L2 caches per thread than CPUs?</summary>

Instead of caching to prevent misses, GPUs maintain **thousands of active warps in registers** and switch instantaneously to ready warps whenever one warp stalls on VRAM (**latency hiding**).
</details>
