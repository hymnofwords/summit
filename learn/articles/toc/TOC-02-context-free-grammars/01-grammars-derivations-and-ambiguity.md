---
id: TOC-02.01
title: "Grammars, derivations and ambiguity"
level: L3
hard: false
prereqs: ["TOC-01"]
cues: ["context-free grammar", "CFG", "derivation", "leftmost derivation", "parse tree", "ambiguity", "inherent ambiguity", "operator precedence", "dangling else", "BNF"]
---

> [!story] The missing bracket problem
> Try writing a regular expression that matches arbitrarily nested parentheses: `()`, `(())`, `((()()))`, and so on. By the pumping lemma ([[TOC-01.04]]), no finite automaton can do it—it runs out of states as soon as nesting depth exceeds its state count. Yet a single line of grammar captures it completely: `S -> (S)S | ε`.

A **context-free grammar (CFG)** generates strings by recursive rewriting rules. Unlike regular languages, CFGs can express nested dependencies of arbitrary depth, making them the standard formalism for programming-language syntax, markup, and algebraic expressions (often written in Backus-Naur Form, BNF).

![Chomsky hierarchy concentric ovals showing Regular inside Context-Free, Context-Sensitive, Decidable, and RE](img/overview.svg)

### Formal definition

A CFG is a 4-tuple $G = (V, \Sigma, R, S)$ where:

- $V$ is a finite set of **variables** (nonterminals).
- $\Sigma$ is a finite set of **terminals**, disjoint from $V$.
- $R \subseteq V \times (V \cup \Sigma)^*$ is a finite set of **production rules**, written $A \to \alpha$. They are called "context-free" because $A$ may be replaced by $\alpha$ regardless of what surrounds $A$.
- $S \in V$ is the **start variable**.

If $uAv \in (V \cup \Sigma)^*$ and $A \to w \in R$, we say $uAv$ **yields** $uwv$ in one step, written $uAv \Rightarrow uwv$. The reflexive transitive closure $\Rightarrow^*$ denotes zero or more derivation steps. The **language** of $G$ is:

$$L(G) = \{w \in \Sigma^* : S \Rightarrow^* w\}$$

Every regular language is context-free: turn each DFA transition $\delta(q, a) = r$ into $q \to a r$, and each accepting state $f \in F$ into $f \to \varepsilon$. That produces a **right-linear grammar**.

### Derivations and parse trees

A **parse tree** displays a derivation hierarchically: the root is $S$, internal nodes are variables whose children spell the right-hand side of the applied rule, and leaves left-to-right spell the derived terminal string.

Different sequences of rewriting steps can produce the exact same parse tree. To make derivations canonical, a **leftmost derivation** always expands the leftmost remaining variable; a **rightmost derivation** always expands the rightmost variable. Parse trees are in exact one-to-one correspondence with leftmost derivations (and with rightmost derivations).

### Ambiguity and fixing it

A grammar $G$ is **ambiguous** if some string $w \in L(G)$ has **two or more distinct parse trees** (equivalently, two distinct leftmost derivations).

Consider the naive arithmetic grammar:

```text
E -> E + E | E * E | (E) | id
```

The string `id + id * id` has two parse trees: `(id + id) * id` and `id + (id * id)`. For a compiler, that is fatal—both trees yield different arithmetic values!

To enforce **precedence** (`*` binds tighter than `+`) and **left-associativity** (`a - b - c` parses as `(a - b) - c`), stratify the grammar into one variable per precedence level:

```text
E -> E + T | T
T -> T * F | F
F -> (E) | id
```

Now `id + id * id` has a unique parse tree where `T -> T * F` sits strictly below `E -> E + T`. Similarly, left-recursion `E -> E + T` guarantees left-associativity, while right-recursion (e.g. `P -> F ^ P | F`) encodes right-associativity for exponentiation.

Another classic example is the **dangling else**: `if c1 then if c2 then s1 else s2`. An ambiguous grammar lets `else s2` attach to either `if`. Compilers fix this either in the grammar (splitting statements into `Matched` vs `Unmatched`) or by specifying a shift-preferring rule that attaches `else` to the nearest enclosing `if`.

> [!watch] Inherent ambiguity
> Sometimes ambiguity is a flaw in the grammar and can be rewritten away. Occasionally, it is unavoidable: a CFL is **inherently ambiguous** if *every* CFG generating it is ambiguous. The classic example is $L = \{a^i b^j c^k : i = j \text{ or } j = k\}$, because strings of the form $a^n b^n c^n$ must be derivable via two fundamentally incompatible groupings.

> [!pause] Check your understanding
> Write an unambiguous CFG for all balanced parenthesis strings over `(` and `)`.
>
> <details class="answer">
> <summary>Show answer</summary>
> `S -> (S)S | ε`. Every non-empty balanced string begins with `(`, has a unique matching `)`, contains a balanced substring inside, and is followed by a balanced remainder. Because both splits are uniquely determined by the prefix balance counter returning to 0, there is exactly one parse tree for every string. (By contrast, `S -> SS | (S) | ε` is ambiguous because `()()` can be split in multiple ways.)
> </details>
