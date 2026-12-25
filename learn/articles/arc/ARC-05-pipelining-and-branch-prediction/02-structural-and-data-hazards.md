---
id: ARC-05.02
title: "Structural and data hazards, and forwarding"
level: L3
hard: true
prereqs: ["ARC-05.01"]
cues: ["structural hazard", "data hazard", "RAW WAR WAW", "forwarding", "bypassing", "pipeline stall", "bubble", "load-use hazard", "hazard detection unit", "instruction scheduling"]
---

> [!story] Passing ingredients straight across the counter
> On a sandwich assembly line, Worker 3 finishes slicing tomatoes at the exact moment Worker 2 needs them for the next step. Instead of walking the tomatoes all the way back to the fridge (`WB`) and having Worker 2 fetch them from the fridge two minutes later (`ID`), Worker 3 simply hands them directly across the counter (**forwarding**).

The neat ideal diagram in [[ARC-05.01]] breaks the instant instructions interact. Anything that stops the next instruction from advancing in its assigned cycle is a **hazard**.

### 1. Structural hazards (hardware conflict)

A **structural hazard** occurs when two instructions in different stages need the **same physical unit** in the same cycle.

- **Example**: unified memory serving `IF` (cycle 4 instruction fetch) and `MEM` (cycle 1 load/store) simultaneously.
- **Fix**: split L1 instruction (`L1I`) and data (`L1D`) caches ([[ARC-03.01]], [[ARC-06]]), or duplicate/pipeline the contended unit (e.g., separate `PC+4` adder from ALU).
- **Register file trick**: `ID` reads and `WB` writes in the same cycle! Hardware solves this cheaply by writing in the **first half** of the clock cycle and reading in the **second half** (double-pumping).

### 2. Data hazards: `RAW`, `WAR`, and `WAW`

When two instructions touch the same register `r`, there are three possible ordering dependencies:

| Type | Full Name | Example (`I1` then `I2`) | True or False? | Happens in 5-stage in-order pipe? |
|---|---|---|---|---|
| **RAW** | Read After Write | `add x1, x2, x3`<br>`sub x4, x1, x5` | **True** (dataflow) | **Yes!** |
| **WAR** | Write After Read | `sub x4, x1, x5`<br>`add x1, x2, x3` | **False** (anti-dep) | No (reads occur in `ID`, writes in `WB`) |
| **WAW** | Write After Write | `add x1, x2, x3`<br>`sub x1, x4, x5` | **False** (output dep) | No (writes happen in order in `WB`) |

`WAR` and `WAW` become critical once instructions execute **out of order** ([[ARC-05.04]]).

### Fixing `RAW` by stalling (the slow way)

Without forwarding, `sub` reads `x1` in `ID` **before** `add` writes `x1` in `WB`, getting a stale value! Inserting **bubbles (`nop` stalls)** holds `sub` in `ID` until `add` finishes `WB` (assuming write-first-half/read-second-half):

```text
Cycle:          C1   C2   C3   C4   C5   C6   C7
add x1, x2, x3  IF   ID   EX   MEM  WB
sub x4, x1, x5       IF  [st] [st]  ID   EX   MEM  WB
```

That wastes **2 full cycles** on every dependent pair!

### Fixing `RAW` by forwarding (bypassing)

Look carefully at the diagram: `add` actually *already computed* the new value of `x1` at the end of its **EX** stage (cycle C3)—long before `WB` (C5)! And `sub` doesn't actually need `x1` until the start of its **EX** stage (cycle C4)!

**Forwarding** adds multiplexer inputs to the ALU fed directly from:
1. **`EX/MEM` → `EX`** (distance-1 ALU result, 0 bubbles!)
2. **`MEM/WB` → `EX`** (distance-2 ALU result or load result, 0 bubbles!)

```text
Cycle:          C1   C2   C3   C4   C5   C6
add x1, x2, x3  IF   ID   EX   MEM  WB
                           \____
sub x4, x1, x5       IF   ID   EX   MEM  WB
```

If *both* `EX/MEM` and `MEM/WB` match the same source register `rs`, **prioritise `EX/MEM`** because it holds the **more recent** write (and never forward `x0`!).

### The load-use hazard (cannot forward backward in time!)

One case defeats forwarding in a 5-stage pipeline: a **load** immediately followed by an instruction that uses the loaded value.

```text
Cycle:          C1   C2   C3   C4   C5   C6   C7
lw  x1, 0(x2)   IF   ID   EX   MEM  WB
                                 \
sub x4, x1, x5       IF   ID  [st] EX   MEM  WB
```

`lw` only produces `x1` from memory at the **end of MEM (C4)**. Even with forwarding, `sub` needs `x1` at the **start of EX**—so hardware **must insert 1 stall bubble** (freezing `PC` and `IF/ID`, and turning `ID/EX` control signals into `0`s).

**Compiler scheduling fix**: if an independent instruction exists nearby, the compiler moves it right after `lw` to fill that 1-cycle gap productively!

#### Worked example: CPI impact of load-use hazards

Suppose 25% of all instructions are loads, and 40% of loads are immediately followed by a dependent consumer. Each load-use stall costs 1 bubble.
- Extra stall cycles per instruction = $0.25 \times 0.40 \times 1 = 0.10$.
- New CPI = $1.00 + 0.10 = \mathbf{1.10}$ (about 10% slowdown).

### Common mistakes

> [!watch] Forwarding from `MEM/WB` instead of `EX/MEM` on double hazards
> Consider `add x1, x2, x3; add x1, x1, x4; add x5, x1, x6`. When the 3rd instruction enters `EX`, *both* `EX/MEM` and `MEM/WB` have `rd = x1`. Forwarding the older `MEM/WB` value silently corrupts `x5`!

> [!watch] Forgetting the `x0` guard
> On RISC-V, `addi x0, x0, 5` has `rd = 0`—a forwarding unit that forgets `if (rd != 0)` will forward `5` instead of `0` into the next instruction!

### Check yourself

<details class="answer">
<summary>In `lw x1, 0(x2); sw x1, 4(x3)` (load immediately followed by store of the *data* value), is a stall required with MEM-to-MEM forwarding?</summary>

No, if hardware includes **MEM/WB → MEM data** forwarding! `sw` does not need `x1` in `EX` (only `x3` is needed to compute address `x3 + 4`); it only needs `x1` entering `MEM`, right when `lw` completes `MEM`. Without MEM→MEM forwarding, it takes 1 stall.
</details>

<details class="answer">
<summary>Classify every hazard pair: `I1: sub x2, x1, x3` then `I2: and x1, x2, x5`.</summary>

`RAW` on `x2` (`I1` writes `x2`, `I2` reads `x2`) AND `WAR` on `x1` (`I1` reads `x1`, `I2` writes `x1`).
</details>
