---
id: PL-06.01
title: "Encapsulation, inheritance and composition"
level: L2
hard: false
prereqs: ["PL-01.03"]
cues: ["encapsulation", "information hiding", "invariants", "inheritance", "fragile base class", "diamond problem", "composition over inheritance", "mixins", "traits", "delegation"]
---

> [!story] The car dashboard vs welding engines together
> A driver turns a steering wheel and presses two pedals without knowing whether the car burns petrol, runs on batteries, or hides a hybrid transmission beneath the hood. That interface preserves the car's **encapsulation**. Inheritance, by contrast, is like welding your new electric scooter onto the frame of a bicycle factory—the moment the bicycle factory changes how it routes brake cables, your scooter mysteriously breaks.

![Dynamic dispatch from object header vtable pointer to Dog::speak, Cat::speak, and shared Animal::move method slots](img/overview.svg)

### Encapsulation and invariants

**Encapsulation** (and David Parnas's **information hiding**) is not simply "putting getters and setters on private fields." If a class exposes `getBalance()` and `setBalance(x)`, it hides nothing! True encapsulation keeps internal fields private and exposes only **domain operations** that preserve **class invariants**—for example, `deposit(amount)` rejects negative numbers and `withdraw(amount)` guarantees balance never drops below the overdraft limit.

### Inheritance and the fragile base class problem

Implementation **inheritance** (`class B extends A`) combines two completely different jobs:
1. **Subtyping** (allowing `B` to be used where `A` is expected—an interface contract).
2. **Code reuse** (borrowing `A`'s private helpers and field layouts).

Bundling those two jobs creates severe coupling:
- **The fragile base class problem:** suppose `CountingSet extends BaseSet` overrides both `add(x)` (incrementing `count` by 1 and calling `super.add(x)`) and `addAll(xs)` (incrementing `count` by `len(xs)` and calling `super.addAll(xs)`). If a later upgrade to `BaseSet.addAll()` internally loops and calls `this.add(x)`, every element added through `addAll` is suddenly counted **twice**! Because inheritance binds `this` dynamically across class boundaries, subclasses silently depend on *undocumented internal call patterns* of their superclass.
- **The diamond problem:** under multiple inheritance, if `B` and `C` both inherit from `A`, and `D` inherits from both `B` and `C`, does `D` contain one copy of `A`'s fields or two? Which overridden method wins? (Python resolves this via **C3 linearization** MRO; C++ offers `virtual` base classes; Java/C#/Rust forbid multiple *state* inheritance entirely.)

### Composition over inheritance

The classic remedy (*Design Patterns*, 1994) is **composition and delegation**: hold a private reference to a helper object and forward calls explicitly.

```pseudo
// Composition: CountingSet HAS-A Set (implements the same interface)
class CountingSet implements Set:
    private inner: Set
    private count: Int = 0

    method add(x):
        count = count + 1
        inner.add(x)

    method addAll(xs):
        count = count + len(xs)
        inner.addAll(xs)   // safe! inner's internal calls never bounce back to CountingSet
```

Because `CountingSet` only touches `Set`'s public contract, upgrading `inner`'s implementation can never double-count.

### Mixins and traits

When you genuinely want reusable method implementations shared across unrelated classes without a rigid hierarchy, modern languages provide **traits** (Rust, Scala, PHP) or **mixins** (Ruby, Dart):
- A trait bundles *stateless* behaviour (default methods built on top of a few required primitive methods—e.g. implement `compare`, get `<`, `<=`, `>`, `>=` for free).
- Unlike multiple inheritance, **conflicts must be resolved explicitly** at the composition site rather than depending on fragile linearisation order.

> [!pause] Pause and check
> Why does wrapping an `inner: BaseSet` via composition eliminate the double-counting bug even if `BaseSet.addAll()` calls `this.add()`?

<details class="answer">
<summary>Answer</summary>

Inside `inner.addAll()`, `this` refers to the `inner` `BaseSet` instance—not the outer `CountingSet` wrapper—so its internal call invokes `BaseSet.add()` directly and bypasses `CountingSet.add()`.
</details>
