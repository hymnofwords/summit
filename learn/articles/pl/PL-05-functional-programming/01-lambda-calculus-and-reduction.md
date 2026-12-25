---
id: PL-05.01
title: "Lambda calculus and reduction"
level: L3
hard: true
prereqs: ["PL-03.03"]
cues: ["lambda calculus", "alpha conversion", "beta reduction", "capture-avoiding substitution", "normal order", "applicative order", "Church-Rosser theorem", "Church numerals", "Y combinator"]
---

> [!story] All of computation in three grammar rules
> In the 1930s, Alonzo Church asked how small a formal language could be and still define *every computable function*. No integers, no booleans, no `if`, no `while`, no named functions, no memory arrays—just anonymous functions of one argument calling other anonymous functions. That three-line language turned out to be exactly as powerful as a Turing machine.

The **untyped lambda calculus** has literally three expression forms:

```text
e ::= x            (variable)
    | λx. e        (abstraction: anonymous function taking x, returning e)
    | e1 e2        (application: call e1 with argument e2, left-associative)
```

By convention, `λx. λy. e` abbreviates to `λx y. e`, and `f a b` means `(f a) b`.

![Pure function updating an immutable persistent binary tree via path copying and structural sharing across versions](img/overview.svg)

### Alpha-conversion and capture-avoiding beta-reduction

Three rewrite rules govern computation:

1. **Alpha ($\alpha$) conversion** — renaming a bound parameter changes no meaning: $\lambda x.\,x \equiv_\alpha \lambda y.\,y$ (provided $y$ does not collide with a variable inside the body).
2. **Beta ($\beta$) reduction** — applying an abstraction substitutes the argument for the parameter:
   $$(\lambda x.\,M)\,N \to_\beta M[x := N]$$
   **Watch out for variable capture!** Suppose you reduce $(\lambda x.\,\lambda y.\,x)\,y$. Naive textual replacement yields $\lambda y.\,y$—wrong! The free `y` got *captured* by the inner binder `λy`. First alpha-rename the inner binder to a fresh name `z`: $(\lambda x.\,\lambda z.\,x)\,y \to_\beta \lambda z.\,y$.
3. **Eta ($\eta$) conversion** — extensional equivalence: $\lambda x.\,(f\,x) \equiv_\eta f$ when $x$ is not free in $f$.

### Normal order vs applicative order (and Church–Rosser)

When an expression contains multiple reducible sub-expressions (**redexes**), order matters:
- **Normal order** reduces the *leftmost, outermost* redex first (substituting unevaluated arguments—closely related to call-by-name/lazy evaluation).
- **Applicative order** reduces arguments *before* calling the function (closely related to strict call-by-value).

The **Church–Rosser theorem (confluence)** guarantees that if an expression reaches a normal form (no redexes left), that normal form is **unique** regardless of reduction order. Moreover, if *any* order terminates, **normal order is guaranteed to terminate**.

Example: let $\Omega = (\lambda x.\,x\,x)(\lambda x.\,x\,x)$ (an infinite self-reducing loop). Evaluate $(\lambda a.\,b)\,\Omega$:
- **Normal order** discards $\Omega$ immediately and returns `b` in 1 step!
- **Applicative order** tries to evaluate $\Omega$ first and loops forever.

### Church encodings: data from pure functions

| Encoding | Definition | Behaviour |
|---|---|---|
| `TRUE` | $\lambda t\,f.\,t$ | Picks first branch |
| `FALSE` | $\lambda t\,f.\,f$ | Picks second branch |
| `IF` | $\lambda p\,t\,f.\,p\,t\,f$ | Condition applies itself to branches |
| `ZERO` | $\lambda f\,x.\,x$ | Apply $f$ zero times to $x$ |
| `ONE` | $\lambda f\,x.\,f\,x$ | Apply $f$ once |
| `TWO` | $\lambda f\,x.\,f\,(f\,x)$ | Apply $f$ twice |
| `SUCC` | $\lambda n\,f\,x.\,f\,(n\,f\,x)$ | One more application of $f$ |
| `PLUS` | $\lambda m\,n\,f\,x.\,m\,f\,(n\,f\,x)$ | Apply $f$ $n$ times, then $m$ more |

Check `SUCC ONE`: $\lambda f\,x.\,f\,(\mathrm{ONE}\,f\,x) \to_\beta \lambda f\,x.\,f\,(f\,x) = \mathrm{TWO}$. Numbers literally *are* iteration!

### Recursion without names: the Y combinator

Lambda calculus has no named definitions, so a function cannot call itself by name. Haskell Curry's **Y combinator** solves this via self-application:

$$Y = \lambda f.\,(\lambda x.\,f\,(x\,x))\,(\lambda x.\,f\,(x\,x))$$

Check the fixed-point property:

$$Y\,g \to_\beta (\lambda x.\,g\,(x\,x))(\lambda x.\,g\,(x\,x)) \to_\beta g\,((\lambda x.\,g\,(x\,x))(\lambda x.\,g\,(x\,x))) = g\,(Y\,g)$$

Give $Y$ a non-recursive step function `factStep = λself n. if n==0 then 1 else n * self (n-1)`, and $Y\,\mathrm{factStep}$ computes factorial! (In strict/applicative languages, $Y$ diverges immediately; wrap the recursive call in a lambda to get the strict **Z combinator** $Z = \lambda f.\,(\lambda x.\,f\,(\lambda v.\,x\,x\,v))(\lambda x.\,f\,(\lambda v.\,x\,x\,v))$.)

> [!pause] Pause and check
> Under Church booleans (`TRUE = λt f. t`, `FALSE = λt f. f`), write a lambda expression for `NOT`.

<details class="answer">
<summary>Answer</summary>

`NOT = λp. p FALSE TRUE` (or equivalently `λp t f. p f t`). Check: `NOT TRUE → TRUE FALSE TRUE → FALSE`, and `NOT FALSE → FALSE FALSE TRUE → TRUE`.
</details>
