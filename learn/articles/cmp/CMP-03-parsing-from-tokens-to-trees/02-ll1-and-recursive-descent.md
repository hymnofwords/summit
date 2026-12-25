---
id: CMP-03.02
title: "LL(1) parsing and recursive descent"
level: L3
hard: false
prereqs: ["CMP-03.01"]
cues: ["LL(1)", "recursive descent", "FIRST set", "FOLLOW set", "PREDICT set", "left recursion elimination", "left factoring", "top-down parsing"]
---

> [!story] Guessing which doorway to walk through with one peek
> Imagine walking down a corridor holding a blueprint of a building. At every junction marked `Stmt`, you peek at **just the next 1 token** in the input stream: if it is `IF`, enter the `if`-door; if it is `WHILE`, enter the `while`-door; if it is `RETURN`, enter the `return`-door. When one token of lookahead uniquely picks the right branch at every junction, your grammar is **LL(1)**—and writing a parser is just writing one clean function per rule.

**LL(1)** means: scan **L**eft-to-right, construct a **L**eftmost derivation, using **1** token of lookahead.

### FIRST, FOLLOW and PREDICT sets

To build an LL(1) parsing table (or verify a recursive-descent parser never guesses wrong), compute three sets over the grammar by fixed-point iteration:

1. **`FIRST(α)`:** the set of terminals (plus possibly $\varepsilon$) that can appear as the *very first* token of some string derived from `α`.
2. **`FOLLOW(A)`:** the set of terminals (plus EOF `$`) that can appear *immediately after* non-terminal `A` in some valid derivation from the start symbol.
3. **`PREDICT(A -> α)`:** the lookahead tokens indicating we should pick production `A -> α`:
   - Start with `FIRST(α) \ {ε}`.
   - If $\varepsilon \in \mathrm{FIRST}(\alpha)$ (`α` can derive the empty string!), also union in `FOLLOW(A)`.

A grammar is **LL(1)** if and only if, for every non-terminal `A`, the `PREDICT` sets of all its alternative productions `A -> α1`, `A -> α2`, ... are **pairwise disjoint**.

### Two fatal obstacles (and their mechanical fixes)

#### 1. Left recursion

In `Expr -> Expr '+' Term | Term`, a top-down function `parseExpr()` immediately calls `parseExpr()` *before consuming a single token*—instant **infinite recursion / stack overflow**!

**Mechanical elimination of direct left recursion** (`A -> A α | β`): introduce a tail non-terminal `A'`:

```text
Before:   A  -> A α | β
After:    A  -> β A'
          A' -> α A' | ε
```

In hand-written recursive descent, simply convert tail recursion into a `while` loop (keeping left-associativity intact!):

```pseudo
fun parseExpr():
    left = parseTerm()              // β
    while peek() in {PLUS, MINUS}:  // A' loop (α = op Term)
        op = consume()
        right = parseTerm()
        left = BinaryExpr(op, left, right)
    return left
```

#### 2. Common prefixes (left factoring)

In `Stmt -> IDENT '=' Expr | IDENT '(' Args ')'`, both branches have `FIRST` = `{IDENT}`, violating LL(1). **Left-factor** the shared prefix:

```text
Stmt     -> IDENT StmtTail
StmtTail -> '=' Expr | '(' Args ')'
```

### Why hand-written recursive descent wins in production

Pure table-driven LL(1) is rigid, yet **hand-written recursive descent** lets you:
- Use `peek(2)` selectively where 1 token isn't quite enough (**LL(k)**).
- Replace left-recursive expression rules with loops or Pratt parsing ([[CMP-03.04]]).
- Emit crystal-clear, context-aware error messages ("expected `)` to close parameter list starting on line 4") instead of generic table mismatches.
- Implement clean panic-mode error recovery ([[CMP-01.03]]).

> [!pause] Pause and check
> Suppose `S -> A 'b'`, `A -> 'a' | ε`. What are `FIRST(A)`, `FOLLOW(A)`, and `PREDICT(A -> ε)`? Is this grammar LL(1)?

<details class="answer">
<summary>Answer</summary>

`FIRST(A) = {'a', ε}`. `FOLLOW(A) = {'b'}`. Therefore `PREDICT(A -> 'a') = {'a'}` and `PREDICT(A -> ε) = FOLLOW(A) = {'b'}`. Because `{'a'}` and `{'b'}` are disjoint, **yes, it is LL(1)**!
</details>
