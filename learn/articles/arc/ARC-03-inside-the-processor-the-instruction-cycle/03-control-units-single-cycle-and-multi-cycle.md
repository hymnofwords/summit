---
id: ARC-03.03
title: "Control units, single-cycle and multi-cycle CPUs"
level: L3
hard: true
prereqs: ["ARC-03.02"]
cues: ["single-cycle CPU", "multi-cycle CPU", "hardwired control", "microcode", "microprogramming", "CPI", "CPU performance equation", "critical path", "iron law of processor performance"]
---

> [!story] One giant stride vs several nimble steps
> Suppose you must run errands across town. A **single-cycle** policy forces you to budget the exact time of your slowest errand (grocery shopping + traffic = 60 minutes) for *every* errand—even dropping a letter in a mailbox takes 60 minutes because you wait until the top of the hour. A **multi-cycle** policy runs on 10-minute slots: dropping a letter uses 1 slot, paying a bill uses 3 slots, and groceries use 6 slots.

There are two classic ways to implement the exact same instruction set (ISA) in non-pipelined hardware: **single-cycle** and **multi-cycle**. Understanding them illuminates **why** performance equations have three terms, and sets the stage for pipelining ([[ARC-05]]).

### Single-cycle datapath

In a **single-cycle CPU**, every instruction fetches, decodes, executes, accesses memory, and writes back within **one single clock period** $T_{\text{clk}}$:

- **CPI is always 1.0**.
- **Hardware duplication is required**: you cannot share one memory port between instruction fetch and data load/store, so you need separate instruction memory and data memory. You also need extra adders (one for `PC + 4`, one for branch targets, plus the main ALU).
- **Critical path penalty**: the clock period $T_{\text{clk}}$ **must** accommodate the slowest instruction—typically `load`:
  $$T_{\text{clk}} = t_{\text{IMem}} + t_{\text{RegRead}} + t_{\text{ALU}} + t_{\text{DMem}} + t_{\text{RegWrite}}$$
  For example: `200 ps + 100 ps + 200 ps + 200 ps + 100 ps = 800 ps` ($1.25\text{ GHz}$), even though an `add` needs only `600 ps` and a branch needs only `500 ps`.

### Multi-cycle datapath

A **multi-cycle CPU** breaks every instruction into smaller **steps**, each fitting into one short clock tick (say `200 ps`, matching the slowest *individual* hardware unit $\implies 5\text{ GHz}$):

- **Hardware is reused**: one unified memory holds instructions and data (used in IF for instructions, MEM for data). One ALU computes `PC + 4`, branch targets, effective addresses, and arithmetic. Intermediate registers (`IR`, `MDR`, `A`, `B`, `ALUOut`) hold values between ticks.
- **Variable CPI per instruction**:
  - Branch: 3 cycles (IF, ID, EX)
  - Store: 4 cycles (IF, ID, EX, MEM)
  - ALU (`add`/`sub`): 4 cycles (IF, ID, EX, WB)
  - Load (`lw`): 5 cycles (IF, ID, EX, MEM, WB)

### The Iron Law of Processor Performance

$$T_{\text{exec}} = \text{IC} \times \text{CPI} \times T_{\text{clk}} = \frac{\text{IC} \times \text{CPI}}{f}$$

- **IC** (Instruction Count): depends on the program, compiler, and ISA.
- **CPI** (Cycles Per Instruction): average cycles needed per instruction; depends on microarchitecture and instruction mix.
- **$T_{\text{clk}} = 1/f$** (Clock Period): depends on critical path length and silicon process technology.

#### Worked comparison: single-cycle vs multi-cycle

Suppose a program has **1,000,000 instructions** with this dynamic mix: 45% ALU, 25% load, 15% store, 15% branch.

Unit delays: memory `200 ps`, ALU `200 ps`, register file `100 ps`. (Ignore latch/mux overhead for simplicity.)

1. **Single-cycle**:
   - $T_{\text{clk}} = 200 + 100 + 200 + 200 + 100 = 800\text{ ps}$
   - $\text{CPI} = 1.0$
   - Total time $= 10^6 \times 1.0 \times 800\text{ ps} = 800\,\mu\text{s}$

2. **Multi-cycle**:
   - $T_{\text{clk}} = \max(200, 200, 100) = 200\text{ ps}$
   - $\text{CPI} = 0.45(4) + 0.25(5) + 0.15(4) + 0.15(3) = 1.80 + 1.25 + 0.60 + 0.45 = 4.10$
   - Total time $= 10^6 \times 4.10 \times 200\text{ ps} = 820\,\mu\text{s}$

Whoa! Look at that surprise: multi-cycle is actually slightly *slower* here because every instruction must hit the `200 ps` worst-case stage even when register reads only needed `100 ps` (plus, in real silicon, intermediate registers add overhead). Multi-cycle saves area/cost and shines when instruction latencies differ *dramatically* (like division taking 30 cycles or DRAM misses taking 200 cycles). To get both fast clock **and** `CPI ~ 1`, modern CPUs use **pipelining** ([[ARC-05]]).

### Designing the control unit: hardwired vs microcoded

How does the CPU generate the exact `1`/`0` control signals for every step?

| Approach | How it works | Strengths | Weaknesses | Typical use |
|---|---|---|---|---|
| **Hardwired control** | Combinational gates + FSM ([[ARC-02.04]]) mapping `(state, opcode)` to control wires | Ultra-fast, compact for simple ISAs | Harder to modify or patch after tape-out | RISC CPUs, hot path of x86 |
| **Microcoded control** | Small fast ROM stores **micro-instructions**; an opcode indexes a short micro-program | Handles arbitrarily complex multi-step instructions; patchable via microcode updates | Slightly slower, extra ROM area | Classic CISC (x86 complex ops like `REP MOVSB`, `CPUID`, reset flows) |

Modern x86-64 processors are **hybrids**: common instructions decode directly via hardwired logic into 1–4 micro-operations (`μops`), while rare legacy instructions invoke a microcode sequencer ROM.

### Common mistakes

> [!watch] Judging CPU speed by clock frequency (`GHz`) alone
> Clock speed ignores both `IC` and `CPI`. A higher-GHz chip with worse `CPI` (or requiring more instructions) can easily lose.

> [!watch] Averaging CPI without weighting by instruction frequency
> Writing $\text{CPI} = (3 + 4 + 4 + 5) / 4 = 4.0$ assumes every instruction class occurs equally often. Always weight by **dynamic** (executed) instruction counts, not static lines in the binary.

> [!watch] Forgetting Amdahl's intuition
> Speeding up an instruction that accounts for only 5% of execution time can never give more than a ~5% total speedup.

### Check yourself

<details class="answer">
<summary>A compiler optimization removes 10% of instructions, but raises average CPI from 1.2 to 1.4 on the same clock. Is the program faster or slower?</summary>

Compare $\text{IC} \times \text{CPI}$: before = $1.0 \times 1.2 = 1.20$; after = $0.9 \times 1.4 = 1.26$. It became **5% slower** (`1.26 / 1.20 = 1.05`)!
</details>

<details class="answer">
<summary>Why does a single-cycle CPU not need `IR`, `MDR`, `A`, `B`, or `ALUOut` intermediate flip-flops?</summary>

Because signals propagate straight from `IMem` through the register file, ALU, and `DMem` all within one clock period; only architectural state (`PC`, register file, memory) gets latched at the clock edge.
</details>

<details class="answer">
<summary>Why do modern CPUs still include microcode ROM even though hardwired decode is faster?</summary>

To execute rare, complex legacy instructions without bloating hardwired decoders, and to ship post-manufacturing **microcode updates** that patch silicon errata or security flaws.
</details>
