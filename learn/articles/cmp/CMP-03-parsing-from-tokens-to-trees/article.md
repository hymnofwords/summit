## The 60-second version

Parsing turns a flat stream of tokens into a nested **Abstract Syntax Tree (AST)** that reflects grammatical structure, precedence, and associativity.

- **CFGs and ambiguity:** a grammar is ambiguous if one token stream has two distinct parse trees (e.g. `1 + 2 * 3` or the **dangling else**). Parse trees keep every grammar rule; **ASTs** keep only semantic structure ([[CMP-03.01]]).
- **LL(1) and recursive descent** parse top-down (leftmost derivation) using `FIRST`, `FOLLOW`, and `PREDICT` sets; you must eliminate **left recursion** and **left-factor** common prefixes ([[CMP-03.02]]).
- **LR shift-reduce parsers** (SLR, LALR(1), canonical LR(1)) parse bottom-up (reverse rightmost derivation), handling left recursion naturally and recognising strictly more languages than LL(1)—watch for **shift-reduce** and **reduce-reduce** conflicts ([[CMP-03.03]]).
- **Pratt parsing** parses prefix, infix, postfix, and mixfix expressions with arbitrary precedence and associativity in ~40 lines using `nud`/`led` and **binding powers** ([[CMP-03.04]]).
- **Beyond LL/LR:** **PEG** uses ordered choice + packrat memoisation ($O(n)$), **GLR** forks a graph-structured stack for ambiguous grammars (like C++), and **Earley** parses *any* CFG ($O(n^3)$ general, $O(n^2)$ unambiguous, $O(n)$ LR) ([[CMP-03.05]]).

## Use this when

**You are writing a real compiler parser by hand.** Combine **recursive descent** for statements/items with a **Pratt parser** for expressions—the industry-standard pairing (GCC, Clang, `rustc`, Go, V8, TypeScript) ([[CMP-03.02]], [[CMP-03.04]]).

**A recursive-descent function stack-overflows immediately without consuming a token.** Your grammar is **left-recursive** (`E -> E + T`); rewrite as a loop or Pratt parser ([[CMP-03.02]]).

**`yacc`/`bison` reports a shift-reduce conflict on `if ... then if ... else`.** That is the dangling else—bind `else` to the nearest `if` (which shift naturally does!) or require braces ([[CMP-03.01]], [[CMP-03.03]]).

**You need to parse arbitrary ambiguous grammars (natural language, C++).** Reach for GLR or Earley rather than forcing hacks into LL(1) ([[CMP-03.05]]).

**Not this topic:** tokenisation/DFAs are in [[CMP-02]]; name resolution and type checking on the AST are in [[CMP-04]].

### Which operation sits at the root?

Draw the expression 2 plus 3 times 4 as a tree. If addition sits at the root, its children are 2 and the product of 3 and 4. The answer is 14.

Put multiplication at the root instead and its left child must add 2 and 3 first. That gives 20. The root describes the operation that combines the final pieces, so the operation with tighter precedence sits deeper in the tree. Parentheses can deliberately change that shape.

## When you're stuck on a problem like this

1. **Draw both parse trees to prove ambiguity.** Never guess precedence rules—encode them in grammar strata or binding powers ([[CMP-03.01]]).
2. **Remember left- vs right-associativity.** Left recursion (`E -> E - T`) gives left-associative `(1 - 2) - 3`; right recursion (`E -> T ^ E`) gives right-associative `2 ^ (3 ^ 4)` ([[CMP-03.01]], [[CMP-03.04]]).
3. **In Pratt parsing, compare `lbp < min_bp`.** Use `(l_bp = p, r_bp = p + 1)` for left-associative, and `(l_bp = p + 1, r_bp = p)` for right-associative ([[CMP-03.04]]).
4. **Watch out for silent PEG bugs.** In PEG ordered choice `A / B`, ordering `"if" / "ifx"` matches `"if"` first and never tries `"ifx"` ([[CMP-03.05]]).

### Three small cases

**`2 - 3 - 4` parses as `2 - (3 - 4) = 3` instead of `-5`.** The recursive-descent rule called `parseExpr()` recursively on the right side instead of looping iteratively (`while op == '-'`) ([[CMP-03.02]]).

**An LALR(1) grammar produces a mysterious reduce-reduce conflict that worked in LR(1).** LALR(1) merges states with identical LR(0) cores, occasionally merging lookahead sets that kept two reductions separate ([[CMP-03.03]]).

**A grammar rule `Stmt -> Ident = Expr | Ident ( Args )` fails LL(1).** Both alternatives share the prefix `Ident`—left-factor it into `Stmt -> Ident ('=' Expr | '(' Args ')')` ([[CMP-03.02]]).

## Cheat card

| Family | Direction | Handles left recursion? | Ambiguous CFGs? | Worst-case time |
|---|---|---|---|---|
| LL(1) / Recursive descent | Top-down | No | No | $O(n)$ |
| Pratt (TDOP) | Top-down (exprs) | Yes (iteratively!) | Precedence resolves | $O(n)$ |
| SLR / LALR(1) / LR(1) | Bottom-up | Yes | No | $O(n)$ |
| PEG + Packrat | Top-down + memo | Usually no | Ordered choice hides it | $O(n)$ (high RAM) |
| GLR | Bottom-up (GSS) | Yes | Yes (parse forest) | $O(n^3)$ ($O(n)$ typical) |
| Earley | Top-down DP | Yes | Yes | $O(n^3)$ / $O(n^2)$ / $O(n)$ |

**Language hierarchy:** $\text{Regular} \subsetneq \text{LL(1)} \subsetneq \text{LR(1)} \subsetneq \text{Deterministic CFG} \subsetneq \text{CFG}$.

**The one sentence.** Match the parser to the job: recursive descent for structure, Pratt for expressions, and LR/GLR/Earley when declarative grammar generation or ambiguity handling dominates.
