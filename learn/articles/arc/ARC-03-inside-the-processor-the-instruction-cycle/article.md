## The 60-second version

A processor is a tireless state machine running one tiny loop forever: fetch the next instruction from memory, decode what it asks for, execute it, and repeat.

- **Stored-program architecture** keeps both instructions and data in the same addressable memory (von Neumann), or separates instruction and data paths (Harvard, used in L1 caches and microcontrollers) ([[ARC-03.01]]).
- **Datapath registers**—`PC`, `IR`, `MAR`, `MDR`, and the general-purpose register file—move values through the ALU and memory buses ([[ARC-03.01]]).
- **Fetch–decode–execute** advances `PC` by instruction length (or overwrites it on a branch/jump) and turns opcode bits into register writes or memory operations ([[ARC-03.02]]).
- **Single-cycle vs multi-cycle**: single-cycle finishes every instruction in 1 long clock tick (`CPI = 1`), bottlenecked by the slowest instruction (`load`). Multi-cycle splits work across shorter ticks (`CPI > 1`) and reuses one ALU and one memory port ([[ARC-03.03]]).
- **Performance equation**: CPU time equals $\text{IC} \times \text{CPI} / f$. Raising clock frequency hits the power wall because dynamic power grows as $C V^2 f$ ([[ARC-03.03]], [[ARC-03.04]]).

## Use this when

**You want to picture what a CPU physically does with each line of machine code.** Trace the `PC`, `IR`, register file, ALU, and memory step by step ([[ARC-03.01]], [[ARC-03.02]]).

**You are comparing two CPU designs or compiler optimisations.** Use the iron law of performance ($\text{Time} = \text{IC} \times \text{CPI} \times T_{\text{clk}}$); shrinking instruction count alone can backfire if `CPI` jumps ([[ARC-03.03]]).

**You wonder why CPUs stopped climbing past ~5 GHz.** Dynamic power scales with $V^2 f$ and leakage grows with miniaturisation, pushing design toward parallelism instead of raw clock speed ([[ARC-03.04]]).

**You need to understand how OS system calls and hardware interrupts hijack execution.** Precise exceptions save `PC`, flip the privilege bit to kernel mode, and jump through a vector table ([[ARC-03.04]]).

**Not this topic:** assembly syntax and calling conventions live in [[ARC-04]], and overlapping instructions in stages lives in [[ARC-05]].

### Following a single addition

Suppose a register holds 7 and the next instruction says to add 3 to it. At what point does the 7 disappear?

Fetching brings in the instruction. Decoding tells the processor which register to read and which operation to perform. The arithmetic unit then produces 10. In a simple processor the register still holds 7 until the result is written back. This is why a diagram can show 7 on one wire and 10 on another at the same instant.

## When you're stuck on a problem like this

1. **Separate instruction count, CPI, and clock period.** Write all three factors explicitly before saying one CPU is "faster" ([[ARC-03.03]]).
2. **Remember `PC` increments during Fetch**, not after Execute. Branch offsets are usually calculated relative to the current or next `PC`—check the ISA specification ([[ARC-03.02]]).
3. **Trace memory byte-by-byte.** Check word width (4 bytes vs 8 bytes) and endianness whenever an instruction loads a multi-byte value ([[ARC-03.01]]).
4. **Distinguish hardwired vs microcoded control.** Hardwired is fast combinational logic/FSM (RISC); microcode uses a tiny internal ROM of micro-instructions (complex CISC operations) ([[ARC-03.03]]).
5. **Check trap vs interrupt.** Synchronous exceptions (divide-by-zero, page fault, `syscall`) repeat or handle the faulting instruction; asynchronous interrupts (timer, disk) pause between instructions ([[ARC-03.04]]).

### Three small cases

**A benchmark claims CPU A (4 GHz) beats CPU B (2.5 GHz).** If CPU A needs `CPI = 2.0` while CPU B achieves `CPI = 1.0` on the same instruction count, CPU B runs at `2.5` billion instructions/s versus CPU A's `2.0` billion instructions/s—B is faster despite the lower gigahertz!

**A jump goes to an address 4 bytes off.** The assembler/CPU computed the relative offset from `PC` instead of `PC + 4` (or vice versa). Always check which `PC` value the architecture uses as the base for branch offsets.

**A single-cycle CPU fails timing after adding a multiply instruction.** Every instruction pays for the slowest instruction's clock period, even `add` and `nop`. Moving `mul` to multi-cycle or a separate unit keeps the common clock fast.

### Which lesson to open

- Von Neumann, Harvard, registers, and buses: [[ARC-03.01]].
- Fetch–decode–execute cycle and full worked trace: [[ARC-03.02]].
- Control units, single-cycle vs multi-cycle, and CPI: [[ARC-03.03]].
- Power wall, clock scaling, traps, and precise exceptions: [[ARC-03.04]].

## Cheat card

| Concept | Key Fact / Formula |
|---|---|
| Von Neumann bottleneck | Shared bus/memory limits fetching instructions and data simultaneously |
| Modified Harvard | Unified main RAM, split L1 instruction cache (`L1I`) and data cache (`L1D`) |
| Key CPU registers | `PC` (next address), `IR` (current opcode), `MAR` (address), `MDR` (data), GPRs |
| Little-endian | Least significant byte stored at the lowest memory address |
| Big-endian | Most significant byte stored at the lowest memory address |
| CPU performance | $T = \text{IC} \times \text{CPI} \times T_{\text{clk}} = \frac{\text{IC} \times \text{CPI}}{f}$ |
| Average CPI | $\sum_i (\text{fraction}_i \times \text{CPI}_i)$ |
| Dynamic power | $P_{\text{dyn}} \propto \alpha C V^2 f$ |
| Precise exception | All prior instructions complete; faulting and later instructions have no architectural effect |

**One sentence:** A processor is a clocked loop that turns stored bits into register updates, memory transfers, and next-address choices.
