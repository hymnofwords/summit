---
id: ARC-04.05
title: "From assembly to machine code: assembling, linking and loading"
level: L3
hard: false
prereqs: ["ARC-04.04"]
cues: ["machine code encoding", "assembler", "two-pass assembler", "pseudo-instruction", "object file", "ELF", "linker", "relocation", "symbol table", "loader", "static vs dynamic linking", "PLT GOT"]
---

> [!story] Printing separate chapters before binding the book
> If you change one sentence in Chapter 7 of an encyclopedia, you don't re-typeset all 20 volumes—you re-print Chapter 7 and have the bookbinder update the table of contents and cross-references. Compiling to **object files (`.o`)** and stitching them together with a **linker** works the exact same way.

Your CPU never reads text like `add a0, a1, a2`; it reads raw 32-bit numbers. Turning assembly into a running process takes three tools: the **assembler**, the **linker**, and the **OS loader**.

### Worked example: encoding a RISC-V instruction bit by bit

Encode `add x10, x11, x12` (i.e., `add a0, a1, a2`). From the RISC-V R-type specification:

- Format: `funct7 (7) | rs2 (5) | rs1 (5) | funct3 (3) | rd (5) | opcode (7)`
- `opcode` for R-type ALU = `0110011` (`0x33`)
- `rd` = `x10` = `01010`
- `funct3` for `add`/`sub` = `000`
- `rs1` = `x11` = `01011`
- `rs2` = `x12` = `01100`
- `funct7` for `add` = `0000000` (whereas `sub` sets bit 30: `0100000`)

Concatenate the 32 bits:
```text
0000000  01100  01011  000  01010  0110011
```

Regroup into 4-bit hex nibbles from the right:
```text
0000 0000 1100 0101 1000 0101 0011 0011
  0    0    C    5    8    5    3    3   -> 0x00C58533
```

That single 32-bit word `0x00C58533` sits in memory and is literally what the CPU fetches!

### Stage 1: the assembler (`.s` → `.o`)

An **assembler** does three jobs:

1. **Expands pseudo-instructions** into real hardware instructions. For instance, RISC-V `mv a0, a1` becomes `addi a0, a1, 0`; `li t0, 5` becomes `addi t0, zero, 5`; `nop` becomes `addi zero, zero, 0`; `ret` becomes `jalr zero, 0(ra)`.
2. **Resolves local labels using two passes**: on pass 1, it walks every instruction counting bytes to build a **symbol table** mapping labels (like `L_loop:`) to offsets—even for **forward branches** whose target hasn't appeared yet! On pass 2, it emits binary machine words.
3. **Emits a relocatable object file** (ELF on Linux, Mach-O on macOS, COFF/PE on Windows) containing:
   - **`.text`**: executable machine code
   - **`.data`**: initialised global/static variables
   - **`.rodata`**: read-only constants and string literals
   - **`.bss`**: zero-initialised globals (occupies **zero** bytes on disk—only a size!)
   - **Symbol table**: exported definitions and imported unresolved names (like `printf`)
   - **Relocation entries**: notes saying "patch the 32-bit address at offset `0x24` once we know where `printf` lives"

### Stage 2: the linker (`.o` + libs → executable)

The **linker** (`ld` / `lld`) merges all `.o` files into a single executable:

1. **Section merging & layout**: concatenates all `.text` sections together, all `.data` together, etc., assigning final virtual addresses.
2. **Symbol resolution**: matches every undefined reference with exactly one strong definition (reporting `undefined reference` if missing, or `multiple definition` if duplicated).
3. **Relocation**: patches every placeholder offset recorded by the assembler with the final address.

#### Static vs dynamic linking

| Aspect | Static linking (`.a`) | Dynamic linking (`.so` / `.dll` / `.dylib`) |
|---|---|---|
| When resolved | At build time | At program load time (or first call, lazy binding) |
| Executable size | Larger (copies library code into binary) | Smaller (shares one copy in RAM across processes) |
| Security patching | Must rebuild every binary | Patch `.so` once; all users pick up the fix |
| Deployment | Self-contained, zero missing-lib risk | Must match compatible shared library version |

Dynamic libraries rely on **Position-Independent Code (PIC)** plus two small tables: the **PLT** (Procedure Linkage Table, tiny jump stubs for external functions) and the **GOT** (Global Offset Table, patched with real runtime addresses by the dynamic linker).

### Stage 3: the loader (executable → running process)

When you run `./app`, the kernel's `execve` **loader** reads the ELF header, maps `.text` (read+execute), `.rodata` (read-only), `.data` (read+write), and zeroed `.bss` pages into a fresh virtual address space ([[OS-06]]), allocates the **stack** and **heap**, invokes the dynamic linker (`ld.so`) if needed, sets `sp` with `argc`/`argv`/`envp`, and jumps `PC` to `_start` (which calls `main()`).

### Common mistakes

> [!watch] Passing static libraries before object files on the linker line
> Traditional GNU `ld` scans left to right: if `libm.a` appears before `main.o`, `ld` doesn't know `sin` is needed yet and skips extracting it from `libm.a`, causing an `undefined reference`. Put `-l` libraries **after** the `.o` files that use them.

> [!watch] Assuming `.bss` bloats your executable file size
> Declaring `int huge[10000000];` globally (uninitialised) adds ~40 MB of RAM at runtime, yet almost **0 bytes** to the file on disk because `.bss` stores only its length.

### Check yourself

<details class="answer">
<summary>Encode `sub x10, x11, x12` in RISC-V hex, given it differs from `add x10, x11, x12` (`0x00C58533`) only in bit 30 being 1.</summary>

Setting bit 30 adds `0x40000000`, giving **`0x40C58533`**.
</details>

<details class="answer">
<summary>Why does an assembler need two passes (or a fixup list) to emit machine code?</summary>

For **forward references**—a branch or jump targeting a label further down in the file whose byte offset is not yet known on the first pass.
</details>

<details class="answer">
<summary>Why can 50 processes using `libc.so` share the same physical RAM pages for code, even if each loads it at a different virtual address?</summary>

Because the code is **read-only and position-independent (PIC)**, using PC-relative addressing and per-process GOT tables for writable/relocated pointers.
</details>
