---
id: CMP-05.04
title: "Inlining, escape analysis and phase ordering"
level: L4
hard: false
prereqs: ["CMP-05.03"]
cues: ["inlining", "devirtualization", "escape analysis", "SROA", "scalar replacement of aggregates", "phase ordering problem", "undefined behavior", "miscompilation", "alias analysis"]
---

> [!story] The mother of all optimisations
> Removing a single `call` and `ret` instruction saves maybe 3 nanoseconds. That is *not* why compiler engineers call **inlining** the single most important optimisation in existence! Inlining tears down the wall between caller and callee—exposing constant arguments, dead branches, redundant bounds checks, and stack-allocated structs so *every other pass* suddenly strikes gold.

### Function inlining and devirtualization

**Inlining** replaces a call site `f(a, b)` with a copy of `f`'s body (substituting parameters with actual arguments).

The trade-off is governed by **cost-model heuristics**:
- **Always profitable:** tiny wrappers/getters, functions with only 1 call site (`static`/private), functions called with *constant* arguments that fold away half the body.
- **Dangerous:** inlining giant cold functions explodes **binary size**, evicts hot code from the L1 **instruction cache (I-cache)**, and increases compile time dramatically.
- **Devirtualization:** turns an indirect vtable call (`obj.draw()`) into a direct call (`Circle::draw(obj)`) when the compiler proves only one concrete type reaches the call site—*enabling inlining*!

### Escape analysis and SROA

Two passes erase abstraction overhead in modern languages (Java, Go, Rust, C++):
1. **Escape analysis:** traces whether a newly allocated object pointer escapes the current function (stored into a global, field, returned, or passed to an unknown function). Non-escaping objects can be **stack-allocated** (or even deleted completely!) instead of hitting the heap/GC.
2. **SROA (Scalar Replacement of Aggregates):** decomposes a local struct `{ x: i64, y: i64 }` (whose address never escapes!) into two separate scalar SSA values `%x` and `%y`, allowing them to live purely in CPU registers—turning abstractions like `Option<T>`, iterators, and `Point` into zero-overhead machine code!

### The phase-ordering problem

Optimisation passes interact heavily:
- Inlining exposes constants → constant folding eliminates a branch → DCE deletes a dead store → escape analysis sees the object no longer escapes → SROA promotes its fields to registers → LICM hoists an invariant → **which shrinks the function enough to enable even more inlining!**

Unfortunately, finding the *optimal* order of passes for a given program is **undecidable** in general (**the phase-ordering problem**). Compilers solve it pragmatically by organising curated **pipelines** (like LLVM's `-O2`/`-O3`) that iterate key cleanups (instcombine, simplifycfg, GVN, DCE, SCCP) multiple times, interspersed with major structural passes (inlining, SROA, loop opts).

### Undefined behaviour (UB) and "time-travel" optimisations

In safe languages (Java, Go, Rust safe subset), out-of-bounds access or integer overflow has defined behaviour (trap or wrap). In C and C++, certain bugs—**signed integer overflow**, **null-pointer dereference**, **use-after-free**, **data races**—are **Undefined Behaviour (UB)**.

> [!watch] Watch out: optimisers treat UB as impossible
> Compilers do *not* just emit unpredictable instructions at a UB site—they assume **no valid program ever executes UB**, and propagate that assumption backward!
>
> ```pseudo
> // In C:
> int val = *ptr;          // implies ptr != NULL (else UB!)
> if (ptr == NULL) return; // optimiser proves condition is always FALSE and DELETES it!
> ```
>
> Similarly, signed overflow being UB lets `for (int i = 0; i < n; i++)` avoid wrapping checks and allows `x + 1 > x` to fold to `true`. Always compile C/C++ test suites with sanitizers (`-fsanitize=address,undefined`)!

> [!pause] Pause and check
> Why do `x + 1 > x` in C (signed `int`) and `x + 1 > x` in Java/Rust (wrapping two's complement) simplify differently under optimisation?

<details class="answer">
<summary>Answer</summary>

In C, signed integer overflow is **undefined behaviour**, so the optimiser is allowed to assume `x + 1` never wraps around from `INT_MAX` to `INT_MIN` and folds the comparison to `true`. In Java (and Rust wrapping arithmetic), overflow is *defined* to wrap modulo $2^{32}$, so the compiler must keep the comparison intact.
</details>
