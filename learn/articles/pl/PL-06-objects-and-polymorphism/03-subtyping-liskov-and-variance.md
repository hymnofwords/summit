---
id: PL-06.03
title: "Subtyping, Liskov and variance"
level: L3
hard: true
prereqs: ["PL-02.03", "PL-06.01"]
cues: ["subtyping", "Liskov substitution principle", "LSP", "width subtyping", "depth subtyping", "covariance", "contravariance", "invariance", "function subtyping", "Java array covariance"]
---

> [!story] The contract on the box
> If a vending machine promises "insert any coin, get a snack," a machine that accepts *any round token* **and** dispenses a *cold soda or snack* is a safe replacement: it demands *less* from the caller and promises *more* back. A machine that demands *only quarters* or sometimes returns *a rock* breaks every customer expecting the old machine.

Subtyping ($S <: T$, read "$S$ is a subtype of $T$") expresses **substitutability**: anywhere a value of type $T$ is expected, a value of type $S$ can be supplied without causing a type error.

### The Liskov Substitution Principle (LSP)

Barbara Liskov and Jeannette Wing (1994) went beyond mere method signatures to state **behavioural subtyping**: if $S <: T$, then every observable property provable about objects of type $T$ must remain true for objects of type $S$. Specifically, a subtype override may:
- **Weaken preconditions** (accept strictly *more* inputs),
- **Strengthen postconditions** (guarantee strictly *more* about outputs),
- **Preserve invariants** and history constraints.

The famous counterexample: a mutable `Square` extending a mutable `Rectangle`. A caller expecting `Rectangle` assumes `r.setWidth(5); r.setHeight(4); assert r.area() == 20;`. A `Square` forces width = height = 4, yielding `area() == 16`—violating LSP even though the method signatures compile cleanly! (Immutable `Square` and `Rectangle` have no setters, so they *do* satisfy LSP.)

### Width and depth record subtyping

For immutable records (structs/objects):
- **Width subtyping:** a record with *more* fields is a subtype of one with *fewer* fields: `{x: Int, y: Int, z: Int} <: {x: Int, y: Int}`.
- **Depth subtyping:** if $S_i <: T_i$, then `{a: S_i} <: {a: T_i}`—**safe only if field `a` is immutable!** If `a` is mutable, writing a `T_i` into a record holding an `S_i` breaks type safety.

### Variance: covariance, contravariance, invariance

Given a generic type constructor `F<T>` and subtypes `Dog <: Animal`, how do `F<Dog>` and `F<Animal>` relate?

| Variance | Definition ($S <: T$) | Meaning / position | Examples |
|---|---|---|---|
| **Covariant** | `F<S> <: F<T>` | Preserves direction (**output / producer**) | `ReadOnlyList<T>`, `Promise<T>`, Kotlin `out T`, C# `out T` |
| **Contravariant** | `F<T> <: F<S>` | Reverses direction (**input / consumer**) | `Comparator<T>`, `Sink<T>`, Kotlin `in T`, C# `in T` |
| **Invariant** | Neither | Both read and written (**mutable slot**) | `List<T>`, `Array<T>`, `Ref<T>` |

#### The function subtyping rule

Functions are **contravariant in their arguments** and **covariant in their return type**:

$$\frac{T_1 <: S_1 \qquad S_2 <: T_2}{S_1 \to S_2 \;<\!:\; T_1 \to T_2}$$

Check with `Dog <: Animal`: suppose a function expects a callback `cb: Dog -> Animal`.
- Can you pass `f: Animal -> Dog`? **Yes!** When given a `Dog`, `f` safely accepts it (every `Dog` is an `Animal`) and returns a `Dog` (which is an `Animal`).
- Can you pass `g: Poodle -> Animal`? **No!** `cb` might be called with a `Bulldog`, crashing `g`.

### The famous Java array covariance bug

Before Java had generics (Java 1.0, 1995), arrays were made **covariant** so `sort(Object[] arr)` could sort `String[]`. That created a static type loophole:

```pseudo
Dog[] dogs = new Dog[2]
Animal[] animals = dogs          // allowed because Dog[] <: Animal[] (unsound!)
animals[0] = new Cat()           // compiles! Crashes at runtime: ArrayStoreException!
```

Every object-array store in the JVM still carries a runtime type check to preserve memory safety. When Java 5 added generics, it learned the lesson: `List<Dog>` is strictly **invariant** (use wildcards `List<? extends Animal>` for covariant reads and `List<? super Dog>` for contravariant writes—the mnemonic **PECS: Producer `extends`, Consumer `super`**).

> [!pause] Pause and check
> Suppose `Cat <: Animal` and `Persian <: Cat`. Which of the following is a subtype of `Cat -> Cat`:
> (a) `Animal -> Persian`, (b) `Persian -> Animal`, (c) `Animal -> Animal`, (d) `Persian -> Persian`?

<details class="answer">
<summary>Answer</summary>

Only **(a) `Animal -> Persian`**. By contravariance on the input, we need `Cat <: input` (`Animal` works; `Persian` fails). By covariance on the output, we need `output <: Cat` (`Persian` works; `Animal` fails).
</details>
