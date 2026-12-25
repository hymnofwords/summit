---
id: TOC-05.02
title: "Polynomial-time reductions"
level: L4
hard: false
prereqs: ["TOC-05.01"]
cues: ["polynomial-time reduction", "Karp reduction", "many-one poly reduction", "Cook reduction", "NP-hard", "NP-complete", "NPC", "transitivity of reductions", "Ladner theorem", "NP-intermediate"]
---

> [!picture] Solving one hard puzzle unlocks all of them
> A **polynomial-time reduction** from $A$ to $B$ is a fast compiler that translates any instance of puzzle $A$ into an instance of puzzle $B$ with the exact same yes/no answer. If puzzle $B$ turns out to have a fast solver, compiling $A$ into $B$ and running $B$'s solver gives a fast solver for $A$ too.

### Polynomial-time mapping (Karp) reductions

A function $f: \Sigma^* \to \Sigma^*$ is **polynomial-time computable** if a deterministic TM halts on every input $w$ in $O(|w|^k)$ steps (for some constant $k$) leaving $f(w)$ on its tape. (Consequently, $|f(w)| = O(|w|^k)$ as well.)

Language $A$ is **polynomial-time mapping reducible** (or **Karp reducible**) to language $B$, written $A \le_P B$, if there exists a polynomial-time computable function $f$ such that for all $w \in \Sigma^*$:

$$w \in A \iff f(w) \in B$$

Three immediate properties make $\le_P$ the workhorse of complexity theory:

1. **Easy-target transfer:** If $A \le_P B$ and $B \in \mathbf{P}$, then $A \in \mathbf{P}$. (Proof: run $f(w)$ in time $O(|w|^c)$, then run $B$'s decider on $f(w)$ in time $O(|f(w)|^d) = O(|w|^{cd})$—still polynomial!)
2. **Hard-source transfer (contrapositive):** If $A \le_P B$ and $A \notin \mathbf{P}$, then $B \notin \mathbf{P}$.
3. **Transitivity:** If $A \le_P B$ and $B \le_P C$, then $A \le_P C$ (composing two polynomials yields a polynomial!).

(By contrast, a **Cook reduction** $A \le_T^P B$ allows a polynomial-time oracle machine to make *multiple* adaptive queries to $B$ and negate answers. Karp reductions are stronger and preserve $\mathbf{NP}$ vs $\mathbf{coNP}$ distinctions, so we always use Karp reductions for defining NP-completeness.)

### NP-hard and NP-complete

- A language $B$ is **NP-hard** if **every** language $A \in \mathbf{NP}$ satisfies $A \le_P B$.
- A language $B$ is **NP-complete** ($B \in \mathbf{NPC}$) if:
  1. **$B \in \mathbf{NP}$**, AND
  2. **$B$ is NP-hard**.

**The fundamental consequence:**
- If **any** NP-complete problem lies in $\mathbf{P}$, then **$\mathbf{P} = \mathbf{NP}$**!
- Conversely, if $\mathbf{P} \neq \mathbf{NP}$, then **no** NP-complete problem lies in $\mathbf{P}$.

### How to prove a new problem $C$ is NP-complete

Once we have *one* known NP-complete problem $B$ (supplied by Cook–Levin in [[TOC-05.03]]), proving any new problem $C$ is NP-complete takes just two steps:

1. **Show $C \in \mathbf{NP}$** by describing a polynomial-size certificate and a polynomial-time verifier.
2. **Show $B \le_P C$** (known NP-complete $\to$ new problem!) by giving a polynomial-time transformation $f$ and proving **both** directions:
   - *Forward:* $x \in B \implies f(x) \in C$,
   - *Backward:* $f(x) \in C \implies x \in B$ (or contrapositive $x \notin B \implies f(x) \notin C$).

By transitivity, since every $A \in \mathbf{NP}$ satisfies $A \le_P B$ and $B \le_P C$, we conclude $A \le_P C$ for all $A \in \mathbf{NP}$!

### A taste of the reduction: `3-SAT` $\le_P$ `CLIQUE`

Wait—let's see a concrete Karp reduction right now to feel how gadgets work. Given a 3-CNF formula $\phi = C_1 \land C_2 \land \dots \land C_k$ where each clause $C_i = (\ell_{i,1} \lor \ell_{i,2} \lor \ell_{i,3})$ has 3 literals, construct an undirected graph $G$ and ask for a clique of size $k$:

- **Vertices:** Create $3k$ vertices, grouped into $k$ triples (one vertex per literal occurrence in each clause).
- **Edges:** Connect two vertices $(u, v)$ if and only if:
  1. they belong to **different** triples (clauses), AND
  2. their literals are **not contradictory** (not $x$ and $\neg x$).

Check both directions:
- **Forward:** If $\phi$ is satisfiable, pick one true literal from each of the $k$ clauses. No two picked literals belong to the same clause, and no two can be contradictory (since both are true!), so those $k$ vertices form a **$k$-clique**.
- **Backward:** If $G$ has a $k$-clique, it must contain exactly one vertex per clause (no intra-clause edges) and no contradictory pair (no edges between $x$ and $\neg x$). Setting every picked literal to `true` (and remaining variables arbitrarily) satisfies all $k$ clauses!

Construction takes $O(k^2)$ time—clearly polynomial.

> [!why] Ladner's theorem: life between P and NPC
> If $\mathbf{P} \neq \mathbf{NP}$, are all problems in $\mathbf{NP}$ either in $\mathbf{P}$ or NP-complete? **No!** Ladner's theorem (1975) proves there exist **NP-intermediate** problems ($\mathbf{NPI}$) that are neither in $\mathbf{P}$ nor NP-complete. Natural candidates include **Graph Isomorphism** and **Integer Factoring** (neither has a known poly-time algorithm, nor an NP-completeness proof).

> [!pause] Check your understanding
> If you prove `MY-PROBLEM` $\le_P$ `3-SAT`, what have you shown about `MY-PROBLEM`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Only that `MY-PROBLEM` is in $\mathbf{NP}$ (since `3-SAT` $\in \mathbf{NP}$ and $\mathbf{NP}$ is closed under $\le_P$)! You have **not** shown it is NP-hard—for that, the arrow must go `3-SAT` $\le_P$ `MY-PROBLEM`.
> </details>
