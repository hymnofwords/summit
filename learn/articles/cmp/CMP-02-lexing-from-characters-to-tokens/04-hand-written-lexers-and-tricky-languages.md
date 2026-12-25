---
id: CMP-02.04
title: "Hand-written lexers and tricky languages"
level: L2
hard: false
prereqs: ["CMP-02.03"]
cues: ["hand-written lexer", "indentation lexing", "INDENT DEDENT", "string interpolation", "generic angle brackets", "lexer hack", "typedef problem", "UTF-8 lexing", "significant whitespace"]
---

> [!story] Where neat textbooks meet messy real languages
> Nearly every major production compiler—GCC, Clang, `rustc`, Go, V8, TypeScript, CPython—uses a **hand-written lexer**, not `flex`. Not because DFAs are slow, but because real languages pack in half a dozen pragmatic features that bend pure regular expressions out of shape.

### 1. Significant indentation (Python, Haskell, YAML)

How does a context-free parser understand Python's indentation blocks? The lexer maintains an **indentation stack** (starting with `[0]`) and emits synthetic zero-width tokens **`INDENT`** and **`DEDENT`**:

- At the start of each non-blank, non-comment logical line, measure leading spaces `col`.
- If `col > stack.top()`: push `col` and emit **`INDENT`**.
- While `col < stack.top()`: pop and emit **`DEDENT`**.
- If after popping, `col != stack.top()`: emit **`IndentationError`**!
- At EOF, pop every remaining level above `0`, emitting matching `DEDENT`s.
- Track open `(`, `[`, `{` bracket depth: **suppress** `NEWLINE`/`INDENT`/`DEDENT` inside brackets (implicit line continuation)!

### 2. Nested string interpolation

Consider: `` `hello ${`inner ${x + 1}`}` `` (JavaScript template literals, Kotlin, Swift, Python f-strings). You cannot lex that with a flat regex because expressions inside `${ ... }` contain arbitrary balanced `{ }` braces—and even *nested interpolated strings*!

Fix: maintain a **mode stack** inside the lexer (`NORMAL`, `IN_STRING`, `IN_INTERP(braceDepth)`):
- Entering `${` pushes `IN_INTERP(0)` and emits `INTERP_START`.
- Inside `IN_INTERP`, `{` increments `braceDepth`; `}` decrements it (or, when `0`, pops back to `IN_STRING` and emits `INTERP_END`).

### 3. Nested generics `List<List<int>>`

In C++98, `vector<vector<int>>` was famously a **syntax error** because maximal munch lexed `>>` as a single `SHR` (right-shift) token! Modern C++, Java, C#, and Rust solve this cleanly in one of two ways:
- **Always emit two separate `>` tokens** (or let the parser inspect token adjacency / split `>>` into `>` + `>` when parsing type arguments, checking spans so `> >` with a space is rejected as a shift operator!).

### 4. The C "lexer hack" (`typedef`)

In C, `a * b;` is **grammatically ambiguous** without knowing whether `a` is a type name or a variable name:
- If `a` is a `typedef` (like `size_t`), it declares a pointer variable `b`.
- If `a` is a normal variable, it multiplies `a` by `b` and discards the result!

To keep parsing LALR(1), C compilers historically feed a table of active `typedef` names from the parser/symbol table **back into the lexer**, returning `TYPE_NAME` instead of `IDENT`. (Rust, Go, and modern languages avoid this entirely by introducing unambiguous keywords like `let`/`var` and `:` for types!)

### 5. UTF-8 and fast scanning

On UTF-8 source files, ASCII delimiters (`0x00`–`0x7F`) never appear as continuation bytes of multi-byte characters (`0x80`–`0xBF` always have the high bit set!). So the lexer can safely scan bytes at full speed for whitespace, quotes, operators, and ASCII keywords—only decoding full Unicode code points when validating non-ASCII identifiers or string escapes! Many modern lexers also keep **zero-copy slices** pointing directly into the memory-mapped source buffer, and use a sentinel `'\0'` byte (if checked carefully against EOF offset) to reduce loop bounds checks.

> [!pause] Pause and check
> Why does Python's lexer suppress `INDENT`, `DEDENT`, and `NEWLINE` tokens whenever the parenthesis/bracket nesting depth is greater than zero?

<details class="answer">
<summary>Answer</summary>

Inside `(...)`, `[...]`, or `{...}`, programmers routinely split long argument lists, dicts, and expressions across multiple lines with arbitrary visual alignment. Suppressing layout tokens while `bracketDepth > 0` lets the grammar stay simple and treats multi-line expressions identically to single-line ones.
</details>
