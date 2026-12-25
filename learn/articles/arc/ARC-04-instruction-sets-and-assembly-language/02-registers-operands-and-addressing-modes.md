---
id: ARC-04.02
title: "Registers, operands and addressing modes"
level: L2
hard: false
prereqs: ["ARC-04.01"]
cues: ["registers", "RISC-V registers", "x86-64 registers", "addressing modes", "immediate", "base plus offset", "PC-relative", "sign extension", "zero extension", "AT&T vs Intel syntax"]
---

> [!story] Reaching your pockets vs driving to the warehouse
> Operands live at different distances. An **immediate** is written straight on the sticky note in your hand. A **register** sits in your jacket pocket (sub-nanosecond). **Main memory** is a warehouse across town (tens to hundreds of nanoseconds). **Addressing modes** are simply the different ways an instruction tells the CPU which pocket or warehouse shelf holds the value.

Every assembly instruction names an **operation** (mnemonic) and its **operands**. Before reading loops or functions, you need fluent command of register roles, syntax dialects, and addressing modes.

### Core register sets: RISC-V vs x86-64

RISC-V has **32 integer registers** (`x0`–`x31`), each 64 bits wide on RV64 (32 bits on RV32). Register `x0` (`zero`) is hardwired to `0`: reading it returns `0`, writing it discards the result.

| RISC-V Register | ABI Name | Purpose | Preserved across call? |
|---|---|---|---|
| `x0` | `zero` | Hardwired constant 0 | N/A |
| `x1` | `ra` | Return address | No (save if non-leaf) |
| `x2` | `sp` | Stack pointer | Yes |
| `x3` / `x4` | `gp` / `tp` | Global / Thread pointer | Yes (fixed) |
| `x5–x7`, `x28–x31` | `t0–t6` | Temporaries | No (caller-saved) |
| `x8` | `s0` / `fp` | Saved / Frame pointer | Yes (callee-saved) |
| `x9`, `x18–x27` | `s1–s11` | Saved registers | Yes (callee-saved) |
| `x10–x17` | `a0–a7` | Arguments (`a0–a1` return values) | No (caller-saved) |

x86-64 has **16 64-bit integer registers**: `rax`, `rbx`, `rcx`, `rdx`, `rsi`, `rdi`, `rbp`, `rsp`, and `r8`–`r15`, plus `rip` (instruction pointer) and `rflags`. Sub-registers alias the low bits:

```text
|<-------------- rax (64 bits) -------------->|
                     |<---- eax (32 bits) --->|
                                |<-- ax (16)->|
                                | ah |  al    |  (8 bits each)
```

> [!watch] Writing `eax` zeros the top 32 bits of `rax`!
> On x86-64, writing a 32-bit register like `mov eax, 5` **zero-extends** into all 64 bits of `rax`. Writing 16-bit (`ax`) or 8-bit (`al`) leaves the upper bits unchanged—a subtle source of partial-register stalls and bugs.

### Intel vs AT&T syntax (x86-64)

| Feature | Intel / NASM / RISC-V style | AT&T / GAS style |
|---|---|---|
| Operand order | `op dst, src` | `op src, dst` |
| Example move | `mov rax, 5` | `movq $5, %rax` |
| Register prefix | none | `%` |
| Immediate prefix | none | `$` |
| Size suffix | `qword ptr` / inferred | `b` (1), `w` (2), `l` (4), `q` (8) |
| Memory operand | `[rbx + rcx*4 + 16]` | `16(%rbx, %rcx, 4)` |

### Addressing modes

An **addressing mode** describes how the CPU computes the **effective address** (or value) of an operand.

| Mode | Formula / Example (RISC-V / x86) | Typical use |
|---|---|---|
| **Immediate** | Constant embedded in instruction (`addi t0, zero, 42`) | Constants, loop bounds, offsets |
| **Register direct** | Value is inside register (`add t0, t1, t2`) | Local variables, temporaries |
| **Register indirect** | `Mem[reg]` (`lw t0, 0(a0)`) | Pointer dereference `*p` |
| **Base + displacement** | `Mem[reg + offset]` (`ld t0, 16(sp)`) | Struct fields (`s->field`), stack locals |
| **Scaled indexed** (x86/ARM) | `Mem[base + idx*scale + disp]` (`mov eax, [rdi + rsi*4]`) | Array indexing `arr[i]` (`scale` in {1,2,4,8}) |
| **PC-relative** | `PC + offset` (`beq a0, a1, label`; `lea rax, [rip + msg]`) | Branches, position-independent code (PIC) |

Why is **PC-relative addressing** so important? It enables **position-independent code (PIC)**: the OS can load a shared library or executable at *any* random virtual address (for security via ASLR) without patching offsets inside the code.

### Sign extension vs zero extension

When loading a narrow value (like a byte `0xF6`) into a 64-bit register, the upper 56 bits must be filled:

- **Sign extension (`lb`, `lh`, `lw`, `movsx`)**: copies the MSB (`1` here) into all upper bits $\implies$ `0xFFFFFFFFFFFFFFF6` (`-10` in signed two's complement).
- **Zero extension (`lbu`, `lhu`, `lwu`, `movzx`)**: fills all upper bits with `0` $\implies$ `0x00000000000000F6` (`246` unsigned).

Using `lb` instead of `lbu` on raw UTF-8 bytes or image pixels turns `0xFF` into `-1` and breaks comparisons!

### Common mistakes

> [!watch] Forgetting AT&T reverses operand order
> `subq %rax, %rbx` in AT&T computes `rbx = rbx - rax`, **not** `rax - rbx`.

> [!watch] Confusing `lea` with `mov` on x86-64
> `lea rax, [rdi + rsi*4 + 8]` does **not** touch memory! It calculates the address arithmetic `rdi + rsi*4 + 8` and puts that number into `rax`. Compilers love `lea` for fast arithmetic like multiplying by 3, 5, or 9.

### Check yourself

<details class="answer">
<summary>What value ends up in `t0` if `Mem[0x1000]` holds `0x85` and we execute `lb t0, 0(a0)` vs `lbu t0, 0(a0)` (with `a0 = 0x1000`, 32-bit registers)?</summary>

`lb` sign-extends `1000 0101` to `0xFFFFFF85` (`-123`). `lbu` zero-extends it to `0x00000085` (`133`).
</details>

<details class="answer">
<summary>Convert `mov eax, [rbx + rcx*8 - 16]` (Intel) to AT&T syntax.</summary>

`movl -16(%rbx, %rcx, 8), %eax`. Notice `l` for 32-bit `eax`, reversed operands, and `disp(base, index, scale)`.
</details>
