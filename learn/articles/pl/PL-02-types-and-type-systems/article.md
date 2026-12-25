## The 60-second version

A type system is a lightweight static proof checker attached to a language: it classifies expressions so illegal combinations are rejected before they corrupt memory or crash at runtime.

- **Static vs dynamic** asks *when* types are checked (compile time vs runtime); **strong vs weak** (better: *safe vs unsafe*) asks whether the language forbids reinterpreting raw bits across incompatible types ([[PL-02.01]]).
- **Algebraic data types (ADTs)** combine **products** (tuples/records, multiplying possibilities) and **sums** (tagged unions, adding possibilities), enabling compiler-checked exhaustiveness ([[PL-02.02]]).
- **Polymorphism** comes in three main flavours: **parametric** (generics), **ad-hoc** (overloading, type classes, traits), and **subtype** (inheritance/interfaces) ([[PL-02.03]]).
- **Hindley–Milner** infers the most general (*principal*) polymorphic type without annotations using unification and let-generalisation ([[PL-02.04]]).
- **Gradual**, **dependent** and **linear/affine** types push boundaries: mixing dynamic and static code, expressing invariants as types (Curry–Howard), and enforcing single-use resource ownership without a GC ([[PL-02.05]]).

Remember Milner's slogan: *well-typed programs cannot go wrong* (meaning they never get stuck in an undefined operation).

## Use this when

**Illegal states keep sneaking through validation.** Model states with sum types (tagged unions) instead of booleans and nullable fields ([[PL-02.02]]).

**A type-inference error prints a cryptic mismatch between `'a -> 'b` and `int`.** Trace the unification constraints and look for a missing base case or an occurs-check cycle ([[PL-02.04]]).

**You are choosing between nominal wrappers and structural interfaces.** Wrap primitives like `UserId` vs `OrderId` nominally so swapping arguments is a compile error ([[PL-02.01]]).

**You want to write one container or algorithm for many types.** Use parametric polymorphism plus type-class/trait bounds for the operations it needs ([[PL-02.03]]).

**Not this topic:** variance and subtyping rules for objects are in [[PL-06.03]]; bidirectional type checking inside compilers is in [[CMP-04.03]].

### When two numbers should stay apart

A route is five kilometres long and takes twenty minutes. Both measurements fit in integers. Would the expression five plus twenty describe anything useful here?

A plain integer type can check that addition is available, yet it knows nothing about distance or time. Separate distance and duration types can make that mix-up visible before the program runs. Dividing distance by duration, on the other hand, has a useful result. The type of that result can tell you it is a speed.

## When you're stuck on a problem like this

1. **Separate "when" from "how strict".** Do not conflate dynamic typing (Python) with weak/unsafe typing (C pointer casts) ([[PL-02.01]]).
2. **Count the inhabitants.** If a record has $3$ booleans for $4$ valid states, $4$ combinations are bugs waiting to happen—replace with a sum type of size $4$ ([[PL-02.02]]).
3. **Check whether a generic function needs operations.** Pure `identity<T>` is parametric; `sort<T>` requires an ordering constraint (ad-hoc polymorphism) ([[PL-02.03]]).
4. **In Hindley–Milner, watch the occurs check.** Trying to unify $\alpha = \alpha \to \beta$ means a function is calling itself with the wrong arity or building a self-referential type ([[PL-02.04]]).
5. **Know the soundness boundary.** TypeScript `any`, Java raw casts, and C `void*` silently turn off static proofs ([[PL-02.05]]).

### Three small cases

**A function takes `(email: string, name: string)` and callers accidentally swap them.** Wrapping them in distinct nominal types (`Email`, `Name`) costs zero bytes at runtime while catching every swap at compile time ([[PL-02.01]]).

**An API returns `{ data: User | null, error: string | null, loading: boolean }`.** That product allows $2 \times 2 \times 2 = 8$ shapes including "loading AND error AND data". A sum type `Loading | Ok(User) | Err(string)` allows only the 3 real states ([[PL-02.02]]).

**A recursive function `fun x -> x x` fails to type-check in OCaml or Haskell.** Self-application forces $\alpha = \alpha \to \beta$, which has no finite type and is rejected by the occurs check ([[PL-02.04]]).

## Cheat card

| Concept | Core idea | Formula / slogan |
|---|---|---|
| Progress | Well-typed closed term is a value or can step | Never "stuck" |
| Preservation | Stepping preserves the term's type | If $e : \tau$ and $e \to e'$, then $e' : \tau$ |
| Product type $A \times B$ | Both $A$ and $B$ (record/tuple) | $\|A \times B\| = \|A\| \cdot \|B\|$ |
| Sum type $A + B$ | Either $A$ or $B$ with a tag | $\|A + B\| = \|A\| + \|B\|$ |
| Function type $A \to B$ | Maps each $A$ to a $B$ | $\|A \to B\| = \|B\|^{\|A\|}$ |
| Hindley–Milner | Let-polymorphism + unification | Principal type $\forall \bar{\alpha}.\,\tau$ |
| Curry–Howard | Types are propositions; programs are proofs | `A -> B` $\leftrightarrow A \implies B$ |
| Affine type | Used *at most* once | Ownership & deterministic drop |

**The one sentence.** A good type system turns runtime assumptions into compile-time theorems—rejecting impossible states before the program ever runs.
