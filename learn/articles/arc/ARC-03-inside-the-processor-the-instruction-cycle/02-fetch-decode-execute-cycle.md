---
id: ARC-03.02
title: "The fetch-decode-execute cycle"
level: L2
hard: false
prereqs: ["ARC-03.01"]
cues: ["fetch decode execute", "instruction cycle", "micro-operations", "register transfer language", "RTL", "writeback", "program counter update", "worked trace"]
---

> [!story] Reading one index card at a time
> A clerk sits at a desk with a bookmark (`PC`) inside a stack of numbered cards (memory). She reads the card at the bookmark onto her scratch pad (`IR`), moves the bookmark to the next card, figures out what verb is written on the pad, grabs any numbers she needs from her tiny desktop trays (registers), computes the result on a calculator (ALU), writes the answer back to a tray or card, and looks up at the bookmark again.

That five-step rhythm—often broken into **Fetch, Decode, Execute, Memory, Writeback**—is the heartbeat of every CPU. Engineers describe each step precisely using **Register Transfer Language (RTL)**, where `X <- Y` means "copy `Y` into `X` on the clock edge" and `Mem[addr]` denotes memory at byte address `addr`.

### The five conceptual phases

1. **Fetch (IF)**:
   - `MAR <- PC`
   - `MDR <- Mem[MAR]` (read the instruction word; 4 bytes on RISC-V/ARM, 1–15 bytes on x86-64)
   - `IR <- MDR`
   - `PC <- PC + 4` (for fixed 32-bit instructions; points optimistically to the next sequential instruction)
2. **Decode (ID)**:
   - The control unit slices `IR` into fields: **opcode**, source register IDs (`rs1`, `rs2`), destination register ID (`rd`), and any **immediate** constant (sign-extended to full word width).
   - Register file reads `A <- Reg[rs1]` and `B <- Reg[rs2]`.
3. **Execute (EX)**:
   - The ALU performs the requested operation: arithmetic (`A + B`), address calculation (`A + imm` for loads/stores), or branch condition test (`A == B` and target address `PC_old + imm`).
   - For a taken branch or jump, `PC` is overwritten with the target address.
4. **Memory (MEM)** (only for loads and stores):
   - Load: `MDR <- Mem[ALUOut]`
   - Store: `Mem[ALUOut] <- B`
5. **Writeback (WB)** (for ALU ops and loads):
   - `Reg[rd] <- ALUOut` (or `MDR` for a load)

Not every instruction uses every phase—a branch finishes in EX with no MEM or WB, and an `add` skips MEM.

### Complete worked trace

Let us trace a tiny 32-bit fixed-width program (one instruction = 4 bytes) that loads `x = Mem[0x100]`, adds `5`, checks if the result equals `12`, and if so jumps over the store to halt.

Initial state:
- `PC = 0x0000`
- `R1 = 0x0100` (base address), `R2 = 0`, `R3 = 0`
- `Mem[0x0100] = 7`

Program in memory:

| Address | Instruction | Meaning |
|---|---|---|
| `0x0000` | `LW R2, 0(R1)` | `R2 <- Mem[R1 + 0]` |
| `0x0004` | `ADDI R3, R2, 5` | `R3 <- R2 + 5` |
| `0x0008` | `BEQ R3, R2, +8` | if `R3 == R2`, `PC <- PC_curr + 8` |
| `0x000C` | `SW R3, 4(R1)` | `Mem[R1 + 4] <- R3` |
| `0x0010` | `HALT` | stop |

Trace cycle by cycle (instruction by instruction):

| Step | `PC` (start) | `IR` | EX / ALU Action | MEM Action | WB / `PC` (end) |
|---|---:|---|---|---|---|
| 1 | `0x0000` | `LW R2, 0(R1)` | `effAddr = 0x0100 + 0 = 0x0100` | `MDR <- Mem[0x0100] = 7` | `R2 <- 7`; `PC = 0x0004` |
| 2 | `0x0004` | `ADDI R3, R2, 5` | `ALUOut = 7 + 5 = 12` | (none) | `R3 <- 12`; `PC = 0x0008` |
| 3 | `0x0008` | `BEQ R3, R2, +8` | `12 == 7`? **False** (not taken) | (none) | (no WB); `PC = 0x000C` |
| 4 | `0x000C` | `SW R3, 4(R1)` | `effAddr = 0x0100 + 4 = 0x0104` | `Mem[0x0104] <- 12` | (no WB); `PC = 0x0010` |
| 5 | `0x0010` | `HALT` | stops clock/execution | — | `Mem[0x0104] == 12` |

Notice how `R1` never changed, `PC` incremented by 4 on every fetch, and only `LW`/`SW` touched data memory.

> [!why] Why `PC` advances *during* Fetch
> Updating `PC <- PC + 4` right away frees the fetch adder/ALU for later phases and ensures sequential instructions advance naturally. On a function call (`JAL`), the CPU saves that already-computed `PC + 4` as the **return address** so returning lands on the instruction right after the call!

### Variable-length decoding complication

Fixed-length 32-bit ISAs (RISC-V, ARMv8 AArch64) know the next instruction starts at `PC + 4` before even decoding the current one. Variable-length ISAs like x86-64 (1 to 15 bytes per instruction) must parse prefixes, opcode bytes, `ModR/M`, `SIB`, displacement, and immediate lengths just to find where the *next* instruction begins—making high-bandwidth parallel fetch significantly trickier.

### What happens on reset?

When you press the power button, hardware holds a `RESET` line high, clearing internal state and hardwiring `PC` to a fixed **reset vector** address (for instance `0xFFFFFFF0` on x86, or a ROM base address on ARM/RISC-V). Firmware (BIOS/UEFI) sits mapped at that address and runs the very first fetch cycle!

### Common mistakes

> [!watch] Confusing `PC` with `IR`
> `PC` holds an **address** pointing into memory. `IR` holds the **instruction bits** fetched *from* that address.

> [!watch] Forgetting `PC`-relative branch base
> Different ISAs define branch offset relative to either `PC` (RISC-V) or `PC + 4` (classic MIPS). Always verify whether the `+4` happened before the offset was added.

> [!watch] Assuming `store` updates a register
> `SW R3, 4(R1)` writes **to memory** and disables `RegWrite`; `R3` and `R1` stay unchanged.

### Check yourself

<details class="answer">
<summary>If instruction 3 in the trace above had been `BNE R3, R2, +8` instead of `BEQ`, what would `Mem[0x0104]` contain at `HALT`?</summary>

Since `R3 = 12 != R2 = 7`, the branch is taken: `PC <- 0x0008 + 8 = 0x0010` (`HALT`), skipping `SW` at `0x000C`. `Mem[0x0104]` remains untouched.
</details>

<details class="answer">
<summary>During a `LW` instruction, list the exact memory accesses that occur across the entire cycle.</summary>

Two memory accesses: (1) Fetch reads the instruction word from `Mem[PC]`; (2) Memory phase reads the data word from `Mem[rs1 + imm]`.
</details>

<details class="answer">
<summary>Why do real programs almost never contain a bare `HALT` instruction in user mode?</summary>

Stopping the whole processor would freeze the OS and every other program! User programs exit via a **system call** (`exit`) that hands control back to the kernel, which schedules another process or runs a privileged halt/sleep when idle.
</details>
