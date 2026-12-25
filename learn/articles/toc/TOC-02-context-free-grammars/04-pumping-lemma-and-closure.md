---
id: TOC-02.04
title: "Pumping lemma and closure"
level: L4
hard: true
prereqs: ["TOC-02.03", "TOC-01.04"]
cues: ["pumping lemma for context-free languages", "CFL pumping lemma", "proving not context-free", "a^n b^n c^n", "ww not context-free", "CFL closure properties", "intersection with regular language", "Ogden lemma", "decidable problems for CFG"]
---

> [!story] Two handles instead of one
> In a regular language, pumping repeats a single substring $y$ along a loop in a finite automaton. In a context-free language, a parse tree has a repeated variable $A$ generating an inner subtree $A \Rightarrow^* x$ inside a larger subtree $A \Rightarrow^* vAx$. Pumping $A$ simultaneously expands or deletes **two** flanking substrings, $v$ and $y$, in lockstep.

### The pumping lemma for context-free languages

**Theorem (CFL Pumping Lemma).** If $L$ is a context-free language, then there exists a pumping length $p \ge 1$ such that every string $s \in L$ with $|s| \ge p$ can be divided into five pieces $s = uvxyz$ satisfying:

1. $|vxy| \le p$,
2. $|vy| \ge 1$ (at least one of $v$ or $y$ is non-empty), and
3. $uv^i x y^i z \in L$ for every integer $i \ge 0$.

**Proof sketch.** Take a CNF grammar $G$ for $L$ with $|V|$ variables and set $p = 2^{|V|+1}$. A binary parse tree of height $h$ has at most $2^{h-1}$ leaves (wait: a tree with branching factor 2 and a single terminal step at the leaves has at most $2^{h-1}$ leaves, so $|s| \ge p$ forces some root-to-leaf path to have length $\ge |V| + 2$, containing at least $|V| + 1$ variable nodes). By the pigeonhole principle, among the **bottom** $|V| + 1$ variable nodes on a longest path, some variable $R$ repeats. Choose the lowest repetition: the upper $R$ spans $vxy$ and has height at most $|V| + 2$, so $|vxy| \le p$. The lower $R$ spans $x$. Because CNF has no unit or $\varepsilon$-rules below $S$, $|vy| \ge 1$. Repeating or deleting the $R$-to-$R$ subtree gives $uv^i x y^i z \in L$ for all $i \ge 0$.

### Worked proof: $L = \{a^n b^n c^n : n \ge 0\}$ is not context-free

Assume $L$ is context-free with pumping length $p$. Choose $s = a^p b^p c^p \in L$ (clearly $|s| = 3p \ge p$). Consider any split $s = uvxyz$ with $|vxy| \le p$ and $|vy| \ge 1$.

Because $|vxy| \le p$, the substring $vxy$ **cannot contain all three symbols** `a`, `b`, and `c` (there are $p$ `b`s separating the `a`s from the `c`s). Thus:

- **Case 1:** $v$ and $y$ each contain only a single type of symbol. Pumping to $i = 2$ increases the counts of at most two symbol types, leaving at least one count stuck at $p$. So $uv^2 x y^2 z \notin L$.
- **Case 2:** Either $v$ or $y$ contains two different types of symbols (say `ab`). Then pumping to $i = 2$ repeats `ab`, producing `...abab...`, which violates the required order $a^* b^* c^*$. So $uv^2 x y^2 z \notin L$.

In every case we reach a contradiction. Therefore $\{a^n b^n c^n : n \ge 0\}$ is not context-free.

#### Another classic: $L = \{ww : w \in \{0,1\}^*\}$ is not context-free

Pick $s = 0^p 1^p 0^p 1^p \in L$. Since $|vxy| \le p$, the window $vxy$ fits within at most two adjacent blocks of identical characters:
- If $vxy$ stays in the first half ($0^p 1^p$), pumping $i = 0$ removes symbols from the first half without changing the second half; careful case checking across the boundary (middle $1^p 0^p$) also breaks the exact match between the two halves!

### Closure properties of CFLs

| operation | closed? | proof idea |
|---|---|---|
| union $L_1 \cup L_2$ | **Yes** | new start $S \to S_1 \mid S_2$ |
| concatenation $L_1 L_2$ | **Yes** | new start $S \to S_1 S_2$ |
| Kleene star $L^*$ | **Yes** | $S \to S_1 S \mid \varepsilon$ |
| reversal $L^R$ | **Yes** | reverse right-hand side of every rule |
| **intersection with regular** $L \cap R$ | **Yes** | product of NPDA for $L$ and DFA for $R$ |
| **intersection** $L_1 \cap L_2$ | **No** | $\{a^n b^n c^m\} \cap \{a^m b^n c^n\} = \{a^n b^n c^n\}$ |
| **complement** $\overline{L}$ | **No** | by De Morgan: $L_1 \cap L_2 = \overline{\overline{L_1} \cup \overline{L_2}}$ |

> [!why] Combining closure with pumping makes proofs easier
> To show $L = \{w \in \{a,b,c\}^* : \#a(w) = \#b(w) = \#c(w)\}$ is not context-free, simply intersect $L$ with the regular language $a^* b^* c^*$. If $L$ were context-free, $L \cap a^* b^* c^* = \{a^n b^n c^n\}$ would also be context-free—contradiction!

### Decidable vs undecidable questions for CFGs

Several useful questions about CFGs have efficient algorithms:
- **Membership** ($w \in L(G)$?): decidable in $O(|G| \cdot n^3)$ via CYK ([[TOC-02.03]]).
- **Emptiness** ($L(G) = \emptyset$?): decidable in linear time by marking generating variables bottom-up and checking if $S$ is marked.
- **Finiteness** ($|L(G)| < \infty$?): decidable by removing useless variables and checking for cycles in the remaining dependency graph.

However, **universality** ($L(G) = \Sigma^*$), **equivalence** ($L(G_1) = L(G_2)$), and **ambiguity** are all *undecidable*—a glimpse of the boundary explored in [[TOC-04]].

> [!pause] Check your understanding
> Can you prove $\{a^n b^n c^n\}$ is not context-free using *only* the fact that $\{a^n b^n c^n\}$ equals the intersection of two CFLs?
>
> <details class="answer">
> <summary>Show answer</summary>
> No—that shows the *reverse*: once we prove $\{a^n b^n c^n\}$ is not a CFL (via the pumping lemma), the fact that it equals $\{a^n b^n c^m\} \cap \{a^m b^n c^n\}$ proves CFLs are not closed under intersection!
> </details>
