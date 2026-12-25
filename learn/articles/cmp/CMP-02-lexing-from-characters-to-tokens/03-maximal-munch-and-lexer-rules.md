---
id: CMP-02.03
title: "Maximal munch and lexer disambiguation"
level: L2
hard: false
prereqs: ["CMP-02.01"]
cues: ["maximal munch", "longest match", "rule priority", "keyword recognition", "trie", "perfect hash", "lookahead", "rollback", "quadratic lexing"]
---

> [!story] Ordering at the deli counter
> If your rules say `=` is `ASSIGN`, `==` is `EQ`, `if` is `IF`, and `[a-z]+` is `IDENT`, what should the input `iff == 1` produce? You obviously want `IDENT("iff")`, `EQ`, `INT(1)`—not `IF`, `IDENT("f")`, `ASSIGN`, `ASSIGN`, `INT(1)`. Two tiny universal rules decide every ambiguous split instantly.

### The two golden rules of lexing

1. **Maximal munch (longest match):** always consume the **longest** prefix starting at the current position that matches *any* token rule.
   - `==` beats `=` (length 2 > length 1).
   - `iff` beats `if` (length 3 > length 2).
   - `123.45` beats `123` (length 6 > length 3).
2. **Rule priority (tie-breaker):** when two rules match the *exact same* longest prefix, pick the rule listed **first**.
   - On `if`, both `IF` and `IDENT` match length 2 → `IF` wins because keywords take priority over identifiers.

### Implementing maximal munch without quadratic blow-up

Suppose your token rules include:
- Rule A: `a` (1 char)
- Rule B: `a(b+)(c)` (ends in `c`)

Now feed the lexer `abbbbbbbbbb` (missing the final `c`!). A DFA walks forward through `a` (accepts Rule A! Record `lastAccept = (pos=1, kind=A)`), then keeps reading `b`, `b`, `b`, ... hoping a `c` shows up. At EOF it hits a dead state, **rewinds** to `lastAccept.pos`, emits `A`, and resumes at `pos=1`!

```pseudo
lastAcceptPos  = -1
lastAcceptKind = NONE
state = dfa.start
pos   = startPos

while pos < len(input):
    nextState = dfa.trans[state, input[pos]]
    if nextState == DEAD:
        break
    state = nextState
    pos   = pos + 1
    if state.isAccepting:
        lastAcceptPos  = pos
        lastAcceptKind = state.tokenKind

if lastAcceptPos == -1:
    reportLexError(startPos)
else:
    emit(lastAcceptKind, input[startPos .. lastAcceptPos])
    cursor = lastAcceptPos    // roll back to last valid accepting position!
```

> [!watch] Watch out: worst-case $O(n^2)$ rollback!
> If the next character starts `b` and fails again after scanning 10,000 characters, naive maximal munch can become $O(n^2)$ (famous classic example: `a | ab*c` on `abbb...b`). Real language tokens avoid arbitrary-length dead prefixes—so in practice lexers rewind at most 1–2 characters (like `1..10` seeing two dots after `1`), or track failed `(pos, state)` pairs (Reps, 1998) to restore $O(n)$.

### Recognising keywords cleanly

Instead of bloating a DFA with 50 keyword branches, almost every hand-written lexer follows one rule:
1. Scan the full identifier `[a-zA-Z_][a-zA-Z0-9_]*` in one tight loop.
2. Look up the resulting slice in a **keyword table**:
   - **Length-switch + trie** (used in `rustc`, V8, Crafting Interpreters): switch on first char and length, compare remaining bytes inline—zero hashing overhead!
   - **Perfect hash table** (`gperf`, phf): guaranteed 1-probe collision-free lookup for the fixed keyword set.
   - **Hash map**: simplest to write, fast enough for most compilers.

Note that some modern languages introduce **contextual keywords** (like `async`, `get`, `set`, `yield`, `match` in C# / JS / Python 3.10): they lex as ordinary `IDENT` tokens and are only treated as keywords in specific parser positions, avoiding breaking older code that used them as variable names!

> [!pause] Pause and check
> Suppose a lexer emits tokens for `a+++b` under maximal munch with tokens `+`, `++`, and `IDENT`. What exact token stream does it emit (and notice how C parses it)?

<details class="answer">
<summary>Answer</summary>

`[IDENT("a"), PLUSPLUS, PLUS, IDENT("b")]`. At the first `+`, maximal munch takes `++` (length 2 > 1), leaving one `+` before `b`. (C rejects `a++ + b` only if `a++` fails—actually `(a++) + b` is valid in C, while `a+++++b` fails because `(a++)++` tries to increment an r-value!)
</details>
