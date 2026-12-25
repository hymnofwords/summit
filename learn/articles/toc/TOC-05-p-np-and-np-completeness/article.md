## The 60-second version

**$\mathbf{P}$** is the class of decision problems solvable by a deterministic Turing machine in polynomial time $O(n^k)$. **$\mathbf{NP}$** is the class of decision problems whose *yes*-answers can be **verified** in polynomial time given a short certificate (equivalently, decided by a nondeterministic TM in polynomial time) ([[TOC-05.01]]).

Clearly $\mathbf{P} \subseteq \mathbf{NP}$, yet whether $\mathbf{P} = \mathbf{NP}$ remains the central open problem of computer science. **Polynomial-time mapping reductions** ($A \le_P B$) compare relative difficulty: a problem $B$ is **NP-hard** if every $A \in \mathbf{NP}$ reduces to $B$, and **NP-complete** if additionally $B \in \mathbf{NP}$ ([[TOC-05.02]]).

The **Cook–Levin theorem** established the first NP-complete problem—Boolean satisfiability (**SAT**)—by encoding any polynomial-time NTM computation tableau directly as a CNF formula ([[TOC-05.03]]). From SAT, Karp's chain of reductions connects **3-SAT**, **CLIQUE**, **INDEPENDENT SET**, **VERTEX COVER**, **HAMILTONIAN PATH**, **3-COLORING**, and **SUBSET SUM**—all sharing the same fate: a polynomial algorithm for any one solves them all ([[TOC-05.04]]).

## Use this when

**Deciding whether to hunt for a clever polynomial algorithm** or recognise a problem as NP-complete and pivot to approximation, fixed-parameter tractability, or SAT/ILP solvers ([[TOC-05.02]], [[TOC-05.04]]).

**Proving a new problem is NP-complete** by showing (1) membership in NP (short certificate + poly-time verifier) and (2) reducing a known NP-complete problem (usually 3-SAT or Vertex Cover) *to* your problem in polynomial time ([[TOC-05.02]], [[TOC-05.04]]).

**Checking subtle input encodings**—especially unary vs binary numbers in Subset Sum and Knapsack (pseudo-polynomial vs strongly NP-complete) ([[TOC-05.04]]).

**Not this topic:** problems with *no* algorithm at all belong to [[TOC-04]]. Space complexity, randomness, and interactive proofs belong to [[TOC-06]]. Practical SAT solving (DPLL/CDCL) belongs to [[TOC-07]].

### Checking a seating plan

A teacher asks whether thirty students can sit around a table so every neighbouring pair gets along. A friend hands you a proposed order. How would you check it?

Mark each name once, check every adjacent pair and remember the last student sits beside the first. This short verification is what a certificate gives you for a yes answer. A bad arrangement only rules out that arrangement. It leaves open whether some other order works, which is why finding and checking are different questions.

## When you're stuck on a problem like this

1. **Always check membership in NP first!** State the certificate clearly, check its size is polynomial in input length $|x|$, and verify checking takes polynomial time.
2. **Pick the right source problem for the reduction.** Logical constraints $\to$ **3-SAT**. Graph picking/covering $\to$ **CLIQUE / INDEPENDENT SET / VERTEX COVER**. Ordering/routing $\to$ **HAMILTONIAN CYCLE**. Arithmetic/packing $\to$ **SUBSET SUM** ([[TOC-05.04]]).
3. **Verify both directions** of $x \in A \iff f(x) \in B$ separately. The reverse direction ("if $f(x)$ has a solution, then $x$ had one") is where hidden bugs hide!
4. **Confirm $f$ runs in polynomial time** in the size of $x$ (never exponential in a parameter!).

### Three classic pitfalls

**Thinking NP means "Non-Polynomial".** It means **Nondeterministic Polynomial**—problems verifiable in polynomial time. $\mathbf{P}$ is *inside* $\mathbf{NP}$!

**Confusing NP-hard with NP-complete.** Optimization versions (like shortest TSP tour length) and undecidable problems (like $HALT_{\text{TM}}$) are NP-hard, not NP-complete, because they are not decision problems in $\mathbf{NP}$.

**Forgetting binary vs unary encoding.** Dynamic programming solves Subset Sum in $O(n \cdot T)$ time, which is *exponential* in the bit-length $\log T$ of the target $T$—so it is **pseudo-polynomial**, not polynomial!

## Cheat card

| class / concept | definition |
|---|---|
| $\mathbf{P}$ | $\bigcup_{k \ge 0} \text{TIME}(n^k)$ (deterministic poly-time) |
| $\mathbf{NP}$ | poly-time verifiable (equiv. $\bigcup_k \text{NTIME}(n^k)$) |
| $\mathbf{coNP}$ | complements of languages in $\mathbf{NP}$ |
| $A \le_P B$ | poly-time computable $f$ with $x \in A \iff f(x) \in B$ |
| NP-hard | $\forall A \in \mathbf{NP},\; A \le_P B$ |
| NP-complete | $B \in \mathbf{NP}$ AND $B$ is NP-hard |
| Cook–Levin | SAT $\in \mathbf{NPC}$ |
| classic chain | SAT $\le_P$ 3-SAT $\le_P$ CLIQUE $\le_P$ IS $\le_P$ VC $\le_P$ HC / SUBSET SUM |
| strong vs weak NPC | weak admits pseudo-poly DP (Subset Sum); strong stays NPC in unary (3-Partition, TSP) |

**Check you have it.** You should be able to give both definitions of NP and prove they agree, sketch the Cook–Levin tableau, reduce 3-SAT to CLIQUE, and explain why $O(nW)$ knapsack does not prove $\mathbf{P} = \mathbf{NP}$.
