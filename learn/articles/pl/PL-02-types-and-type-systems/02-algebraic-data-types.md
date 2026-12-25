---
id: PL-02.02
title: "Algebraic data types and cardinality"
level: L2
hard: false
prereqs: ["PL-02.01"]
cues: ["algebraic data types", "ADT", "product types", "sum types", "tagged union", "discriminated union", "exhaustiveness checking", "cardinality", "make illegal states unrepresentable", "Option", "Result"]
---

> [!story] Counting outfits in a wardrobe
> If you own 3 shirts and 4 pairs of trousers, wearing *both* a shirt and trousers gives $3 \times 4 = 12$ outfits. If you own 3 hats and 4 scarves and wear *one* accessory, you have $3 + 4 = 7$ choices. Types obey the exact same counting rules—that is why they are called **algebraic** data types.

Viewing a type as the set of distinct values (its **cardinality** $|T|$) lets you compute how many states a data model permits using ordinary arithmetic. Almost every great modelling trick in modern languages (Rust `enum`, Haskell `data`, OCaml variants, TypeScript discriminated unions, Swift `enum`) comes from two combinators: **products** and **sums**.

### Product types (AND)

A **product type** combines fields that must *all* be present together: tuples `(A, B)`, structs, and records. Its cardinality is the product of its components:

$$|A \times B| = |A| \cdot |B|$$

A record `{ active: Bool, role: Role }` where `Role` has 3 values has $2 \times 3 = 6$ possible inhabitants. Special cases:
- **Unit** (`()` or `void` in functional languages) is the empty product with $|1| = 1$ (one trivial value).
- **Zero / Never / Bottom** (`!` in Rust, `never` in TypeScript, `Void` in Haskell) is the empty sum with $|0| = 0$ (no values—a function returning `never` cannot return normally).

### Sum types (OR)

A **sum type** (tagged union / discriminated union) holds *one* alternative from a fixed list of variants, paired with a runtime **tag** recording which variant is present:

$$|A + B| = |A| + |B|$$

Classic standard-library examples:
- `Option<T> = None | Some(T)` has cardinality $1 + |T|$.
- `Result<T, E> = Ok(T) | Err(E)` has cardinality $|T| + |E|$.
- A recursive list `List<T> = Nil | Cons(T, List<T>)` solves $L = 1 + T \cdot L$.

### Function types (exponentials)

Even functions fit the algebra! A pure total function `A -> B` chooses one output from $B$ for every possible input in $A$, so:

$$|A \to B| = |B|^{|A|}$$

Check this on booleans: `Bool -> Bool` has $2^2 = 4$ functions (`id`, `not`, `const true`, `const false`). Notice that currying falls out of the exponent law:

$$|(A \times B) \to C| = |C|^{|A| \cdot |B|} = \left(|C|^{|B|}\right)^{|A|} = |A \to (B \to C)|$$

### Making illegal states unrepresentable

Compare two models of a network request:

```pseudo
// Product of loose flags: 2 * 2 * (|Data|+1) * (|Err|+1) states!
// Allows nonsense like { loading: true, data: user, error: "timeout" }
type BadState = {
    loading: Bool,
    succeeded: Bool,
    data: Option<User>,
    error: Option<String>
}

// Sum type: exactly 1 + 1 + |User| + |String| legal states
type RequestState =
    | Idle
    | Loading
    | Loaded(User)
    | Failed(String)
```

With the sum type, it is *literally impossible* to construct a state that is both `Loading` and `Failed`, or `Loaded` without a `User`. Better still, compilers perform **exhaustiveness checking** on pattern matches (compiling patterns into decision trees—see [[CMP-04.04]]). Add a fifth variant `Cancelled` later and the compiler flags every `match` expression that forgets to handle it.

> [!why] Why memory layout of a sum type is compact
> In a C/Rust/Swift runtime, a sum type takes `size(tag) + max(size(variant_i))` bytes (plus alignment), not the *sum* of variant sizes—because only one variant exists at a time. When a variant contains a non-null pointer (`Box<T>`, reference), compilers often apply the **niche optimisation**: representing `None` as the all-zero bit pattern so `Option<NonNullPtr>` occupies the exact same size as a raw pointer.

> [!pause] Pause and check
> How many distinct values inhabit the type `Either<Bool, (Bool, Maybe<Bool>)>`?

<details class="answer">
<summary>Answer</summary>

`Bool` has 2 values. `Maybe<Bool>` has $1 + 2 = 3$ values. `(Bool, Maybe<Bool>)` has $2 \times 3 = 6$ values. Therefore `Either<Bool, (Bool, Maybe<Bool>)>` has $2 + 6 = 8$ distinct values.
</details>
