---
id: PL-06.04
title: "Prototypes, hidden classes and reflection"
level: L3
hard: false
prereqs: ["PL-06.02"]
cues: ["prototype-based programming", "delegation chain", "hidden classes", "shapes", "inline cache", "metaclasses", "reflection", "JavaScript prototypes", "V8 maps"]
---

> [!story] Borrowing a ladder from next door
> In a class-based language, every object is stamped from an architect's blueprint (its class). In a **prototype-based** language, there are no blueprints—just real objects sitting in memory. If you ask an object for a property `draw` it does not own itself, it simply asks the neighbour object linked behind it, who asks its neighbour, until someone has it or the chain ends.

### Prototype-based delegation (Self, JavaScript, Lua)

Prototype-based languages replace classes with a single mechanism: **object cloning and delegation**. Each object holds a dictionary of own properties plus a hidden link (`[[Prototype]]` in JS, metatable `__index` in Lua) pointing to another object:

```js
const animal = {
  speak() { return this.sound; }
};
const dog = Object.create(animal);   // dog.[[Prototype]] -> animal
dog.sound = "woof";
dog.speak();   // "speak" found on animal, called with `this = dog` -> "woof"
```

Crucially, **reads** walk up the prototype chain, while **writes** (`dog.sound = "bark"`) attach to the receiver object itself—shadowing the prototype without mutating it for siblings. Even JavaScript's ES6 `class` syntax is syntactic sugar over this exact prototype chain!

### How VMs make dynamic objects fast: hidden classes (shapes)

If JavaScript/Python objects were literally hash maps at runtime, reading `point.x` would compute a string hash and probe buckets on every loop iteration—10–50× slower than C struct offset loads!

Engines like **V8** (hidden classes / `Map`s), **SpiderMonkey** (Shapes), and **PyPy/CPython 3.11+** recover struct-like speed dynamically:
1. Objects that receive the **same properties in the same order** transition along a shared **hidden-class tree**:
   - `{}` → `Shape0`
   - add `x` → `Shape1 { x: offset 0 }`
   - add `y` → `Shape2 { x: offset 0, y: offset 8 }`
2. At runtime, the object stores a single `shape_ptr` plus a compact flat array of property slots `[slot0, slot1]`.
3. Paired with an **inline cache** ([[PL-06.02]]), reading `p.y` compiles down to:
   - Check `if p.shape == Shape2` (1 pointer compare)
   - Load `p.slots[1]` (1 fixed-offset memory read!)

That is why initialising all fields in a constructor in the **same order** matters in V8, and why `delete obj.x` is notorious: it forces the object out of its fast hidden class into slow dictionary mode.

### Metaclasses and reflection

Because classes in dynamic languages are themselves objects at runtime, a **metaclass** is simply "the class of a class"—governing how new classes are constructed (in Python, `type` is the default metaclass; overriding `__init_subclass__` or `__new__` powers ORMs, dataclasses, and plugin registries).

**Reflection** (introspection + dynamic modification) lets a program inspect its own types, fields, annotations, and methods by name at runtime—powering JSON serialisers, dependency injection frameworks, and debuggers.

> [!watch] Watch out: costs of reflection
> Reflection trades compile-time verification for runtime flexibility: typos in field names fail late, static optimisers cannot see dynamic calls (hurting inlining and dead-code elimination / tree-shaking), and reflective invocations run orders of magnitude slower than direct calls unless cached or replaced by compile-time code generation / macros.

> [!pause] Pause and check
> In a JavaScript engine using hidden classes, why do `const a = {x: 1, y: 2}` and `const b = {y: 2, x: 1}` end up with **different** hidden classes?

<details class="answer">
<summary>Answer</summary>

Hidden classes are built by transition edges recorded in property *insertion order* (`{} → +x → +y` vs `{} → +y → +x`), giving `x` offset 0 in `a` and offset 1 in `b`. Passing both objects to the same hot function turns a fast monomorphic offset read into a slower polymorphic check.
</details>
