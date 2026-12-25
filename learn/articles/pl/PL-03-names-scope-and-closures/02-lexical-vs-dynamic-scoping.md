---
id: PL-03.02
title: "Lexical vs dynamic scoping"
level: L2
hard: false
prereqs: ["PL-03.01"]
cues: ["lexical scoping", "static scoping", "dynamic scoping", "static link", "access link", "dynamic link", "funarg problem", "environment", "free variable lookup"]
---

> [!story] Reading a letter vs answering the phone
> Suppose a note inside an envelope says "meet me at *the usual place*." Under **lexical scoping**, you ask where the *author* lived when writing the note—that answer never changes, no matter who forwards the letter. Under **dynamic scoping**, you ask which room the *reader* happens to be standing in when opening the envelope—so passing the exact same note to two different people sends them to two different places.

When a function references a non-local variable `x` (neither a parameter nor declared inside that function), there are two classic rules for deciding *which* `x` it means:

- **Lexical (static) scoping:** follow the nesting structure of the **source code** outward from where the function was *defined*.
- **Dynamic scoping:** walk backward down the runtime **call stack** from where the function was *called*, picking the most recent active binding for `x`.

### Tracing the difference

```pseudo
x = 10

fun readX():
    return x

fun caller():
    x = 99
    return readX()

print(caller())
```

- Under **lexical scoping** (C, Python, JS, Java, Rust, Haskell, Scheme, OCaml): `readX` was *defined* at top level where `x = 10`. Calling it from inside `caller` still sees `x = 10`, so the program prints **`10`**.
- Under **dynamic scoping** (early Lisp, Emacs Lisp default historically, TeX, Bash variables without care, PostScript): `readX` searches the live call stack: `readX`'s frame has no `x`, so it checks its caller `caller`'s frame, finds `x = 99`, and prints **`99`**.

> [!why] Why almost every modern language chose lexical scoping
> Dynamic scoping breaks **local reasoning** and **alpha-renaming** (renaming a local variable safely). If you write a library helper `caller()` and name a local temporary `x`, you can silently hijack a free variable `x` inside any callback passed to you—even if that callback came from a completely separate file written years earlier! With lexical scoping, you can understand every identifier just by reading the enclosing blocks on screen, and compilers can resolve variable lookups to fixed `(nesting_depth, frame_offset)` pairs at compile time.

### Static (access) links vs dynamic links

In runtime stack frames (activation records, see [[PL-04.01]]), nested functions create two distinct pointer chains:

| Pointer in frame | Points to | Used for |
|---|---|---|
| **Dynamic link** (control link / saved FP) | Caller's frame on the call stack | Returning control when the callee finishes |
| **Static link** (access link) | Lexically enclosing function's frame | Finding non-local variables in lexical scope |

If a function nested 3 levels deep accesses a variable declared 2 levels up, the compiler follows the static link twice (`fp -> static_link -> static_link + offset`)—regardless of how many recursive calls occurred in between!

### The funarg problem

Lexical scoping works effortlessly on a pure stack as long as functions never escape their enclosing scope. The trouble appears with **first-class functions** (identified by John McCarthy in 1958 as the **funarg problem**):

1. **Downward funarg problem:** passing a nested function *down* as an argument to another function (e.g. `map(f, list)`). Under dynamic scoping, `map`'s local variables could shadow `f`'s free variables. Passing a `(code, static_link)` pair fixes this because `map` returns before the caller's frame is popped.
2. **Upward funarg problem:** *returning* a nested function *up* out of its enclosing function (like `makeCounter()` in [[PL-03.01]]). Now the enclosing stack frame is popped and destroyed when `makeCounter` returns—so a plain static link would point at garbage memory! Solving the upward funarg problem requires moving captured bindings off the stack into a heap-allocated **closure environment** ([[PL-03.03]]).

Dynamic scoping survives intentionally in controlled niches: **exception handling** (`catch` finds the nearest enclosing caller handler), **thread-local / implicit context** (request trace IDs, React Context, Clojure dynamic vars), and **configuration flags**—situations where "whatever context called me" is genuinely what you mean.

> [!pause] Pause and check
> Suppose `a()` calls `b()`, where `b` is defined *inside* `a`, and `b` calls `c()`, where `c` is defined at top level. Which frames do `b`'s static link and dynamic link point to? Which frames do `c`'s point to?

<details class="answer">
<summary>Answer</summary>

For `b`, both the dynamic link (caller) and static link (lexical parent) point to `a`. For `c`, the dynamic link points to `b` (its caller), while the static link points to the top-level/global scope (its lexical parent)—it cannot see `a`'s or `b`'s locals.
</details>
