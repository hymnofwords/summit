---
id: TOC-02.02
title: "Pushdown automata"
level: L3
hard: false
prereqs: ["TOC-02.01", "TOC-01.02"]
cues: ["pushdown automaton", "PDA", "stack automaton", "NPDA", "DPDA", "deterministic context-free language", "DCFL", "CFG to PDA", "acceptance by final state vs empty stack"]
---

> [!picture] An NFA with a spring-loaded stack of trays
> Imagine adding a single vertical stack to a finite automaton. On each step, the machine reads an input symbol (or $\varepsilon$), inspects the top tray of the stack, pops it, and optionally pushes a string of new trays. It can grow as tall as needed—there is no finite cap—but the machine can only ever see the **top** tray.

That machine is a **pushdown automaton (PDA)**. Because it can push arbitrarily many symbols and pop them in reverse order, it solves nested matching and palindromes effortlessly.

### Formal definition

A (nondeterministic) PDA is a 6-tuple $M = (Q, \Sigma, \Gamma, \delta, q_0, F)$ where:

- $Q$ is a finite set of states, $q_0 \in Q$ is the start state, $F \subseteq Q$ are accepting states.
- $\Sigma$ is the finite input alphabet.
- $\Gamma$ is the finite **stack alphabet** (often containing a bottom-of-stack marker `$`).
- $\delta: Q \times \Sigma_\varepsilon \times \Gamma_\varepsilon \to \mathcal{P}(Q \times \Gamma_\varepsilon)$ is the transition function.

A transition $(r, b) \in \delta(q, a, t)$ means: in state $q$, read $a$ from the input (nothing if $a = \varepsilon$), pop $t$ from the top of the stack (do not pop if $t = \varepsilon$), move to state $r$, and push $b$ onto the stack (do not push if $b = \varepsilon$). Allowing shorthand pushes of multi-symbol strings like `ab` is equivalent via intermediate $\varepsilon$-transitions.

There are two standard acceptance conventions:
1. **Acceptance by final state:** $M$ accepts $w$ if some computation reaches a state in $F$ after reading all of $w$ (stack contents irrelevant).
2. **Acceptance by empty stack:** $M$ accepts $w$ if some computation empties the stack after reading all of $w$ (state irrelevant).

With nondeterminism, both conventions recognise the exact same class of languages.

#### Example: PDA for $L = \{0^n 1^n : n \ge 0\}$

1. Start in `q0`, push bottom marker `$` onto the stack via $\varepsilon$-transition, move to `q1`.
2. In `q1`, on reading `0`, push `0` onto the stack and stay in `q1`.
3. In `q1`, on reading `1` with `0` on top, pop `0` and move to `q2` (or jump via $\varepsilon$ if no `0`s were read).
4. In `q2`, on reading `1` with `0` on top, pop `0` and stay in `q2`.
5. In `q2`, if `$` is on top, pop `$` via $\varepsilon$ and move to accepting state `q3`.

If input ends with extra `0`s, `$` is never exposed; if extra `1`s arrive after `$` is exposed, no transition exists. Thus $M$ accepts precisely $\{0^n 1^n : n \ge 0\}$.

### Equivalence: $L(\text{NPDA}) = \text{CFL}$

**CFG $\to$ PDA (top-down derivation simulator).** Given CFG $G$, construct a PDA with a single main loop state `q_loop`:
- Push `$` then start variable `S`.
- If the stack top is a variable $A$, nondeterministically pop $A$ and push the right-hand side $\alpha$ (in reverse order so the leftmost symbol sits on top) of any rule $A \to \alpha$.
- If the stack top is a terminal $a$, read $a$ from input and pop $a$ from the stack.
- If the stack top is `$`, pop it and transition to the accepting state.

A string $w$ is accepted if and only if $S \Rightarrow^* w$ in $G$ (effectively tracing a leftmost derivation!).

**PDA $\to$ CFG.** Conversely, assume the PDA starts empty, ends empty, and either pushes *or* pops exactly one symbol per transition (easily ensured with helper states). Introduce variables $A_{p,q}$ generating all strings that take the PDA from state $p$ with an empty stack to state $q$ with an empty stack:
- Empty run: $A_{p,p} \to \varepsilon$.
- Stack never returns to empty until the end: $A_{p,q} \to a A_{r,s} b$ whenever $p$ reads $a$ and pushes $u$ to reach $r$, and $s$ reads $b$ and pops $u$ to reach $q$.
- Stack hits empty at an intermediate state $r$: $A_{p,q} \to A_{p,r} A_{r,q}$.

Induction on the number of steps shows $A_{q_0, q_{\text{acc}}}$ generates exactly $L(M)$.

### Deterministic PDAs are strictly weaker

A **deterministic PDA (DPDA)** allows at most one transition for any `(state, input, stack_top)` triple (with no conflict between $\varepsilon$-moves and symbol-reading moves). DPDAs recognise the **deterministic context-free languages (DCFLs)**—the theoretical foundation of LR($k$) parsers in real compilers.

Unlike finite automata, **$\text{DCFL} \subsetneq \text{CFL}$**. Even-length palindromes $\{ww^R : w \in \{0,1\}^*\}$ are context-free (`S -> 0S0 | 1S1 | ε`), because an NPDA can nondeterministically guess when it has reached the midpoint and switch from pushing to popping. No DPDA can recognise $\{ww^R\}$ without a centre marker, because upon seeing `0011`, it cannot know whether the string ends there or continues as `00111100`.

> [!why] Why compilers care about DCFLs
> Real programming languages are deliberately designed to fall inside DCFL (specifically LR(1) or LL($k$)) so parsers run deterministically in guaranteed $O(n)$ time with a single stack and no backtracking.

> [!pause] Check your understanding
> Describe informally how a nondeterministic PDA recognises $\{w \in \{0,1\}^* : w \neq w^R\}$ or $\{a^i b^j c^k : i = j \text{ or } j = k\}$.
>
> <details class="answer">
> <summary>Show answer</summary>
> For $\{a^i b^j c^k : i = j \text{ or } j = k\}$, the start state branches via $\varepsilon$-transitions into two sub-PDAs: the first pushes `a`s, matches them against `b`s, and ignores any number of `c`s; the second ignores `a`s, pushes `b`s, and matches them against `c`s. Nondeterminism makes union effortless!
> </details>
