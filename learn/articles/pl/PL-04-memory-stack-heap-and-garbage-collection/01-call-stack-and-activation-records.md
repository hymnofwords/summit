---
id: PL-04.01
title: "The call stack and activation records"
level: L1
hard: false
prereqs: ["ARC-01"]
cues: ["call stack", "activation record", "stack frame", "stack pointer", "frame pointer", "calling convention", "stack overflow", "escape analysis", "buffer overflow"]
---

> [!story] A stack of trays in a cafeteria
> Every time a function is called, the CPU drops a fresh tray onto the top of a pile. That tray holds everything belonging to this one call: its return address, parameters, and local scratchpad. When the function finishes, the tray is lifted off in a single motion—no searching, no bookkeeping, no fragmentation. The catch: you can only take trays off in strictly reverse order (LIFO), and the stack has a fixed ceiling.

Each thread owns a contiguous region of virtual memory called the **call stack** (on x86-64 Linux, typically 8 MB; on Windows, 1 MB; in Go, goroutine stacks start at 2 KB and grow dynamically). On most architectures, the stack grows **downward** from high addresses toward low addresses.

![Process virtual memory layout with stack growing down and heap growing up alongside Young/Old generational garbage collection](img/overview.svg)

### Anatomy of an activation record (stack frame)

Every active function invocation owns one **stack frame** (activation record):

```text
High address
+-------------------------------+
| caller's frame                |
|   stacked args (if > 6 on x64)|
+-------------------------------+
| return address (pushed by call)|
+-------------------------------+
| saved old frame pointer (rbp) |  <-- current rbp (frame pointer)
+-------------------------------+
| callee-saved registers        |
+-------------------------------+
| local variables & spills      |
| padding for 16-byte alignment |  <-- current rsp (stack pointer)
+-------------------------------+
Low address (grows downward ↓)
```

Two registers track the top frame:
- **Stack pointer (`rsp`/`sp`)**: always points to the current top of the stack. Allocating 64 bytes of locals is a single instruction: `sub rsp, 64`.
- **Frame pointer (`rbp`/`fp`)**: optionally marks the fixed base of the current frame so locals and arguments sit at constant offsets (e.g. `[rbp - 8]`), even if `rsp` moves for variable-length allocations or outgoing arguments. Modern optimisers often omit the frame pointer (`-fomit-frame-pointer`) to free a register, though profilers and debuggers love keeping it for fast stack unwinding.

### Calling conventions (ABI)

To let independently compiled functions interoperate, every platform defines a **calling convention** (Application Binary Interface, ABI). On System V AMD64 (Linux/macOS):
- The first 6 integer/pointer arguments pass in registers `rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9` (and 8 floats in `xmm0`–`xmm7`); extra arguments spill onto the stack.
- Return values pass in `rax` (and `rdx` for 128-bit values).
- **Caller-saved** registers may be overwritten freely by the callee; **callee-saved** registers (`rbx`, `rbp`, `r12`–`r15`) must be saved and restored by the callee if used.

### Stack overflow and guard pages

Because a stack frame is allocated without checking bounds on every call, runaway recursion or giant stack arrays (`int buf[10_000_000]`) push `rsp` past the bottom of the stack segment. The OS places an unmapped **guard page** immediately below the stack: touching it triggers a hardware page fault, turning a silent memory stomp into a clean `SIGSEGV` / `StackOverflowError`.

### Escape analysis: deciding stack vs heap

Even in garbage-collected languages (Java, Go), allocating on the heap when an object dies before the function returns is wasteful. Compilers run **escape analysis** to prove whether a newly allocated object *escapes* its creating function (by being returned, stored in a global/field, or passed to an unknown function). If it does not escape, the compiler allocates it right on the stack—or eliminates the object completely via **scalar replacement** (putting its fields directly into CPU registers!).

> [!watch] Watch out: stack-buffer overflow
> Because the **return address** sits directly above local buffers on a downward-growing stack, writing past the end of a local char array in C/C++ can overwrite the saved return address and redirect CPU execution to attacker-controlled code. Modern defenses combine **stack canaries** (secret values checked before `ret`), **non-executable stacks (NX/DEP)**, and **ASLR**.

> [!pause] Pause and check
> Why does allocating on the call stack take $O(1)$ time with zero fragmentation, while freeing requires zero per-object work?

<details class="answer">
<summary>Answer</summary>

Because function calls follow strict last-in, first-out (LIFO) nesting. Every frame lives strictly below its caller, so pushing and popping simply subtract and add the frame size to the stack pointer register—leaving no holes in the middle.
</details>
