## The 60-second version

A **context-free grammar (CFG)** generates nested, recursive structures—like balanced parentheses, JSON documents, and programming-language syntax—by repeatedly replacing a single nonterminal variable with a string of variables and terminals ([[TOC-02.01]]).

The matching machine model is a **pushdown automaton (PDA)**: an NFA equipped with an unbounded LIFO stack. Nondeterministic PDAs recognise the exact class of **context-free languages (CFLs)**, strictly larger than regular languages ([[TOC-02.02]]). Unlike finite automata, *deterministic* PDAs are strictly weaker than nondeterministic PDAs.

Any CFG can be normalised into **Chomsky normal form (CNF)**, where every rule has the shape $A \to BC$ or $A \to a$. CNF enables the **CYK algorithm**, an $O(|G| \cdot n^3)$ dynamic programming parser that decides membership for *any* CFG ([[TOC-02.03]]). Finally, the **CFL pumping lemma** proves languages like $\{a^n b^n c^n\}$ are not context-free, and shows CFLs are *not* closed under intersection or complement ([[TOC-02.04]]).

## Use this when

**Specifying nested syntax** such as expressions, balanced delimiters, markup languages, and programming languages ([[TOC-02.01]]).

**Eliminating ambiguity** in arithmetic or control-flow grammars by introducing precedence layers and associativity rules ([[TOC-02.01]]).

**Parsing an arbitrary CFG** without hand-writing a specialised LR or recursive-descent parser, using CNF and CYK ([[TOC-02.03]]).

**Checking whether a single stack suffices.** One unbounded stack handles $\{a^n b^n\}$ and palindromes, but not three-way matching $\{a^n b^n c^n\}$ or duplicated strings $\{ww\}$ ([[TOC-02.02]], [[TOC-02.04]]).

**Not this topic:** flat lexical tokens (identifiers, numbers, keywords) are faster with finite automata ([[TOC-01]]). General computation beyond one stack requires Turing machines ([[TOC-03]]).

### Building balanced brackets

Start with an empty string. You may wrap a balanced string in parentheses or place two balanced strings side by side. Can you build a pair containing two smaller pairs?

Wrap the empty string twice in separate branches to make two individual pairs. Join them to get ()() and wrap the whole result to get (()()). The construction explains why the brackets balance. Joining preserves two complete groups, and wrapping adds exactly one opener with its matching closer around an already complete group.

## When you're stuck on a problem like this

1. **Factor nested pairs recursively.** Match outermost pairs first ($S \to aSb \mid \varepsilon$), and concatenate independent subproblems ($S \to SS$).
2. **Design a PDA around stack invariants.** Push symbols for the first half of a pattern, then pop and match them against the second half ([[TOC-02.02]]).
3. **Check for ambiguity by looking for two distinct leftmost derivations** of the same short string (like `a + b * c` or `if e1 then if e2 then s1 else s2`).
4. **Watch for cross-dependencies.** If a language enforces two separate counting equalities that overlap ($a^i b^j c^i d^j$ or $ww$), it is almost certainly not context-free—apply the CFL pumping lemma ([[TOC-02.04]]).
5. **Convert to CNF step by step** in the exact safe order: `START`, `DEL` ($\varepsilon$-rules), `UNIT` ($A \to B$), `TERM` (terminals in long rules), `BIN` (shorten length $\ge 3$ rules) ([[TOC-02.03]]).

### Three classic pitfalls

**Assuming DPDA = NPDA.** Palindromes $\{ww^R\}$ require a nondeterministic PDA to guess the midpoint; deterministic PDAs only handle languages with explicit markers like $\{wcw^R\}$.

**Forgetting non-closure under intersection.** If you intersect two CFLs—such as $\{a^n b^n c^m\}$ and $\{a^m b^n c^n\}$—you get $\{a^n b^n c^n\}$, which is *not* context-free! However, intersecting a CFL with a *regular* language always stays context-free.

**Using $\varepsilon$ removal after unit removal.** Removing $\varepsilon$-rules can create new unit rules, so always run `DEL` before `UNIT`.

## Cheat card

| concept | key fact |
|---|---|
| CFG 4-tuple | $(V, \Sigma, R, S)$ |
| ambiguity | some $w \in L(G)$ has $\ge 2$ distinct leftmost derivations / parse trees |
| PDA | NFA + unbounded stack; $L(\text{NPDA}) = \text{CFL}$ |
| DPDA vs NPDA | $\text{DCFL} \subsetneq \text{CFL}$ (e.g. $\{ww^R\} \notin \text{DCFL}$) |
| Chomsky normal form | rules $A \to BC$, $A \to a$ (and optional $S \to \varepsilon$) |
| CYK complexity | $O(|G| \cdot n^3)$ time, $O(|G| \cdot n^2)$ space |
| CFL pumping lemma | $s = uvxyz$, $|vxy| \le p$, $|vy| \ge 1$, $uv^i x y^i z \in L$ |
| closed under | $\cup, \cdot, ^*, \text{reversal}$, intersection with regular |
| NOT closed under | $\cap$, complement, set difference |

**Check you have it.** You should be able to disambiguate an expression grammar, draw a PDA for $\{a^n b^n\}$, convert a small grammar to CNF, run CYK on a 4-symbol string, and prove $\{a^n b^n c^n\}$ is not context-free.
