## The 60-second version

An **Instruction Set Architecture (ISA)** is the contract that lets software talk to hardware without knowing how the gates inside are arranged. **Assembly language** is the human-readable spelling of that contract.

- **RISC vs CISC**: RISC (RISC-V, ARM) uses simple, fixed-length, load-store instructions; CISC (x86-64) uses variable-length, memory-operand instructions. Modern x86 cracks CISC ops into RISC-like micro-ops internally ([[ARC-04.01]]).
- **Addressing modes** tell the CPU where an operand lives: immediate, register, base+offset, indexed, or PC-relative ([[ARC-04.02]]).
- **High-level code lowers cleanly**: `if`/`else` and loops become compare-and-branch; arrays become `base + index * stride`; structs become fixed byte offsets ([[ARC-04.03]]).
- **Functions obey an ABI (calling convention)**: which registers carry arguments, which return values, how the stack stays aligned, and which registers are caller-saved vs callee-saved ([[ARC-04.04]]).
- **Build pipeline**: assembler encodes instructions and records relocations in `.o` files; linker stitches `.o` files and libraries into an executable; OS loader maps it into virtual memory ([[ARC-04.05]]).

## Use this when

**You are reading disassembly, crash dumps, or compiler output.** Map register names, stack offsets, and branches back to source code ([[ARC-04.02]], [[ARC-04.03]], [[ARC-04.04]]).

**You hit a segmentation fault or stack overflow.** Check stack alignment, overwritten return addresses, or bad base+offset pointers ([[ARC-04.04]]).

**You are debugging a linker error (`undefined reference`) or missing shared library.** Trace symbol resolution and static vs dynamic linking ([[ARC-04.05]]).

**You are learning how compilers target CPUs or exploiting/defending binary vulnerabilities.** Calling conventions and machine encodings are the foundation ([[ARC-04.04]], [[ARC-04.05]]).

**Not this topic:** pipeline hazards live in [[ARC-05]], compiler IR/optimisation lives in [[CMP-06]], and memory corruption defences live in [[SEC-08]].

### Why changing a register can leave memory alone

On a load/store machine, imagine a score of 12 saved at address 400. Load that score into a register and add one. What would a fresh load from 400 give you?

It would still give you 12. Loading made a copy, and the addition changed only that copy. Store the register back to address 400 and the next load gives 13. When tracing assembly, draw separate boxes for the address, the value in memory and the register.

## When you're stuck on a problem like this

1. **Check the syntax dialect!** x86 AT&T writes `op src, dst` (`movq $5, %rax`), while Intel and RISC-V write `op dst, src` (`addi a0, zero, 5`). Mixing them reverses every assignment ([[ARC-04.02]]).
2. **Trace the stack pointer (`sp` / `rsp`) line by line.** Remember stacks grow **down** (toward lower addresses), so allocating space subtracts from `sp` ([[ARC-04.04]]).
3. **Check signed vs unsigned comparisons and extensions.** `lb` sign-extends a byte (`0xFF -> -1`), `lbu` zero-extends it (`0xFF -> 255`); `blt` vs `bltu` changes branch outcomes on negative bits ([[ARC-04.02]], [[ARC-04.03]]).
4. **Verify ABI preservation across calls.** Never expect caller-saved registers (`t0-t6`, `a0-a7`, `rax`, `rcx`, `rdx`) to survive a `call`/`jal`! Save live values in callee-saved registers (`s0-s11`, `rbx`, `r12-r15`) or on the stack ([[ARC-04.04]]).
5. **Multiply array index by element size.** A 64-bit `int64_t arr[i]` lives at `base + i * 8`, not `base + i` ([[ARC-04.03]]).

### Three small cases

**A recursive assembly function crashes right after its first recursive call.** It forgot to push the return address (`ra` on RISC-V) onto the stack before calling itself, overwriting `ra` and looping forever until the stack explodes.

**A `printf` or SSE instruction segfaults in x86-64 assembly.** System V AMD64 ABI requires `rsp` to be **16-byte aligned** right before `call`. Pushing an odd number of 8-byte registers leaves it misaligned by 8 bytes.

**A linker says `undefined reference to foo`, even though `foo.o` was built.** Either `foo.o` was omitted from the link command, or the library appeared *before* the object file referencing it (static linkers scan left-to-right), or C++ name mangling changed the symbol name.

### Which lesson to open

- ISA contract, RISC vs CISC, and instruction formats: [[ARC-04.01]].
- Registers, operands, sign extension, and addressing modes: [[ARC-04.02]].
- Arithmetic, memory loads/stores, branches, loops, and arrays: [[ARC-04.03]].
- Stack frames, calling conventions, recursion, and buffer overflows: [[ARC-04.04]].
- Bit-level encoding, assemblers, linkers, loaders, and shared libraries: [[ARC-04.05]].

## Cheat card

| Feature | RISC-V (RV64I) | x86-64 (System V ABI) |
|---|---|---|
| Instruction length | Fixed 32 bits (16-bit compressed optional) | Variable 1–15 bytes |
| Memory style | Load-store (ALU only touches registers) | Register-memory (ALU can read/write RAM) |
| Integer arg regs | `a0`–`a7` (8 args) | `rdi, rsi, rdx, rcx, r8, r9` (6 args) |
| Return regs | `a0`, `a1` | `rax`, `rdx` |
| Callee-saved regs | `sp`, `s0`–`s11` (save `ra` if non-leaf) | `rbx, rbp, rsp, r12`–`r15` |
| Stack growth | Downward (toward lower addresses) | Downward (toward lower addresses) |
| Stack alignment | 16 bytes at call boundary | 16 bytes before `call` (`call` pushes 8-byte ret addr) |
| Zero register | `x0` / `zero` (hardwired 0) | None (uses `xor eax, eax`) |

**One sentence:** Assembly is human-readable machine code; calling conventions are the truce that lets separately compiled functions share one CPU without wrecking each other's registers.
