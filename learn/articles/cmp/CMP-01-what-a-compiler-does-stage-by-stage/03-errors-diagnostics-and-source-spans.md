---
id: CMP-01.03
title: "Errors, diagnostics and source spans"
level: L2
hard: false
prereqs: ["CMP-01.01"]
cues: ["compiler diagnostics", "source span", "error recovery", "panic mode", "synchronization token", "error cascade", "poison node", "error reporting"]
---

> [!story] A GPS that says "recalculating" instead of hanging up
> Nothing frustrates a programmer faster than a compiler printing `syntax error` with no line number—or printing 87 bogus errors caused by *one* missing closing brace on line 12. Users experience a compiler primarily through its error messages, so designing clean spans and recovery up front matters just as much as the parser itself.

### Source spans: keeping coordinates from byte zero

Every token and AST node should carry a compact **span**—a pair of byte offsets `(start, end)` into the source buffer (plus a `file_id` for multi-file builds):

```pseudo
struct Span {
    file_id: u32,
    start:   u32,   // inclusive byte offset
    end:     u32    // exclusive byte offset
}
```

Storing byte offsets rather than `(line, col)` in every AST node saves memory (8–12 bytes per node) and keeps lexing fast. When an error actually occurs, binary-search a small per-file array of **newline byte offsets** (`line_starts`) in $O(\log L)$ time to recover `(line, col)` and slice the exact source line to print with `^^^^` underlines!

### Error taxonomy by phase

Each stage catches a fundamentally different class of mistake:

| Phase | Catches | Example |
|---|---|---|
| **Lexer** | Malformed tokens | Unterminated string `"hello`, invalid character `@`, bad hex `0xZZ` |
| **Parser** | Structural / grammar errors | Missing `)` or `;`, unexpected `else`, misplaced keyword |
| **Name resolver** | Scoping / declaration errors | Undefined variable `foo`, duplicate parameter name |
| **Type checker** | Type & invariant errors | Adding `Int + String`, wrong argument count, non-exhaustive `match` |
| **Borrow / flow checker** | Control & lifetime errors | Use of uninitialised variable, missing `return`, dangling borrow |

### Error recovery without crashing or cascading

Stopping on the very first error forces a painful edit–compile loop. Yet blindly continuing leaves garbage state that spawns dozens of fake errors. Two simple strategies solve this cleanly:

1. **Panic-mode synchronisation (parser):** when an unexpected token appears, record the diagnostic, set a `panic` flag to suppress noise, and skip tokens until reaching a likely **synchronisation boundary** (`;`, `}`, `fn`, `let`, `if`, `return`, `EOF`), then resume parsing the next statement cleanly!
2. **Error / poison nodes and `ErrorType` (semantic checker):** when parsing or typing fails inside a sub-expression, return a synthetic `ErrorExpr` whose type is a special wildcard `ErrorType`. Whenever `ErrorType` meets any operator or type check downstream, **do not emit another error**—silently propagate `ErrorType`!

> [!why] Why missing-delimiter diagnostics point to the previous token
> In:
> ```text
> let x = 1 + 2
> let y = 3
> ```
> The parser only *notices* the missing `;` when it reads `let` on line 2. If it blindly underlines `let`, the user looks at the wrong line! Recording the **end span of the previous token** (`2` on line 1) places the caret right where the `;` belongs.

> [!pause] Pause and check
> Suppose `let a: Int = "oops"; let b = a + 1;`. With `ErrorType` propagation, how many errors should the compiler report, and why?

<details class="answer">
<summary>Answer</summary>

Exactly **one** error (on line 1: expected `Int`, got `String`). If `a` gets `ErrorType` (or keeps its declared `Int` type—even better here!), line 2 produces zero cascading errors.
</details>
