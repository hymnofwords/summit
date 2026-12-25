---
id: TOC-03.03
title: "Church-Turing thesis and universal machines"
level: L4
hard: false
prereqs: ["TOC-03.02"]
cues: ["Church-Turing thesis", "universal Turing machine", "UTM", "lambda calculus", "mu-recursive functions", "stored-program computer", "encoding a Turing machine", "Hilbert Entscheidungsproblem"]
---

> [!story] Three independent inventions, one answer
> In the 1930s, mathematicians tried to solve David Hilbert's *Entscheidungsproblem*—finding a mechanical procedure to decide whether any mathematical statement is provable. Independently, Alonzo Church invented the **$\lambda$-calculus**, Kurt Gödel and Stephen Kleene defined **$\mu$-recursive functions**, and Alan Turing invented **Turing machines**. When they compared their three radically different formalisms, every single one defined the *exact same* set of computable functions.

### The Church–Turing thesis

The **Church–Turing thesis** asserts:

> Every function or problem that can be solved by an intuitive, step-by-step algorithm is computable by a Turing machine.

Why is it called a *thesis* rather than a *theorem*? Because the phrase "intuitive algorithm" is informal—you cannot write a formal mathematical proof about an informal concept. Instead, the thesis rests on overwhelming evidence:

- Turing machines, $\lambda$-calculus, $\mu$-recursive functions, Post tag systems, register/RAM machines, Conway's Game of Life, and every general-purpose programming language (Python, C, Haskell, SQL with recursion) are **Turing-complete**: each can simulate all the others.
- Even **quantum computers** do not violate the Church–Turing thesis: a classical Turing machine can simulate any quantum circuit (by multiplying complex amplitude matrices), albeit with likely exponential time slowdown. Quantum computing challenges only the *extended* (polynomial-time) Church–Turing thesis.

### Encoding objects and machines as strings

Before a Turing machine can manipulate graphs, grammars, or other Turing machines, we must encode them as finite strings over a standard alphabet (such as $\{0, 1\}$). We write $\langle O \rangle$ for a canonical, unambiguous string encoding of object $O$, and $\langle O_1, O_2, \dots, O_k \rangle$ for the encoding of a tuple.

For example, a TM $M = (Q, \Sigma, \Gamma, \delta, q_0, q_{\text{acc}}, q_{\text{rej}})$ has only finite sets and a finite transition table, so $\langle M \rangle$ can list the sizes of $Q, \Sigma, \Gamma$, the indices of $q_0, q_{\text{acc}}, q_{\text{rej}}$, and every transition `(q, a, r, b, D)` encoded in binary with clear delimiters. Crucially, a TM can parse $\langle M \rangle$ and validate whether a given string is a syntactically well-formed machine description.

### The universal Turing machine (UTM)

Early computing devices were wired for one task: add numbers, or break a cipher. Turing realised you do not need a new machine for every algorithm—you can build **one** fixed machine $U$ that acts as a general-purpose interpreter.

The **universal Turing machine** $U$ takes as input $\langle M, w \rangle$ (the encoded description of any TM $M$, paired with an input string $w$) and simulates $M$ running on $w$:

- If $M$ accepts $w$, $U$ accepts $\langle M, w \rangle$.
- If $M$ rejects $w$, $U$ rejects $\langle M, w \rangle$.
- If $M$ loops on $w$, $U$ loops on $\langle M, w \rangle$.

Conceptually, $U$ uses three logical tapes (simulated on one tape via [[TOC-03.02]]):
1. **Tape 1 (code):** holds the static encoding $\langle M \rangle$.
2. **Tape 2 (memory):** holds $M$'s current simulated tape contents and head position.
3. **Tape 3 (state):** holds $M$'s current simulated state $q$.

Each simulated step scans Tape 1 to find the transition matching Tape 3's state and Tape 2's current symbol, then updates Tapes 2 and 3. If Tape 3 reaches $q_{\text{acc}}$ or $q_{\text{rej}}$, $U$ halts with the same verdict.

> [!picture] Hardware meets software
> The universal Turing machine is the direct conceptual ancestor of the **von Neumann stored-program architecture** ([[ARC-01]]): **program instructions and data live in the exact same memory**, so a single piece of hardware can execute any program simply by loading a different description into memory.

The language accepted by $U$ is the famous **acceptance problem**:

$$A_{\text{TM}} = \{\langle M, w \rangle : M \text{ is a TM and } M \text{ accepts } w\}$$

Because $U$ accepts $\langle M, w \rangle$ whenever $M$ accepts $w$ (and may loop when $M$ loops), $U$ **recognises** $A_{\text{TM}}$. In [[TOC-04.02]], we will prove $A_{\text{TM}}$ is **not decidable**—no machine can guarantee halting on every input!

> [!pause] Check your understanding
> Why can a fixed single TM simulate machines $M$ that have *more states* than $U$ itself?
>
> <details class="answer">
> <summary>Show answer</summary>
> Because $U$ does not store $M$'s state inside $U$'s own finite control! It writes $M$'s state number on Tape 3 (unbounded tape memory), where an arbitrarily large integer fits easily in binary.
> </details>
