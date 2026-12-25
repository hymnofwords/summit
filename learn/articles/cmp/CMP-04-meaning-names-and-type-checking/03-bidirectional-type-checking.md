---
id: CMP-04.03
title: "Bidirectional type checking"
level: L4
hard: true
prereqs: ["PL-02.04", "CMP-04.02"]
cues: ["bidirectional type checking", "typing judgment", "synthesis mode", "checking mode", "subsumption", "annotation burden", "unannotated lambda"]
---

> [!story] Detective vs verifier
> Suppose someone asks you two slightly different questions about a painting. Question 1 (**synthesis**): *"Tell me who painted this."* Hard when there is no signature! Question 2 (**checking**): *"Verify whether Rembrandt painted this."* Much easier—you already know the exact brushstrokes and pigments to inspect! Splitting a type checker into those exact two modes lets you infer almost everything *without* the complexity of full Hindley–Milner unification.

Traditional bottom-up type checking struggles the moment you add subtyping, overloaded literals, empty lists `[]`, or unannotated lambdas `fun x -> x + 1` (what type is `x`?). Full Hindley–Milner solves this globally with unification, yet becomes brittle or undecidable once you add subtyping, higher-rank types, or dependent types.

**Bidirectional type checking** (Pierce & Turner, 2000; Dunfield & Krishnaswami, 2013) hits the sweet spot used in **TypeScript, Rust, Swift, Scala, Lean, Agda, and Haskell extensions**.

### The two typing judgments

Every AST expression checker runs in one of two explicit modes:

1. **Synthesis ($\Gamma \vdash e \Rightarrow \tau$):** *"Given context $\Gamma$, **compute** the type $\tau$ of $e$."* (Output: $\tau$)
2. **Checking ($\Gamma \vdash e \Leftarrow \tau$):** *"Given context $\Gamma$ and **expected** type $\tau$, **verify** that $e$ has type $\tau$."* (Input: $\tau$)

### Which expressions go in which mode?

| Construct | Mode | Rule intuition |
|---|---|---|
| Variable `x` | **Synth ($\Rightarrow$)** | Look up `x : τ` in $\Gamma$ |
| Literals `42`, `"hi"` | **Synth ($\Rightarrow$)** | Known immediately (`Int`, `String`) |
| Annotated `(e : T)` | **Synth ($\Rightarrow$)** | **Check** `e ⇐ T`, then synthesise `T`! |
| Application `f arg` | **Synth ($\Rightarrow$)** | **Synth** `f ⇒ A -> B`, then **Check** `arg ⇐ A`, return `B`! |
| Unannotated lambda `λx. body` | **Check ($\Leftarrow$)** | Against expected `A -> B`: bind `x : A`, **Check** `body ⇐ B`! |
| Empty list `[]` | **Check ($\Leftarrow$)** | Against expected `List<T>`: succeeds immediately! |
| `if c then t else e` | **Check ($\Leftarrow$)** | **Check** `c ⇐ Bool`, **Check** `t ⇐ T` and `e ⇐ T` |
| **Subsumption bridge** | **Check ($\Leftarrow$)** | Fallback for any synthesising term `e`: **Synth** `e ⇒ S`, verify **`S <: T`**! |

### Writing it in code

```pseudo
fun synth(ctx, expr) -> Type:
    match expr:
        IntLit(_)       -> return INT
        Var(x)          -> return ctx.lookup(x)
        Ann(e, T)       -> check(ctx, e, T); return T
        App(f, arg)     ->
            fnType = synth(ctx, f)
            assert fnType is Fn(A, B)
            check(ctx, arg, A)          // expected arg type flows DOWN into arg!
            return B
        Lam(x, body)    -> error("Cannot infer type of unannotated lambda; add annotation")

fun check(ctx, expr, expected):
    match expr:
        Lam(x, body)    ->
            assert expected is Fn(A, B)
            check(ctx.extend(x, A), body, B)  // NO annotation needed on x!
        If(c, t, e)     ->
            check(ctx, c, BOOL)
            check(ctx, t, expected)
            check(ctx, e, expected)
        other           ->
            actual = synth(ctx, other)
            if not isSubtype(actual, expected):
                error("Type mismatch: expected " + expected + ", got " + actual)
```

> [!why] Why TypeScript's contextual typing feels effortless
> Look at `const f: (n: number) => number = x => x + 1;` or `nums.map(x => x * 2)`. Neither requires annotating `x`! Why? Because the outer annotation or function signature switches the checker into **checking mode (`⇐`)**, pushing `number -> number` straight into the lambda parameter `x`! Even better: **error messages stay dramatically local**, pointing directly at the offending sub-expression rather than producing mysterious unification errors 40 lines away.

> [!pause] Pause and check
> Why does `(fun x -> x) : Int -> Int` type-check cleanly in a bidirectional checker even though `fun x -> x` alone fails?

<details class="answer">
<summary>Answer</summary>

The annotation node `Ann(e, T)` runs in synthesis mode by invoking **checking mode** `check(ctx, fun x -> x, Int -> Int)`. In checking mode, the lambda extracts parameter type `Int` from the expected function type, binds `x : Int`, checks the body `x ⇐ Int`, and succeeds.
</details>
