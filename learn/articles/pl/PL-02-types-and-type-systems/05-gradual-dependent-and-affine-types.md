---
id: PL-02.05
title: "Gradual, dependent and affine types"
level: L5
hard: true
prereqs: ["PL-02.04"]
cues: ["gradual typing", "blame tracking", "dependent types", "Curry-Howard correspondence", "linear types", "affine types", "substructural types", "ownership", "borrowing", "proof assistant"]
---

> [!story] Three ways to push past classic types
> Classic static types live in the middle of a spectrum. On one side, large teams want to migrate dynamically typed codebases file by file without rewriting everything at once. On the other side, safety-critical engineers want types strong enough to prove array bounds, protocol states, or "this socket is closed exactly once." Gradual, dependent, and substructural types explore both ends of that frontier.

### Gradual typing and blame

**Gradual typing** (Siek & Taha, 2006) adds a special dynamic type `?` (often spelled `any` or `Dynamic`) that is **consistent** with every other type—distinct from being a universal supertype like `Top`/`Object`.

The static checker enforces strict typing wherever annotations exist and inserts runtime **casts** at boundaries between typed and untyped code. When a dynamic value fails a typed boundary at runtime, **blame tracking** pinpoints *which boundary* broke the contract rather than crashing deep inside already-checked code.

| System | Runtime boundary checks? | Sound? |
|---|---|---|
| Typed Racket, Reticulated Python | Yes (casts/proxies + blame) | Sound (with runtime overhead) |
| TypeScript, mypy (default) | No (types erased completely) | Unsound at untyped boundaries |

### Dependent types and the Curry–Howard correspondence

A **dependent type** lets a type *depend on a runtime value*. Instead of `Array<T>`, you can write `Vec<T, n>`—a vector whose length `n` is part of its type. Then:

```pseudo
head   : ∀ T, n. Vec<T, n + 1> -> T          // empty vector is a compile error!
append : ∀ T, m, n. Vec<T, m> -> Vec<T, n> -> Vec<T, m + n>
```

Dependent types unlock the **Curry–Howard correspondence**, a deep structural isomorphism between programming languages and formal logic:

| Programming | Mathematical logic |
|---|---|
| Type `A` | Proposition $A$ |
| Program `e : A` | Proof of $A$ |
| Function type `A -> B` | Implication $A \implies B$ |
| Product type `(A, B)` | Conjunction $A \land B$ |
| Sum type `Either<A, B>` | Disjunction $A \lor B$ |
| Empty type `Void` / `never` | Falsity $\bot$ |
| Unit type `()` | Truth $\top$ |
| Dependent pair $\Sigma x:A.\,B(x)$ | Existential $\exists x \in A.\,B(x)$ |
| Dependent function $\Pi x:A.\,B(x)$ | Universal $\forall x \in A.\,B(x)$ |

Languages like **Lean**, **Coq/Rocq**, **Agda**, and **Idris** let you write programs and machine-checked proofs in the same language. The catch is that type checking must evaluate terms to compare types (like verifying `m + n == n + m`), so these languages require functions appearing in types to **terminate** (otherwise an infinite loop makes type checking diverge).

### Substructural types: linear and affine ownership

Classic type systems allow any variable to be used zero times, once, or a hundred times. **Substructural type systems** restrict that freedom by tracking how many times a value may be consumed:

| Discipline | Uses allowed | Resource intuition |
|---|---|---|
| **Linear** | *Exactly* once | Must consume (e.g. close a transaction or send a reply) |
| **Affine** | *At most* once | Ownership move semantics (Rust defaults here) |
| **Relevant** | *At least* once | Must never be silently dropped |
| **Unrestricted** | Any number of times | Ordinary garbage-collected or copyable values |

Rust's **ownership and borrow checker** applies affine types to memory and resources without a tracing garbage collector:
- Every heap value has a single owner. Passing it by value *moves* ownership, invalidating the old binding (preventing double-free and use-after-free).
- **Borrowing** temporarily lends either *any number* of shared immutable references (`&T`) **or** *exactly one* exclusive mutable reference (`&mut T`)—enforcing "aliasing XOR mutability" at compile time, which simultaneously eliminates data races ([[PL-07.01]]).

> [!why] Why types and memory management converge
> With affine types, the compiler knows the exact lexical scope where an owner goes out of scope and inserts `drop()` automatically (deterministic destruction). That removes garbage-collection pauses while keeping memory safety—trading a steeper learning curve when modelling cyclic graphs (where you opt into `Rc`/`RefCell` or arena indices).

> [!pause] Pause and check
> Under Curry–Howard, what does the type `forall A B. (A -> B) -> A -> B` correspond to in logic, and what is the program implementing it?

<details class="answer">
<summary>Answer</summary>

It corresponds to *modus ponens*: if $A \implies B$ and $A$ hold, then $B$ holds. The program is function application: `fun f -> fun x -> f x`.
</details>
