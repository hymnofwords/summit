---
id: PL-05.04
title: "Functors, applicatives and monads"
level: L4
hard: true
prereqs: ["PL-02.03", "PL-05.02"]
cues: ["functor", "applicative functor", "monad", "bind", "flatMap", "fmap", "Kleisli composition", "Maybe monad", "Either monad", "State monad", "IO monad", "monad laws"]
---

> [!story] Working inside a sealed envelope
> Imagine a value sitting inside a context box: a `Maybe<User>` (might be empty), a `Result<Int, Error>` (might hold a failure), a `List<Order>` (zero or many items), or a `Future<Bytes>` (arrives later). Instead of opening every box manually with repetitive `if`/`try`/`for` boilerplate, **Functor**, **Applicative**, and **Monad** give you three standard adapters for operating on values *without leaving the box*.

These three type classes form a strict hierarchy of expressive power (each extends the one before it). They are easiest to learn by **reading their type signatures side by side**:

```pseudo
// 1. Functor: lift a 1-arg plain function into a context F
fmap   : (a -> b)     -> F<a> -> F<b>

// 2. Applicative: lift values and apply wrapped functions (independent steps)
pure   : a            -> F<a>
ap     : F<a -> b>    -> F<a> -> F<b>

// 3. Monad: sequence a step whose choice of NEXT context depends on the value
return : a            -> M<a>
bind   : M<a> -> (a -> M<b>) -> M<b>      // written >>= in Haskell, flatMap/andThen elsewhere
```

### Concrete instances you already use

| Context `M<a>` | Meaning | `fmap` | `bind` (`>>=`) |
|---|---|---|---|
| `Option<a>` / `Maybe<a>` | Possibly absent | Apply if `Some`, keep `None` | Short-circuit on first `None` |
| `Result<a, e>` / `Either<e, a>` | Value or error | Transform `Ok`, pass `Err` through | Short-circuit on first `Err` |
| `List<a>` | Nondeterminism (0..N values) | Transform each element | Map each to a list, then flatten |
| `State<s, a>` (`s -> (a, s)`) | Threaded mutable state | Transform output value | Pass updated state `s1` to next step |
| `Future<a>` / `Promise<a>` | Asynchronous result | Transform when resolved | Chain next async call (`.then`) |
| `IO<a>` | Description of external effect | Transform eventual result | Sequence effect descriptions in order |

### Why Functor and Applicative are not enough

Compare validating a form (`User(name, age)`) versus fetching a user's manager from a database:
- **Applicative** fits form validation: validating `name` and validating `age` are **independent**. Because the second step does not depend on the *value* of the first, an applicative validator can run *both* checks and **accumulate all errors**!
- **Monad** is required for `findUser(id) >>= fun u -> findManager(u.managerId)`: the *second* computation cannot even be constructed until you unwrap the *value* `u` from the first. (Notice monadic `bind` also lets you write **Kleisli composition** `(f >=> g)(x) = f(x) >>= g` for chaining `a -> M<b>` with `b -> M<c>`.)

```pseudo
// Without monadic chaining: pyramid of early checks
fun managerEmail(userId):
    u = findUser(userId)
    if u == None: return None
    m = findManager(u.managerId)
    if m == None: return None
    return m.email

// With bind / flatMap (do-notation / Rust `?` operator desugars to this!)
fun managerEmail(userId):
    findUser(userId)
        .andThen(fun u -> findManager(u.managerId))
        .map(fun m -> m.email)
```

### The algebraic laws (why refactoring stays safe)

Every valid implementation must obey laws so compilers and humans can transform code predictably:

**Functor laws:**
1. Identity: `fmap id x == x`
2. Composition: `fmap (f ∘ g) x == fmap f (fmap g x)`

**Monad laws:**
1. **Left identity:** `return a >>= f  ==  f a`
2. **Right identity:** `m >>= return  ==  m`
3. **Associativity:** `(m >>= f) >>= g  ==  m >>= (fun x -> f x >>= g)`

### Pure core + `IO` monad

A common myth says "`IO` in Haskell hides side effects." It does not: an `IO<String>` value is purely a **recipe/description** of reading a line—evaluating it does zero I/O! Referential transparency holds completely: passing the same `getLine` action twice builds a recipe that reads twice. Only the **runtime system** executes the `IO` recipe attached to `main`, cleanly separating a pure functional core from an effectful outer shell.

> [!pause] Pause and check
> Why can an `Applicative` accumulate *multiple* validation errors from two checks, whereas a `Monad` short-circuits at the first error?

<details class="answer">
<summary>Answer</summary>

In `bind(m, f)`, the function `f` producing the second action cannot even be called without a value of type `a`—if `m` is an `Err`, there is no `a` to pass to `f`, so the second check never runs. In `ap(ff, fx)`, both computations already exist independently and can both be inspected to combine their errors.
</details>
