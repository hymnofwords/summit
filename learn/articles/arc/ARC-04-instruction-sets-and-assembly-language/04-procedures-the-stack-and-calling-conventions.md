---
id: ARC-04.04
title: "Procedures, the stack and calling conventions"
level: L3
hard: false
prereqs: ["ARC-04.03"]
cues: ["stack frame", "activation record", "calling convention", "ABI", "caller-saved", "callee-saved", "prologue epilogue", "recursion assembly", "buffer overflow", "return address"]
---

> [!story] The shared workbench agreement
> Two carpenters share one workshop. If Carpenter A leaves a saw on the bench, calls Carpenter B over to make a cut, and B sweeps everything off the bench without putting it back, A loses her tools. They solve this by splitting the tools into two drawers: "B promises to put these back untouched" (**callee-saved**) and "A must pack these away if she still wants them after calling B" (**caller-saved**).

Functions can be compiled in different files, even written in different languages, and still call each other seamlessly because everyone obeys an **Application Binary Interface (ABI)** calling convention.

### Anatomy of a stack frame

The **call stack** is a LIFO region of memory growing **downward** (from high addresses toward low addresses). Every active function call claims a **stack frame** (activation record):

```text
High addresses
  +-----------------------------+
  | caller's frame              |
  | (extra args beyond reg limit)|
  +-----------------------------+  <-- sp on entry (16-byte aligned)
  | saved return address (ra)   |
  | saved frame pointer (fp)    |
  | saved callee-saved regs     |
  | local variables / arrays    |
  | spilled temporaries         |
  +-----------------------------+  <-- current sp (16-byte aligned before nested call)
Low addresses (stack grows down)
```

- **Leaf function**: calls no other functions; often needs **no** stack frame at all!
- **Non-leaf function**: makes nested calls, so its **prologue** saves `ra` (and any `s*` registers it uses) onto the stack by subtracting from `sp`, and its **epilogue** restores them and adds back to `sp` before returning (`ret`).

### Caller-saved vs callee-saved registers

| Category | Who preserves it? | Best used for | Examples (RISC-V / x86-64 SysV) |
|---|---|---|---|
| **Caller-saved** (volatile) | **Caller** (if it still needs the value after the call) | Short temporaries inside leaf functions or between calls | `t0–t6`, `a0–a7`, `ra` / `rax, rcx, rdx, rsi, rdi, r8–r11` |
| **Callee-saved** (non-volatile) | **Callee** (must save/restore if it modifies them) | Values that must stay live **across** nested function calls | `s0–s11`, `sp` / `rbx, rbp, rsp, r12–r15` |

Splitting registers roughly half-and-half avoids wasted memory traffic: leaf functions use caller-saved registers with zero stack saves, while functions with loops containing calls keep loop counters in callee-saved registers so they don't reload on every iteration.

### Worked trace: recursive `fact(n)` in RISC-V

```pseudo
fact(n):
    if n <= 1: return 1
    return n * fact(n - 1)
```

```asm
fact:
    addi sp, sp, -16       # allocate 16-byte aligned stack frame
    sd   ra, 8(sp)         # save return address
    sd   s0, 0(sp)         # save callee-saved s0 (we need n after the call!)

    li   t0, 1
    ble  a0, t0, L_base    # if n <= 1, jump to base case

    mv   s0, a0            # keep n safely in s0 across recursive call
    addi a0, a0, -1        # argument = n - 1
    jal  ra, fact          # recursive call: result returns in a0
    mul  a0, s0, a0        # a0 = n * fact(n - 1)
    j    L_ret

L_base:
    li   a0, 1             # return 1

L_ret:
    ld   s0, 0(sp)         # restore caller's s0
    ld   ra, 8(sp)         # restore return address
    addi sp, sp, 16        # free stack frame
    ret                    # jalr zero, 0(ra)
```

Trace `fact(3)`:
1. Entry `sp = 0x1000`: frame at `0x0FF0..0x0FFF` saves caller's `ra` and `s0`; sets `s0 = 3`; calls `fact(2)`.
2. Entry `sp = 0x0FF0`: frame at `0x0FE0..0x0FEF` saves `ra_1`, `s0 = 3`; sets `s0 = 2`; calls `fact(1)`.
3. Entry `sp = 0x0FE0`: frame at `0x0FD0..0x0FDF` saves `ra_2`, `s0 = 2`; hits base case `a0 = 1`; restores `s0=2, ra_2`; `sp = 0x0FE0`; returns `1`.
4. Back in `fact(2)`: computes `2 * 1 = 2`; restores `s0=3, ra_1`; `sp = 0x0FF0`; returns `2`.
5. Back in `fact(3)`: computes `3 * 2 = 6`; restores caller's `s0, ra`; `sp = 0x1000`; returns `6`.

### Stack buffer overflows (why layout matters for security)

Look back at the stack frame diagram: a local byte array (`char buf[16]`) sits **below** the saved return address (`ra` / saved `rip`)—meaning writing **past the end** of `buf` marches *upward* toward higher addresses, straight over the saved return address!

If a program copies untrusted input without bounds checks, an attacker overwrites the return address with the address of their choice (code injection or **Return-Oriented Programming (ROP)**). Modern defences—stack canaries, non-executable stacks (`NX`), and ASLR—are covered in [[SEC-08]].

### Common mistakes

> [!watch] Calling another function while keeping live data in `a0` or `t0`
> After `jal`/`call`, assume **every** caller-saved register (`t*`, `a*`, `ra`) now holds garbage (except return values in `a0`/`a1`).

> [!watch] Forgetting the 16-byte stack alignment rule
> Both RISC-V and System V AMD64 require 16-byte alignment at call sites (on x86-64, `call` pushes an 8-byte return address, so upon *entry* to a function `rsp % 16 == 8`, meaning you adjust by `8 + 16*k` to realign).

> [!watch] Returning the address of a stack local variable
> When the function executes `addi sp, sp, 16; ret`, its frame is popped and immediately overwritten by the next function call!

### Check yourself

<details class="answer">
<summary>In `fact(3)` above, how many bytes of stack were allocated at peak depth?</summary>

Three frames × 16 bytes each = **48 bytes** (`sp` dropped from `0x1000` to `0x0FD0`).
</details>

<details class="answer">
<summary>Why doesn't the `fact` base case check happen *before* allocating the stack frame?</summary>

A smart compiler **does** check `if n <= 1: return 1` first so the base case executes with zero stack traffic—a neat "shrink-wrapping" optimisation!
</details>

<details class="answer">
<summary>What happens in System V AMD64 when a function takes 8 integer arguments?</summary>

The first 6 pass in `rdi, rsi, rdx, rcx, r8, r9`. Arguments 7 and 8 are pushed onto the stack by the caller (right-to-left) so the callee reads them at positive offsets above its saved return address.
</details>
