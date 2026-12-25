---
id: PL-02.04
title: "Hindley-Milner type inference"
level: L4
hard: true
prereqs: ["PL-02.03"]
cues: ["Hindley-Milner", "HM type inference", "Algorithm W", "unification", "occurs check", "principal type", "let-polymorphism", "type scheme", "value restriction", "substitution"]
---

> [!story] Solving a Sudoku before filling in ink
> Imagine a program written with zero type annotations: `let id = fun x -> x`. A Hindley–Milner compiler writes tiny pencil-mark placeholders—`α`, `β`, `γ`—on every variable and sub-expression. Every time the code uses `+`, calls a function, or returns from both branches of an `if`, it jots down an equation like `α = int` or `β = γ -> int`. Solving those equations simultaneously discovers the single most general type that fits—or proves no type can.

The **Hindley–Milner (HM)** type system powers ML, OCaml, Haskell's core, Elm, and F#. Its magic is remarkable: every well-typed program has a unique **principal (most general) type**, and **Algorithm W** (Damas & Milner, 1982) finds it automatically with zero user annotations.

### Monotypes vs type schemes (let-polymorphism)

HM separates two levels of types:

- **Monotypes** ($\tau$): concrete types (`Int`, `Bool`), type variables ($\alpha$), and type constructors ($\tau_1 \to \tau_2$, $\mathrm{List}\langle\tau\rangle$). No $\forall$ quantifiers allowed inside!
- **Type schemes (polytypes)** ($\sigma$): monotypes wrapped in top-level universal quantifiers, $\forall \alpha_1 \dots \alpha_k.\,\tau$.

Only `let`-bound names receive polymorphic type schemes (**let-polymorphism**):

```pseudo
// OK: `id` is let-bound, so it gets scheme: ∀α. α -> α
let id = fun x -> x in
(id 42, id true)     // instantiated once as Int->Int, once as Bool->Bool

// ERROR: lambda parameter `f` gets a monotype α, NOT a scheme!
fun f -> (f 42, f true)   // α must equal Int->β AND Bool->γ => Int = Bool!
```

That restriction—keeping $\forall$ strictly outside `let`—is what keeps HM inference decidable.

### First-order unification and the occurs check

Unification (`unify(t1, t2)`) computes the **most general unifier (MGU)**: a substitution mapping type variables to types such that $S(t_1) = S(t_2)$.

```pseudo
fun unify(t1, t2):
    if t1 == t2: return emptySubst()
    if t1 is TypeVar(a): return bindVar(a, t2)
    if t2 is TypeVar(a): return bindVar(a, t1)
    if t1 is (l1 -> r1) and t2 is (l2 -> r2):
        s1 = unify(l1, l2)
        s2 = unify(apply(s1, r1), apply(s1, r2))
        return compose(s2, s1)
    error("Cannot unify " + t1 + " with " + t2)

fun bindVar(a, t):
    if a in freeTypeVars(t):
        error("Occurs check failed: infinite type " + a + " = " + t)
    return { a |-> t }
```

The **occurs check** (`a in freeTypeVars(t)`) prevents cyclic equations like $\alpha = \alpha \to \beta$, which arise when someone writes self-application `fun x -> x x`. Without it, unification loops forever or constructs infinite (equi-recursive) types.

### Algorithm W step by step

Algorithm W takes a typing environment $\Gamma$ (mapping variable names to type schemes) and an expression $e$, returning `(substitution S, inferred type τ)`:

1. **Variable `x`**: look up $\sigma = \forall \bar{\alpha}.\,\tau$ in $\Gamma$, and **instantiate** it by replacing each bound $\alpha_i$ with a brand-new fresh variable $\beta_i$.
2. **Abstraction `fun x -> body`**: invent fresh variable $\alpha$, infer `(S, τ_body)` under $\Gamma \cup \{x : \alpha\}$, return `(S, S(α) -> τ_body)`.
3. **Application `f arg`**: infer `(S1, τ_f)` for `f`; apply `S1` to $\Gamma$ and infer `(S2, τ_arg)` for `arg`; invent fresh result variable $\beta$; compute `S3 = unify(S2(τ_f), τ_arg -> β)`; return `(S3 ∘ S2 ∘ S1, S3(β))`.
4. **Let binding `let x = e1 in e2`**: infer `(S1, τ1)` for `e1`; **generalise** $\tau_1$ by quantifying over all free type variables in $\tau_1$ that are *not* free in $S_1(\Gamma)$:
   $$\mathrm{gen}(\Gamma, \tau) = \forall (\mathrm{ftv}(\tau) \setminus \mathrm{ftv}(\Gamma)).\,\tau$$
   Then infer `e2` under $S_1(\Gamma) \cup \{x : \mathrm{gen}(S_1(\Gamma), \tau_1)\}$.

#### Worked trace: `fun f -> fun x -> f x`

1. Assign `f : α`, `x : β`.
2. Infer `f x`: unify `α` with `β -> γ` (fresh `γ`), giving substitution `S = { α ↦ β -> γ }` and body type `γ`.
3. Close over `x`: `β -> γ`.
4. Close over `f`: `S(α) -> (β -> γ)` = `(β -> γ) -> β -> γ`.
5. Generalise at top level: $\forall \beta, \gamma.\,(\beta \to \gamma) \to \beta \to \gamma$ — the exact principal type of function application!

> [!watch] Watch out: complexity and mutable state
> HM inference runs in *nearly linear time* on realistic code, yet its worst-case complexity is **EXPTIME-complete** (Mairson, 1990) because nested `let` bindings can double the size of a type scheme at each level (`let f1 x = (x, x) in let f2 x = f1 (f1 x) in ...`). In addition, adding mutable references breaks naive generalisation—a polymorphic empty ref cell `let r = ref None` could store an `Int` and be read back as a `String`! ML languages fix this with the **value restriction**: only syntactic values (functions, literals, constructors) are generalised.

> [!pause] Pause and check
> Why must `gen(Γ, τ)` exclude variables that are free in `Γ`?

<details class="answer">
<summary>Answer</summary>

If a variable $\alpha$ is already free in an outer binding in $\Gamma$, it represents a single fixed (possibly not yet constrained) type shared with the enclosing scope. Quantifying it locally would falsely claim the `let` binding works for *any* $\alpha$, letting two uses conflict with the outer binding's true type.
</details>
