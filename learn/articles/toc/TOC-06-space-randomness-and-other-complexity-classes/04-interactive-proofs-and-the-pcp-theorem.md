---
id: TOC-06.04
title: "Interactive proofs and the PCP theorem"
level: L6
hard: true
prereqs: ["TOC-06.02", "TOC-06.03"]
cues: ["interactive proof", "IP = PSPACE", "Arthur-Merlin", "graph non-isomorphism", "sum-check protocol", "zero-knowledge proof", "PCP theorem", "probabilistically checkable proof", "hardness of approximation", "BQP"]
---

> [!story] The blindfolded verifier and the magician
> You suspect two graphs $G_1$ and $G_2$ are **not** isomorphic, yet checking every permutation takes $n!$ time. How can an all-powerful wizard **Merlin** convince skeptical, coin-flipping **Arthur** that $G_1 \not\cong G_2$ without writing down all $n!$ permutations? Arthur secretly picks one graph $G_b$ ($b \in \{1, 2\}$), randomly permutes its vertex labels to get $H$, and sends $H$ to Merlin. If $G_1 \not\cong G_2$, Merlin can always tell which graph Arthur started from. If $G_1 \cong G_2$, even an omnipotent Merlin can only guess $b$ with probability $1/2$! Repeat 100 times and Arthur's error drops to $2^{-100}$.

Replacing static NP certificates with **interaction** and **randomness** triggered one of the greatest surprises in modern complexity theory.

### Interactive proofs ($\mathbf{IP}$)

An **interactive proof system** pairs an all-powerful (computationally unbounded, possibly dishonest) **Prover** $P$ with a probabilistic polynomial-time **Verifier** $V$. They exchange polynomially many messages back and forth, after which $V$ accepts or rejects. Language $L \in \mathbf{IP}$ if:

1. **Completeness:** If $x \in L$, there exists an honest prover $P$ such that $\Pr[V \leftrightarrow P \text{ accepts } x] \ge 2/3$.
2. **Soundness:** If $x \notin L$, then for **every** cheating prover $P^*$, $\Pr[V \leftrightarrow P^* \text{ accepts } x] \le 1/3$.

Notice $\mathbf{NP}$ is the special case of $\mathbf{IP}$ with 1 message (prover $\to$ verifier) and zero randomness! Adding interaction and coin flips explodes the power all the way to $\mathbf{PSPACE}$:

**Theorem (Lund–Fortnow–Karloff–Nisan & Shamir, 1990).**

$$\mathbf{IP} = \mathbf{PSPACE}$$

**Proof sketch (arithmetisation + sum-check protocol).** To prove a QBF $\Psi$ is true, convert Boolean logic into polynomials over a large finite field $\mathbb{F}_p$:
- $\neg x \mapsto 1 - x$,
- $x \land y \mapsto x \cdot y$,
- $x \lor y \mapsto 1 - (1-x)(1-y)$,
- $\exists x \mapsto \sum_{x \in \{0,1\}}$, $\quad \forall x \mapsto \prod_{x \in \{0,1\}}$.

(Insert degree-reduction operators $R_x$ so intermediate polynomial degrees stay polynomial.) Then verifying $\Psi$ reduces to proving a multivariate polynomial sum $\sum_{x_1,\dots,x_m \in \{0,1\}} g(x_1, \dots, x_m) = K$. In the **sum-check protocol**, the prover sends the univariate polynomial $s_1(x_1) = \sum_{x_2,\dots,x_m} g(x_1, x_2, \dots, x_m)$: the verifier checks $s_1(0) + s_1(1) = K$, picks a **random** challenge $r_1 \in \mathbb{F}_p$, and recursively asks the prover to prove $\sum_{x_2,\dots,x_m} g(r_1, x_2, \dots, x_m) = s_1(r_1)$. At the end, the verifier evaluates $g(r_1, \dots, r_m)$ itself! If the prover ever lies about a low-degree polynomial, by the Schwartz–Zippel lemma the random challenge catches the lie with overwhelming probability.

*(Remarkably, the Graph Non-Isomorphism trick above also exemplifies **zero-knowledge proofs**: Arthur becomes convinced without learning *anything* about why the graphs differ—a cornerstone of modern cryptography!)*

### The PCP theorem and hardness of approximation

Instead of reading an entire NP proof from start to finish, what if a probabilistic verifier flips $r(n)$ random coins and reads only **$q(n)$ bits** of a (suitably encoded) proof? Define $\mathbf{PCP}(r(n), q(n))$ as languages checkable with $O(r(n))$ random bits and $O(q(n))$ proof queries (completeness 1, soundness $\le 1/2$).

**The PCP Theorem (Arora–Lund–Motwani–Sudan–Szegedy, 1992; Dinur 2005).**

$$\mathbf{NP} = \mathbf{PCP}(\log n, 1)$$

Every mathematical proof in $\mathbf{NP}$ can be rewritten (in polynomial time) into a slightly larger format where a verifier can catch a bogus claim with constant probability by flipping just **$O(\log n)$ coins** and inspecting only a **constant number of bits** (in fact, just **3 bits** with Håstad's theorem!).

> [!why] Why PCP revolutionised approximation algorithms
> PCP immediately yields **hardness of approximation**! Because a constant-query verifier on a 3-SAT proof accepts with probability $1$ on yes-instances and $\le 1/2$ on no-instances, reducing the verifier's checks to clauses produces a **gap**:
> - Either **100%** of clauses are satisfiable, or at most **$\frac{7}{8} + \varepsilon$** (Håstad's optimal bound!) are satisfiable.
>
> Therefore, unless $\mathbf{P} = \mathbf{NP}$, **no polynomial-time algorithm can approximate MAX-3SAT better than $7/8$**—matching the trivial random-assignment algorithm!

### A glance at quantum complexity ($\mathbf{BQP}$)

Allowing quantum interference amplitudes instead of classical probabilities defines **$\mathbf{BQP}$** (Bounded-error Quantum Polynomial time). We know $\mathbf{BPP} \subseteq \mathbf{BQP} \subseteq \mathbf{PP} \subseteq \mathbf{PSPACE}$. Shor's algorithm puts **Integer Factoring** in $\mathbf{BQP}$, yet $\mathbf{NP} \subseteq \mathbf{BQP}$ is widely conjectured *false*—quantum computers excel at structured algebraic periodicity, not brute-force unstructured search (Grover's algorithm gives only a quadratic $\sqrt{N}$ speedup).

> [!pause] Check your understanding
> In the Graph Non-Isomorphism interactive proof, why can't Arthur just ask Merlin directly "give me a proof they aren't isomorphic"?
>
> <details class="answer">
> <summary>Show answer</summary>
> No short static proof (certificate) is known for Graph Non-Isomorphism (`GNI` is not known to be in $\mathbf{NP}$!). Checking all $n!$ permutations takes exponential time. The random challenge turns Merlin's claimed ability to distinguish the graphs into an interactive test that Arthur *can* verify in polynomial time.
> </details>
