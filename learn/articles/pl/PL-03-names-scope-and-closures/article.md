## The 60-second version

A variable name is not a value—it is a label wired to a storage location by a **binding**. Every surprise involving shadowed variables, stale loop callbacks, or dangling references comes from confusing *where a name is visible* with *how long its storage lives*.

- **Scope** (spatial visibility) is separate from **lifetime/extent** (temporal existence of storage) and **binding time** (compile time vs run time) ([[PL-03.01]]).
- **Lexical (static) scoping** resolves names by looking outward through the written program text (via static/access links); **dynamic scoping** searches the runtime call stack (via dynamic links) ([[PL-03.02]]).
- A **closure** pairs a function's code pointer with the captured environment holding its **free variables**—solving the upward funarg problem by keeping captured bindings alive past stack-frame return ([[PL-03.03]]).
- **Evaluation strategies** choose when arguments are evaluated and what gets passed: call-by-value, call-by-sharing, call-by-reference, call-by-name, and memoised **call-by-need** (lazy thunks) ([[PL-03.04]]).

## Use this when

**Callbacks created inside a `for` loop all print the final index.** The closures captured the same mutable loop variable *binding* instead of a fresh per-iteration binding ([[PL-03.03]]).

**Reassigning a parameter inside a function changes the caller's list—or unexpectedly does not.** Distinguish mutating an object through a shared reference from rebinding the local parameter name ([[PL-03.04]]).

**A nested function fails to see or unexpectedly shadows an outer variable.** Trace the lexical scope chain outward from the *definition* site, never the call site ([[PL-03.02]]).

**A tiny closure keeps a multi-megabyte object alive in memory.** A shared environment struct may retain outer local variables that the closure never even references ([[PL-03.03]], [[PL-04]]).

**Not this topic:** stack-frame layouts and heap garbage collection are in [[PL-04]]; symbol tables inside compilers are in [[CMP-04.01]].

### Who remembers the starting value?

Imagine a function that takes a number and returns a new function that adds that number to its input. Make one adder with 2 and another with 10. Call both with 5.

You get 7 and 15. The outer calls finished earlier, yet each returned function still has access to its own starting value. That pairing of code with the surrounding bindings it needs is a closure. Draw two arrows from the two adders to separate boxes and the different answers make sense.

## When you're stuck on a problem like this

1. **Draw boxes for bindings, arrows for references.** Never confuse two names pointing to the same box with two boxes holding equal values ([[PL-03.01]], [[PL-03.04]]).
2. **Walk outward in the source text (lexical) to resolve a name.** Check whether an inner declaration shadows an outer one ([[PL-03.02]]).
3. **List the closure's free variables.** Every name used inside the function that is neither a parameter nor a local variable must come from its captured environment ([[PL-03.03]]).
4. **Check if the captured variable is mutated after capture.** Value capture freezes a copy; reference/box capture shares future writes ([[PL-03.03]]).
5. **Check whether an argument expression has side effects.** Short-circuiting and lazy evaluation skip unused arguments entirely ([[PL-03.04]]).

### Three small cases

**`var fns = []; for (var i = 0; i < 3; i++) fns.push(() => i);` returns `[3, 3, 3]`.** In JavaScript `var` creates one function-scoped binding for `i`. Changing `var` to `let` creates a fresh binding per iteration, giving `[0, 1, 2]` ([[PL-03.03]]).

**A Python helper writes `def f(x, acc=[]): acc.append(x)`.** Default arguments are bound at *definition* time, not *call* time, so every call shares the same list object ([[PL-03.01]]).

**A C++ function returns a reference to a local stack array.** Scope ends at `}` and *lifetime* ends at the same instant, leaving a dangling reference ([[PL-03.01]], [[PL-04.01]]).

## Cheat card

| Strategy | Evaluated when? | What is passed? | Caller sees rebind? | Caller sees mutation? |
|---|---|---|---|---|
| Call-by-value | Before call | Copy of value | No | No |
| Call-by-sharing | Before call | Copy of pointer/ref | No | Yes |
| Call-by-reference | Before call | Alias (l-value address) | Yes | Yes |
| Call-by-name | Each time used | Unmemoised thunk | Depends | Yes |
| Call-by-need | At most once, on first use | Memoised thunk | No | (Usually pure) |

| Term | Meaning |
|---|---|
| Scope | Region of source code (or runtime stack) where a name refers to a binding |
| Extent / lifetime | Time interval during execution when the binding's storage exists |
| Free variable | Used in a function body, declared in an enclosing scope |
| Closure | `(code_pointer, captured_environment)` |
| Shadowing | Inner binding hides an outer binding with the same identifier |

**The one sentence.** Resolve names where a function was *born* (lexical scope), and ask whether a closure captured a *snapshot* or a *shared box*.
