---
id: CMP-03.05
title: "Beyond LL and LR: PEG, GLR and Earley"
level: L4
hard: false
prereqs: ["CMP-03.02", "CMP-03.03"]
cues: ["PEG", "Parsing Expression Grammar", "ordered choice", "packrat parsing", "GLR", "graph-structured stack", "Earley parser", "chart parsing", "parser combinators", "ambiguous grammars"]
---

> [!story] When the highway ends and you need all-terrain gear
> LL(1) and LALR(1) are blazing sports cars built for clean, unambiguous highways. Occasionally you run off-road: parsing C++ (famously undecidable in pure syntax), parsing natural languages, or rapidly prototyping a domain grammar without wrestling shift-reduce conflicts. **PEG**, **GLR**, and **Earley** handle those terrains using three very different trade-offs.

### 1. PEG and Packrat parsing

A **Parsing Expression Grammar (PEG)** (Bryan Ford, 2004) looks like EBNF with one radical change: the alternation operator **`A / B`** is **ordered choice**, not unordered union!
- Try `A`. If `A` succeeds, **commit to `A` forever**—never backtrack into `B`, even if something later in the rule fails!
- As a result, **every PEG is strictly unambiguous** (even dangling else resolves naturally).
- PEGs also support **lookahead predicates** `&e` (succeeds without consuming if `e` matches) and `!e` (negative lookahead).

Naive backtracking PEG parsers can take exponential time $O(2^n)$ on nested expressions. **Packrat parsing** memoises `(rule, input_position) -> result` in a table, guaranteeing strict **$O(n)$ time** at the cost of higher memory ($O(n \cdot |R|)$ table entries).

> [!watch] Watch out: silent ordered-choice bugs
> In a PEG, writing `Keyword <- "if" / "ifdef"` silently **breaks `"ifdef"`**—`"if"` always succeeds first! Longer prefixes must come *before* shorter ones (`"ifdef" / "if"`). Standard PEGs also forbid direct/indirect left recursion (though Warth et al., 2008 showed an extension handling it).

### 2. GLR (Generalized LR)

Suppose you feed an ambiguous grammar (or C++!) into an LR table generator. Instead of rejecting a shift-reduce or reduce-reduce conflict, **GLR** (Tomita, 1985; used by **Tree-sitter** for fast incremental IDE parsing and Bison's `%glr-parser`) **forks the parser stack** and explores *all* conflicting actions in parallel!

To avoid exponential memory explosion, GLR merges identical states into a **graph-structured stack (GSS)** and combines identical sub-trees into a **Shared Packed Parse Forest (SPPF)**:
- Time complexity: **$O(n)$** on deterministic stretches, **$O(n^3)$** worst-case on wildly ambiguous grammars.
- Bonus: you can disambiguate later during semantic analysis (once types are known!)—ideal for C/C++ templates and casts.

### 3. Earley's algorithm (general CFG chart parsing)

Jay Earley (1970) devised a dynamic-programming parser that accepts **every context-free grammar**—including left recursion, right recursion, $\varepsilon$-rules, and ambiguity—with *zero* grammar preprocessing!

It builds a chart of item sets $S[0], S[1], \dots, S[n]$ where each **Earley item** `(A -> α • β, origin)` says: *"We began matching rule `A` at token index `origin`, have matched `α` through the current index `k`, and still expect `β`."* Three operations fill $S[k]$:

1. **Predictor:** if `A -> α • B γ` is in $S[k]$, add `(B -> • δ, k)` to $S[k]$ for all rules of `B`.
2. **Scanner:** if `A -> α • t γ` is in $S[k]$ and `input[k] == t`, add `(A -> α t • γ, origin)` to $S[k+1]$.
3. **Completer:** if `(B -> δ •, j)` finishes in $S[k]$, advance every waiting `(A -> α • B γ, i)` in $S[j]$ by adding `(A -> α B • γ, i)` to $S[k]$.

| Grammar class | Earley time complexity |
|---|---|
| Arbitrary (even ambiguous) CFG | $O(n^3)$ |
| Unambiguous CFG | $O(n^2)$ |
| Almost all LR($k$) / deterministic grammars | **$O(n)$** |

> [!pause] Pause and check
> Why do `Tree-sitter` (used in Neovim, VS Code, Zed) and similar IDE parsers prefer **GLR** over strict LALR(1)?

<details class="answer">
<summary>Answer</summary>

Real-world languages like C++, TypeScript, and Bash contain local ambiguities that require extra lookahead or context to resolve. GLR lets the grammar stay natural and handles temporary conflicts gracefully by forking a graph-structured stack and picking the highest-precedence or valid branch—even on partially edited, incomplete code.
</details>
