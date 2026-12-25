---
id: CMP-03.01
title: "Grammars, derivations and ambiguity"
level: L1
hard: false
prereqs: ["CMP-02.01"]
cues: ["context-free grammar", "CFG", "BNF", "EBNF", "derivation", "leftmost derivation", "rightmost derivation", "parse tree", "CST", "AST", "ambiguity", "dangling else", "precedence", "associativity"]
---

> [!story] One sentence, two meanings
> "I saw the programmer with a telescope." Did the programmer hold the telescope, or did I look through it? The words are valid and clear—the problem is that English grammar admits *two* tree structures for the same sentence. A compiler cannot afford to guess whether `1 + 2 * 3` means `7` or `9`.

![Concrete parse tree versus simplified abstract syntax tree for 1 + 2 * 3 respecting operator precedence](img/overview.svg)

### Context-free grammars (BNF and EBNF)

A **context-free grammar (CFG)** is a 4-tuple $G = (V, \Sigma, R, S)$:
- **Terminals ($\Sigma$):** token kinds emitted by the lexer (`INT`, `+`, `IF`, `IDENT`).
- **Non-terminals ($V$):** syntactic categories (`Expr`, `Stmt`, `ParamList`).
- **Productions ($R$):** rewrite rules `A -> α` replacing a single non-terminal `A` with a sequence of symbols `α`.
- **Start symbol ($S$):** the root non-terminal (e.g. `Program`).

**EBNF** adds regular-style shorthands for readability: `x*` (zero or more), `x+` (one or more), `x?` (optional), and `(a | b)` (grouping).

### Derivations, parse trees (CST) and ASTs

A **derivation** starts at `S` and repeatedly expands non-terminals until only terminals remain:
- **Leftmost derivation:** always expand the leftmost non-terminal first (mirrors **top-down LL** parsers).
- **Rightmost derivation:** always expand the rightmost non-terminal first (its reverse mirrors **bottom-up LR** parsers!).

Notice two different trees:
- **Parse tree (Concrete Syntax Tree, CST):** records every single grammar rule, parenthesis token, semicolon, and intermediate wrapper node (`Expr -> Term -> Factor -> INT`). Great for code formatters and IDE refactoring tools that must preserve whitespace and comments!
- **Abstract Syntax Tree (AST):** discards punctuation and wrapper non-terminals, keeping only semantically meaningful structure (`Add(1, Mul(2, 3))`). Ideal for type checking, IR lowering, and optimisation.

### Ambiguity: precedence and dangling else

A grammar is **ambiguous** if some valid token string has **two or more distinct parse trees** (equivalently, two distinct leftmost derivations).

Consider the naive arithmetic grammar `E -> E + E | E * E | INT`. On `1 + 2 * 3`, there are two trees:
- `(1 + 2) * 3 = 9` (wrong!)
- `1 + (2 * 3) = 7` (right!)

**Fix via stratification (one non-terminal per precedence level):**

```text
Expr   -> Expr '+' Term | Term          // lowest precedence, left-associative
Term   -> Term '*' Factor | Factor      // higher precedence, left-associative
Factor -> INT | '(' Expr ')'            // highest precedence (atoms & parens)
```

Now `1 + 2 * 3` has *only one* parse tree: `Add(1, Mul(2, 3))`. And `1 - 2 - 3` can *only* derive `(1 - 2) - 3` (**left-associative**). To make exponentiation `^` **right-associative** (`2 ^ (3 ^ 4)`), recurse on the *right* side: `Pow -> Atom '^' Pow | Atom`.

**The dangling-else ambiguity:**
```text
if c1 then if c2 then s1 else s2
```
Does `else s2` belong to the inner `if c2` or the outer `if c1`? Two valid parse trees exist! Languages fix this either by:
- **Grammar rule** separating "matched" statements (no unmatched `if` inside the `then` branch) from "open" statements—forcing `else` to attach to the nearest `if`;
- **Syntax design** requiring braces (`{ ... }`) or `end` keywords around branches (Go, Rust, Ruby, Python).

> [!pause] Pause and check
> Does an unambiguous grammar for expressions like `E -> E - T | T` and `T -> INT` make `10 - 3 - 2` evaluate to `5` or `9`?

<details class="answer">
<summary>Answer</summary>

**`5`**. Because `E` recurses on the *left* (`E - T`), the only valid parse tree is `Sub(Sub(10, 3), 2) = 7 - 2 = 5` (left-associative).
</details>
