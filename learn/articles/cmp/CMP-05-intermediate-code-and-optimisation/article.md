## The 60-second version

Optimisers rarely transform nested ASTs directly; they lower code into a flat **Control-Flow Graph (CFG)** of **basic blocks** in **Static Single Assignment (SSA)** form—where every variable is assigned *at most once*.

- **TAC, CFG and SSA:** break functions into straight-line basic blocks linked by jumps; compute **dominance frontiers** to place **$\phi$-functions** where definitions merge (as in **LLVM IR** and modern JITs) ([[CMP-05.01]]).
- **Dataflow analysis** propagates facts around the CFG over a finite **lattice** using a monotone worklist loop until reaching a fixed point—powering **reaching definitions**, **live variables**, and **available expressions** ([[CMP-05.02]]).
- **Local and loop optimisations** chain together: constant folding/propagation, copy propagation, CSE, DCE, strength reduction, **LICM** (hoisting loop invariants safely to the preheader), unrolling, and SIMD vectorisation ([[CMP-05.03]]).
- **Interprocedural passes** (**inlining**, **devirtualization**, **escape analysis / SROA**) unlock whole cascades of local simplifications—yet pass interaction creates the **phase-ordering problem**, and C/C++ **undefined behaviour** lets optimisers delete code that assumes UB never occurs ([[CMP-05.04]]).

## Use this when

**You want to understand why LLVM IR uses `%x1 = ...; %x2 = ...; phi [...]`.** SSA turns def-use chains into direct pointers so optimisation passes become fast and sparse ([[CMP-05.01]]).

**An optimisation unexpectedly hoisted a division-by-zero or null dereference out of an `if` inside a loop.** Speculative LICM is only sound if the instruction cannot trap/side-effect or always executes ([[CMP-05.03]]).

**A C/C++ compiler deleted your `if (ptr == NULL)` check.** Dereferencing `ptr` earlier told the optimiser "assuming this program has no UB, `ptr` cannot be null" ([[CMP-05.04]]).

**You are choosing which optimisations to add to a hobby compiler.** Implement constant folding + copy propagation + DCE + basic inlining + LICM first—they capture the lion's share of gains ([[CMP-05.03]], [[CMP-05.04]]).

**Not this topic:** lowering IR to machine registers and instructions (instruction selection, Chaitin–Briggs graph coloring, VMs, JITs) is in [[CMP-06]].

### Can we reuse that sum?

A program calculates the sum of a and b twice. An optimiser could save the first result in a temporary and use it again. What must be true between the two calculations?

For ordinary integers, both inputs must still have the same values and reading them must have no observable side effects. A call in between might change a through a shared reference. Intermediate code helps the compiler trace which definitions reach each use. Identical spelling alone cannot justify replacing the second calculation.

## When you're stuck on a problem like this

1. **Check the direction of your dataflow problem.** Forward (entry → exit): reaching definitions, available expressions. Backward (exit → entry): live variables ([[CMP-05.02]]).
2. **Check MAY ($\cup$) vs MUST ($\cap$) at join points.** Live variables and reaching definitions take *union* (might hold on *some* path); available expressions take *intersection* (must hold on *all* paths) ([[CMP-05.02]]).
3. **Never hoist past a trap or unknown memory write.** Check purity and guaranteed execution before moving code into a loop preheader ([[CMP-05.03]]).
4. **Run cleanup passes in a loop.** Inlining exposes constant arguments → constant folding simplifies branches → DCE deletes dead blocks → smaller code enables more inlining ([[CMP-05.04]]).

### Three small cases

**`a = x + y` inside a loop is recomputed on every iteration even though `x` and `y` never change.** LICM moves it once into the loop **preheader** ([[CMP-05.03]]).

**A `for` loop computes `i * 8` array offsets on every step.** Strength reduction replaces multiplication with adding `8` to a running pointer (**induction variable optimisation**) ([[CMP-05.03]]).

**A small getter `getX()` wraps a struct field access inside a hot loop.** Inlining removes call/return overhead *and* lets SROA keep the field in a CPU register ([[CMP-05.04]]).

## Cheat card

| Dataflow analysis | Direction | Meet operator | Transfer `out`/`in` |
|---|---|---|---|
| Reaching definitions | Forward | $\cup$ (may) | `gen[B] ∪ (in[B] \ kill[B])` |
| Live variables | Backward | $\cup$ (may) | `use[B] ∪ (out[B] \ def[B])` |
| Available expressions | Forward | $\cap$ (must) | `gen[B] ∪ (in[B] \ kill[B])` |
| Very busy expressions | Backward | $\cap$ (must) | `use[B] ∪ (out[B] \ kill[B])` |

**SSA $\phi$-placement rule:** if variable `v` is assigned in block `B`, place a `v = φ(...)` node at the start of every block in the **iterated dominance frontier $\mathrm{DF}^+(B)$**.

**The one sentence.** Compiler optimisation is the art of making equivalent code cheaper by proving local facts over SSA and CFGs—and running simple passes together until nothing left simplifies.
