---
id: TOC-05.01
title: "Polynomial time and verifiers"
level: L4
hard: false
prereqs: ["CPX-01", "TOC-03.02"]
cues: ["complexity class P", "complexity class NP", "co-NP", "polynomial verifier", "certificate witness", "TIME(t(n))", "NTIME(t(n))", "extended Church-Turing thesis", "P vs NP"]
---

> [!story] Finding the factor vs checking the factor
> Multiplying two 500-digit prime numbers takes milliseconds. Given only the 1000-digit product, finding the two prime factors is believed to be astronomically hard—yet if someone whispers the two factors in your ear, checking their product still takes milliseconds. That asymmetry between *solving* and *verifying* defines the $\mathbf{P}$ versus $\mathbf{NP}$ question.

![Complexity classes P, NP, coNP, and NP-complete alongside a polynomial-time reduction arrow](img/overview.svg)

### Time complexity classes and $\mathbf{P}$

Let $t: \mathbb{N} \to \mathbb{N}$ be a function. The time complexity class $\mathbf{TIME}(t(n))$ is the collection of all languages decidable by a deterministic single-tape Turing machine running in $O(t(n))$ steps on inputs of length $n$.

Define:

$$\mathbf{P} = \bigcup_{k=0}^{\infty} \mathbf{TIME}(n^k)$$

Because every reasonable deterministic model of computation (single-tape TM, multi-tape TM, RAM machine, real programming languages) simulates any other with at most **polynomial** overhead ([[TOC-03.02]]), $\mathbf{P}$ is completely model-independent! It is the mathematical formalisation of "efficiently solvable problems."

Examples in $\mathbf{P}$ include:
- `PATH`: is there a directed path from $s$ to $t$ in graph $G$? (BFS/DFS, $O(V + E)$)
- `RELPRIME`: are binary integers $x$ and $y$ coprime? (Euclidean algorithm, $O(\log^2 \max(x, y))$)
- `2-SAT`: is a 2-CNF Boolean formula satisfiable? (Strongly connected components, linear time)
- `PRIMES`: is a binary integer $n$ prime? (AKS algorithm, polynomial in $\log n$)
- Context-free language membership via CYK ($O(|G| \cdot n^3)$).

Notice input size is always measured in **bits** (length of the encoded input string), so an integer $N$ has size $O(\log N)$—not $N$!

### Two equivalent definitions of $\mathbf{NP}$

**Definition 1 (Verifier).** A **verifier** for a language $A$ is a deterministic algorithm $V$ such that:

$$A = \{w \in \Sigma^* : \exists c \in \Sigma^* \text{ such that } V \text{ accepts } \langle w, c \rangle\}$$

A **polynomial-time verifier** runs in time polynomial in $|w|$ (which forces the certificate/witness $c$ to also have length polynomial in $|w|$, since $V$ can only read polynomially many bits of $c$). **$\mathbf{NP}$** is the class of languages that have a polynomial-time verifier.

For example, `HAMPATH` (does directed graph $G$ have a Hamiltonian path from $s$ to $t$?) is in $\mathbf{NP}$: the certificate $c$ is the proposed vertex sequence $(v_1, \dots, v_n)$. Checking that $v_1 = s$, $v_n = t$, all vertices appear once, and every edge $(v_i, v_{i+1}) \in E$ takes $O(n^2)$ time.

**Definition 2 (Nondeterministic TM).** Define $\mathbf{NTIME}(t(n))$ as the class of languages decided by a *nondeterministic* TM in $O(t(n))$ steps along every branch. Then:

$$\mathbf{NP} = \bigcup_{k=0}^{\infty} \mathbf{NTIME}(n^k)$$

> [!why] Why both definitions agree
> - **Verifier $\to$ NTM:** Given input $w$, the NTM nondeterministically writes a polynomial-length certificate $c$ onto its tape, then runs the deterministic verifier $V(\langle w, c \rangle)$.
> - **NTM $\to$ Verifier:** Given input $w$, let the certificate $c$ record the sequence of nondeterministic branch choices taken along an accepting path of $N(w)$ (length $O(n^k)$). The deterministic verifier $V$ simply replays $N(w)$ following the recorded choices and checks whether it reaches $q_{\text{acc}}$!

### $\mathbf{P} \subseteq \mathbf{NP} \subseteq \mathbf{EXP}$ and $\mathbf{coNP}$

- **$\mathbf{P} \subseteq \mathbf{NP}$:** Any problem in $\mathbf{P}$ has a trivial verifier that ignores the certificate and runs the polynomial-time decider directly.
- **$\mathbf{NP} \subseteq \mathbf{EXP} = \bigcup_k \mathbf{TIME}(2^{n^k})$:** A deterministic TM can loop over every possible certificate $c$ of length $\le p(n)$ and run $V(\langle w, c \rangle)$—at most $2^{p(n)+1}$ trials.
- **$\mathbf{coNP}$:** The class of languages whose **complements** are in $\mathbf{NP}$ (equivalently, *no*-answers have short verifiable proofs). For instance, `UNSAT` (showing a formula has *no* satisfying assignment) and `NO-HAMPATH` belong to $\mathbf{coNP}$.

Whether $\mathbf{P} = \mathbf{NP}$ and whether $\mathbf{NP} = \mathbf{coNP}$ are both open! Note that if $\mathbf{P} = \mathbf{NP}$, then automatically $\mathbf{NP} = \mathbf{coNP}$ (since $\mathbf{P}$ is closed under complement). So showing $\mathbf{NP} \neq \mathbf{coNP}$ would immediately prove $\mathbf{P} \neq \mathbf{NP}$.

> [!pause] Check your understanding
> Is `COMPOSITES` $= \{n \in \mathbb{N} : n \text{ is composite}\}$ in $\mathbf{NP}$? What about `PRIMES`?
>
> <details class="answer">
> <summary>Show answer</summary>
> `COMPOSITES` is trivially in $\mathbf{NP}$: the certificate is any non-trivial factor $d$ with $1 < d < n$, checked by division in $O(\log^2 n)$ time. `PRIMES` is in $\mathbf{coNP}$ (complement of `COMPOSITES`), also in $\mathbf{NP}$ (via Pratt primality certificates), and in fact in $\mathbf{P}$ (Agrawal–Kayal–Saxena, 2002)!
> </details>
