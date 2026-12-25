---
id: CMP-05.03
title: "Local and loop optimisations"
level: L4
hard: false
prereqs: ["CMP-05.01", "CMP-05.02"]
cues: ["constant folding", "constant propagation", "copy propagation", "common subexpression elimination", "CSE", "dead code elimination", "DCE", "strength reduction", "LICM", "loop invariant code motion", "loop unrolling", "vectorization", "SIMD"]
---

> [!story] Polishing the inner loop where 90% of CPU time lives
> Most programs spend 90% of their execution time inside 10% of their code—almost always loops. Clean local simplifications peel away algebraic clutter and dead branches; then loop optimisations hoist constant work *out* of the loop, replace multiplies with cheap adds, and pack multiple iterations side by side into SIMD vector lanes.

### Classic local & scalar optimisations

| Pass | Transformation | Example |
|---|---|---|
| **Constant folding** | Evaluate constant ops at compile time | `t = 3 * 4 + 1` → `t = 13` |
| **Constant propagation** | Replace uses of known constants | `x = 10; y = x + 2` → `y = 12` |
| **Copy propagation** | Replace `y` with `x` after `y = x` | `y = x; z = y + 1` → `z = x + 1` |
| **Algebraic identities** | Simplify using math laws (careful with NaN/signed float!) | `x * 1 → x`, `x - x → 0`, `x + 0 → x` |
| **Strength reduction** | Swap expensive ops for cheaper equivalents | `x * 8 → x << 3`, `x % 16 → x & 15` (unsigned) |
| **CSE / GVN** | Reuse already-computed identical expressions | `a = x*y; b = x*y` → `b = a` |
| **Dead Code Elimination (DCE)** | Remove pure instructions whose results have zero uses (or unreachable blocks) | Remove unused `t = a + b` |

Notice how **Sparse Conditional Constant Propagation (SCCP)** combines constant propagation *and* unreachable-branch pruning in one SSA pass: if `if (false)` is proven constant, the dead branch is never marked executable—which can turn a `phi([5, live], [unknown, dead])` into the pure constant `5`!

### Loop-Invariant Code Motion (LICM)

An instruction `t = a + b` inside a natural loop is **loop-invariant** if every operand (`a`, `b`) is either a constant or has all its reaching definitions *outside* the loop (or is itself defined by another invariant instruction).

**Hoisting** moves invariant instructions once into the loop **preheader** (a synthetic block placed right before the loop header so it executes once before iteration 0):

```pseudo
// Before LICM: recomputes (limit * stride) on every iteration!
for i = 0; i < n; i++:
    offset = limit * stride
    arr[i] = offset + i

// After LICM: hoisted safely to preheader!
offset = limit * stride
for i = 0; i < n; i++:
    arr[i] = offset + i
```

> [!watch] Watch out: when hoisting is ILLEGAL
> You must NOT hoist an instruction out of a loop if:
> 1. It has **side effects** (I/O, volatile access, modifying aliased memory that the loop might read).
> 2. It **may trap** (e.g. `a / b` when `b` might be `0`, or dereferencing a nullable pointer) *unless* the block **dominates all loop exits** (so it is guaranteed to execute on every non-empty path—and the loop is guaranteed to run $\ge 1$ time!). Hoisting `1 / b` out of a 0-iteration loop introduces a brand-new crash!

### Induction variables, unrolling and SIMD vectorisation

- **Induction variable strength reduction:** when `i` increments by `+1`, replace `base + i * 8` with a running pointer `p` incremented by `+8` per step.
- **Loop unrolling:** duplicate the loop body $k$ times (e.g. $4\times$) to cut branch/counter overhead and expose instruction-level parallelism (at the risk of overflowing the CPU instruction cache if overdone!).
- **Auto-vectorisation (SIMD):** execute 4, 8, or 16 iterations simultaneously in wide vector registers (SSE/AVX2/AVX-512/NEON). Requires proving no **loop-carried dependencies** or **pointer aliasing** (`arr[i] = arr[i-1] + 1` blocks vectorisation; C `restrict` or runtime alias checks unlock it!).

> [!pause] Pause and check
> Why can an optimiser *not* safely hoist `x = arr[i]` out of `for (k = 0; k < n; k++) { x = arr[i]; foo(arr); }` even though `i` never changes inside the loop?

<details class="answer">
<summary>Answer</summary>

`foo(arr)` might modify `arr[i]` on each iteration (memory dependency / aliasing). Without proving `foo` does not write to `arr[i]`, hoisting would read a stale value instead of the updated element.
</details>
