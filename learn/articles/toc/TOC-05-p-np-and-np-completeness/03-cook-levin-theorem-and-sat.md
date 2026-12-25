---
id: TOC-05.03
title: "Cook-Levin theorem and SAT"
level: L5
hard: true
prereqs: ["TOC-05.02", "TOC-03.01"]
cues: ["Cook-Levin theorem", "SAT NP-complete", "tableau proof", "computation history formula", "3-SAT", "Tseitin transformation", "Boolean satisfiability", "cell window start accept clauses"]
---

> [!story] Bootstrapping an entire complexity class
> Proving NP-completeness by reduction hits a chicken-and-egg problem: to prove problem $B$ is NP-complete, you need an *already known* NP-complete problem $A$ to reduce from. In 1971, Stephen Cook (and independently Leonid Levin in the Soviet Union) broke the circle by proving **Boolean satisfiability (SAT)** directly simulates *every* nondeterministic polynomial-time Turing machine.

### Boolean satisfiability (SAT)

A **Boolean formula** $\phi$ combines Boolean variables $x_1, \dots, x_m$ with $\land$ (AND), $\lor$ (OR), and $\neg$ (NOT). **SAT** is the language:

$$\text{SAT} = \{\langle \phi \rangle : \phi \text{ has a truth assignment making } \phi = \text{true}\}$$

A formula is in **conjunctive normal form (CNF)** if it is an AND of **clauses**, where each clause is an OR of **literals** ($x_i$ or $\neg x_i$). In **3-SAT**, every clause has **at most 3** (or exactly 3) literals.

### The Cook–Levin theorem

**Theorem (Cook 1971, Levin 1973).** `SAT` is NP-complete.

**Part 1: `SAT` $\in \mathbf{NP}$.** A satisfying truth assignment is a certificate of length $O(|\phi|)$, and evaluating $\phi$ takes polynomial time.

**Part 2: `SAT` is NP-hard.** Let $A \in \mathbf{NP}$ be *any* language, decided by a single-tape nondeterministic TM $N = (Q, \Sigma, \Gamma, \delta, q_0, q_{\text{acc}}, q_{\text{rej}})$ running in time $p(n) = n^k$ on inputs of length $n$. We construct a polynomial-size CNF formula $\phi_{N,w}$ that is satisfiable **if and only if** $N$ has an accepting computation history on $w$.

#### The computation tableau

Arrange an accepting computation history ([[TOC-03.01]]) into an **$m \times m$ grid (tableau)** where $m = p(n)$ (padded with blanks and repeating $q_{\text{acc}}$ after halting):

- Row $i$ ($1 \le i \le m$) represents configuration $C_{i-1}$ at time step $i - 1$.
- Every row is bracketed by `#` sentinel symbols at columns $1$ and $m$.
- Each cell holds one symbol from the finite set $C = Q \cup \Gamma \cup \{\#\}$ (the state symbol sits immediately left of the tape symbol under the head!).

Define Boolean variables $x_{i,j,s}$ for every $1 \le i, j \le m$ and every $s \in C$, intended to mean: **"cell $(i, j)$ contains symbol $s$."** Since $|C|$ is constant, there are $O(m^2) = O(n^{2k})$ variables—polynomial in $n$!

#### Four families of CNF clauses

We set $\phi = \phi_{\text{cell}} \land \phi_{\text{start}} \land \phi_{\text{move}} \land \phi_{\text{accept}}$:

1. **$\phi_{\text{cell}}$ (valid table entries):** Every cell $(i, j)$ holds **at least one** symbol ($\bigvee_{s \in C} x_{i,j,s}$) and **at most one** symbol ($\bigwedge_{s \neq t} (\neg x_{i,j,s} \lor \neg x_{i,j,t})$). Size: $O(m^2)$.
2. **$\phi_{\text{start}}$ (initial configuration):** Row 1 spells `# q_0 w_1 w_2 ... w_n ⊔ ... ⊔ #` by adding a unit clause $x_{1,j,s_j}$ for each column $j = 1 \dots m$. Size: $O(m)$.
3. **$\phi_{\text{accept}}$ (accepting state reached):** At least one cell in the tableau contains $q_{\text{acc}}$: $\bigvee_{1 \le i,j \le m} x_{i,j,q_{\text{acc}}}$. Size: $O(m^2)$.
4. **$\phi_{\text{move}}$ (local $2 \times 3$ window legality):** Crucially, Turing machine transitions are **strictly local**! Each step only modifies the state and at most two adjacent tape squares. Therefore row $i+1$ validly follows row $i$ under $\delta$ **if and only if every $2 \times 3$ window** spanning `(i..i+1, j-1..j+1)` is a *legal* window allowed by $\delta$ (or leaving unchanged symbols alone)!

For each $2 \times 3$ window position, assert the disjunction over all legal 6-symbol patterns $(a_1, a_2, a_3, a_4, a_5, a_6)$ (or equivalently, forbid every *illegal* 6-symbol pattern with a 6-literal clause $\neg x_{i,j-1,a_1} \lor \dots \lor \neg x_{i+1,j+1,a_6}$). Because $|C|$ is a fixed constant, $|C|^6$ is a **constant**! Summing over $O(m^2)$ windows gives size **$O(m^2) = O(n^{2k})$**!

*(By putting $\phi_{\text{cell}} \land \phi_{\text{start}} \land \phi_{\text{accept}}$ and $\phi_{\text{move}}$ directly in CNF, $\phi$ is even a CNF formula!)*

> [!why] Locality is the whole magic
> A single TM step can touch only the head's neighbourhood—it never teleports information across the tape in one tick. That is why checking global correctness reduces to $O(n^{2k})$ independent $2 \times 3$ local window checks!

### Reducing `CNF-SAT` $\le_P$ `3-SAT`

Any CNF clause can be converted to 3-CNF without changing satisfiability (at the cost of fresh auxiliary variables):
- Length 1 clause $(a)$: duplicate to $(a \lor a \lor a)$.
- Length 2 clause $(a \lor b)$: duplicate to $(a \lor b \lor b)$.
- Length $k \ge 4$ clause $(a_1 \lor a_2 \lor \dots \lor a_k)$: introduce $k - 3$ fresh variables $y_1, \dots, y_{k-3}$ and split into a chain:
  $$(a_1 \lor a_2 \lor y_1) \land (\neg y_1 \lor a_3 \lor y_2) \land \dots \land (\neg y_{k-3} \lor a_{k-1} \lor a_k)$$

Check: if *none* of $a_1, \dots, a_k$ is true, the first clause forces $y_1 = T$, the second forces $y_2 = T$, ..., forcing $y_{k-3} = T$, which falsifies the final clause. If *some* $a_j$ is true, set $y_1 \dots y_{j-2} = T$ and $y_{j-1} \dots y_{k-3} = F$, satisfying every clause! Therefore **`3-SAT` is NP-complete**!

*(Contrast `2-SAT`: because two-literal clauses $(\neg a \lor b)$ are implications $a \implies b$, `2-SAT` is solved in **linear time** via SCCs in the implication graph! The sharp jump from 2-SAT in $\mathbf{P}$ to 3-SAT in $\mathbf{NPC}$ is one of the cleanest thresholds in CS.)*

> [!pause] Check your understanding
> In the Cook–Levin proof, why would a non-local machine (able to flip every cell on the tape in 1 step based on all other cells) break the $2 \times 3$ window construction?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because each cell in row $i+1$ would depend on all $m$ cells of row $i$, so checking legality with a fixed-size window wouldn't work—forbidding illegal patterns would need $|C|^{m}$ clauses instead of a constant $|C|^6$!
> </details>
