---
id: CMP-05.02
title: "Dataflow analysis and lattices"
level: L4
hard: true
prereqs: ["CMP-05.01"]
cues: ["dataflow analysis", "lattice", "transfer function", "meet operator", "worklist algorithm", "reaching definitions", "live variables", "available expressions", "fixed point", "Knaster-Tarski"]
---

> [!story] Spreading news across a city until nothing changes
> Imagine every block in a CFG is an intersection passing flyers either forward (with traffic) or backward (against traffic). Whenever two roads merge, you combine their flyers using either union ("any fact that *might* be true") or intersection ("only facts that *must* be true on every road"). Keep passing flyers around loops until an entire sweep produces zero new information—you have reached a **fixed point**.

**Dataflow analysis** is a single unified mathematical framework (Kildall, 1973) that solves dozens of compiler problems with the same 15-line worklist loop.

### The four ingredients of any dataflow framework

1. **Lattice $(L, \le, \land, \top, \bot)$:** the domain of abstract facts (usually bitvectors over variables/definitions/expressions), with a partial order $\le$ (often $\subseteq$ or $\supseteq$ on bitvectors), a **meet** operator $\land$ combining information at CFG merges, top $\top$ (least constrained / optimistic init), and bottom $\bot$ (most conservative).
2. **Direction:** **forward** (along CFG edges, `entry → exit`) or **backward** (reversed, `exit → entry`).
3. **Transfer function $f_B$:** how basic block $B$ transforms incoming facts into outgoing facts (typically `gen[B] ∪ (x \ kill[B])`).
4. **Initialisation:** `entry` (or `exit` for backward) starts at boundary value $v_0$; all other blocks start at $\top$ (empty set $\emptyset$ for union/may analyses, universal set $U$ for intersection/must analyses).

### The three classic textbook analyses

| Analysis | Direction | Meet | `gen[B]` / `use[B]` | `kill[B]` / `def[B]` | Used for |
|---|---|---|---|---|---|
| **Reaching definitions** | Forward | $\cup$ (may) | Last defs of vars in $B$ | Other defs of vars reassigned in $B$ | Constant prop, def-use chains |
| **Live variables** | **Backward** | $\cup$ (may) | Vars read in $B$ *before* being defined in $B$ | Vars overwritten in $B$ | **Dead-code elim**, **register allocation** |
| **Available expressions** | Forward | $\cap$ (must) | Exprs `a+b` computed in $B$ with neither operand later killed | Exprs mentioning a var reassigned in $B$ | **Global CSE** |

Look closely at the **must vs may** distinction:
- A variable is **live** at point $p$ if it *may* be read before being overwritten along *at least one* path from $p$ to exit → **union ($\cup$)**!
- An expression `a + b` is **available** at point $p$ if it was *definitely* computed and neither `a` nor `b` changed along *every* path reaching $p$ → **intersection ($\cap$)**!

### The iterative worklist algorithm

```pseudo
// Forward dataflow example (reverse preds/succs and in/out for backward!)
for each block B:
    out[B] = TOP
out[ENTRY] = boundaryValue
worklist = all blocks except ENTRY

while worklist not empty:
    B = worklist.pop()
    in[B] = meet over all P in preds(B) of out[P]
    newOut = transfer(B, in[B])
    if newOut != out[B]:
        out[B] = newOut
        for each S in succs(B):
            worklist.push(S)
```

> [!why] Why termination is guaranteed
> By the **Knaster–Tarski fixed-point theorem**, when the lattice has **finite height** (e.g. a finite set of variables or expressions) and every transfer function $f_B$ is **monotone** ($x \le y \implies f_B(x) \le f_B(y)$), each update strictly moves down the finite lattice. Therefore, the worklist algorithm **always terminates** at the unique maximal fixed point! Visiting blocks in **reverse post-order (RPO)** for forward problems (and post-order for backward) typically converges in just **2–3 passes** on real structured programs.

> [!pause] Pause and check
> Suppose variable `x` is assigned in block `B` (`x = 5`), read only along the `then` branch afterwards, and never read along the `else` branch. Is `x` **live** at the end of `B`?

<details class="answer">
<summary>Answer</summary>

**Yes.** Liveness is a backward **may** analysis (meet = $\cup$). Because *at least one* path (`then`) reads `x` before overwriting it, `x` must be preserved at the exit of `B`.
</details>
