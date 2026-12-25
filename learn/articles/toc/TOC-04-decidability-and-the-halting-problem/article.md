## The 60-second version

There are only **countably infinitely** many Turing machines (each has a finite string description), yet **uncountably many** languages over $\{0, 1\}$. Cantor's **diagonalisation** proves almost all languages cannot even be recognised by any algorithm ([[TOC-04.01]]).

Even among concrete, natural problems, exact decision algorithms are impossible. Feeding a hypothetical decider for the acceptance problem $A_{\text{TM}}$ its own description creates a liar-paradox contradiction, proving both $A_{\text{TM}}$ and the **halting problem** $HALT_{\text{TM}}$ are **undecidable** ([[TOC-04.02]]).

**Mapping reducibility** ($A \le_m B$) proves new problems undecidable without repeating diagonalisation: if you can compute a transformation mapping yes-instances of $A$ to yes-instances of $B$ (and no to no), then undecidability of $A$ forces undecidability of $B$ ([[TOC-04.03]]). Finally, **Rice's theorem** sweeps away almost every question about program *behaviour*: every non-trivial semantic property of Turing-machine languages is undecidable ([[TOC-04.04]]).

## Use this when

**Proving a static analyser, bug finder, or optimiser cannot be both sound, complete, and terminating** on all programs ([[TOC-04.02]], [[TOC-04.04]]).

**Showing a new problem is undecidable** by reducing from $A_{\text{TM}}$, $HALT_{\text{TM}}$, $E_{\text{TM}}$, or the Post Correspondence Problem ([[TOC-04.03]]).

**Distinguishing syntactic from semantic properties.** Asking "does this program contain at least 10 states / never touch register 5?" is syntactic (decidable). Asking "does this program ever print `hello` / always halt / compute the same function as `P`?" is semantic (undecidable by Rice's theorem) ([[TOC-04.04]]).

**Not this topic:** problems that *are* decidable but take exponential time belong to complexity theory ([[TOC-05]], [[TOC-06]]).

### When waiting gives an answer

Suppose you want to know whether a program ever prints a star. Running it works beautifully if a star appears. After a million silent steps, what can you report?

You can report silence so far. The next step could print the star. A recogniser may keep waiting on a negative case, while a decider must eventually answer either way. Change the question to whether a star appears within a million steps and simulation now gives a definite answer for every program.

## When you're stuck on a problem like this

1. **Check the direction of the reduction!** To prove $B$ is undecidable, reduce *known hard* $\le_m B$ (never $B \le_m$ known hard).
2. **Never run the target machine $M$ directly inside the reducer $f$!** The reducer must *construct* a new machine description $\langle M' \rangle$ quickly and always halt; $M'$ is the one that calls $M$ when tested ([[TOC-04.03]]).
3. **Try Rice's theorem first** if the input is a single TM $\langle M \rangle$ and the property depends *only* on $L(M)$: verify the property is non-trivial (some TM has it, some TM lacks it) and semantic (if $L(M_1) = L(M_2)$, they agree) ([[TOC-04.04]]).
4. **Watch for complementation.** If $\overline{A_{\text{TM}}} \le_m B$, then $B$ is not even *Turing-recognisable* ([[TOC-04.03]]).

### Three classic pitfalls

**Thinking Rice's theorem applies to finite-state machines or fixed-bound programs.** A real computer with finite RAM is technically a huge DFA—its halting problem *is* decidable in theory (just with $2^{\text{RAM bits}}$ states, utterly useless in practice).

**Forgetting $M'$ must be built correctly for both yes and no cases.** When reducing $A_{\text{TM}} \le_m E_{\text{TM}}$ (emptiness), make $L(M') = \emptyset$ when $M$ rejects $w$ and $L(M') = \Sigma^*$ when $M$ accepts $w$; remember this actually shows $\overline{E_{\text{TM}}}$ is undecidable, and decidability is closed under complement so $E_{\text{TM}}$ is undecidable too.

**Applying Rice's theorem to "does $M$ halt in 100 steps?".** Step counts are a property of the machine *execution*, not just $L(M)$, and bounded halting *is* decidable!

## Cheat card

| problem / theorem | status |
|---|---|
| $A_{\text{TM}} = \{\langle M, w \rangle : M \text{ accepts } w\}$ | recognisable, **undecidable** |
| $\overline{A_{\text{TM}}}$ | **not recognisable** |
| $HALT_{\text{TM}} = \{\langle M, w \rangle : M \text{ halts on } w\}$ | recognisable, **undecidable** |
| $E_{\text{TM}} = \{\langle M \rangle : L(M) = \emptyset\}$ | co-recognisable, **undecidable** |
| $EQ_{\text{TM}} = \{\langle M_1, M_2 \rangle : L(M_1) = L(M_2)\}$ | neither recognisable nor co-recognisable |
| Post Correspondence Problem (PCP) | recognisable, **undecidable** |
| $A_{\text{DFA}}, E_{\text{DFA}}, EQ_{\text{DFA}}$ | **decidable** |
| $A_{\text{CFG}}, E_{\text{CFG}}$ | **decidable** |
| $ALL_{\text{CFG}}, EQ_{\text{CFG}}$ | **undecidable** |
| Rice's theorem | every non-trivial property of $L(M)$ is undecidable |
| mapping reduction $A \le_m B$ | computable $f$ with $w \in A \iff f(w) \in B$ |

**Check you have it.** You should be able to run Cantor's diagonalisation proof on $\mathbb{R}$, prove $A_{\text{TM}}$ is undecidable in 6 lines, reduce $A_{\text{TM}} \le_m HALT_{\text{TM}}$, and apply Rice's theorem accurately (including spotting non-examples).
