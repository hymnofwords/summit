---
id: ARC-04.03
title: "Arithmetic, memory and control flow in assembly"
level: L2
hard: false
prereqs: ["ARC-04.02"]
cues: ["assembly loops", "assembly if else", "compare and branch", "condition codes", "array indexing assembly", "struct layout padding", "alignment", "natural alignment"]
---

> [!story] Flattening a tree of braces into signposts
> High-level languages nest `if`, `else`, `for`, and `while` inside clean indented blocks. Machine memory has no indentation—only a flat numbered road of instructions. The compiler turns every structured block into conditional signposts: "if the test fails, jump ahead to lane `L_else`."

Every loop, branch, array access, and struct field you write compiles down to the exact same handful of assembly idioms. Seeing them side by side makes reading disassembly feel natural.

### Translating `if / else`

In **condition-code ISAs** (x86-64, ARM), comparison runs `cmp a, b` (computes `a - b`, sets `N, Z, C, V`, discards result) followed by a conditional jump (`je`, `jne`, `jl`, `jg` for signed; `jb`, `ja` for unsigned). In **RISC-V**, compare and branch merge into one instruction (`beq`, `bne`, `blt`, `bge`, `bltu`, `bgeu`)—avoiding a shared flags register that complicates pipelining!

Consider:
```pseudo
if (a < b) {
    x = a + 1
} else {
    x = b - 1
}
```

In RISC-V (with `a=a0, b=a1, x=a2`), notice the compiler **inverts** the condition to skip the `then` branch when false:

```asm
    bge  a0, a1, L_else    # if a >= b, jump to else
    addi a2, a0, 1         # then: x = a + 1
    j    L_end             # skip else block
L_else:
    addi a2, a1, -1        # else: x = b - 1
L_end:
```

### Translating loops: summing an array

Consider summing `n` 32-bit signed integers starting at `base`:
```pseudo
sum = 0
for i = 0 .. n-1:
    sum += arr[i]
```

In RISC-V (`arr=a0, n=a1, sum=a2, i=t0`):

```asm
    li   a2, 0             # sum = 0
    li   t0, 0             # i = 0
L_loop:
    bge  t0, a1, L_done    # if i >= n, exit
    slli t1, t0, 2         # offset = i * 4 (each int32 is 4 bytes)
    add  t1, a0, t1        # addr = &arr[i]
    lw   t2, 0(t1)         # val = arr[i]
    add  a2, a2, t2        # sum += val
    addi t0, t0, 1         # i++
    j    L_loop
L_done:
```

Optimising compilers tighten this further by **pointer bumping** (advancing `p += 4` instead of recomputing `i * 4` every iteration) and turning `while` into a **bottom-tested (`do-while`)** loop so the body needs only one branch per iteration instead of two (`bge` + `j`).

### Memory alignment and struct padding

Most architectures require (or strongly prefer) **natural alignment**: a $k$-byte scalar should sit at a byte address divisible by $k$ (e.g., 4-byte `int32` at multiples of 4, 8-byte `int64`/pointer at multiples of 8). Why? An unaligned load may straddle two memory words or two cache lines, forcing hardware to issue two accesses or raise an alignment fault.

Because of alignment rules, compilers insert invisible **padding bytes** inside structs! Consider:

```pseudo
struct Record {
    byte  tag      // 1 byte
    int32 count    // 4 bytes (must align to 4)
    byte  flags    // 1 byte
    int64 stamp    // 8 bytes (must align to 8)
}
```

Memory layout of `struct Record`:

| Byte Offset | Size | Field |
|---:|---:|---|
| `0` | 1 | `tag` |
| `1..3` | 3 | *(padding)* |
| `4..7` | 4 | `count` |
| `8` | 1 | `flags` |
| `9..15` | 7 | *(padding)* |
| `16..23` | 8 | `stamp` |

Total size is **24 bytes** (10 bytes wasted as padding, because the struct size itself is rounded up to a multiple of its largest field's alignment, 8). Reordering fields from largest to smallest (`stamp`, `count`, `tag`, `flags`) shrinks it to **16 bytes** with only 2 bytes of tail padding—a **33% memory saving** for large arrays of structs!

### Common mistakes

> [!watch] Using `blt` when comparing unsigned pointers or sizes
> Address `0x80000000` looks negative in signed 32-bit comparison! Always use unsigned branches (`bltu`/`bgeu` on RISC-V, `jb`/`ja`/`jae` on x86) for unsigned integers and addresses.

> [!watch] Scaling a byte array by 4 or forgetting to scale an `int64` array by 8
> Element offset is always `index * sizeof(element)`. On 64-bit systems, pointers themselves are 8 bytes, so an array of pointers advances by `8`.

> [!watch] Reading `s.b` assuming tight packing
> Do not assume `sizeof(struct)` equals the sum of its field sizes when writing structs straight to disk or network packets. Serialise explicitly with a defined layout.

### Check yourself

<details class="answer">
<summary>What is the byte size and alignment of `struct S { byte a; int64 b; int32 c; }`?</summary>

`a` at offset 0 (1 byte), 7 bytes padding, `b` at offset 8 (8 bytes), `c` at offset 16 (4 bytes), 4 bytes tail padding to round total size to a multiple of 8. Total size: **24 bytes**, alignment: **8 bytes**.
</details>

<details class="answer">
<summary>Why do compilers place a loop test at the *bottom* of the loop (`do-while` form) after an initial guard check?</summary>

A top-tested loop runs **two** branches per iteration (conditional exit + unconditional `j` back to the top). Moving the test to the bottom cuts it to **one** conditional branch back-edge per iteration.
</details>
