---
id: ARC-05.01
title: "The five-stage pipeline: latency vs throughput"
level: L3
hard: false
prereqs: ["ARC-04.05"]
cues: ["instruction pipelining", "five-stage pipeline", "IF ID EX MEM WB", "pipeline registers", "throughput vs latency", "pipeline speedup", "unbalanced stages", "pipeline latch overhead"]
---

> [!story] Doing four loads of laundry
> If washing (30 min), drying (40 min), folding (20 min), and putting away (10 min) run strictly one batch at a time, four loads take $4 \times 100 = 400$ minutes. Pipeline them—start Load 2 washing as soon as Load 1 moves to the dryer—and all four finish in $100 + 3 \times 40 = 220$ minutes. **Every single load still takes ~100 minutes (latency)**, yet a clean load finishes every 40 minutes (**throughput**)!

In [[ARC-03.03]], a single-cycle CPU had a slow clock (`800 ps`) and `CPI = 1`, while a multi-cycle CPU had a fast clock (`200 ps`) and `CPI ≈ 4.1`. **Pipelining** gives us the best of both worlds: a short clock period **and** `CPI ≈ 1`.

![Five-stage pipeline timing diagram comparing EX-to-EX forwarding with zero stalls against stalling two bubbles without forwarding.](img/overview.svg)

### The classic five-stage RISC pipeline

Each instruction marches through five stages separated by **pipeline registers** (edge-triggered flip-flops that freeze intermediate data and control signals between clock edges):

```text
  [ IF ] --> |IF/ID| --> [ ID ] --> |ID/EX| --> [ EX ] --> |EX/MEM| --> [ MEM ] --> |MEM/WB| --> [ WB ]
  Fetch                  Decode                 Execute                 Memory                   Writeback
  (IMem)                (RegRead)                (ALU)                  (DMem)                   (RegWrite)
```

Time-space diagram for 5 independent instructions (`I1`–`I5`):

| Instruction | C1 | C2 | C3 | C4 | C5 | C6 | C7 | C8 | C9 |
|---|---|---|---|---|---|---|---|---|---|
| `I1` | IF | ID | EX | MEM | WB | | | | |
| `I2` | | IF | ID | EX | MEM | WB | | | |
| `I3` | | | IF | ID | EX | MEM | WB | | |
| `I4` | | | | IF | ID | EX | MEM | WB | |
| `I5` | | | | | IF | ID | EX | MEM | WB |

Notice cycle **C5**: all five stages are busy at once! Once filled, **one instruction completes every clock cycle** (`CPI = 1`). Total execution time for $N$ independent instructions in a $k$-stage pipeline is $(k + N - 1)$ cycles. As $N \to \infty$, average CPI approaches `1.0`.

### What lives inside each pipeline register?

A subtle beginner bug is forgetting to carry `rd` (the destination register number!) and future control bits along the pipeline:

- **`IF/ID`**: `PC + 4`, fetched 32-bit instruction word.
- **`ID/EX`**: `PC + 4`, read values `Reg[rs1]` and `Reg[rs2]`, sign-extended immediate, `rd`, `rs1`, `rs2`, and control signals for EX/MEM/WB.
- **`EX/MEM`**: branch target & zero flag, `ALUOut`, store data (`Reg[rs2]`), `rd`, and control signals for MEM/WB.
- **`MEM/WB`**: loaded data (`MemData`), `ALUOut`, `rd`, and control signals for WB.

Because `WB` writes back into the register file using the `rd` field stored in `MEM/WB`, it updates the right instruction's destination—not the destination of whatever newer instruction happens to sit in `ID` four cycles later!

### Realistic speedup: imbalance and latch overhead

If a non-pipelined instruction takes $T_{\text{seq}}$, an ideal $k$-stage pipeline achieves speedup $k$. Real silicon falls short for two reasons:

1. **Unbalanced stages**: every stage must share the same clock period, set by the **slowest** stage.
2. **Pipeline register overhead** ($t_{\text{latch}}$): flip-flop `clk-to-Q` plus `setup` time gets added to **every** cycle.

$$T_{\text{clk,pipe}} = \max(t_1, t_2, \dots, t_k) + t_{\text{latch}}$$

#### Worked example

Suppose the five stages take `IMem = 200 ps`, `ID = 100 ps`, `EX = 200 ps`, `MEM = 200 ps`, `WB = 100 ps`, and each pipeline latch adds `20 ps` overhead.

- **Single-cycle**: $T_{\text{clk}} = 200 + 100 + 200 + 200 + 100 = 800\text{ ps}$.
- **Pipelined**: $T_{\text{clk}} = \max(200, 100, 200, 200, 100) + 20 = 220\text{ ps}$.
- **Ideal steady-state speedup**: $800 / 220 = \mathbf{3.64\times}$ (not $5\times$!).

### Common mistakes

> [!watch] Saying pipelining reduces individual instruction latency
> Pipelining **increases** individual latency slightly (`5 * 220 ps = 1100 ps` vs `800 ps`) due to stage imbalance and latch overhead! It speeds up programs purely by boosting **throughput**.

> [!watch] Adding stages indefinitely expecting infinite speedup
> Once stage delay shrinks near $t_{\text{latch}}$, adding more stages gives diminishing returns while massively inflating branch-flush penalties and power draw.

### Check yourself

<details class="answer">
<summary>How many clock cycles does a 6-stage pipeline take to execute 100 independent instructions (assuming no hazards)?</summary>

$k + N - 1 = 6 + 100 - 1 = \mathbf{105}$ cycles.
</details>

<details class="answer">
<summary>Why must `rd` travel through `ID/EX`, `EX/MEM`, and `MEM/WB` instead of staying wired directly from `IF/ID`?</summary>

By the time instruction `I1` reaches `WB`, instruction `I4` is sitting in `IF/ID`. Wiring `rd` directly from `IF/ID` would overwrite `I4`'s destination register with `I1`'s answer!
</details>
