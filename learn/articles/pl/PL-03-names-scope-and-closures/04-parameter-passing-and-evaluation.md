---
id: PL-03.04
title: "Parameter passing and evaluation strategies"
level: L2
hard: false
prereqs: ["PL-03.01"]
cues: ["call by value", "call by reference", "call by sharing", "call by name", "call by need", "lazy evaluation", "thunk", "strict vs non-strict", "Jensen's device", "short-circuit evaluation"]
---

> [!story] Photocopy, house key, or instruction slip
> Sending someone to edit a contract works three ways. You can hand them a **photocopy** (call-by-value): their scribbles never touch your original. You can hand them the **key to your filing cabinet** (call-by-reference): they can swap out the folder itself. Or you can hand them a **phone number to call when they actually need the contract** (call-by-name / call-by-need): if they never ask for it, nobody even prints it.

An **evaluation strategy** answers two questions at every function call `f(expr)`: *when* is `expr` evaluated, and *what* gets bound to the parameter name inside `f`?

### Strict (eager) strategies

Strict languages evaluate all arguments *before* entering the function body.

1. **Call-by-value (CBV)** (C, Rust, Go, Java primitives, OCaml): evaluates `expr` to a value and copies it into a fresh local parameter variable. Reassigning the parameter inside `f` has zero effect on the caller.
2. **Call-by-sharing** (Python, Java objects, JavaScript, Ruby, Lua): evaluates `expr` to a reference/pointer and *copies the pointer by value*. People loosely call this "pass by reference," which causes confusion:
   - **Mutating the object** through the parameter (`lst.append(1)`) *is* visible to the caller, because both pointers target the same heap object.
   - **Reassigning the parameter** (`lst = [99]`) is *not* visible to the caller, because it only overwrites the local copy of the pointer!
3. **Call-by-reference (CBR)** (C++ `T&`, C# `ref`, Pascal `var`, Fortran): passes the *memory address of the caller's variable* (its l-value). Reassigning the parameter (`x = 99`) overwrites the caller's variable directly—which is how `swap(a, b)` works without returning a pair.

```python
def demo(items, other):
    items.append(99)   # Mutates shared object -> caller sees 99!
    other = [0]        # Rebinds local pointer only -> caller unchanged!

a = [1, 2]
b = [3, 4]
demo(a, b)
# a is [1, 2, 99], b is still [3, 4]
```

### Non-strict (lazy) strategies

Non-strict languages delay evaluating `expr` until its value is actually demanded inside `f`.

4. **Call-by-name (CBN)** (Algol 60, Scala `=> T` parameters, C preprocessor macros conceptually): passes an unevaluated expression wrapped in a zero-argument closure called a **thunk**. Every time the parameter is mentioned, the thunk runs *again*!
   - Advantage: unused parameters are never evaluated (so `if cond then a else b` can be an ordinary function!).
   - Disadvantage: if used $k$ times, an expensive expression runs $k$ times—and with mutable variables, it produces bizarre aliasing tricks like **Jensen's device** (passing `sum(i, 1, 10, a[i])` where `a[i]` re-reads the caller's changing `i` on every iteration).
5. **Call-by-need (lazy evaluation)** (Haskell, Nix, R): passes a **memoised thunk**. The first time the parameter is forced, it computes the result and *overwrites the thunk* with the value; subsequent uses read the cached value in $O(1)$ time.

Call-by-need enables **infinite data structures** effortlessly—you can define the list of all Fibonacci numbers or primes and take only the first 10 elements.

> [!watch] Watch out: space leaks in lazy evaluation
> Lazy evaluation does not magically save memory. Folding a million-element list with a naive left fold (`foldl (+) 0 xs`) builds a chain of one million nested unevaluated thunks `((((0 + 1) + 2) + 3) + ...)` on the heap—causing a **space leak** and stack overflow when finally forced! Haskell provides strict `foldl'` to force each accumulator step immediately.

> [!why] Why short-circuit `&&` and `||` cannot be normal strict functions
> In `if ptr != null && ptr.value > 0`, a strict function `and(a, b)` would evaluate `ptr.value > 0` *before* checking `ptr != null` and crash! That is why strict languages build `&&`, `||`, and `if/else` as special non-strict forms in the compiler—only evaluating the second operand when the first does not decide the result.

> [!pause] Pause and check
> Suppose `x = 1` and you evaluate `double(f())` where `double(n) = n + n`, and `f()` increments a counter `c` and returns `c`. What does `double(f())` return under call-by-value, call-by-name, and call-by-need (assuming `c` starts at `0`)?

<details class="answer">
<summary>Answer</summary>

Under **call-by-value**, `f()` runs once before entry → `n = 1` → `1 + 1 = 2`. Under **call-by-name**, `f()` runs twice (once per mention of `n`) → `1 + 2 = 3`. Under **call-by-need**, `f()` runs once when the first `n` is forced, caches `1`, and reuses it → `1 + 1 = 2`. Mixing side effects with call-by-name/need is why Haskell isolates effects inside monads ([[PL-05.04]]).
</details>
