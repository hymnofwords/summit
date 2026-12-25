---
id: TOC-03.01
title: "Turing machine model and configurations"
level: L3
hard: false
prereqs: ["TOC-01", "TOC-02"]
cues: ["Turing machine", "TM 7-tuple", "tape alphabet", "blank symbol", "TM configuration", "accept and reject states", "deciding 0^2^n", "computable function"]
---

> [!story] A clerk with infinite scratch paper
> In 1936, Alan Turing wanted to capture the most general process a human mathematician could perform purely mechanically—no flashes of insight, just following rigid rules. He pictured a clerk with a pencil, an eraser, a finite list of instructions in their head, and a strip of paper divided into squares extending infinitely to the right. That strip of paper became the Turing machine.

Compared to a finite automaton ([[TOC-01]]) and a pushdown automaton ([[TOC-02]]), a **Turing machine (TM)** changes only three things: it can **write** to the tape, it can move **both left and right**, and its accept/reject states take effect **immediately** without needing to finish reading the input.

![Single-tape Turing machine showing tape cells, read-write head, finite control, and transition table](img/overview.svg)

### Formal definition

A deterministic single-tape Turing machine is a 7-tuple $M = (Q, \Sigma, \Gamma, \delta, q_0, q_{\text{acc}}, q_{\text{rej}})$ where:

- $Q$ is a finite set of states.
- $\Sigma$ is the finite input alphabet, **not** containing the blank symbol $\sqcup$.
- $\Gamma$ is the finite **tape alphabet**, satisfying $\Sigma \subset \Gamma$ and $\sqcup \in \Gamma$.
- $\delta: Q \times \Gamma \to Q \times \Gamma \times \{L, R\}$ is the transition function. (Some texts allow $S$ for "stay", easily simulated by moving $R$ then $L$.)
- $q_0 \in Q$ is the start state.
- $q_{\text{acc}} \in Q$ is the accept state and $q_{\text{rej}} \in Q$ is the reject state, with $q_{\text{acc}} \neq q_{\text{rej}}$.

Initially, the input string $w = w_1 w_2 \dots w_n$ occupies tape cells $1 \dots n$, every cell beyond $n$ holds the blank symbol $\sqcup$, the tape head rests on cell $1$, and the control state is $q_0$. On each step, if the machine is in state $q$ reading symbol $a$, and $\delta(q, a) = (r, b, D)$, it writes $b$ into the current cell, moves one cell left ($D = L$; if already at cell $1$, it stays at cell $1$) or right ($D = R$), and transitions to state $r$.

The machine halts the instant it enters $q_{\text{acc}}$ (accepting $w$) or $q_{\text{rej}}$ (rejecting $w$). Otherwise, it may run forever (**loop**).

### Configurations

To describe a snapshot of a running TM formally, write a **configuration** as a string $u q v$, where:

- $u \in \Gamma^*$ is the tape content to the left of the head,
- $q \in Q$ is the current state, and
- $v \in \Gamma^*$ is the tape content starting **at** the head and extending through the rightmost non-blank symbol.

Thus `101 q2 011` means the tape holds `101011` (followed by blanks), the head sits on the second `0` (first symbol of `011`), and the state is `q2`. The start configuration on input $w$ is $q_0 w$. A configuration $C_1$ **yields** $C_2$ ($C_1 \vdash C_2$) if one application of $\delta$ transforms $C_1$ into $C_2$.

An **accepting computation history** is a finite sequence of configurations $C_0, C_1, \dots, C_k$ where $C_0 = q_0 w$, each $C_i \vdash C_{i+1}$, and $C_k$ contains $q_{\text{acc}}$. This clean string representation becomes essential for proving the Cook–Levin theorem ([[TOC-05.03]]).

### Worked example: deciding $A = \{0^{2^n} : n \ge 0\}$

This language is neither regular nor context-free, yet a single-tape TM decides it by repeatedly halving the number of `0`s:

1. Sweep left to right across the tape, crossing off every *other* `0` (replacing it with `x`).
2. If during step 1 the tape contained **only one** uncrossed `0`, accept (we reached $2^0 = 1$).
3. If the tape contained an **odd** number of uncrossed `0`s greater than 1, reject (not a power of 2).
4. Rewind the head to the left end of the tape and repeat from step 1.

Each pass cuts the count of remaining `0`s in half, so on an input of length $n$ the machine makes $O(\log n)$ sweeps of length $O(n)$, deciding $A$ in $O(n \log n)$ steps!

> [!why] Why TMs compute functions as well as languages
> Instead of only accepting or rejecting, a TM can leave an output string on its tape before entering $q_{\text{acc}}$. A function $f: \Sigma^* \to \Sigma^*$ is **Turing-computable** if some TM halts on every input $w$ with exactly $f(w)$ on the tape.

> [!pause] Check your understanding
> In the example TM for $A = \{0^{2^n}\}$, what happens on the empty string $\varepsilon$?
>
> <details class="answer">
> <summary>Show answer</summary>
> The head starts on $\sqcup$ (blank). The machine should immediately transition to $q_{\text{rej}}$, since $0 = 2^n$ has no integer solution $n \ge 0$. Checking the boundary case $\varepsilon$ first avoids accidentally looping or accepting.
> </details>
