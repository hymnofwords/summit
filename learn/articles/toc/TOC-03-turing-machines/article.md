## The 60-second version

A **Turing machine (TM)** is a finite automaton given an unbounded read/write tape whose head can move left or right. That tiny upgrade crosses the final boundary in computability: no physical or mathematical model of step-by-step computation has ever proved stronger ([[TOC-03.01]]).

Adding multiple tapes, two-way infinite tapes, random-access memory, or even nondeterminism does **not** expand the set of computable languages—a single-tape deterministic TM can simulate all of them ([[TOC-03.02]]). The **Church-Turing thesis** captures this empirical consensus: our intuitive notion of an "algorithm" is precisely what a Turing machine computes. And a **universal Turing machine** takes another machine's description as input and simulates it, inspiring the stored-program computer ([[TOC-03.03]]).

Crucially, a TM may **accept**, **reject**, or **loop forever**. Languages with always-halting machines are **decidable** (recursive); those where a machine only guarantees halting on *yes*-instances are **Turing-recognisable** (recursively enumerable) ([[TOC-03.04]]).

## Use this when

**Reasoning about the ultimate limits of computation** independent of programming language, hardware architecture, or clock speed ([[TOC-03.01]], [[TOC-03.03]]).

**Choosing a convenient model for a proof.** Multi-tape TMs, RAM machines, and Python programs all compute the exact same languages; pick whichever makes your algorithm easiest to describe ([[TOC-03.02]]).

**Separating "guaranteed to finish" from "finds yes-answers eventually"** when classifying decision problems ([[TOC-03.04]]).

**Not this topic:** finite-memory matching belongs to [[TOC-01]]; nested single-stack syntax belongs to [[TOC-02]]. Proving specific problems have *no* algorithm belongs to [[TOC-04]].

### A carry that travels left

Write 1011 on a tape and start at the rightmost digit. You want to add one. What should the machine remember when it sees a 1?

Write 0, move left and stay in the state that means a carry is pending. Do that twice. At the next 0 write 1 and stop. The tape now reads 1100. Try 111 next. The carry reaches a blank, where the machine must write a new leading 1. The tape supplies space for the answer to grow.

## When you're stuck on a problem like this

1. **Distinguish looping from rejecting.** A recogniser is allowed to run forever on inputs $w \notin L$; a decider must halt on *every* input.
2. **Use high-level descriptions carefully.** Once you know TMs simulate multi-tape TMs, you can describe algorithms using variables, loops, and queues—as long as every step is finite and mechanical ([[TOC-03.02]]).
3. **Never simulate nondeterminism with depth-first search!** A single infinite rejecting branch traps DFS forever; always use **breadth-first search** (dovetailing) across computation tree levels ([[TOC-03.02]], [[TOC-03.04]]).
4. **Use the complement test for decidability:** $L$ is decidable if and only if both $L$ and $\overline{L}$ are Turing-recognisable ([[TOC-03.04]]).

### Three classic pitfalls

**Assuming nondeterministic TMs recognise more languages.** They compute faster (potentially exponentially faster—the $P$ vs $NP$ question in [[TOC-05]]), not *more* languages.

**Thinking a universal TM is just a trick for one problem.** Encoding a machine description `⟨M⟩` as a string lets programs operate on programs—the exact foundation for compilers, interpreters, and undecidability proofs ([[TOC-04]]).

**Confusing the Church-Turing thesis with a theorem.** Because "intuitive algorithm" is informal, the thesis cannot be proved purely mathematically; it is supported by equivalence across radically different models (TMs, $\lambda$-calculus, $\mu$-recursive functions, cellular automata).

## Cheat card

| concept | key fact |
|---|---|
| TM 7-tuple | $(Q, \Sigma, \Gamma, \delta, q_0, q_{\text{acc}}, q_{\text{rej}})$ |
| transition | $\delta: Q \times \Gamma \to Q \times \Gamma \times \{L, R\}$ |
| multi-tape simulation | $t$-step $k$-tape TM $\to O(t^2)$ steps on 1-tape TM |
| nondeterminism | NTM has same computability power as DTM (simulate via BFS) |
| universal TM | $U(\langle M, w \rangle)$ simulates $M$ on $w$ |
| decidable (recursive) | $M$ halts on every input and decides $w \in L$ |
| recognisable (RE) | $M$ accepts every $w \in L$; may reject or loop if $w \notin L$ |
| Post's theorem | $L$ decidable $\iff L$ recognisable and $\overline{L}$ recognisable |
| enumerator | TM with printer; enumerates $L \iff L$ is recognisable |

**Check you have it.** You should be able to design a TM that decides $\{0^{2^n} : n \ge 0\}$, explain why simulating an NTM requires BFS instead of DFS, state the Church-Turing thesis, and prove that $L$ is decidable iff both $L$ and $\overline{L}$ are recognisable.
