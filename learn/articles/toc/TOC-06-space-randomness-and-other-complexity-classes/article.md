## The 60-second version

Memory (**space**) can be *reused*, unlike time. That single difference reshapes complexity theory: **Savitch's theorem** proves nondeterministic space $f(n)$ can be simulated deterministically in space $O(f(n)^2)$, so **$\mathbf{PSPACE} = \mathbf{NPSPACE}$** ([[TOC-06.01]]).

The canonical PSPACE-complete problem is **TQBF** (True Quantified Boolean Formulas)—effectively modelling two-player games like generalised Chess or Go. Below $\mathbf{P}$, **logspace** ($\mathbf{L} \subseteq \mathbf{NL}$) studies read-only-input algorithms using $O(\log n)$ scratch memory, and **Immerman–Szelepcsényi** proves $\mathbf{NL} = \mathbf{coNL}$ ([[TOC-06.02]]).

Adding coin flips gives **$\mathbf{RP}$** (one-sided error), **$\mathbf{ZPP}$** (zero error, expected poly-time), and **$\mathbf{BPP}$** (two-sided bounded error, amplifiable via Chernoff bounds) ([[TOC-06.03]]). Finally, **interactive proofs** ($\mathbf{IP} = \mathbf{PSPACE}$) and the **PCP theorem** ($\mathbf{NP} = \mathbf{PCP}(\log n, 1)$) turn proofs into randomised spot-checks and prove hardness of approximation ([[TOC-06.04]]).

## Use this when

**Comparing the resources a problem needs:** reusable space, nondeterminism, coin flips, or interaction with an untrusted prover ([[TOC-06.01]], [[TOC-06.03]], [[TOC-06.04]]).

**Classifying two-player game winning strategies** (alternating $\exists / \forall$ quantifiers point straight to $\mathbf{PSPACE}$) ([[TOC-06.02]]).

**Boosting a randomised algorithm's confidence** from $2/3$ to $1 - 2^{-k}$ using $O(k)$ independent repetitions ([[TOC-06.03]]).

**Understanding why even *approximating* MAX-3SAT or Clique is NP-hard** via the PCP theorem ([[TOC-06.04]]).

**Not this topic:** basic NP-completeness reductions belong to [[TOC-05]].

### Reusing a small desk

Imagine listing every possible sequence of twenty yes-or-no choices. You could keep every sequence on a separate sheet, or keep one sheet with twenty boxes and count in binary.

The second method still visits over a million sequences. It just erases the old one each time. With one more box you double the number of sequences but need only one more position to hold the current one. Counting steps and counting the largest amount of working storage answer very different questions.

## When you're stuck on a problem like this

1. **Remember the master chain of inclusions:**
   $$\mathbf{L} \subseteq \mathbf{NL} = \mathbf{coNL} \subseteq \mathbf{P} \subseteq \mathbf{NP} \subseteq \mathbf{PSPACE} = \mathbf{NPSPACE} \subseteq \mathbf{EXP}$$
   *(Every $\subseteq$ is conjectured strict, yet remarkably we only know $\mathbf{NL} \subsetneq \mathbf{PSPACE}$ and $\mathbf{P} \subsetneq \mathbf{EXP}$ by the hierarchy theorems!)*
2. **Count configurations to bound time from space.** A TM using $s(n) \ge \log n$ space has at most $2^{O(s(n))}$ configurations, so if it halts, it runs in time $2^{O(s(n))}$ ([[TOC-06.01]]).
3. **For logspace reductions, never write the whole intermediate output to memory**—recompute any needed bit of $f(x)$ on the fly! ([[TOC-06.02]]).
4. **Amplify $\mathbf{RP}$ with OR (any yes wins) and $\mathbf{BPP}$ with majority vote** ([[TOC-06.03]]).

### Three classic pitfalls

**Assuming Savitch proves $\mathbf{P} = \mathbf{NP}$.** Savitch trades quadratic *space* for *exponential time* (divide-and-conquer recursion on midpoints). That solves space cleanly, not time.

**Forgetting the read-only input tape in $\mathbf{L}$ and $\mathbf{NL}$.** Otherwise $O(\log n)$ space couldn't even hold the input! Only the *work tape* counts toward space below linear.

**Confusing $\mathbf{BPP}$ error with guessing.** A $1/2$ error probability is useless (just flip a coin); $\mathbf{BPP}$ requires error bounded strictly away from $1/2$, such as $\le 1/3$ (so repetitions concentrate rapidly around the truth).

## Cheat card

| class | resource / definition | key theorem |
|---|---|---|
| $\mathbf{PSPACE}$ | poly space on work tape | $= \mathbf{NPSPACE}$ (Savitch); TQBF is complete |
| $\mathbf{L}$ | $O(\log n)$ work space | undirected `USTCON` $\in \mathbf{L}$ (Reingold 2004) |
| $\mathbf{NL}$ | nondeterministic $O(\log n)$ space | $= \mathbf{coNL}$ (Immerman–Szelepcsényi); `PATH` complete |
| $\mathbf{RP}$ | poly-time, no false positives, err $\le 1/2$ on yes | $\mathbf{RP} \subseteq \mathbf{NP} \cap \mathbf{BPP}$ |
| $\mathbf{ZPP}$ | expected poly-time, zero error (Las Vegas) | $\mathbf{ZPP} = \mathbf{RP} \cap \mathbf{coRP}$ |
| $\mathbf{BPP}$ | poly-time, two-sided error $\le 1/3$ (Monte Carlo) | conjectured $\mathbf{BPP} = \mathbf{P}$ |
| $\mathbf{IP}$ | polynomial-round interactive proof | $\mathbf{IP} = \mathbf{PSPACE}$ (Shamir) |
| $\mathbf{PCP}$ | $O(\log n)$ random bits, $O(1)$ proof queries | $\mathbf{PCP}(\log n, 1) = \mathbf{NP}$ |

**Check you have it.** You should be able to prove Savitch's theorem (`CAN-YIELD` recursion), explain why `TQBF` is PSPACE-complete, distinguish $\mathbf{RP}$, $\mathbf{ZPP}$, and $\mathbf{BPP}$ error tables, and state $\mathbf{IP} = \mathbf{PSPACE}$ and the PCP theorem.
