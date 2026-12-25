---
id: ARC-05.05
title: "Speculation limits and microarchitectural side channels"
level: L5
hard: true
prereqs: ["ARC-05.04"]
cues: ["speculative execution", "ILP wall", "Spectre", "Meltdown", "side channel attack", "Flush+Reload", "cache timing channel", "transient execution"]
---

> [!story] The detective who reads the footprints left behind
> Suppose an overeager assistant speculatively peeks into a locked folder, fetches a clue to a desk, realizes she didn't have permission, and neatly puts every sheet back inside the folder. On paper nothing happened. Yet the folder she touched is still warm—and a clever observer with a stopwatch can tell *which* drawer was opened.

**Speculative execution**—combining branch prediction ([[ARC-05.03]]) with out-of-order ROB execution ([[ARC-05.04]])—lets CPUs fly past unresolved branches and faults at full speed. Yet it runs into both **performance walls** and a stunning class of **security flaws**.

### The ILP wall: why we can't just build 64-wide cores

Why don't modern CPUs retire 64 instructions per cycle instead of ~6–8?

| Limit | Why it hurts |
|---|---|
| **Control flow / mispredictions** | Branch accuracy hits diminishing returns; each miss burns deeper speculation work |
| **True `RAW` dependency chains** | Pointer chasing (`p = p->next`) cannot be parallelised across iterations |
| **Memory latency** | A 200+ cycle DRAM miss eventually fills the entire ROB and stalls dispatch |
| **Hardware complexity & power** | Wakeup/select scheduler logic, bypass networks, and multi-ported register files scale roughly as $O(W^2)$ with issue width $W$ |

That **ILP wall**—combined with the power wall ([[ARC-03.04]])—is why architects pivoted toward **thread-level parallelism (multicore)**, **data-level parallelism (SIMD/GPUs)** ([[ARC-08]]), and specialised accelerators.

### Transient execution attacks: Spectre and Meltdown

Before 2018, engineers assumed rolling back the ROB completely erased a wrong speculative guess. **Meltdown** and **Spectre** shattered that assumption by demonstrating a **cache timing side channel**:

1. **Architectural state** (registers, committed memory) IS cleanly restored when speculation squashes.
2. **Microarchitectural state** (which lines were pulled into the L1/L2 cache, BTB entries, branch predictor state) is **NOT rolled back**!

#### Conceptual Spectre v1 (Bounds-Check Bypass) walkthrough

Consider this seemingly safe bounds check:
```pseudo
if (x < array1_size) {                   // branch trained to be TAKEN
    y = array2[array1[x] * 4096]         // transiently reads secret if x >= size!
}
```

1. **Train**: an attacker calls this code repeatedly with valid `x` so the branch predictor expects `taken`.
2. **Evict**: attacker flushes `array1_size` (and probes of `array2`) out of cache.
3. **Trigger**: attacker passes an out-of-bounds `x` pointing at a secret byte `S` in memory.
4. **Transient execution**: while the CPU waits ~200 cycles for `array1_size` to arrive from RAM, it speculatively executes the `if` body! It reads secret byte `S` (say `S = 65`) and issues a load for `array2[65 * 4096]`, pulling cache line 65 into the L1 cache!
5. **Rollback**: `array1_size` arrives, the CPU discovers `x >= array1_size`, and squashes `y` cleanly—**no exception, no visible value leaked**.
6. **Probe (Flush+Reload / Prime+Probe)**: attacker times reading `array2[0 * 4096]`, `array2[1 * 4096]`, ..., `array2[255 * 4096]`. Entry `65` hits in ~4 cycles instead of ~200 cycles! The attacker just learned `S = 65`.

*(Meltdown exploited a hardware bug on certain CPUs that transiently ignored kernel-only page-table permission bits before checking them at retirement; OSes mitigated it with **KPTI**—unmapping kernel pages during user execution—and newer silicon fixed the check directly.)*

### Defences and their cost

- **Software fences (`lfence` / speculation barriers)**: halt speculative loads after bounds checks (safe, yet hurts speed if sprinkled blindly).
- **Index masking**: `x &= mask` creates a true data dependency that keeps `x` in bounds even during speculation.
- **Compiler/ABI mitigations**: `retpoline` prevents indirect branch poisoning on Spectre v2.
- **Hardware fixes**: privilege checks before forwarding (Meltdown), predictor partitioning/flushing across privilege boundaries (`IBRS`/`STIBP`).

### Common mistakes

> [!watch] Assuming Spectre leaks data only by crashing or bypassing virtual memory
> Spectre v1 reads secrets that are **already legally readable** inside the same process (such as a browser tab's JS sandbox) or across trained kernel gadgets—turning timing into an exfiltration channel.

> [!watch] Thinking disabling out-of-order execution is practical for desktops
> Turning off speculation and OoO cuts general-purpose CPU speed by **2× to 5×+**! Real defences target the specific leakage boundaries rather than reverting to 1985 CPUs.

### Check yourself

<details class="answer">
<summary>Why does the Spectre gadget multiply `array1[x]` by `4096` (a full page) instead of `1`?</summary>

Cache lines are typically 64 bytes (and hardware prefetchers pull adjacent lines). Spacing probes by 4096 bytes puts each possible secret byte value (`0..255`) on a distinct cache line and page, avoiding cross-talk and prefetcher noise.
</details>

<details class="answer">
<summary>If the ROB discards `y` on misprediction, why didn't the CPU also evict the cache line loaded by `array2[...]`?</summary>

Because rolling back microarchitectural caches on every mispredicted branch was historically thought unnecessary for correctness—and tracking every speculative fill to undo it adds complexity and hurts performance when useful data happened to be prefetched.
</details>
