---
id: PL-02.01
title: "Static, dynamic, safe and structural typing"
level: L1
hard: false
prereqs: []
cues: ["static typing", "dynamic typing", "strong vs weak typing", "type safety", "progress and preservation", "nominal typing", "structural typing", "duck typing", "soundness", "Rice theorem"]
---

> [!story] Customs inspection at the border
> Memory holds only raw bits ([[ARC-01]]). A static type checker is a customs officer inspecting every shipping crate before the boat leaves port, rejecting mislabelled cargo immediately. A dynamic type checker puts a barcode tag on every item and scans it at the moment it is used in the warehouse. An unsafe language hands you a crowbar and trusts you to remember what you packed.

Every serious discussion of types starts by splitting two axes that are routinely muddled together: **when** checks happen and **whether** memory representation invariants are actually enforced.

![Static vs dynamic and strong vs weak type grid alongside Hindley–Milner type inference flow](img/overview.svg)

### Axis 1: static vs dynamic checking

- **Static typing** checks types at compile time using only the program text—before any input arrives. Because a compiler cannot execute every branch, static checking is **conservative** (by Rice's theorem, exact semantic safety is undecidable): it rejects some programs that would actually run fine (for instance `if false then 1 + "a" else 2`) in order to reject *all* programs containing a class of type errors.
- **Dynamic typing** attaches a **type tag** to every runtime *value* (not variable) and checks operations as they execute. Adding an integer and a string fails only when that exact line runs, which gives faster prototyping and flexible metaprogramming at the cost of runtime tag checks and late bug discovery.

### Axis 2: type safety (replacing "strong vs weak")

The terms "strong" and "weak" have no single formal definition. Language theorists use **type safety** instead, defined precisely by Robin Milner and operationalised by Wright and Felleisen (1994) through two theorems over small-step evaluation rules:

1. **Progress:** A well-typed expression (with no free variables) is never *stuck*—either it is already a finished value, or it can take a well-defined evaluation step.
2. **Preservation (subject reduction):** If an expression has type $\tau$ and takes a step $e \to e'$, then $e'$ still has type $\tau$.

Together, progress and preservation imply by induction that a well-typed program can **never perform a forbidden operation** (like calling an integer as a function or reading past a pointer's allocated type). Notice that Python is *dynamically* typed yet *type-safe* (it raises `TypeError` cleanly rather than corrupting memory). C is *statically* typed yet *unsafe* (pointer casts, uninitialised reads, and out-of-bounds arrays can reinterpret arbitrary bits without error).

| | Statically checked | Dynamically checked |
|---|---|---|
| **Memory/type safe** | Haskell, OCaml, Rust (safe subset), Java | Python, Ruby, Clojure, Scheme |
| **Unsafe / unchecked escapes** | C, C++, TypeScript (erased + `any`) | JavaScript implicit coercions (safe from UB, weak coercions) |

### Nominal, structural and duck typing

Once a language decides to check types, how does it decide whether type `A` matches type `B`?

1. **Nominal typing** (Java, C#, Rust, Haskell): compatibility depends on the *declared name*. Two structs with identical fields `{ x: int, y: int }` named `Point` and `Vector` are incompatible. This prevents accidental confusion between values that share the same representation (`Meters` vs `Seconds`, `UserId` vs `OrderId`).
2. **Structural typing** (TypeScript, Go interfaces, OCaml objects): compatibility depends purely on *shape*—the set of fields and method signatures. If `Duck` has a method `quack(): void`, any value possessing `quack(): void` satisfies `Duck` even if its author never mentioned the interface.
3. **Duck typing** (Python, Ruby, JavaScript): the dynamic cousin of structural typing. Compatibility is checked per attribute access at runtime: the caller only requires the methods it actually calls on that execution path.

```pseudo
// Nominal: fails unless Customer explicitly declares "implements HasEmail"
type EmailAddress = newtype(string)   // distinct from raw string

// Structural: any record containing { email: string } matches
type HasEmail = { email: string }
fun sendWelcome(target: HasEmail) -> ...
```

> [!watch] Watch out: soundness loopholes in mainstream static languages
> Many "static" languages contain deliberate holes where the compiler stops proving safety: `any` and unchecked assertions in TypeScript, covariant arrays in Java (checked at runtime with `ArrayStoreException`), `null` in older C-family languages ("the billion-dollar mistake" by Tony Hoare), and `unsafe` blocks in Rust. Treat every escape hatch as an unverified proof obligation.

> [!pause] Pause and check
> Why can a statically typed language reject a program that would never actually crash at runtime?

<details class="answer">
<summary>Answer</summary>

Static type checking must decide safety without running the program on real inputs. Because exact runtime reachability and semantic equivalence are undecidable (Rice's theorem), a sound checker over-approximates and rejects any expression that lacks a valid typing proof, even inside an unreachable branch.
</details>
