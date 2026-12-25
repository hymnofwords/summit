---
id: TOC-02.03
title: "Chomsky normal form and CYK"
level: L4
hard: false
prereqs: ["TOC-02.01"]
cues: ["Chomsky normal form", "CNF", "CYK algorithm", "Cocke-Younger-Kasami", "CFG membership", "O(n^3) parsing", "unit rule elimination", "nullable variables", "binarisation"]
---

> [!story] Making wild rules behave
> Arbitrary CFGs can be messy: rules can erase variables ($A \to \varepsilon$), rename them in cycles ($A \to B \to A$), mix terminals with variables ($A \to aBcD$), or grow ten symbols wide. **Chomsky normal form (CNF)** tames every CFG into a clean binary tree format—without changing the language—unlocking a remarkably simple dynamic programming parser.

### Chomsky normal form (CNF)

A CFG is in **Chomsky normal form** if every production rule has one of the following forms:

1. $A \to BC$ (where $A, B, C \in V$ and neither $B$ nor $C$ is the start variable $S$),
2. $A \to a$ (where $A \in V$ and $a \in \Sigma$), or
3. $S \to \varepsilon$ (allowed only if $\varepsilon \in L(G)$).

Because every internal branching step replaces one variable with exactly two, any parse tree of a non-empty string $w$ of length $n$ in CNF is a **full binary tree** with $n$ leaves. It therefore has **exactly $2n - 1$ derivation steps** ($n - 1$ binary expansions and $n$ terminal steps). That bounded derivation depth immediately guarantees membership is decidable!

### Converting any CFG to CNF in five ordered steps

Apply these transformations in exact order (`START`, `DEL`, `UNIT`, `TERM`, `BIN`):

1. **START:** Add a fresh start variable $S_0$ and rule $S_0 \to S$. Now the start variable never appears on any right-hand side.
2. **DEL (remove $\varepsilon$-rules):** Find all **nullable** variables (those with $A \Rightarrow^* \varepsilon$) via fixed-point iteration. For every rule $B \to \alpha$ containing one or more nullable variables, add all versions obtained by omitting any subset of those nullable occurrences (omitting the empty right-hand side unless $B = S_0$). Then delete all $A \to \varepsilon$ rules for $A \neq S_0$.
3. **UNIT (remove unit rules):** Delete self-loops $A \to A$. Compute all unit pairs $(A, B)$ such that $A \Rightarrow^* B$ using only unit rules. For each pair $(A, B)$ and every non-unit rule $B \to \alpha$, add $A \to \alpha$. Delete all unit rules.
4. **TERM (isolate terminals):** For every rule of length $\ge 2$ containing a terminal $a$, introduce a fresh variable $U_a \to a$ and replace $a$ with $U_a$ in the rule.
5. **BIN (binarise long rules):** Replace any rule $A \to X_1 X_2 \dots X_k$ with $k \ge 3$ by a chain of binary rules using fresh variables:
   $$A \to X_1 A_1, \quad A_1 \to X_2 A_2, \quad \dots, \quad A_{k-2} \to X_{k-1} X_k$$

> [!watch] Why order matters
> Step `DEL` can turn $A \to BC$ into a unit rule $A \to B$ if $C$ is nullable; running `UNIT` afterwards cleans those up. Step `DEL` can also blow up rule count exponentially if a single rule has many nullable variables, so in practice you binarise *before* `DEL` if you want polynomial grammar size! (Standard textbook order keeps steps 1–5 conceptually crisp, and `BIN` before `DEL` keeps size polynomial in $|G|$.)

### The CYK parsing algorithm

Once $G$ is in CNF, the **Cocke–Younger–Kasami (CYK)** algorithm decides whether $w = w_1 w_2 \dots w_n$ ($n \ge 1$) belongs to $L(G)$ using bottom-up dynamic programming ([[DP-01]]).

Define the table entry `T[i][j]` (for $1 \le i \le j \le n$) as the set of variables $A \in V$ such that $A \Rightarrow^* w_i \dots w_j$:

- **Base case (length 1):** `T[i][i] = { A : (A -> w_i) in R }`.
- **Transition (length $\ell = 2 \dots n$):** For every span $[i, j]$ of length $\ell = j - i + 1$ and every split point $k$ with $i \le k < j$: if rule $A \to BC \in R$ satisfies $B \in T[i][k]$ and $C \in T[k+1][j]$, add $A$ to `T[i][j]`.
- **Answer:** $w \in L(G) \iff S \in T[1][n]$.

(For $w = \varepsilon$, simply check whether $S \to \varepsilon$ is in $R$.)

```pseudo
function cyk(G_cnf, w):
    n = length(w)
    if n == 0: return (S -> eps) in G_cnf.rules
    T = 2D table of empty sets (1..n by 1..n)
    for i from 1 to n:
        for each rule (A -> a) in G_cnf.rules:
            if a == w[i]: T[i][i].add(A)
    for len from 2 to n:
        for i from 1 to n - len + 1:
            j = i + len - 1
            for k from i to j - 1:
                for each rule (A -> B C) in G_cnf.rules:
                    if B in T[i][k] and C in T[k+1][j]:
                        T[i][j].add(A)
    return G_cnf.start in T[1][n]
```

**Complexity.** There are $O(n^2)$ spans, $O(n)$ split points per span, and $|G|$ rules checked per split, yielding **$O(|G| \cdot n^3)$ time** and **$O(|V| \cdot n^2)$ space**. Storing backpointers `(k, B, C)` inside each cell reconstructs a full parse tree (or counts parse trees, or finds a minimum-cost parse for probabilistic CFGs).

> [!pause] Check your understanding
> Given CNF grammar $S \to AB \mid BC$, $A \to BA \mid a$, $B \to CC \mid b$, $C \to AB \mid a$, trace `T[1][2]` and `T[2][3]` on string `baaba` (Wait: consider length-3 prefix `baa`: $w_1=b, w_2=a, w_3=a$). Is `baa` generated?
>
> <details class="answer">
> <summary>Show answer</summary>
> Length 1: `T[1][1]={B}`, `T[2][2]={A,C}`, `T[3][3]={A,C}`. Length 2: `T[1][2]` checks `B` + `{A,C}` $\to$ `BA` gives `{A}`; `T[2][3]` checks `{A,C}` + `{A,C}` $\to$ `CC` gives `{B}`. Length 3: `T[1][3]` splits at `k=1` (`B`+`B` $\to \emptyset$) and `k=2` (`A`+`B` $\to$ `{S}`). Since `S` is in `T[1][3]`, `baa` is in $L(G)$!
> </details>
