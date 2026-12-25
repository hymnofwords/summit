---
id: PL-02.03
title: "Generics and the three kinds of polymorphism"
level: L3
hard: false
prereqs: ["PL-02.02"]
cues: ["polymorphism", "parametric polymorphism", "generics", "ad-hoc polymorphism", "type classes", "traits", "subtype polymorphism", "monomorphization", "type erasure", "parametricity", "free theorems"]
---

> [!story] One cardboard box, one sorting scale, one postal truck
> A cardboard box can hold books, mugs, or shoes without caring what is inside—it treats every item uniformly. A sorting scale weighs packages, but only if the item *has a weight*. A postal truck accepts any vehicle that implements the `Drivable` contract. All three let one piece of code handle many types, yet each uses a completely different mechanism.

Christopher Strachey (1967) distinguished **parametric** and **ad-hoc** polymorphism; Luca Cardelli and Peter Wegner (1985) added **subtype** (inclusion) polymorphism to complete the classic taxonomy. Understanding all three tells you both what you can express and what machine code the compiler generates.

### 1. Parametric polymorphism (generics)

A **parametrically polymorphic** function works identically for *every* type `T` without inspecting `T`. In type notation, the type variable is universally quantified:

$$\text{id} : \forall \alpha.\,\alpha \to \alpha \qquad \text{reverse} : \forall \alpha.\,\mathrm{List}\langle\alpha\rangle \to \mathrm{List}\langle\alpha\rangle$$

Because the function knows nothing about $\alpha$, **parametricity** (Philip Wadler's *Theorems for Free!*) severely restricts what it can do:
- Any total pure function of type $\forall \alpha.\,\alpha \to \alpha$ *must* be the identity function.
- Any total pure function of type $\forall \alpha.\,(\alpha \to \alpha) \to \alpha \to \alpha$ simply applies the first argument to the second $n \ge 0$ times.
- A `reverse` function can reorder or duplicate list elements, never invent or inspect them.

Compilers implement generics in two contrasting ways:

| Strategy | Used by | Runtime cost | Binary size & compile time |
|---|---|---|---|
| **Type erasure** | Java, TypeScript, OCaml, Haskell (boxed) | Boxed values / uniform pointer width; casts inserted in bytecode | Small binary, fast compile, separate compilation |
| **Monomorphization** | C++ templates, Rust, Zig, Go (stencilled) | Zero indirection; specialises per concrete type (e.g. `Vec<i32>`, `Vec<u8>`) | Code bloat & slower compile; enables inlining/SIMD |

### 2. Ad-hoc polymorphism (overloading, type classes, traits)

An **ad-hoc** polymorphic operation selects *different* implementations for different types. Function overloading (`add(int, int)` vs `add(float, float)`) is the simplest form, resolved statically at the call site.

**Type classes** (Haskell) and **traits** (Rust, Swift protocols) make ad-hoc polymorphism composable and compatible with generics by constraining type variables:

```pseudo
trait Ord<T>:
    fun compare(a: T, b: T) -> Ordering

fun sort<T>(items: List<T>) -> List<T> where Ord<T>:
    ... // uses compare(x, y) without knowing anything else about T
```

Under the hood, Haskell compiles a type-class constraint `Ord a => ...` using **dictionary passing**: the compiler passes a hidden struct of function pointers containing `compare` for type `a`. Rust resolves trait bounds statically via monomorphization—or dynamically via fat pointers (`&dyn Ord`) holding `(data_ptr, vtable_ptr)` when runtime heterogeneity is needed.

### 3. Subtype polymorphism (inclusion)

In **subtype polymorphism** (covered deeply in [[PL-06.03]]), a value of subtype `S` can be supplied wherever a supertype `T` is expected (written $S <: T$). OOP interfaces and class hierarchies use this so a `List<Shape>` can hold both `Circle` and `Rect` objects at runtime and dispatch `s.area()` dynamically via a vtable ([[PL-06.02]]).

### Comparing the three

| Kind | Relation | Behaviour across types | Example |
|---|---|---|---|
| Parametric | $\forall \alpha.\,\tau$ | Identical code/logic for every $\alpha$ | `map<A, B>` |
| Ad-hoc | $\forall \alpha.\,C(\alpha) \Rightarrow \tau$ | Type-specific implementation selected per $\alpha$ | `==`, `sort`, `Show` |
| Subtype | $S <: T$ | Derived value stands in for base type via dispatch | `s.draw()` |

> [!hard] Hard part: rank-1 vs higher-rank types
> Standard generics are **rank-1** (prenex): all $\forall$ quantifiers sit at the outermost level, like $\forall \alpha.\,(\alpha \to \alpha) \to \mathrm{Int}$ where the *caller* picks $\alpha$. In **rank-2** polymorphism, $\left(\forall \alpha.\,\alpha \to \alpha\right) \to (\mathrm{Int}, \mathrm{Bool})$, the *callee* requires a genuinely polymorphic function it can apply to both an `Int` and a `Bool`. Full type inference becomes undecidable beyond rank-2 (Wells, 1999), which is why languages require explicit annotations for higher-rank functions.

> [!pause] Pause and check
> Without running it or reading its body, how many distinct total pure functions have type $\forall \alpha.\,(\alpha, \alpha) \to \alpha$?

<details class="answer">
<summary>Answer</summary>

Exactly two: `first(x, y) = x` and `second(x, y) = y`. Parametricity guarantees the function cannot inspect, combine, or invent values of an unknown type $\alpha$.
</details>
