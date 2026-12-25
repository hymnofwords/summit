---
id: ARC-04.01
title: "What an ISA is, and RISC vs CISC"
level: L2
hard: false
prereqs: ["ARC-03.04 (forward)"]
cues: ["ISA", "instruction set architecture", "microarchitecture", "RISC", "CISC", "load-store architecture", "RISC-V instruction formats", "x86-64", "ARM"]
---

> [!story] The steering wheel and the engine
> A driver from 1995 can get into a 2026 electric car and drive immediately. The pedals, steering wheel, and turn signals form the same **interface** even though everything underneath—engine, transmission, wiring—changed completely. In computing, the **ISA** is the steering wheel and pedals; the **microarchitecture** is what sits under the hood.

An **Instruction Set Architecture (ISA)** specifies everything a machine-code programmer or compiler needs to know: registers, data types, memory addressing, instruction encodings, privilege modes, and exception behaviour. Two chips implementing the same ISA (like an Intel Core and an AMD Ryzen, both implementing **x86-64**, or a budget laptop chip and an Apple M-series core, both implementing **ARMv8/v9**) run the **same compiled binary** at wildly different speeds, costs, and power budgets.

![RISC-V RV32I 32-bit instruction formats (R, I, S, B, U, J) aligned on a 31-to-0 bit ruler showing fixed opcode and register positions.](img/overview.svg)

### RISC vs CISC: two design philosophies

In the 1970s–80s, memory was slow and compilers were primitive, so designers packed powerful multi-step instructions into **CISC** (Complex Instruction Set Computer) ISAs like x86 and VAX. Later, measurements revealed compilers mostly used simple instructions anyway—inspiring **RISC** (Reduced Instruction Set Computer) designs like MIPS, SPARC, ARM, and **RISC-V**.

| Property | RISC (RISC-V, ARMv8, MIPS) | CISC (x86-64, IBM z/Architecture) |
|---|---|---|
| Instruction count & complexity | Small, uniform, single-cycle-friendly | Large, varied, including string/crypto/legacy ops |
| Instruction length | Fixed (usually 32 bits; optional 16-bit compressed) | Variable (1 to 15 bytes on x86-64) |
| Memory access | **Load-store** (only `lw`/`sw` touch RAM) | **Register-memory** (`add [rdi], eax` reads/modifies RAM) |
| Register count | Many (typically 32 GPRs) | Historically few (8 on x86-32; 16 on x86-64) |
| Hardware decoder | Simple, fast, low-power | Complex parallel length-decoding + microcode ROM |
| Code density | Historically lower (solved by compressed ops like RV64C) | High (short common instructions like 1-byte `ret`) |

> [!why] Why the boundary blurred in modern silicon
> Today, x86-64 CPUs decode variable-length CISC instructions in their front end into simple, fixed-size, RISC-like **micro-operations (`μops`)** and run them on an out-of-order RISC execution engine! Meanwhile, ARM and RISC-V have added SIMD, AES, and atomic instructions. CISC won desktop backwards compatibility; RISC won mobile/embedded efficiency and clean pipeline design.

### Instruction formats: packing fields into 32 bits

Fixed-length ISAs align bit fields consistently so decoding can read registers **in parallel** with decoding the opcode. Here are the six core **RISC-V (RV32I/RV64I)** 32-bit formats:

```text
Bit:  31        25 24   20 19   15 14  12 11    7 6      0
R:   [   funct7   |  rs2  |  rs1  |funct3|  rd   | opcode ]  (reg-reg ALU: add, sub)
I:   [      imm[11:0]     |  rs1  |funct3|  rd   | opcode ]  (imm ALU, loads, jalr)
S:   [ imm[11:5]  |  rs2  |  rs1  |funct3|imm[4:0]| opcode ] (stores: sw, sd)
B:   [imm[12|10:5]|  rs2  |  rs1  |funct3|imm[4:1|11]|opcode] (branches: beq, blt)
U:   [            imm[31:12]             |  rd   | opcode ]  (upper imm: lui, auipc)
J:   [     imm[20|10:1|11|19:12]         |  rd   | opcode ]  (jumps: jal)
```

Notice two brilliant engineering details in RISC-V:

1. **`opcode`, `rd`, `rs1`, and `rs2` stay in the exact same bit positions** across formats! The register file can begin reading `rs1` and `rs2` *before* the decoder even finishes identifying the instruction.
2. **The sign bit of every immediate is always at bit 31**, letting the sign-extender start immediately without waiting for format decoding.

(The scrambled immediate bits in B and J formats look bizarre to humans, yet they simplify the multiplexer wires in hardware compared to moving `rd` or `rs1`.)

### Common mistakes

> [!watch] Confusing "RISC" with "fewer total instructions"
> Modern ARMv8 and RISC-V vector/crypto extensions have hundreds of instructions. What really defines RISC is **load-store discipline**, **uniform encoding**, and **simple execution semantics**, not a tiny total opcode count.

> [!watch] Assuming two chips with the same ISA have the same performance
> ISA guarantees **functional compatibility**, not clock speed, cache size, pipeline depth, or branch predictor accuracy.

### Check yourself

<details class="answer">
<summary>In a load-store architecture, how many instructions does it take to add 1 to a value in memory (`*p += 1`)?</summary>

Three instructions: load from `p` into a register (`lw`), add `1` (`addi`), and store back to `p` (`sw`). (In x86-64, a single `add dword ptr [rdi], 1` expresses it, though hardware still executes load-add-store micro-ops inside.)
</details>

<details class="answer">
<summary>Why does RISC-V keep `rs1` at bits 19:15 across R, I, S, and B formats?</summary>

So the register file can start reading `Reg[rs1]` immediately in parallel with opcode decoding, shortening the decode stage's critical path.
</details>

<details class="answer">
<summary>Why do B-type branch immediates omit bit 0 (`imm[0]`)?</summary>

All RISC-V instructions are at least 2-byte aligned (with compressed 16-bit instructions enabled), so every valid branch offset is even and `imm[0]` is implicitly `0`. Dropping it doubles branch reach for free!
</details>
