---
id: CMP-02.01
title: "Tokens, lexemes and regular languages"
level: L1
hard: false
prereqs: ["CMP-01.01"]
cues: ["token", "lexeme", "regular language", "regular expression", "pumping lemma", "nested parentheses", "string interning"]
---

> [!story] Reading words before diagramming sentences
> When you read *"The cat chased the mouse,"* your eyes do not feed raw letters `T-h-e- -c-a-t` one by one into your grammar center. First your visual system groups letters into words and skips the blank spaces. The **lexer** performs that exact grouping step for a compiler—so the parser deals in clean words (`IF`, `IDENT`, `INT_LIT`) instead of individual bytes.

![Regex to NFA to DFA pipeline and DFA state machine recognising identifier and integer tokens with maximal munch](img/overview.svg)

### Tokens, lexemes and attributes

Three terms stay distinct:
- **Lexeme:** the exact sequence of characters matched in the source file (e.g. `total_sum`, `3.14`, `<=`).
- **Token (kind):** the abstract syntactic category passed to the parser (`IDENT`, `FLOAT_LIT`, `LE`).
- **Attribute / payload:** optional metadata attached to the token—such as the parsed numeric value `3.14`, the decoded string contents, the **source span** `(start, end)`, or an **interned symbol ID** (storing every unique identifier string once in a table so comparing two variable names becomes an $O(1)$ integer comparison!).

```text
Source:  let count = 42;
Tokens:  [LET@0..3, IDENT("count")@4..9, EQ@10..11, INT(42)@12..14, SEMI@14..15]
```

Separating lexing from parsing pays off immediately:
- Whitespace and comments are stripped once in the lexer (instead of cluttering every grammar rule).
- Parsing speeds up because the parser loops over ~5× fewer items than raw bytes.
- Input buffering, UTF-8 decoding, and line tracking stay isolated in one small module.

### Regular languages describe tokens

Most token classes are described concisely by **regular expressions** built from just three operations over an alphabet $\Sigma$:
- **Concatenation:** `ab` (followed by)
- **Alternation (union):** `a | b` (either)
- **Kleene star:** `a*` (zero or more repetitions)

Shorthands like `a+` (`aa*`), `a?` (`a | ε`), and character classes `[0-9]` expand directly into those three primitives:

```text
IDENT   = [a-zA-Z_][a-zA-Z0-9_]*
INT     = [0-9]+
FLOAT   = [0-9]+ "." [0-9]+ ([eE] [+-]? [0-9]+)?
```

### Why regular languages cannot parse nested structures

A **finite automaton** (DFA or NFA) has a *fixed, finite* number of states $p$—meaning it can only "remember" a bounded amount of history. It **cannot** recognise languages requiring unbounded counting, such as balanced parentheses `(()(()))` or arbitrarily nested blocks `if { if { ... } }`.

> [!why] Intuition via the Pumping Lemma (sketch)
> Suppose a DFA with $p$ states claimed to accept exactly $\{ \text{`(`}^n \text{`)`}^n \mid n \ge 0 \}$. Feed it $p+1$ opening parentheses `(`. By the **pigeonhole principle**, the DFA must visit some state twice during those $p+1$ steps—forming a loop of length $k \ge 1$. Walking around that loop *twice* feeds $p+1+k$ opening parens followed by only $p+1$ closing parens, yet lands in the exact same accepting state! Contradiction.

That sharp theoretical boundary explains the classic division of labour:
- **Lexing** uses **regular languages** (DFAs, $O(n)$ time, $O(1)$ stack) for flat words.
- **Parsing** uses **context-free grammars** (pushdown automata with a stack, [[CMP-03]]) for nested trees.

> [!pause] Pause and check
> Which of the following token rules is *not* regular: (a) C-style single-line comments `//...`, (b) flat C block comments `/*...*/`, (c) Rust nested block comments `/* /* ... */ */`?

<details class="answer">
<summary>Answer</summary>

**(c) Rust nested block comments** are not regular, because matching an arbitrary depth of opening `/*` with closing `*/` requires an unbounded counter (a stack)—just like balanced parentheses. Hand-written lexers handle it cleanly with a single integer `depth` variable.
</details>
