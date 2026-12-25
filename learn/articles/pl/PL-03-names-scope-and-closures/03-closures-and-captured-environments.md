---
id: PL-03.03
title: "Closures and captured environments"
level: L3
hard: false
prereqs: ["PL-03.02"]
cues: ["closure", "free variable", "bound variable", "environment record", "closure conversion", "capture by value", "capture by reference", "loop variable trap", "memory leak closure"]
---

> [!story] A backpack packed at departure
> When a function is returned from another function, it cannot leave its outer variables behind on a vanishing stack frame. So the runtime packs a backpack—an **environment struct** containing the outer bindings the function still needs—and tapes that backpack to the function's code pointer. Wherever the function travels later, it reaches into its backpack.

A **closure** is a runtime value consisting of two pointers:

1. A **code pointer** to the compiled machine instructions (or bytecode) of the function.
2. An **environment pointer** holding the bindings of the function's **free variables**.

### Free vs bound variables

In any function body, every identifier is either:
- **Bound:** a parameter of that function or a local variable declared inside it.
- **Free:** declared in an enclosing lexical scope (neither a parameter nor local to this function).

In `fun(x) -> x + a * b`, `x` is bound, while `a` and `b` are free (assuming they come from an outer scope). The compiler performs **closure conversion** (also called lambda lifting when flattened into extra parameters): it rewrites the function into a plain top-level procedure taking a hidden first parameter `env`:

```pseudo
// Before closure conversion
fun makeAdder(k):
    return fun(x): return x + k

// After closure conversion
struct AdderEnv { k: Int }

fun __adder_code(env: AdderEnv, x: Int):
    return x + env.k

fun makeAdder(k):
    env = heapAlloc(AdderEnv { k: k })
    return Closure { code: __adder_code, env: env }
```

Calling `f(5)` on a closure simply invokes `f.code(f.env, 5)`. Notice that two closures created by two calls `makeAdder(3)` and `makeAdder(10)` share the exact same machine code `__adder_code`, yet carry two distinct environment structs holding `k = 3` and `k = 10`.

### Capture by reference (box) vs capture by value

When the captured outer variable can be **mutated**, languages differ critically in what goes into the backpack:

| Mode | Examples | What is stored in `env` | Effect of later mutation |
|---|---|---|---|
| **Capture by reference / box** | JavaScript, Python, Go (pre-1.22 loop vars), C# | Pointer to a heap-allocated cell/box | Both outer scope and closure see updates |
| **Capture by value** | Java lambdas (requires effectively final), C++ `[=]` | Copied value snapshot | Independent copies; outer changes invisible |
| **Explicit per-variable** | C++ `[x, &y]`, Rust `move` vs borrow | Programmer picks copy, move, `&T`, or `&mut T` | Compiler enforces lifetime/borrow safety |

### The classic loop-variable trap

```js
// Bug: `var i` creates ONE shared binding for the whole enclosing function
const fns = [];
for (var i = 0; i < 3; i++) {
  fns.push(() => i);
}
// All three closures point to the same box, which ends at 3 -> [3, 3, 3]

// Fix: `let i` creates a FRESH binding on every iteration
const fixed = [];
for (let i = 0; i < 3; i++) {
  fixed.push(() => i);
}
// Three distinct boxes holding 0, 1, 2 -> [0, 1, 2]
```

The exact same bug happens in Python (`[lambda: i for i in range(3)]` yields `[2, 2, 2]`; fix with default arg `lambda i=i: i`), and historically plagued Go goroutines launched inside `for` loops (fixed semantically in Go 1.22 by making loop variables per-iteration).

> [!watch] Watch out: accidental retention leaks
> If an outer function holds a 50 MB buffer `bigBuf` alongside a tiny string `label`, and returns a closure using only `label`, a naive compiler that allocates **one shared environment record** for all closures in that scope keeps `bigBuf` pinned in memory until the closure is garbage-collected! Smart compilers either perform **environment pruning** (capturing only free variables actually mentioned) or split records per lifetime. In JavaScript, V8 notoriously hit this when *sibling* closures inside the same function shared a single `Context` object.

> [!pause] Pause and check
> Why does Java allow lambdas to capture local variables only if they are `final` or *effectively final*?

<details class="answer">
<summary>Answer</summary>

Java avoids heap-boxing mutable local variables for closure capture: instead it copies the variable's value into the synthetic lambda object. Requiring the variable never to be reassigned prevents the confusing illusion where mutating a variable in the enclosing method fails to show up inside the lambda (or fails across threads).
</details>
