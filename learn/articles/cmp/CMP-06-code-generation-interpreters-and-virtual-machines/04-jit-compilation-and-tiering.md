---
id: CMP-06.04
title: "JIT compilation and tiering"
level: L4
hard: false
prereqs: ["CMP-06.02", "CMP-06.03", "PL-06.02"]
cues: ["JIT compilation", "tiered compilation", "baseline compiler", "profiling counter", "speculative optimization", "type feedback", "deoptimization", "OSR", "on-stack replacement", "inline cache"]
---

> [!story] Upgrading a kitchen only after a dish becomes popular
> A chef opening a new restaurant does not install an industrial waffle press before knowing whether anyone will order waffles. First, make every dish by hand (**interpreter / baseline**), quietly keep tally marks (**profiling**), build a fast station for popular dishes (**tier 1**), and bring in a custom robot arm only for the dish ordered ten thousand times an hour (**tier 2 optimising JIT**).

Modern high-performance dynamic and managed VMs—**V8** (JavaScript), **HotSpot** (Java), **.NET RyuJIT**, **JavaScriptCore**, and **PyPy**—use **multi-tier JIT compilation** to beat the startup-vs-throughput trade-off.

### A typical tiered pipeline

```text
Source / Bytecode
   -> Tier 0: Interpreter (instant startup + collects type/branch profiles)
   -> Tier 1: Baseline JIT (fast 1-pass codegen + inline caches, low compile cost)
   -> Tier 2: Optimising JIT (SSA, speculative type specialisation, GVN, LICM,
                              escape analysis, graph-coloring regalloc)
```

Every function and **loop back-edge** carries a tiny invocation counter. Crossing threshold $T_1$ promotes it to Tier 1; crossing threshold $T_2$ schedules Tier 2 compilation (often asynchronously on a **background compiler thread**!).

### Speculative optimisation and deoptimization

Dynamic languages like JavaScript or Python allow `a + b` to mean 32-bit integer add, 64-bit IEEE float add, or string concatenation. How does V8 emit native `add eax, ebx` anyway?

1. **Collect type feedback** in Tier 0/1 inline caches ([[PL-06.02]]): "at bytecode offset 14, `a` and `b` were *always* small signed integers (`Smi`), and property `p.x` always had hidden class `Shape2`!"
2. **Speculate in Tier 2:** emit **guards** checking those assumptions, then emit blazing unboxed integer machine code:
   ```asm
   ; Speculative compiled code for `a + b`:
   test a, 1               ; guard: is `a` a tagged Smi integer?
   jnz  DEOPT_STUB_14      ; if not -> bail out safely!
   test b, 1               ; guard: is `b` a Smi?
   jnz  DEOPT_STUB_14
   add  eax, ebx           ; fast native add!
   jo   DEOPT_STUB_14      ; guard: overflowed 31/32-bit Smi -> bail out!
   ```
3. **Deoptimization (bailout):** if a guard *ever* fails at runtime (suddenly someone passes `"hello"` or overflows `INT_MAX`!), execution jumps to `DEOPT_STUB_14`. Using compiler-emitted **frame reconstruction metadata (safepoint maps)**, the runtime unpacks CPU registers back into an exact **interpreter stack frame** at bytecode PC 14 and seamlessly resumes interpreting—updating feedback so the function re-compiles without making that false assumption next time!

### On-Stack Replacement (OSR)

What if `main()` is called *only once*, yet contains a `for i in 0..1_000_000_000` loop? A function-entry counter stays at `1` forever!

**On-Stack Replacement (OSR)** solves this using the **loop back-edge counter**: when the loop spins hot inside Tier 0/1, the JIT compiles a specialised version starting *at the loop header*, maps the live interpreter local variables straight into the compiled loop's CPU registers/stack frame, and **jumps mid-execution directly into native machine code** without waiting for the function to return!

> [!watch] Watch out: deoptimization cliffs
> Speculative JITs are astonishingly fast when types stay predictable—and can cliff-dive when a hot function suddenly turns polymorphic or megamorphic, triggering a **deopt loop** (compile → deopt → re-profile → recompile). Feeding consistent object shapes and numeric types keeps Tier 2 humming cleanly.

> [!pause] Pause and check
> Why must a speculative JIT emit **deoptimization metadata** (mapping machine registers/stack slots back to bytecode PCs and source variables) at every guard instruction?

<details class="answer">
<summary>Answer</summary>

Because a speculative assumption can fail *mid-function* after side effects have already occurred. The runtime cannot re-run the function from the start—it must reconstruct the exact equivalent interpreter frame at that exact bytecode offset and continue safely without losing any state.
</details>
