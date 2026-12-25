---
id: CMP-03.04
title: "Pratt parsing and precedence climbing"
level: L3
hard: false
prereqs: ["CMP-03.02"]
cues: ["Pratt parser", "top-down operator precedence", "TDOP", "nud", "led", "binding power", "precedence climbing", "infix prefix postfix", "associativity"]
---

> [!story] Tug-of-war between operators
> Imagine placing every operator in `1 + 2 * 3 ^ 4` between two numbers, and giving each operator a strength rating (**binding power**). Does `2` go with `+` on its left or `*` on its right? `*` pulls harder, so `2` swings right. To make `1 - 2 - 3` swing left instead of right, simply give each operator a *tiny* asymmetry: left pull `10`, right pull `11`! That single idea—Vaughan Pratt's 1973 algorithm—replaces ten boilerplate grammar levels with one 35-line function.

In standard recursive descent, adding a new precedence level (like C's 15 operator levels) requires writing 15 nearly identical wrapper functions that hurt both readability and speed (every literal `42` recurses through 15 function calls!). **Pratt parsing** (Top-Down Operator Precedence, TDOP) flattens all of them into a single loop.

### `nud`, `led` and binding powers

Every token can play up to two roles:
1. **`nud` (null denotation / prefix position):** nothing to its left! Examples: literals (`42`), identifiers (`x`), grouping `( expr )`, unary prefix (`-x`, `!b`).
2. **`led` (left denotation / infix or postfix position):** takes an already-parsed `left` expression! Examples: `+`, `*`, `=`, `^`, postfix `!`, function call `f(args)`, indexing `a[i]`, ternary `c ? a : b`.

Every infix operator gets a pair **`(l_bp, r_bp)`**—its left and right **binding powers** (higher binds tighter!):

| Operator | Associativity | `(l_bp, r_bp)` | Effect |
|---|---|---|---|
| `=` (assign) | Right | `(2, 1)` | `a = (b = c)` (`l_bp > r_bp`!) |
| `+`, `-` | Left | `(10, 11)` | `(a - b) - c` (`l_bp < r_bp`!) |
| `*`, `/` | Left | `(20, 21)` | `(a * b) / c` |
| `^` (power) | Right | `(31, 30)` | `a ^ (b ^ c)` (`l_bp > r_bp`!) |
| Prefix `-`, `!` | Right-unary | `(None, 40)` | `-(a * b)`? Wait: `(-a) * b` since `40 > 20`! |
| Postfix `(` / `[` | Left | `(50, None)` | `f(x)[0] + 1` binds tightest |

### The entire Pratt expression parser

```pseudo
fun parseExpr(minBp = 0):
    // 1. Prefix / atom (nud)
    tok = consume()
    if tok is INT or IDENT:
        left = Atom(tok)
    else if tok is LPAREN:
        left = parseExpr(0)
        expect(RPAREN)
    else if tok is MINUS:
        rBp = 40
        left = Unary(tok, parseExpr(rBp))
    else:
        error("Expected expression, got " + tok)

    // 2. Postfix & infix loop (led)
    loop:
        op = peek()
        if op == LPAREN:                // postfix call: f(a, b)
            if 50 < minBp: break
            consume()
            args = parseCommaArgs()
            expect(RPAREN)
            left = Call(left, args)
            continue

        (lBp, rBp) = infixBindingPower(op)
        if lBp == NONE or lBp < minBp:
            break                       // caller's operator pulls harder!
        consume()
        right = parseExpr(rBp)
        left = Binary(op, left, right)

    return left
```

### Tracing `1 - 2 - 3` vs `2 ^ 3 ^ 4`

- **`1 - 2 - 3`** with `'-' -> (10, 11)`:
  - Top call `parseExpr(0)` reads `left = 1`, sees `'-'` (`lBp = 10 >= 0`), consumes `'-'`, calls `parseExpr(rBp = 11)`.
  - Inner call reads `2`, peeks next `'-'` (`lBp = 10 < 11` → **breaks!**), returns `2`.
  - Outer builds `left = Sub(1, 2)`, loops, consumes second `'-'`, parses `3` → returns **`Sub(Sub(1, 2), 3)`**!
- **`2 ^ 3 ^ 4`** with `'^' -> (31, 30)`:
  - Outer call sees `'^'` (`lBp = 31 >= 0`), calls `parseExpr(rBp = 30)`.
  - Inner call reads `3`, peeks next `'^'` (`lBp = 31 >= 30` → **keeps going!**), parses `4`, returns `Pow(3, 4)`.
  - Outer returns **`Pow(2, Pow(3, 4))`**!

> [!why] Why compilers love recursive descent + Pratt
> Real compilers (`rustc`, `clang`, `go/parser`, `v8`, `TypeScript`, `Crafting Interpreters`) overwhelmingly pair recursive descent for declarations/statements with Pratt parsing for expressions: it handles dynamic user-defined precedence levels effortlessly, runs in strictly $O(n)$ time with zero backtracking, and stays completely readable.

> [!pause] Pause and check
> Suppose unary prefix `-` has `rBp = 25`, `*` has `(20, 21)`, and `^` has `(31, 30)`. How does `-2 ^ 3` parse?

<details class="answer">
<summary>Answer</summary>

**`-(2 ^ 3)`** (matching standard math!). After consuming `-`, the parser calls `parseExpr(25)`. It reads `2`, peeks `^` (`lBp = 31 >= 25`), so it keeps parsing `2 ^ 3` first before attaching the unary `-`.
</details>
