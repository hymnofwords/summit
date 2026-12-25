---
id: ARC-08.01
title: "Multicore CPUs and cache coherence"
level: L4
hard: true
prereqs: ["ARC-06.03"]
cues: ["multicore", "cache coherence", "MESI", "MOESI", "snooping", "directory-based coherence", "false sharing", "true sharing", "NUMA", "write propagation", "write serialization"]
---

> [!story] Four cooks sharing one recipe binder
> Each cook keeps a personal photocopy of page 12 on their station (**private L1 cache**). As long as everyone only *reads*, all four copies match happily. The instant Cook 2 scribbles "change salt to 1 tsp" on her copy, Cooks 1, 3, and 4 are staring at **stale nonsense**! Either Cook 2 shouts across the kitchen "cross out your page 12!" (**snooping invalidate**) or a receptionist tracks exactly who checked out page 12 and notifies only them (**directory protocol**).

Put 8 or 64 CPU cores on one chip, each with its own private L1 and L2 caches ([[ARC-06.04]]), and they must maintain one unified illusion of RAM. That problem is **cache coherence**—ensuring all cores see a consistent history for any single memory address:
1. **Write propagation**: a write by one core must eventually become visible to every other core.
2. **Write serialisation**: all cores agree on the exact same *order* of writes to any single cache line.

![Comparison of scalar SISD execution, 4-wide SIMD vector lanes, and GPU SIMT warps on a streaming multiprocessor.](img/overview.svg)

### The MESI coherence protocol

Each 64-byte cache line carries a 2-bit state inside every private cache:

| State | Valid? | Dirty (vs RAM)? | May other caches hold it? | Read / Write permission |
|---|:-:|:-:|:-:|---|
| **M**odified | Yes | **Yes** | **No** (sole owner) | Read & Write locally |
| **E**xclusive | Yes | No (clean) | **No** (sole owner) | Read; upgrade to **M** silently on write! |
| **S**hared | Yes | No (clean) | Possibly yes | Read only; must invalidate others before writing |
| **I**nvalid | **No** | — | — | Miss! Must fetch from another cache or RAM |

#### Worked MESI trace (two cores, cache line `X`)

Start: both Core 0 and Core 1 hold `X` in **I** (invalid). RAM has `X = 10`.

| Step | Action | Bus / Interconnect Message | Core 0 State | Core 1 State | RAM `X` |
|---|---|---|---|---|---:|
| 1 | Core 0 reads `X` | `BusRd(X)` — nobody else has it | **E** (`10`) | I | 10 |
| 2 | Core 0 writes `X = 20` | *(none! Silent upgrade E→M!)* | **M** (`20`) | I | 10 |
| 3 | Core 1 reads `X` | `BusRd(X)` — Core 0 snoops, flushes `20` to bus/RAM | **S** (`20`) | **S** (`20`) | 20 |
| 4 | Core 1 writes `X = 30` | `BusRdX / BusUpgr(X)` — invalidates Core 0! | **I** | **M** (`30`) | 20 |
| 5 | Core 0 reads `X` | `BusRd(X)` — Core 1 supplies `30` | **S** (`30`) | **S** (`30`) | 30 |

Look at Step 2: **why does `E` (Exclusive) exist at all?** Without `E`, a single-threaded program reading and then writing its own private stack variable would have to broadcast a pointless invalidate message on every single write! (`MOESI` adds **O**wned, letting a core serve dirty data to readers without writing back to RAM immediately.)

### Snooping vs Directory-based coherence

- **Snooping**: every cache listens to every coherence broadcast on a shared bus/ring. Simple and low-latency for small core counts (2–16), yet broadcast traffic explodes as $O(N^2)$ at 64–128+ cores.
- **Directory-based**: the shared LLC/home node keeps a compact **bitmask directory** listing *which* cores currently cache each line. Invalidations are sent point-to-point only to actual sharers—scaling cleanly to hundreds of server cores!

### False sharing: silent performance killer

MESI tracks coherence at **cache-line granularity (64 bytes)**, *not* per variable! If Core 0 writes `a` (offset 0) and Core 1 writes `b` (offset 4) on the exact same line, the two cores bounce the line back and forth `M -> I -> M -> I` on every single loop iteration—even though `a` and `b` are completely independent! This **false sharing** destroys parallel scaling; fix it with thread-local accumulators or 64-byte alignment/padding.

### NUMA (Non-Uniform Memory Access)

Large multi-socket servers (and chiplet CPUs) attach local DRAM controllers directly to each socket/node. Accessing **local RAM** takes ~70–80 ns; crossing the interconnect (UPI / Infinity Fabric) to **remote RAM** on another socket takes ~120–180 ns with lower shared bandwidth! OS schedulers and databases try to pin threads and allocate their pages on the **same NUMA node** (`first-touch` allocation).

### Common mistakes

> [!watch] Assuming cache coherence alone makes multithreaded code race-free
> Coherence guarantees `x = 1` propagates cleanly, **not** that `x++` is atomic! Two cores reading `x = 10` in state `S` can both compute `11`, win ownership in turn, and lose one update. You still need **atomic RMW or locks** ([[ARC-08.02]], [[OS-04]]).

> [!watch] Confusing `E` and `S`
> Both are clean and match RAM; only **`E`** guarantees no other core has a copy, allowing a silent local transition to `M`.

### Check yourself

<details class="answer">
<summary>If Core 0 holds line `X` in state `M` and Core 1 executes a `store` to `X`, what state does Core 0 transition to?</summary>

**I (Invalid)**—and Core 0 must first transfer its dirty copy of `X` so Core 1 receives the rest of the 64-byte line before overwriting its target bytes!
</details>

<details class="answer">
<summary>Why do modern 128-core server CPUs use directory-based coherence instead of pure bus snooping?</summary>

Broadcast snooping floods every core's L1/L2 tag ports and interconnect links with traffic proportional to core count. A directory sends invalidations **only** to cores that actually hold the line.
</details>
