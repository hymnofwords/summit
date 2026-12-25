---
id: CMP-05.01
title: "Three-address code, CFG and SSA form"
level: L3
hard: false
prereqs: ["CMP-04.01"]
cues: ["three-address code", "TAC", "quadruples", "basic block", "control-flow graph", "CFG", "dominance", "dominance frontier", "SSA", "static single assignment", "phi function", "Cytron algorithm", "LLVM IR"]
---

> [!story] Giving every variable update a fresh serial number
> In ordinary code, the name `x` can mean 5 different values at 5 different lines—so an optimiser asking "is `x + 1` still equal to `x + 1` here?" has to chase backwards through every branch and loop. **Static Single Assignment (SSA)** gives every assignment a brand-new numbered version (`x1`, `x2`, `x3`). Now a variable's value *never changes after definition*, turning tricky mutation queries into instant graph lookups!

![Control flow graph in SSA form showing phi(x1, x2) merge node at dominance frontier B3](img/overview.svg)

### Three-Address Code (TAC) and Basic Blocks

**Three-Address Code (TAC)** flattens nested expressions so each instruction performs **at most one operator** over two source operands and one destination (a **quadruple** `(op, arg1, arg2, dst)`):

```text
// Source:  y = (a + b) * (c - d)
t1 = a + b
t2 = c - d
y  = t1 * t2
```

Group instructions into **basic blocks**: maximal straight-line sequences with **one entry** (only the first instruction may be a branch target) and **one exit** (only the last instruction may be a branch/jump/return). Connecting blocks by possible control-flow jumps yields the **Control-Flow Graph (CFG)**—a directed graph $G = (V, E)$ with a single `entry` block.

### Dominance and dominance frontiers

- Node $d$ **dominates** node $n$ ($d \text{ dom } n$) if *every* path from `entry` to $n$ passes through $d$.
- The **immediate dominator** `idom(n)` is the unique closest strict dominator of $n$ (forming a **dominator tree**).
- The **dominance frontier** $\mathrm{DF}(B)$ of block $B$ is the set of blocks $Y$ where **$B$ dominates a predecessor of $Y$, yet $B$ does *not* strictly dominate $Y$**—intuitively, the exact merge points where $B$'s control-flow influence *first stops being guaranteed*!

### Static Single Assignment (SSA) and $\phi$-functions

In **SSA form**, every virtual register is defined **statically once** in the entire function. Where two control-flow paths merge with different versions of `x`, a pseudo-instruction called a **$\phi$-function** (phi node) selects the version matching the predecessor edge we arrived from:

```text
entry:
    br i1 %cond, label %then, label %else
then:
    %x1 = add i32 %a, 1
    br label %merge
else:
    %x2 = add i32 %b, 2
    br label %merge
merge:
    %x3 = phi i32 [ %x1, %then ], [ %x2, %else ]
    %r  = mul i32 %x3, 10
    ret i32 %r
```

That snippet is real **LLVM IR**! Notice the properties that make SSA the universal IR of modern compilers (LLVM, GCC GIMPLE, V8 TurboFan, HotSpot C2, Go SSA, Cranelift):
- **Def-use chains are explicit and sparse:** every use points straight to its single defining instruction (`O(1)` lookup!).
- **Dataflow facts hold globally** for a variable name—if `%t1 = add %a, %b`, `%t1` *always* means `%a + %b` everywhere `%t1` is dominated!

### Cytron's algorithm for minimal SSA construction (sketch)

1. Compute dominator tree and dominance frontier $\mathrm{DF}(B)$ for every block.
2. **Place $\phi$-nodes:** for each variable `v` assigned in blocks $S$, compute the **iterated dominance frontier** $\mathrm{DF}^+(S)$ and insert `v = φ(...)` at the top of each block in $\mathrm{DF}^+(S)$.
3. **Rename variables:** walk the dominator tree in pre-order keeping one stack per variable (`stack[v]`); each new definition pushes a fresh subscript `v_k`, each use reads `stack[v].top()`, fill in outgoing CFG successors' $\phi$ arguments, and pop on exiting the subtree!

*(Braun et al., 2013 later introduced an even simpler on-the-fly SSA construction algorithm directly from ASTs—used in Cranelift and libFirm—without computing dominance frontiers first!)*

> [!pause] Pause and check
> When a compiler later emits actual CPU machine code (which has no `φ` hardware instruction!), how does **out-of-SSA destruction** implement `x3 = phi([x1, then], [x2, else])`?

<details class="answer">
<summary>Answer</summary>

It inserts ordinary copy instructions `x3 = x1` at the end of block `then` and `x3 = x2` at the end of block `else` (splitting any **critical edge** if a predecessor has multiple outgoing targets!). Register coalescing then usually assigns `x1`, `x2`, and `x3` to the exact same physical register, deleting the copies completely.
</details>
