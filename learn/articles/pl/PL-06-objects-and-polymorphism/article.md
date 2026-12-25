## The 60-second version

Object-oriented systems organise code around objects that bundle private state with the operations preserving its invariants—and then make those objects interchangeable through subtyping and dynamic dispatch.

- **Encapsulation** protects invariants; deep **inheritance** creates fragile base-class coupling, so favour **composition**, small interfaces, and mixins/traits for reuse ([[PL-06.01]]).
- **Dynamic dispatch** usually compiles to a single pointer indirection through a per-class **vtable** (virtual method table); VMs accelerate repeated call sites with **inline caches** ([[PL-06.02]]).
- **Subtyping** obeys the **Liskov Substitution Principle (LSP)**: functions are **contravariant** in parameter types and **covariant** in return types; mutable containers must be **invariant** ([[PL-06.03]]).
- **Prototype-based** languages (JavaScript, Self, Lua) delegate directly from object to object without classes; engines recover C-like speed using **hidden classes (shapes)** ([[PL-06.04]]).

## Use this when

**A subclass breaks assumptions made by a parent method.** Check the **fragile base class** problem and Liskov's behavioural rules (Square vs Rectangle) ([[PL-06.01]], [[PL-06.03]]).

**A generic container rejects passing `List<Dog>` where `List<Animal>` is expected.** Read-only sequences can be covariant (`out T`), consumers contravariant (`in T`), and mutable boxes must be invariant ([[PL-06.03]]).

**A hot loop spending cycles in `obj.method()` fails to inline.** Check megamorphic call sites blowing up the inline cache, or switch to static dispatch / devirtualisation ([[PL-06.02]]).

**JavaScript object property lookups slow down.** Adding properties in inconsistent orders or using `delete` breaks hidden-class sharing ([[PL-06.04]]).

**Not this topic:** general ADT vs OOP trade-offs (the expression problem) are in [[PL-01.03]]; JIT tiering and OSR are in [[CMP-06.04]].

### One call and two drawings

A drawing program holds a circle and a rectangle in a list of shapes. The loop asks each shape for its area. How can the same call use two different formulas?

The shared interface promises an area operation. Each object supplies the calculation for its own dimensions. With dynamic dispatch the actual object determines which implementation runs. Add a triangle and the loop still works if the triangle honours the promise. That includes returning area in the same units as the other shapes.

## When you're stuck on a problem like this

1. **Test "is-a" with substitution, not English nouns.** A `Square` is mathematically a `Rectangle`, yet mutable `Square` violates `setWidth()` postconditions of `Rectangle` ([[PL-06.03]]).
2. **Draw the vtable and object header.** Every virtual call is two loads (`vptr = *obj; fn = vptr[slot]; call fn(obj, args)`), plus a pointer offset under multiple inheritance ([[PL-06.02]]).
3. **Check variance by asking "read, write, or both?"** Output-only (producer) → covariant; input-only (consumer) → contravariant; read+write → invariant ([[PL-06.03]]).
4. **Replace multi-level inheritance with delegation.** Store a field `engine: Engine` instead of inheriting from `VehicleWithGasEngine` ([[PL-06.01]]).

### Three small cases

**Adding a `Dog` succeeds, then `Animal[] arr = new Dog[1]; arr[0] = new Cat();` crashes at runtime in Java.** Java made mutable arrays covariant in 1995 before generics existed, forcing a runtime store check on every array write ([[PL-06.03]]).

**A subclass overrides `addAll()` to count items, calling `super.addAll()` which internally calls `add()`.** Every item gets counted **twice**—the classic fragile base class bug ([[PL-06.01]]).

**A hot JS function receives objects with `{a, b}` in half the calls and `{b, a}` in the other half.** V8 builds two different hidden classes, turning a monomorphic property load into a slower polymorphic lookup ([[PL-06.04]]).

## Cheat card

| Position in type `F<T>` | Variance | Subtype rule when $S <: T$ | Safe examples |
|---|---|---|---|
| Read-only / return (producer) | **Covariant** | `F<S> <: F<T>` | `Fn() -> T`, `ReadOnlyList<T>` |
| Write-only / parameter (consumer) | **Contravariant** | `F<T> <: F<S>` | `Fn(T) -> ()`, `Comparator<T>` |
| Read + write (mutable slot) | **Invariant** | Neither | `Array<T>`, `MutableList<T>`, `Ref<T>` |

**Function subtyping rule:** $S_1 \to S_2 <: T_1 \to T_2 \iff T_1 <: S_1 \text{ and } S_2 <: T_2$.

**The one sentence.** Objects stay maintainable when you share contracts via small interfaces, compose behaviour instead of inheriting internals, and obey variance at every boundary.
