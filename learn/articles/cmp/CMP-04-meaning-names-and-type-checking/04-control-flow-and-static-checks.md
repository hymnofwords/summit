---
id: CMP-04.04
title: "Control-flow checks, exhaustiveness and const eval"
level: L2
hard: false
prereqs: ["CMP-04.01", "PL-02.02"]
cues: ["definite assignment", "definite return", "unreachable code", "exhaustiveness checking", "pattern matrix", "Maranget algorithm", "decision tree", "constant evaluation", "CTFE"]
---

> [!story] Closing every loose end before generating code
> Even when every name exists and every operator's types match, a function can still forget to return a value on one branch, read an uninitialised variable, leave dead code after a `return`, or ignore a new `enum` variant in a `match`. A small suite of static checks catches all of these right in the frontend.

### 1. Definite assignment and definite return

- **Definite assignment** (Java, C#, Rust, TypeScript): guarantees no local variable is read before being initialised on *every* control-flow path reaching the read.
  - Maintain a set `init` of definitely-assigned variables: on `if (c) A else B`, the post-`if` set is the **intersection** `init_A ∩ init_B` (only variables initialised on *both* branches are guaranteed assigned!). If a branch ends in `return`/`throw`/`break`, exclude it from the intersection.
- **Definite return:** checks whether a non-`void` function can fall off the end of its body without executing `return` (or a diverging expression of type `never`/`!`).
- **Unreachable code detection:** warns when statements follow an unconditional `return`, `break`, `continue`, or infinite loop `loop { ... }` with no `break`.

### 2. Exhaustiveness & redundancy checking for pattern matching

Given a `match` on an algebraic data type ([[PL-02.02]]) with nested patterns like `(Some(Ok(x)), _)`, how do compilers check *both* that no case is missing (**exhaustiveness**) and that no arm is dead (**redundancy**)?

Luc Maranget's classic **pattern-matrix usefulness algorithm** (used in OCaml and `rustc`) asks one question: *given prior pattern rows $P$, is a new pattern row $q$ **useful** (does there exist some value matching $q$ that matches NONE of the rows in $P$)?*

- **Redundancy:** check whether each arm `q_i` is useful against all earlier arms `P = [q_0, ..., q_{i-1}]`. If *not* useful → warn **"unreachable pattern"**!
- **Exhaustiveness:** check whether the all-wildcard row `[_, _, ...]` is useful against *all* arms `P`. If useful → **non-exhaustive match!** Even better, the algorithm **constructs a concrete witness value** (e.g. `Err(Timeout)`) to print straight in the compiler error message!

How `useful(P, q)` works recursively by inspecting column 0:
- If column 0 of `q` is a constructor `C(r1, ..., rk)`, **specialise** matrix `P` to rows matching `C` (plus wildcard rows expanded into `k` wildcards!) and recurse.
- If column 0 of `q` is a wildcard `_`:
  - If `P` mentions **all** constructors of the type (a *complete signature*), check if any constructor `C` makes the specialised sub-matrix useful.
  - Otherwise (some constructor `M` is missing!), drop column 0 from wildcard rows in `P` and recurse—if useful, `M(...)` is the missing witness!

### 3. Compile-time constant evaluation (CTFE)

Languages need constant evaluation in the frontend for array lengths (`[T; N]`), enum discriminants, `const` initialisers, and static assertions (`static_assert`, Zig `comptime`). A tiny **AST/HIR interpreter** evaluates pure expressions using safe integer arithmetic (checking overflow!), rejecting side effects, heap leaks, and unbounded iteration (step limit / fuel) so compilation always terminates.

> [!pause] Pause and check
> Given `type Light = Red | Yellow | Green` and a match with arms `Red -> ...` and `Yellow -> ...`, how does Maranget's algorithm discover the missing case?

<details class="answer">
<summary>Answer</summary>

It asks whether the wildcard pattern `_` is useful against `P = [[Red], [Yellow]]`. Because `{Red, Yellow}` is *not* a complete signature for `Light`, the algorithm immediately identifies the unmentioned constructor `Green` as a concrete witness proving the match is non-exhaustive.
</details>
