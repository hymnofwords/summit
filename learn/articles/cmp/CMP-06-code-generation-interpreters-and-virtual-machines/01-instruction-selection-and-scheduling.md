---
id: CMP-06.01
title: "Instruction selection and scheduling"
level: L3
hard: false
prereqs: ["CMP-05.01"]
cues: ["instruction selection", "tree tiling", "maximal munch", "BURG", "peephole optimization", "instruction scheduling", "pipeline stall", "list scheduling", "DAG tiling"]
---

> [!story] Paving a hallway with combo tiles
> Suppose your hardware offers small 1×1 tiles (`MOV`, `ADD`, `SHL`) and fancy L-shaped combo tiles (`LEA dst, [base + idx*4 + disp]`, `FMA a*b+c`). **Instruction selection** covers your IR expression tree with legal hardware tiles at the lowest total cycle cost—using the fewest, most expressive instructions the CPU provides.

![Stack VM versus register VM instruction execution and tiered JIT compilation loop with deoptimization](img/overview.svg)

### Tree tiling: Maximal Munch vs Dynamic Programming

Each machine instruction matches a small **tree pattern (tile)** with an associated cost:
- `ADD r1, r2` covers `Add(reg, reg)` (cost 1)
- `ADDI r1, imm` covers `Add(reg, Const)` (cost 1 — saves loading `imm`!)
- `LEA r1, [r2 + r3*4 + disp]` covers `Add(Add(reg, Mul(reg, 4)), Const)` (cost 1 — replaces 3 instructions!)

Two classic tiling algorithms cover the IR tree:
1. **Maximal Munch (greedy, top-down):** at the root, pick the **largest** matching tile (ties broken by lowest cost), emit it, and recursively tile the uncovered subtrees. Fast ($O(n)$) and simple, though occasionally suboptimal globally.
2. **Optimal dynamic programming (BURG / bottom-up rewriting):** compute `bestCost[node, targetKind]` bottom-up across every possible tile rooted at `node`, guaranteeing the **globally minimum-cost** tree cover in $O(n)$ time! (Real backends like LLVM's SelectionDAG and GlobalISel extend this to **DAGs** to handle shared sub-expressions and multi-result ops like `divmod`.)

### Peephole optimization

After selecting instructions, a **peephole optimiser** slides a tiny fixed window (2–5 consecutive instructions) over the linear instruction sequence, replacing clumsy adjacent patterns with cleaner ones:

```asm
; Redundant store followed immediately by load:
mov [rbp - 8], rax
mov rax, [rbp - 8]      ; -> delete! rax already holds the value

; Redundant jump to the very next label:
jmp .L1
.L1:                    ; -> delete! falls through directly

; Zero-effect arithmetic / move:
mov rax, rax            ; -> delete!
sub rbx, rbx            ; -> xor ebx, ebx (shorter, breaks false dependency on x86!)
```

Despite its simplicity, peephole optimisation cleans up mountains of awkward boundary artifacts emitted by naive code generators.

### Instruction scheduling

Modern CPUs are deeply pipelined and superscalar—they fetch and execute multiple independent instructions per cycle, yet **stall** when an instruction needs the result of a slow preceding instruction (e.g. a load from L1 cache taking 4 cycles, or floating-point multiply taking 4–5 cycles).

**List scheduling** builds a **data-dependence DAG** inside a basic block and reorders *independent* instructions to fill latency bubbles:
- Compute each node's critical-path height to the block exit.
- Repeatedly pick the highest-priority **ready** instruction whose operands have finished their hardware latency!
- **Tension with register allocation:** aggressive scheduling lengthens live ranges (increasing **register pressure** and causing spills), so top compilers schedule lightly *before* register allocation and finely *after* register allocation.

> [!pause] Pause and check
> Why might replacing `mul rax, 8; add rax, rdi; add rax, 16` with `lea rax, [rdi + rbx*8 + 16]` be faster even if `mul` were replaced by `shl`?

<details class="answer">
<summary>Answer</summary>

It compresses three dependent serial instructions (taking 3 cycles of latency and 3 decoder/I-cache slots) into a single hardware tile executed by the AGU (Address Generation Unit) in 1 cycle—reducing both latency and code size.
</details>
