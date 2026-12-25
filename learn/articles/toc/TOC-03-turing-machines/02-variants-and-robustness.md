---
id: TOC-03.02
title: "Variants and robustness"
level: L3
hard: false
prereqs: ["TOC-03.01"]
cues: ["multi-tape Turing machine", "nondeterministic Turing machine", "NTM", "two-way infinite tape", "TM equivalence", "quadratic slowdown", "dovetailing BFS", "robustness of Turing machines", "RAM machine"]
---

> [!story] Upgrading the hardware does not beat the model
> Give a Turing machine ten tapes instead of one, let the tapes extend infinitely in both directions, add a random-access memory array, or even grant it magical nondeterministic guessing. Surely that breaks the sound barrier? Astonishingly, **no**: every single one of these upgrades recognises the exact same class of languages as a plain single-tape deterministic TM.

This **robustness** is the single most important reason Turing machines remain the standard definition of computability ninety years after their invention.

### Multi-tape Turing machines

A $k$-tape TM has $k$ independent infinite tapes, each with its own read/write head. Its transition function reads all $k$ symbols simultaneously and independently writes and moves each head:

$$\delta: Q \times \Gamma^k \to Q \times \Gamma^k \times \{L, R, S\}^k$$

**Theorem.** Every $k$-tape TM $M$ has an equivalent single-tape TM $S$.

**Simulation proof.** Store the contents of all $k$ tapes sequentially on $S$'s single tape, separated by a fresh delimiter symbol `#`. To remember where each of the $k$ heads sits, expand the tape alphabet with a "dotted" copy $\dot{a}$ for every symbol $a \in \Gamma$:

```text
# 0 1 0̇ 1 # a ḃ c # 1̇ 0 #
```

To simulate **one** step of $M$:
1. Sweep left to right across the entire active region, recording the $k$ dotted symbols in $S$'s finite control state (this works because $k$ and $\Gamma$ are fixed constants!).
2. Look up $M$'s transition $\delta(q, a_1, \dots, a_k)$.
3. Sweep back across the tape, updating each dotted symbol, shifting its dot left or right, and updating $q$.
4. If any head tries to move right onto a delimiter `#`, insert a blank cell by shifting the rest of the tape one position to the right.

If $M$ runs for $t$ steps, each tape uses at most $O(t)$ cells (the input length $n$ plus at most $t$ new cells), so the combined simulation tape has length $O(t)$ (assuming $t \ge n$). Each simulated step takes $O(t)$ time on $S$, yielding total time **$O(t^2)$**—only a quadratic slowdown! (Notice the Hennie–Stearns theorem improves this further to $O(t \log t)$ with a 2-tape simulator.)

### Two-way infinite tapes and multi-dimensional tapes

A tape infinite in both left and right directions is equivalent to a one-way tape by folding it at cell 0 into two tracks (even indices on the upper track, odd indices on the lower track, or positive positions on track 1 and negative positions on track 2), doubling the alphabet size to $\Gamma \times \Gamma$.

Similarly, a 2D grid tape or a **Random Access Machine (RAM)** (the formal model matching real CPUs with addressable memory registers) can be simulated by storing `(address, value)` pairs on a tape and scanning to look up any address—again with polynomial slowdown.

### Nondeterministic Turing machines (NTMs)

A **nondeterministic TM** has transition function $\delta: Q \times \Gamma \to \mathcal{P}(Q \times \Gamma \times \{L, R\})$. Its computation on input $w$ forms a **computation tree** where every node is a configuration and children are its valid next configurations. $M$ accepts $w$ if *at least one* finite path in this tree ends in $q_{\text{acc}}$.

**Theorem.** Every nondeterministic TM $N$ has an equivalent deterministic TM $D$.

**Proof idea (BFS simulation).** Suppose every state in $N$ has at most $b$ outgoing transitions. Label each branch choice at step $i$ by a digit in $\{1, \dots, b\}$, so any finite path from the root is uniquely addressed by a string in $\{1, \dots, b\}^*$.

Use a 3-tape deterministic TM $D$:
- Tape 1 holds the immutable input $w$.
- Tape 2 serves as the scratch tape to simulate $N$ along one branch.
- Tape 3 enumerates all branch-address strings in **shortlex order** (length 1, then length 2, then length 3, ...).

For each address string $s$ on Tape 3, copy $w$ onto Tape 2 and deterministically follow the choices specified by $s$. If the branch accepts, $D$ accepts. If it rejects, hits an invalid choice index, or runs past $|s|$ steps, erase Tape 2, advance Tape 3 to the next address, and continue.

> [!watch] Why DFS fails catastrophically
> If you tried depth-first search instead of breadth-first search, $D$ could dive down an infinite looping branch and **never** visit a short accepting branch sitting right next to it! Shortlex BFS guarantees that if an accepting path of depth $d$ exists, $D$ finds it in at most $O(d \cdot b^d)$ steps.

Notice the catch: simulating an NTM deterministically costs **exponential time** ($b^d$), not polynomial time. That gap is the exact heart of the P vs NP problem ([[TOC-05]]). Also, if $N$ is a *decider* (all branches halt on every input), then $D$ is also a decider (by König's lemma, a finitely branching tree with no infinite paths is finite).

> [!pause] Check your understanding
> How many steps does a 1-tape TM take in the worst case to simulate a 2-tape TM running in $t(n) = n^2$ steps?
>
> <details class="answer">
> <summary>Show answer</summary>
> At most $O(t(n)^2) = O(n^4)$ steps, because the active region grows to length $O(t)$ and each of the $t$ simulated steps takes $O(t)$ time to scan and shift delimiters.
> </details>
