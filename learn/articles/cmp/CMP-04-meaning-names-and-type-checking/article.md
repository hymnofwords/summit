## The 60-second version

A syntactically valid AST can still be nonsense (`return x + "hi"` where `x` was never declared). **Semantic analysis** attaches meaning to the tree and enforces every static rule that a context-free grammar cannot express.

- **Symbol tables and name resolution** map every identifier occurrence to its exact unique declaration (`SymbolId`), using a stack of hash maps (or persistent **cactus stack** for parallel/nested scopes) and **two-pass collection** for forward/mutual references ([[CMP-04.01]]).
- **Attribute grammars** formalise AST computations via **synthesised** (bottom-up) and **inherited** (top-down) attributes, distinguishing S-attributed and L-attributed passes ([[CMP-04.02]]).
- **Bidirectional type checking** splits typing judgments ($\Gamma \vdash e : \tau$) into **synthesis** ($\Rightarrow$, infer a type from `e`) and **checking** ($\Leftarrow$, verify `e` against an expected type)—handling lambdas, subtyping, and higher-rank types cleanly with minimal annotations ([[CMP-04.03]]).
- **Static flow checks** catch missing returns, uninitialised reads (**definite assignment**), unreachable code, and non-exhaustive pattern matches (via usefulness matrices / decision trees) ([[CMP-04.04]]).

## Use this when

**Mutual recursion (`isEven` calls `isOdd` declared below it) reports "undefined identifier."** Split name resolution into Pass 1 (collect top-level item declarations) and Pass 2 (resolve function bodies) ([[CMP-04.01]]).

**Two local variables share the name `x` in nested blocks and later IR stages mix them up.** Resolve every identifier reference directly to a unique numeric `SymbolId` once and never look up raw strings again ([[CMP-04.01]]).

**You are writing a type checker for a language with generics, lambdas, or subtyping.** Prefer **bidirectional type checking** over ad-hoc inference hacks or full Hindley–Milner ([[CMP-04.03]]).

**A `match` expression silently forgets a variant or contains dead wildcard arms.** Implement Maranget's usefulness matrix check to warn on both non-exhaustiveness and redundancy ([[CMP-04.04]]).

**Not this topic:** Hindley–Milner Algorithm W is in [[PL-02.04]]; dataflow analysis on CFGs (liveness, reaching definitions) is in [[CMP-05.02]].

### Two names spelled count

An outer block declares count as a number. An inner block declares another count as text. Inside that block you try to multiply count by two. Which declaration should the type checker consult?

In a language with ordinary lexical shadowing, name resolution finds the inner declaration first. The type checker then asks whether that language supports multiplying text by a number. Leaving the block makes the outer count visible again. Mark each use with an arrow to its declaration before reasoning about its type.

## When you're stuck on a problem like this

1. **Keep namespaces explicit.** Types, values, labels, and modules often live in separate symbol tables so `type User` and `let User` do not collide unless intended ([[CMP-04.01]]).
2. **Watch for cyclic attribute dependencies.** If `A.x` depends on `B.y` and `B.y` depends on `A.x`, the pass cannot run sequentially ([[CMP-04.02]]).
3. **Flip mode at annotation boundaries.** In bidirectional typing, `(e : T)` switches from synthesis into checking; a bare lambda `x -> body` checks against `A -> B` instead of failing to guess `A` ([[CMP-04.03]]).
4. **Propagate `ErrorType` silently.** Never emit cascading type errors after one sub-expression already failed ([[CMP-01.03]]).

### Three small cases

**Inside `let x = x + 1;`, does the right-hand `x` refer to the outer `x` or the new uninitialised `x`?** Resolve the RHS *before* inserting the new binding into the current scope for lexical shadowing (or insert first only for recursive functions) ([[CMP-04.01]]).

**`[1, 2, 3].map(x -> x + 1)` type-checks without writing `(x: Int)`.** Bidirectional checking pushes `Int -> ?` into the lambda argument of `map` from the receiver array's element type ([[CMP-04.03]]).

**A function returns `int` inside `if (c) return 1; else if (!c) return 2;`.** Simple syntactic definite-return checks treat arbitrary expressions as possibly false unless constant-folded or paired with an explicit `else` ([[CMP-04.04]]).

## Cheat card

| Phase / concept | Direction | Key data structure |
|---|---|---|
| Name resolution | Two-pass (headers → bodies) | Stack of maps / cactus stack → `SymbolId` |
| Synthesised attribute | Child → Parent (bottom-up) | Post-order AST visitor |
| Inherited attribute | Parent/Sibling → Child (top-down) | Pre-order / contextual argument |
| Bidirectional $\Gamma \vdash e \Rightarrow \tau$ | Synthesise type from term | Literals, vars, annotations, calls |
| Bidirectional $\Gamma \vdash e \Leftarrow \tau$ | Check term against expected type | Lambdas, empty lists `[]`, `if` branches |
| Exhaustiveness check | Pattern matrix specialisation | Maranget usefulness algorithm |

**The one sentence.** Semantic analysis resolves every raw name to a unique symbol, checks every type and flow invariant locally, and hands a clean, unambiguous tree to the optimiser.
