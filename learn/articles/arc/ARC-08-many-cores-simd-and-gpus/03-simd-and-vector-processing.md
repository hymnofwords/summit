---
id: ARC-08.03
title: "SIMD, vector processing and the roofline model"
level: L4
hard: false
prereqs: ["ARC-06.05"]
cues: ["SIMD", "Flynn taxonomy", "SISD SIMD MISD MIMD", "AVX", "AVX-512", "SSE", "NEON", "SVE", "RVV", "vectorization", "tail loop", "masking", "roofline model", "arithmetic intensity"]
---

> [!story] Stamping eight envelopes at once
> If you must stamp 1,000 envelopes, you could pick up one stamp, press it 1,000 times (**scalar / SISD**)—or mount 8 stamps on a single wooden bar and press 8 envelopes in one motion (**SIMD**). Same instruction fetch, same loop control overhead, **8× the work per clock cycle**!

**Data-Level Parallelism (DLP)** processes whole arrays of uniform numbers identically. **Flynn's taxonomy** classifies the four ways instructions and data streams combine:

| Class | Meaning | Real Example |
|---|---|---|
| **SISD** | Single Instruction, Single Data | Classic scalar single-core CPU |
| **SIMD** | Single Instruction, Multiple Data | AVX/NEON vector lanes, classic vector processors |
| **MISD** | Multiple Instruction, Single Data | Rare (fault-tolerant voting systems like Space Shuttle computers) |
| **MIMD** | Multiple Instruction, Multiple Data | Multicore CPUs, compute clusters |

### Packed SIMD vs scalable vectors

Inside modern CPUs sit wide vector registers alongside the scalar register file:

| Extension | Architecture | Vector Width | 32-bit `float`s per register |
|---|---|---:|---:|
| **SSE** | x86-64 (baseline) | 128-bit | 4 |
| **AVX / AVX2** | x86-64 (modern) | 256-bit | 8 |
| **AVX-512** | x86-64 (server / newer) | 512-bit | 16 |
| **NEON** | ARMv8 / Apple Silicon | 128-bit | 4 |
| **SVE / SVE2 / RVV** | ARM / RISC-V (scalable) | Variable (128–2048 bit) | Hardware-determined (**vector-length agnostic!**) |

**Why scalable vectors (SVE/RVV) matter:** fixed SIMD forces you to recompile binaries for SSE → AVX → AVX-512 every generation. Vector-length-agnostic ISAs query the hardware lane count at runtime so **one binary** automatically scales across wider chips!

### How vectorisation works (with alignment & tail loops)

Consider `for i in 0..N: c[i] = a[i] + b[i]` on `float`s with 256-bit AVX (8 lanes):

```text
  ymm0 = [ a[i+7] | a[i+6] | a[i+5] | a[i+4] | a[i+3] | a[i+2] | a[i+1] | a[i+0] ]
  ymm1 = [ b[i+7] | b[i+6] | b[i+5] | b[i+4] | b[i+3] | b[i+2] | b[i+1] | b[i+0] ]
  vaddps ymm2, ymm0, ymm1    --> adds ALL 8 floats in ONE instruction!
```

Two practical details compilers handle:
1. **Tail (cleanup) loop**: if `N = 1003` (not a multiple of 8), run 125 vector iterations covering `0..999`, then handle the remaining 3 elements with a scalar loop—or **predicate/mask** the final vector instruction (`AVX-512`, `SVE`, `RVV`).
2. **Branchless masking**: `if (a[i] > 0) b[i] = a[i]; else b[i] = -a[i];` becomes a vector compare producing an all-1s/all-0s bitmask, then a masked **blend/select** across all 8 lanes with zero branching!

### The Roofline Model: compute-bound vs memory-bound

Adding 16-wide SIMD will **not** speed up a loop if RAM can't feed it fast enough! Define **Arithmetic Intensity ($I$)**:
$$I = \frac{\text{FLOPs performed}}{\text{Bytes transferred from DRAM}}$$

The **Roofline Model** caps achievable performance at:
$$\text{Attainable FLOP/s} \le \min\bigl(\text{Peak FLOP/s},\ I \times \text{Peak Memory Bandwidth (B/s)}\bigr)$$

#### Worked example: vector add vs matrix multiply

Suppose a CPU has **Peak = 1,000 GFLOP/s** and **DRAM Bandwidth = 50 GB/s**. The **ridge point** sits at $I^* = 1000 / 50 = \mathbf{20\text{ FLOP/byte}}$:
- **Vector add** (`c[i] = a[i] + b[i]` on 4-byte `float`s): 1 FLOP, reads `a[i]` (4 B) + reads `b[i]` (4 B) + writes `c[i]` (4 B) = 12 bytes $\implies I = 1/12 \approx \mathbf{0.083\text{ FLOP/byte}}$.
  - Ceiling $= 0.083 \times 50 = \mathbf{4.17\text{ GFLOP/s}}$! **99.6% of peak ALU capacity sits idle**—purely **memory-bandwidth-bound**.
- **Blocked matrix multiply** ($N \times N$ with tile $T$): $2N^3$ FLOPs, DRAM traffic $O(N^3 / T)$ $\implies I \propto T$ (easily exceeds `20–100+ FLOP/byte`!)—**compute-bound**, where AVX/FMA/tensor cores shine!

### Common mistakes

> [!watch] Expecting 8× speedup from AVX2 on `c[i] = a[i] + b[i]`
> As the roofline shows, huge arrays are limited by DRAM bandwidth, not ALU speed. SIMD gives massive speedups when data fits in **L1/L2 cache** or has **high arithmetic intensity**.

> [!watch] Blocking auto-vectorisation with possible pointer aliasing
> In C/C++, if the compiler cannot prove `c` doesn't overlap `a` or `b`, it must emit conservative scalar code (or a runtime overlap check). Adding `restrict` or `__restrict` unlocks vectorisation.

### Check yourself

<details class="answer">
<summary>On a machine with 2,000 GFLOP/s peak and 100 GB/s bandwidth, what is the maximum performance of a kernel with arithmetic intensity 4 FLOP/byte?</summary>

Ridge point is `2000 / 100 = 20 FLOP/byte`. Since `4 < 20`, it is **memory-bound** at $\min(2000,\ 4 \times 100) = \mathbf{400\text{ GFLOP/s}}$ (only 20% of peak compute).
</details>

<details class="answer">
<summary>Why is Struct-of-Arrays (SoA, [[ARC-06.05]]) ideal for SIMD?</summary>

SIMD loads expect contiguous `x[0], x[1], x[2], x[3]` packed back-to-back. With AoS, `x` fields are separated by stride jumps, forcing expensive gather/shuffle instructions.
</details>
