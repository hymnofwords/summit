---
id: CMP-04.01
title: "Symbol tables and name resolution"
level: L2
hard: false
prereqs: ["CMP-03.01", "PL-03.02"]
cues: ["symbol table", "name resolution", "cactus stack", "scoped hash map", "namespaces", "two-pass resolution", "forward declaration", "shadowing", "SymbolId"]
---

> [!story] Giving every employee a unique badge number
> If two people in a company are both named "Sam," telling a clerk "send this check to Sam" risks paying the wrong person. HR solves this on day one by issuing unique badge IDs (`#1042` and `#2089`). Name resolution does the same thing for an AST: it walks every scope once and stamps every identifier with its unique **`SymbolId`**, so later passes never touch variable-name strings again.

![Scoped symbol table cactus stack of nested lexical blocks alongside bottom-up AST type annotation pass](img/overview.svg)

### Scoped symbol tables

To model lexical blocks (`{ ... }`), a **symbol table** stores bindings layered by scope:

1. **Stack of hash maps** (simplest): push a new empty map on entering `{`, insert declarations into the top map (flagging duplicate names *within the same map*), search from top to bottom on lookup, and pop on exiting `}`.
   - Shadowing works automatically: an inner map hides an outer binding without deleting it.
2. **Parent-pointer tree (cactus stack / spaghetti stack):** when you must keep *all* scopes alive simultaneously (for incremental type checking, closures, LSP autocompletion, or parallel compilation of functions), each scope stores `{ bindings: Map, parent: ScopeId }`. Scopes are never popped or overwritten!
3. **Namespaces:** many languages keep *separate* lookup tables per syntactic role—e.g. C separates tags (`struct Foo`), ordinary identifiers (`Foo`), and `goto` labels; Rust separates the **type namespace**, **value namespace**, and **macro namespace**.

```pseudo
struct Scope {
    parent:   Option<ScopeId>,
    bindings: Map<InternedString, SymbolId>
}

fun resolve(scopeId, name):
    cur = scopeId
    while cur != NONE:
        if name in scopes[cur].bindings:
            return scopes[cur].bindings[name]
        cur = scopes[cur].parent
    error("Undefined identifier: " + name)
```

### Forward references and two-pass resolution

In single-pass languages like C, calling a function defined later in the same file fails unless you write a forward prototype (`void foo(int);`). Modern languages (Rust, Go, Java, C#, TypeScript) allow **arbitrary declaration order** at module/class scope—supporting mutually recursive types (`Node` contains `Edge`, `Edge` contains `Node`) and functions (`isEven` calls `isOdd`).

The fix is **two-pass (or multi-pass) name resolution**:
- **Pass 1 (collection / declaration pass):** walk only top-level headers (`struct`, `enum`, `fn`, `type`, `import`) and insert their names and fresh `SymbolId`s into the module scope—do *not* inspect function bodies yet!
- **Pass 2 (body resolution pass):** resolve type annotations, struct field types, and function bodies against the populated module scope.

(For local `let` statements inside a function body, order *does* matter: resolve the RHS `e` **before** inserting `x` into the local block scope so `let x = x + 1;` binds the outer `x` on the right and shadows it only afterwards!)

### What lives inside a `Symbol` record?

- Unique `SymbolId` (integer index into a flat `Vec<Symbol>`)
- Name & definition `Span` (for "jump to definition" and error reporting!)
- Kind (`LocalVar`, `Param`, `Function`, `Type`, `Field`, `Const`)
- Resolved type (filled in during type checking)
- Mutability flag (`let` vs `let mut`) and visibility (`pub` vs private)
- Storage metadata (stack offset, register, or static label—filled in during lowering/codegen)

> [!pause] Pause and check
> Why does an IDE language server (like `rust-analyzer` or `tsserver`) keep a **cactus stack** of scopes rather than popping and discarding each block's hash map after parsing?

<details class="answer">
<summary>Answer</summary>

An IDE must answer queries ("go to definition", "autocomplete", "hover type") at *any* cursor position inside the file at any time. A cactus stack preserves every inner block scope's bindings permanently along parent pointers instead of destroying them on exit.
</details>
