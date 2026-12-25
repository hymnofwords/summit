---
id: PL-05.03
title: "Higher-order functions, folds and tail calls"
level: L3
hard: false
prereqs: ["PL-05.01"]
cues: ["higher-order function", "map", "filter", "fold", "reduce", "catamorphism", "currying", "partial application", "function composition", "tail call optimization", "TCO", "trampoline"]
---

> [!story] Assembly-line stamps instead of hand-carving loops
> Imperative code writes the same `for` loop skeleton a thousand times—initialise index, check bound, read element, update accumulator, increment index—changing only two lines in the middle. Higher-order functions pull that skeleton out once and let you plug in *only* the custom rule.

A **higher-order function (HOF)** either takes a function as an argument, returns a function as a result, or both.

### The big three: `map`, `filter`, and `fold`

- **`map f xs`:** transform every element independently, preserving length and shape: `[x1, x2, x3]` → `[f(x1), f(x2), f(x3)]`.
- **`filter p xs`:** keep only elements satisfying predicate `p`.
- **`fold` (`reduce`):** collapse a structure into a single summary value (a **catamorphism**). Notice there are two directions:

```pseudo
// Right fold: associates to the right (works on infinite lazy lists if f is lazy!)
foldr(f, z, [1, 2, 3]) = f(1, f(2, f(3, z)))

// Left fold: associates to the left (tail-recursive accumulator!)
foldl(f, z, [1, 2, 3]) = f(f(f(z, 1), 2), 3)
```

For associative operators with identity (`+` with `0`, `*` with `1`), both agree; for non-associative operators like subtraction or cons (`:`), they differ dramatically! In fact, **both `map` and `filter` can be written purely in terms of `fold`**:

```pseudo
map(f, xs)    = foldr(fun x acc -> cons(f(x), acc), [], xs)
filter(p, xs) = foldr(fun x acc -> if p(x) then cons(x, acc) else acc, [], xs)
```

### Currying, partial application and composition

- **Currying** turns a multi-argument function `(a, b) -> c` into a chain of single-argument functions `a -> (b -> c)` (named after Haskell Curry, discovered earlier by Moses Schönfinkel).
- **Partial application** supplies *fewer* arguments than a curried function expects, yielding a specialised function: `add = fun a b -> a + b; inc = add(1)`.
- **Composition** `(f ∘ g)(x) = f(g(x))` chains functions into pipelines without naming intermediate variables (**point-free style**): `normalize = trim ∘ lowercase ∘ collapseSpaces`.

### Tail call optimization (TCO) and trampolines

In a functional language without `while` loops, repetition uses recursion. Normally each recursive call pushes a new stack frame ([[PL-04.01]]), causing stack overflow at depth ~$10^4$–$10^5$.

A call is in **tail position** if its return value is *immediately returned* by the caller with zero remaining work:

```pseudo
// NOT tail-recursive: multiplication waits for fact(n - 1) to return
fun fact(n):
    if n <= 1: return 1
    return n * fact(n - 1)

// Tail-recursive: recursive call is the very last operation
fun factTail(n, acc):
    if n <= 1: return acc
    return factTail(n - 1, n * acc)
```

**Tail call optimization (TCO)** (mandatory in Scheme and Erlang, performed in OCaml/Haskell/GCC/Clang/LLVM when safe) replaces the tail `call` + `ret` with overwriting the arguments and executing a single `jmp` back to the top—running in **$O(1)$ stack space**, identical to a `while` loop!

> [!why] Why Java, Python and JS (mostly) omit TCO
> Full TCO destroys caller stack frames, making exception stack traces harder to read and complicating debuggers/security stack-inspection models. When working in a non-TCO language, convert tail recursion into an explicit loop—or use a **trampoline**: have the recursive function return a zero-arg thunk `() => nextStep(...)` instead of calling itself directly, and bounce it inside a tiny `while (typeof res === 'function') res = res();` loop on $O(1)$ stack!

> [!pause] Pause and check
> Is `fun search(node, key): return node == null ? false : (node.key == key || search(node.left, key) || search(node.right, key))` tail-recursive?

<details class="answer">
<summary>Answer</summary>

The *first* call `search(node.left, key)` is **not** in tail position (if it returns `false`, control must return to evaluate `search(node.right, key)`). Only the *final* call `search(node.right, key)` is in tail position.
</details>
