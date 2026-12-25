---
id: PL-03.01
title: "Binding, lifetime and name resolution"
level: L1
hard: false
prereqs: []
cues: ["binding", "binding time", "l-value", "r-value", "shadowing", "lifetime", "extent", "hoisting", "static variable", "dangling reference"]
---

> [!story] A locker number is not the jacket inside
> At a gym, your name is written on a peg (the **binding**), the locker behind it is a slot of storage (the **location**), and the jacket hanging inside is the **value**. Closing the gym for the night empties the locker (its **lifetime** ends), even if your name tag stays printed in the directory. Confusing the label, the box, and the contents causes half the bugs beginners hit with variables.

Every identifier in a program connects through a chain of three distinct entities:

$$\text{name} \;\xrightarrow{\text{scope}}\; \text{storage location (l-value)} \;\xrightarrow{\text{state}}\; \text{value (r-value)}$$

- An **l-value** (locator value, originally "left-hand side of assignment") denotes a storage location that has an address you can write into—like `x`, `arr[i]`, or `node.next`.
- An **r-value** (read value) is a pure value produced by evaluating an expression—like `42`, `a + b`, or the contents read from `x`.

![Lexical closure capturing an outer environment frame on the heap after makeAdder returns](img/overview.svg)

### Binding time

A **binding** associates an attribute (a type, a memory address, a function implementation, a constant value) with a name. **Binding time** is *when* that association becomes fixed:

| Binding time | Example |
|---|---|
| Language design time | `+` means integer addition on primitive ints |
| Compile time | Variable types in Rust/Haskell; offset of field `y` in a struct |
| Link time | Address of an external library function in a static binary |
| Load time | Addresses of shared libraries relocated by OS loader (ASLR) |
| Runtime (module/function entry) | Default arguments in Python; stack-frame address of local variable `x` |
| Runtime (statement execution) | Dynamic dispatch target `obj.method()`; current value stored in `x` |

Earlier binding times yield faster code and earlier error detection; later binding times yield greater flexibility (plugins, reflection, dynamic configuration).

### Scope vs lifetime (extent)

Two properties are easily confused because in simple C-like blocks they coincide:

1. **Scope** (a *spatial* question): in which regions of the program can this name be used to refer to this binding?
2. **Lifetime / extent** (a *temporal* question): from when until when does the underlying storage location exist in memory?

They come apart in both directions:
- **Lifetime longer than scope:** a `static` local variable in C or a variable captured by a closure ([[PL-03.03]]). You cannot name `count` outside `next_id()`, yet its storage survives across every call!
- **Scope longer than lifetime (bug!):** returning a pointer to a local stack variable in C/C++. The caller still holds a reference inside its scope, while the frame's storage has already been popped—a **dangling pointer**.

```pseudo
fun makeCounter():
    count = 0           // lifetime extends past makeCounter() because closure captures it
    return fun():
        count = count + 1
        return count    // scope of `count` includes this inner function only
```

### Shadowing and hoisting

**Shadowing** happens when an inner block declares a variable with the same name as an outer binding. Inside the inner block, the outer binding still exists and keeps its value—it is merely *hidden* until the inner block ends. (Note: shadowing is distinct from *mutating* the outer variable; in languages like Rust, `let x = x + 1;` creates a brand-new binding that can even have a different type!)

Some languages (like JavaScript `var` and `function` declarations) **hoist** bindings to the top of the enclosing function before execution begins. That can produce surprising reads of `undefined` before the declaration line—which is why modern JavaScript introduced block-scoped `let` and `const` with a **temporal dead zone** that throws an error if read before initialisation.

> [!pause] Pause and check
> A C function declares `static int hits = 0;` inside a helper function `record()`. Compare the **scope** and the **lifetime** of `hits`.

<details class="answer">
<summary>Answer</summary>

Its **scope** is strictly local to `record()` (no other function can refer to it by name), while its **lifetime** is the entire run of the program (its storage lives in the static data segment, not the call stack, so it keeps its value between calls).
</details>
