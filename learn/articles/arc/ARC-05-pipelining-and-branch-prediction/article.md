## The 60-second version

Pipelining does not make one instruction finish faster—it makes instructions **finish more often** by overlapping their stages like an assembly line.

- **Five-stage pipeline (`IF -> ID -> EX -> MEM -> WB`)** keeps five instructions in flight at once, approaching 5× throughput (`CPI ≈ 1`) with a short clock tick ([[ARC-05.01]]).
- **Hazards** disrupt the flow: **structural** (two stages want one unit), **data** (`RAW`/`WAR`/`WAW` dependencies), and **control** (branches change `PC` before we know where) ([[ARC-05.02]], [[ARC-05.03]]).
- **Forwarding (bypassing)** routes fresh ALU outputs straight into the next instruction's EX input, removing most stalls—except the **load-use hazard**, which still costs 1 bubble unless reordered ([[ARC-05.02]]).
- **Branch prediction** guesses outcomes in Fetch using 2-bit saturating counters, global history, BTB, and return-address stacks so the pipeline stays full; mispredictions flush younger ops ([[ARC-05.03]]).
- **Superscalar out-of-order cores** issue multiple instructions per cycle, eliminate false `WAR`/`WAW` dependencies via **register renaming**, run ready ops out of order in **reservation stations**, and commit strictly in program order via a **Reorder Buffer (ROB)** ([[ARC-05.04]], [[ARC-05.05]]).

## Use this when

**Your branch-heavy code is mysteriously slow on unpredictable data.** Sorting before iterating or replacing unpredictable branches with branchless `cmov`/bitwise masks eliminates expensive 15–20 cycle misprediction flushes ([[ARC-05.03]]).

**You are drawing pipeline diagrams or computing speedup/CPI with stalls.** Track every `IF/ID/EX/MEM/WB` slot, check forwarding availability, and add flush/bubble penalties ([[ARC-05.01]], [[ARC-05.02]]).

**You want to understand why microarchitectural timing attacks like Spectre work.** Speculative execution leaves footprints in caches even after the ROB rolls back architectural registers ([[ARC-05.05]]).

**Not this topic:** memory latency hiding via caches lives in [[ARC-06]], and multicore/SIMD parallelism lives in [[ARC-08]].

### Five stages in nine beats

Draw five boxes in a row. Each instruction spends one clock tick in each box and then leaves. If five independent instructions can move together, how long until all five finish?

The first result takes five ticks. By then the second instruction is already in box four, so it finishes on tick six. The rest finish on ticks seven, eight and nine. A wrong branch prediction costs time because some of those occupied boxes contain work the program will never need.

## When you're stuck on a problem like this

1. **Check whether the pipeline has forwarding enabled.** Without forwarding, a producer-consumer pair stalls until `WB` finishes (2 bubbles); with forwarding, ALU-to-ALU costs 0 bubbles and load-to-ALU costs 1 bubble ([[ARC-05.02]]).
2. **Remember stage balancing limits speedup.** A pipeline's clock period equals `max(stage delays) + latch_overhead`, not `total / k` ([[ARC-05.01]]).
3. **Distinguish true vs false dependencies.** Only `RAW` is a true data dependency; `WAR` and `WAW` are name dependencies erased completely by register renaming ([[ARC-05.02]], [[ARC-05.04]]).
4. **Watch the branch resolution stage.** If a branch resolves in `EX`, misprediction flushes 2 instructions; in `MEM`, 3; on a deep 15-stage modern CPU, ~14–20 cycles ([[ARC-05.03]]).
5. **Compute CPI with hazard penalties explicitly.** `CPI = 1 + stalls_per_instruction`, where `stalls = freq(event) * penalty` ([[ARC-05.02]], [[ARC-05.03]]).

### Three small cases

**Sorting an array before looping over `if (a[i] >= 128) sum += a[i]` makes it 4× faster.** Same instructions, same cache footprint—sorting turns random 50/50 branches into long streaks of not-taken then taken, letting the branch predictor hit >99% accuracy instead of 50%.

**Reordering two independent instructions cuts a load-use stall.** Putting an unrelated `add` between `lw t0, 0(a0)` and `add t1, t0, t2` fills the 1-cycle delay slot with useful work instead of a `nop` bubble.

**Making a pipeline 40 stages deep actually hurt performance.** Latch overhead, wire delays, and massive branch-misprediction flush penalties outweigh the smaller per-stage logic delay (as happened historically with Intel's NetBurst Pentium 4).

### Which lesson to open

- Five stages, latch registers, throughput vs latency: [[ARC-05.01]].
- Structural/data hazards, forwarding, load-use stalls: [[ARC-05.02]].
- Control hazards, 2-bit counters, BTB, TAGE/correlating predictors: [[ARC-05.03]].
- Superscalar, register renaming, Tomasulo, and ROB: [[ARC-05.04]].
- Speculation recovery, ILP walls, and Spectre side channels: [[ARC-05.05]].

## Cheat card

| Concept | Key Fact / Rule |
|---|---|
| Ideal $k$-stage speedup | $k$ (real: $T_{\text{seq}} / (\max_i t_i + t_{\text{latch}})$) |
| Three hazard types | Structural (hardware clash), Data (`RAW`/`WAR`/`WAW`), Control (branch/jump) |
| Forwarding (`EX/MEM`→`EX`) | Eliminates ALU→ALU stalls (0 bubbles) |
| Load-use hazard | 1 bubble even with full forwarding (`MEM`→`EX`) |
| 2-bit saturating counter | `00` SN, `01` WN, `10` WT, `11` ST; survives single loop-exit glitch |
| True vs false dependency | `RAW` = true; `WAR` (anti) and `WAW` (output) = false (removed by renaming) |
| Tomasulo core structures | Register Alias Table (`RAT`), Reservation Stations (`RS`), Common Data Bus (`CDB`), `ROB` |
| CPI with stalls | $1 + \sum (\text{event freq} \times \text{penalty cycles})$ |

**One sentence:** Modern CPUs gamble continuously on what code comes next, run independent instructions whenever their inputs arrive, and quietly roll back any wrong guess before software notices.
