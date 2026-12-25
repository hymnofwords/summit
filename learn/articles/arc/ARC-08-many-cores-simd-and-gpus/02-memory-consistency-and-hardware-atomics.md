---
id: ARC-08.02
title: "Memory consistency models and hardware atomics"
level: L5
hard: true
prereqs: ["ARC-08.01"]
cues: ["memory consistency", "sequential consistency", "SC", "TSO", "total store order", "weak ordering", "store buffer", "memory fence", "barrier", "acquire release", "CAS", "compare and swap", "LL/SC"]
---

> [!story] Letters sitting in the outbox
> Suppose Alice writes "Dinner ready" into her **outbox**, then immediately peeks into Bob's window to see if Bob put up his "On my way" flag. Meanwhile, Bob writes "On my way" into *his* outbox and peeks at Alice's window. Neither letter has actually been mailed yet! Both see empty windows and go back to sleep forever—even though both wrote their own letter *first*!

**Cache coherence** ([[ARC-08.01]]) keeps *one* address sane. **Memory consistency** defines the rules for what values a core may observe across **multiple** addresses when compilers, out-of-order cores, and **store buffers** reorder operations!

### Why hardware breaks intuition: the classic store-buffer litmus test

Start: `x = 0`, `y = 0`. Two cores run simultaneously:

```text
  Core 0:         Core 1:
    x = 1           y = 1
    r1 = y          r2 = x
```

Under intuitive **Sequential Consistency (SC)**—some single global interleaving of both cores' instructions—**`r1 == 0 && r2 == 0` is impossible**, because whichever write happened first must be visible to the other core's read.

Yet on **real x86-64, ARM, and RISC-V CPUs**, `r1 == 0 && r2 == 0` **happens constantly!** Why? Each core buffers its pending writes (`x = 1` / `y = 1`) in a private FIFO **store buffer** so it doesn't stall waiting for MESI invalidations, and lets its younger `load` (`r1 = y` / `r2 = x`) **bypass ahead** of the store buffer to read stale `0` from L1!

### Comparing major memory consistency models

| Model | Allowed Hardware Reorderings | Examples | What stops `r1=0, r2=0`? |
|---|---|---|---|
| **SC** (Sequential Consistency) | None | Theoretical ideal; strict mode in languages | Already forbidden |
| **TSO** (Total Store Order) | **`Store -> Load`** (different addresses) via FIFO store buffer | **x86-64**, SPARC | Full fence (`mfence` / `lock`-prefixed op) |
| **Weak / Relaxed** | **`Load->Load`, `Load->Store`, `Store->Store`, `Store->Load`** | **ARMv8/v9, RISC-V, Power** | `dmb` / `fence` or **Acquire/Release** instructions |

> [!watch] The classic "works on Intel, breaks on Apple Silicon" bug
> On x86-64 (TSO), **message passing** (`data = 42; ready = 1;` paired with `while (!ready); use(data);`) happens to work even without fences because TSO forbids `Store->Store` and `Load->Load` reordering! On **ARM and RISC-V**, hardware *can* reorder `ready = 1` before `data = 42`—printing `0` or garbage! Always use proper language-level **acquire/release atomics** (or mutexes), never rely on x86 TSO accidents.

### Acquire, Release, and Fences

Modern languages and ISAs express minimal, fast ordering guarantees:
- **Release store (`store_release(&ready, 1)`)**: prevents any earlier reads or writes from moving *after* this store. ("Finish packing the box before sticking the `READY` label on it.")
- **Acquire load (`load_acquire(&ready)`)**: prevents any later reads or writes from moving *before* this load. ("Check the `READY` label before opening the box.")
- **Sequential consistency (`seq_cst` / full fence)**: enforces a single total order (drains store buffer on x86, emits full barriers on ARM/RISC-V).

### Hardware atomic read-modify-write (RMW) primitives

Ordinary `load` + `add` + `store` cannot build a lock because another core can slip between the load and store. Hardware provides indivisible **atomic instructions**:

1. **Test-and-Set (`TAS`)**: atomically sets memory to `1` and returns the *old* value.
2. **Fetch-and-Add (`FAA`)**: atomically executes `old = *p; *p += delta; return old;` (great for ticket locks and shared counters!).
3. **Compare-and-Swap (`CAS`)** (x86 `lock cmpxchg`):
   ```pseudo
   atomic CAS(addr, expected, new_val):
       old = *addr
       if old == expected:
           *addr = new_val
       return old            // caller checks if old == expected
   ```
4. **Load-Linked / Store-Conditional (`LL/SC`)** (ARM `ldxr`/`stxr`, RISC-V `lr`/`sc`):
   - `LL` reads `*addr` and sets a per-core **reservation flag** on that cache line.
   - `SC` writes `new_val` **only if** no other core modified/invalidated the line since `LL`—otherwise fails cleanly and loops! `LL/SC` naturally avoids certain ABA pitfalls ([[OS-04.05]]).

### Common mistakes

> [!watch] Thinking `volatile` (C/C++) provides thread safety or memory fences
> In C/C++, `volatile` prevents compiler optimizations for **MMIO** ([[ARC-07.01]])—it emits **zero** hardware memory fences or atomic RMW instructions! (Java/C# `volatile` *does* enforce release/acquire-like visibility.)

> [!watch] Putting full `mfence` everywhere
> Draining the store buffer stalls out-of-order execution unnecessarily. Prefer **acquire/release** atomics where message passing suffices—on ARMv8 they compile to dedicated single-instruction `ldar`/`stlr`, and on x86-64 plain loads/stores already satisfy them!

### Check yourself

<details class="answer">
<summary>In `Core 0: x = 1; r1 = y;` and `Core 1: y = 1; r2 = x;`, can a pure compiler reorder also produce `r1 == 0 && r2 == 0` even on an SC machine?</summary>

**Yes!** Because `x` and `y` are independent variables in single-threaded view, a compiler can legally hoist `r1 = y` above `x = 1`! Both compiler *and* CPU reordering must be constrained by atomics/fences.
</details>

<details class="answer">
<summary>How can `CAS` implement atomic `fetch_and_multiply(p, k)` when hardware has no atomic multiply instruction?</summary>

Use a **CAS retry loop**: read `old = *p`, compute `next = old * k`, and retry `CAS(p, old, next)` until it succeeds!
</details>
