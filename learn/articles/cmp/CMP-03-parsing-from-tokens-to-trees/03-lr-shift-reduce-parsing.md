---
id: CMP-03.03
title: "LR shift-reduce parsing"
level: L4
hard: true
prereqs: ["CMP-03.01"]
cues: ["LR parsing", "shift-reduce parsing", "handle", "LR(0) items", "SLR", "LALR(1)", "canonical LR(1)", "shift-reduce conflict", "reduce-reduce conflict", "ACTION GOTO table"]
---

> [!story] Assembling jigsaw edges on a stack until a rule clicks
> Instead of predicting from the top down what a sentence *will* be before reading it, an **LR parser** reads tokens onto a stack (**shift**) until the top few items match the right-hand side of a grammar rule (**a handle**), then snaps them together into that rule's non-terminal (**reduce**). Because it waits to *see* the entire right-hand side before committing, it handles left recursion effortlessly and recognises a vastly larger family of grammars than LL(1).

**LR(k)** means: scan **L**eft-to-right, construct a **R**ightmost derivation *in reverse*, using **k** tokens of lookahead.

### The shift-reduce engine

An LR parser uses one **state stack** and two precomputed tables:
- **`ACTION[state, lookahead]`** yields one of:
  - **`shift s`**: push token and new state `s`, advance input.
  - **`reduce A -> β`**: pop `|β|` states, inspect exposed state `t`, push `GOTO[t, A]`.
  - **`accept`**: valid program (stack holds start symbol and lookahead is EOF `$`).
  - **`error`**: syntax error.
- **`GOTO[state, A]`**: transition state after reducing non-terminal `A`.

Execution runs in strictly **$O(n)$** time—each token is shifted once and each AST node is reduced once!

### LR(0) items, `closure` and `goto`

An **LR(0) item** is a production with a dot `•` showing how much of its right-hand side we have already seen on the stack:

```text
E -> E • '+' T     (seen E; expecting '+' then T next)
E -> E '+' T •     (complete item — ready to reduce E -> E + T!)
```

A parser state is a set of items representing *all* rules we might currently be halfway through:
- **`closure(I)`:** whenever the dot sits before a non-terminal (`A -> α • B γ`), add `B -> • δ` for every rule of `B`.
- **`goto(I, X)`:** advance the dot past symbol `X` in all items matching `• X`, then take `closure`.

### SLR(1) vs LALR(1) vs Canonical LR(1)

When a state contains *both* a shift item and a complete item (or two complete items), lookahead decides which action to take. The three LR(1) table-building methods differ only in how accurately they compute that lookahead:

| Algorithm | Lookahead stored per item | States (typical C grammar) | Power |
|---|---|---|---|
| **LR(0)** | None (blind reduce) | ~few hundred | Weakest (rarely practical alone) |
| **SLR(1)** | Global `FOLLOW(A)` | Same as LR(0) | Easy to build; misses local context |
| **LALR(1)** (`yacc`/`bison`) | Exact LR(1) lookaheads merged across states with the same LR(0) core | Same as LR(0)! (~200–1,000) | Nearly full LR(1); occasional reduce-reduce merges |
| **Canonical LR(1)** | Exact `(item, lookahead)` pairs per state | 5–10× larger (~2,000–10,000) | Strongest deterministic 1-lookahead parser |

### Shift-reduce and reduce-reduce conflicts

A conflict means two legal actions compete in the same `ACTION[state, token]` cell:

1. **Shift-reduce conflict:** the parser can either keep shifting the next token *or* immediately reduce what is on the stack. Classic examples:
   - **Dangling else:** on lookahead `else`, shift attaches `else` to the inner `if` (the desired default!).
   - **Precedence (`E + E •` with lookahead `*`):** shifting `*` gives `*` higher precedence than `+`!
2. **Reduce-reduce conflict:** two *different* complete rules match the top of the stack for the same lookahead (e.g. `Stmt -> Expr` vs `Stmt -> Ident` when seeing `;`). Usually indicates a genuine design flaw or ambiguity in the grammar that must be rewritten.

> [!why] Why LALR(1) was invented in 1969
> In 1970s RAM budgets, canonical LR(1) tables for languages like C or Pascal were far too large to fit in memory. Frank DeRemer noticed that merging LR(1) states sharing the same LR(0) dot-positions slashes table size by ~10× while almost never creating a new shift-reduce conflict—though it can rarely merge lookaheads into a **mystery reduce-reduce conflict** (IELR(1) solves this cleanly in modern Bison).

> [!pause] Pause and check
> Suppose an LR parser stack contains `E + E` with lookahead `*`. To give `*` higher precedence than `+`, should `ACTION[state, '*']` **shift** or **reduce**?

<details class="answer">
<summary>Answer</summary>

**Shift**. Shifting pushes `*` onto the stack so the upcoming `E * E` is reduced *first* into a sub-tree before the enclosing `E + (E * E)` is reduced.
</details>
