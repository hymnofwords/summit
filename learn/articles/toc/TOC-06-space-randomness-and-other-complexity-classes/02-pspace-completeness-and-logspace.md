---
id: TOC-06.02
title: "PSPACE-completeness and logspace"
level: L5
hard: true
prereqs: ["TOC-06.01", "TOC-05.02"]
cues: ["PSPACE-complete", "TQBF", "QBF", "alternating quantifiers", "two-player games", "logspace L", "NL-complete", "Immerman-Szelepcsenyi", "NL = coNL", "inductive counting", "Reingold theorem"]
---

> [!story] From puzzles to two-player games
> An $\mathbf{NP}$ problem asks a single existential question: *"Does there **exist** a move sequence that solves this Sudoku?"* A **$\mathbf{PSPACE}$** problem lets quantifiers alternate arbitrarily: *"Does there **exist** a move for White such that for **all** replies by Black, there **exists** a move for White, ..., so White wins?"*

### TQBF: the canonical PSPACE-complete problem

A **quantified Boolean formula (QBF)** places $\exists x_i$ and $\forall x_i$ quantifiers in front of a Boolean formula $\phi(x_1, \dots, x_m)$:

$$\Psi = Q_1 x_1\, Q_2 x_2\, \dots\, Q_m x_m\; \phi(x_1, \dots, x_m), \qquad Q_i \in \{\exists, \forall\}$$

Define **$\text{TQBF} = \{\langle \Psi \rangle : \Psi \text{ is a true fully quantified Boolean formula}\}$**.

A language $B$ is **PSPACE-complete** if $B \in \mathbf{PSPACE}$ and every $A \in \mathbf{PSPACE}$ satisfies $A \le_P B$.

**Theorem (Stockmeyer–Meyer).** `TQBF` is PSPACE-complete.

- **`TQBF` $\in \mathbf{PSPACE}$:** Recursively evaluate the outermost quantifier! For $\exists x\, \psi(x)$, try $x = 0$ then reuse the same space for $x = 1$ (true if either holds). For $\forall x\, \psi(x)$, require both. Recursion depth is $m$ (number of variables), each frame stores 1 bit, so total space is $O(m + |\Psi|)$!
- **`TQBF` is PSPACE-hard:** Mirror Savitch's `CANYIELD` trick! For any machine $M$ using $f(n)$ space, write a polynomial-size QBF $\phi_{c_1, c_2, t}$ asserting $c_1$ reaches $c_2$ in $\le 2^k$ steps:
  $$\phi_k(c_1, c_2) \equiv \exists c_{\text{mid}}\; \forall (u, v) \in \{(c_1, c_{\text{mid}}), (c_{\text{mid}}, c_2)\}\; \phi_{k-1}(u, v)$$
  Notice the **universal quantifier trick**! If you wrote $\phi_{k-1}(c_1, c_{\text{mid}}) \land \phi_{k-1}(c_{\text{mid}}, c_2)$ directly, the formula size would *double* at each level, blowing up to $2^k$! By factoring both subcalls under a single $\forall (u, v)$ (easily encoded with an auxiliary selector bit), the formula size grows only **linearly** per level—staying $O(f(n)^2)$!

Other PSPACE-complete problems include the **Formula Game**, **Generalised Geography** (and bounded versions of **Chess**, **Go**, and **Checkers**), and **NFA Universality** ($\{\langle N \rangle : L(N) = \Sigma^*\}$).

### Logspace: $\mathbf{L}$ and $\mathbf{NL}$

Drop the work tape down to $O(\log n)$ bits—just enough to store a constant number of pointers/counters into the read-only input of length $n$:

- **$\mathbf{L} = \mathbf{SPACE}(\log n)$**: deterministic logspace (e.g., palindrome checking, comparing two integers, adding two binary numbers, and **undirected** graph reachability `USTCON` by Reingold's 2004 theorem).
- **$\mathbf{NL} = \mathbf{NSPACE}(\log n)$**: nondeterministic logspace (e.g., directed graph reachability **`PATH`**—guess the next vertex at each step while keeping only the current vertex index and step counter!).

To define $\mathbf{NL}$-completeness without letting the reduction itself solve the problem, we use **logspace reductions** ($A \le_L B$): a deterministic transducer running in $O(\log n)$ work space that streams output bits to a write-only output tape. Under $\le_L$, directed **`PATH`** (and **`2-SAT`**) are **$\mathbf{NL}$-complete**!

### The Immerman–Szelepcsényi theorem: $\mathbf{NL} = \mathbf{coNL}$

For a long time, researchers assumed directed *non-reachability* ($\overline{\text{PATH}}$: proving **no** path exists from $s$ to $t$) could not be done in $\mathbf{NL}$. In 1987, Neil Immerman and Róbert Szelepcsényi independently stunned complexity theory with **inductive counting**, proving:

$$\mathbf{NL} = \mathbf{coNL}$$

**Proof idea for $\overline{\text{PATH}} \in \mathbf{NL}$.** Let $R_i$ be the set of vertices reachable from $s$ in at most $i$ steps, and let $r_i = |R_i|$.
1. Trivially $r_0 = 1$ (just $\{s\}$).
2. **Given $r_i$, compute $r_{i+1}$ nondeterministically:** Initialize `count = 0`. Loop over every vertex $v \in V$. To verify whether $v \in R_{i+1}$, nondeterministically verify either $v \in R_i$ or there is an edge $u \to v$ with $u \in R_i$. Wait—what if we accidentally guess "no path" when one exists? To *prove* $v \notin R_{i+1}$, loop over all vertices $u \in V$, nondeterministically guess paths to **exactly $r_i$ distinct vertices** from $s$ in $\le i$ steps (checking we reach the count $r_i$; if we fall short, reject this branch!), and verify none of them equals $v$ or has an edge to $v$!
3. Once we know $r_{n-1}$, certify $t \notin R_{n-1}$ the exact same way: guess paths to $r_{n-1}$ distinct reachable vertices and verify none of them is $t$.

Total work memory holds only a constant number of vertex indices and counters: **$O(\log n)$ bits**! (By contrast, whether $\mathbf{NP} = \mathbf{coNP}$ remains wide open—inductive counting fails when there are $2^n$ configurations because the counter needs $n$ bits instead of $\log n$.)

> [!pause] Check your understanding
> Why can't we use polynomial-time reductions to define $\mathbf{NL}$-completeness?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because $\mathbf{NL} \subseteq \mathbf{P}$! A polynomial-time reduction could solve *every* problem in $\mathbf{NL}$ outright and output a trivial constant yes/no instance of any non-trivial target language, making every language in $\mathbf{NL}$ vacuously "$\mathbf{NL}$-complete".
> </details>
