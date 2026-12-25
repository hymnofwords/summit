---
id: ARC-05.04
title: "Superscalar and out-of-order execution"
level: L5
hard: true
prereqs: ["ARC-05.03"]
cues: ["superscalar", "VLIW", "ILP", "out-of-order execution", "OoO", "Tomasulo algorithm", "register renaming", "RAT", "reservation station", "common data bus", "CDB", "reorder buffer", "ROB", "in-order commit"]
---

> [!story] The short-order kitchen
> A strict in-order cook refuses to fry Table 2's quick eggs while waiting for Table 1's slow steak to thaw—so the whole restaurant stalls. A smart **out-of-order** kitchen hands every order ticket a numbered slot on the rail (**ROB**), cooks whichever dishes have ingredients ready (**reservation stations**), uses fresh clean pans so dishes never collide (**register renaming**), and still delivers meals to tables cleanly in ticket order (**in-order commit**).

A single-issue scalar pipeline can never beat `CPI = 1.0` (`IPC = 1.0` instructions per cycle). Modern desktop and phone cores routinely retire **4 to 8 instructions per cycle** by exploiting **Instruction-Level Parallelism (ILP)** using **superscalar out-of-order (OoO) execution**.

### Multiple issue: superscalar vs VLIW

- **Superscalar**: hardware dynamically inspects incoming instructions each cycle and dispatches 2, 4, 6, or 8 independent ones in parallel to multiple ALUs, load/store units, and floating-point pipes. Binaries stay 100% compatible across chip generations.
- **VLIW (Very Long Instruction Word)**: the *compiler* packs independent ops into wide fixed bundles at compile time, simplifying hardware—used in some DSPs, historically Intel Itanium (struggled with unpredictable cache misses and binary compatibility).

### Why out-of-order needs register renaming

Consider this tiny snippet:
```asm
I1: lw   x1, 0(x10)       # slow cache miss (200 cycles!)
I2: add  x2, x1, x3       # TRUE dep (RAW) on I1 -> must wait
I3: add  x1, x4, x5       # FALSE dep (WAW/WAR) on x1 -> independent!
I4: mul  x6, x1, x7       # depends on I3, NOT I1!
```

There are only 32 architectural register names (`x0–x31`), so compilers reuse `x1` constantly. Yet `I3` and `I4` do **not** actually need `I1`'s loaded value!

**Register renaming** decouples architectural names (`x1`) from a much larger **Physical Register File (PRF)** (often 180–300+ physical registers, `p0, p1, p2, ...`) using a **Register Alias Table (RAT)**:

- `I1` allocates fresh `p50` for `x1` (`RAT[x1] <- p50`).
- `I2` reads `p50` (waits for `I1`'s load).
- `I3` allocates fresh `p51` for `x1` (`RAT[x1] <- p51`)—**completely eliminating both `WAR` and `WAW`!**
- `I4` reads `p51` (runs immediately after `I3`, 200 cycles ahead of `I1`!).

### The three pillars of Tomasulo + Reorder Buffer (ROB)

```text
  Fetch/Decode/Rename (IN ORDER)
         |
         +---> [ Reorder Buffer (ROB) ]  (circular FIFO in program order; holds commit state)
         |
         v
  [ Reservation Stations / Scheduler ]   (buffers waiting micro-ops until operands ready)
         |
         v  (dispatch ANY ready op -- OUT OF ORDER!)
  [ ALU 1 | ALU 2 | ALU 3 | Mul/Div | Load/Store Units ]
         |
         v  (broadcast result tag + value on Common Data Bus)
  Forward to waiting RS entries, PRF, and ROB --> Commit head of ROB (IN ORDER!)
```

1. **Reservation Stations (RS)** (modern term: Issue Queue / Scheduler): each issued op waits with either operand *values* (if ready) or operand *producer tags* (if pending). As soon as all source tags match a broadcast on the **Common Data Bus (CDB)**, the op fires **out of order**!
2. **Reorder Buffer (ROB)**: a circular queue holding every in-flight instruction in exact **program order** (often 200–600+ entries deep on modern CPUs!). Instructions write speculative results into the PRF/ROB as they finish, **not** architectural state. Only when an instruction reaches the **head** of the ROB without exceptions does it **commit (retire)**—making its writes permanent and freeing the old physical register.
3. **Load/Store Queue (LSQ)**: ensures memory operations respect aliasing! A younger load must check whether an older unresolved store targets the same address (**store-to-load forwarding** if yes; stall or speculate with rollback if unknown).

### Why the ROB is pure magic

In-order commit via the ROB solves **both** big nightmares of out-of-order execution at once:
- **Precise exceptions** ([[ARC-03.04]]): if `I2` divides by zero or faults on a page, nothing younger (`I3`, `I4`) has committed yet! Flush the ROB after `I2`, restore the architectural RAT snapshot, and trap cleanly.
- **Branch misprediction recovery**: if a branch finishes in EX and reveals a wrong guess, simply squash all ROB entries newer than the branch and roll the RAT back to the checkpoint taken at the branch!

### Common mistakes

> [!watch] Saying out-of-order CPUs violate program semantics
> Execution happens out of order; **commit (retirement)** happens strictly **in program order**. Single-threaded software observes the exact illusion of sequential execution (for multicore memory ordering, see [[ARC-08.02]]).

> [!watch] Thinking register renaming removes `RAW` hazards
> Renaming eliminates *false* name dependencies (`WAR`, `WAW`). A *true* `RAW` producer-consumer chain still has to wait for the value to be computed.

### Check yourself

<details class="answer">
<summary>What happens in an OoO CPU if instruction `I5` finishes dividing by zero while older instruction `I1` is still waiting on a cache miss?</summary>

`I5` simply records the exception flag inside its ROB entry and waits. If `I1` (or a branch `I2`) later triggers a flush, `I5` is discarded and the fake divide-by-zero **never fires**. Only if `I5` actually reaches the head of the ROB does the CPU raise the exception!
</details>

<details class="answer">
<summary>Why do modern high-end cores have 200+ physical registers even though x86-64 only exposes 16 architectural integer registers?</summary>

To keep hundreds of in-flight instructions renamed simultaneously without stalling on free physical registers while older long-latency loads sit at the head of the ROB.
</details>
