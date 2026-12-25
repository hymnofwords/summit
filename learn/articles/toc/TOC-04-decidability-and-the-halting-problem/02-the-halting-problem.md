---
id: TOC-04.02
title: "The halting problem"
level: L4
hard: true
prereqs: ["TOC-04.01", "TOC-03.03"]
cues: ["halting problem", "A_TM undecidable", "HALT_TM", "self-reference paradox", "diagonalisation TM proof", "unrecognisable complement", "proof by contradiction halting"]
---

> [!story] The program that predicts and betrays itself
> Suppose someone claims to have invented a universal bug detector `WillAccept(M, w)` that always finishes in finite time and tells you whether program `M` will accept input `w`. Immediately write a mischievous wrapper `D(M)` that asks `WillAccept(M, M)` and does the **exact opposite**. Now run `D` on its own source code `D`. If `D(D)` accepts, the oracle said it accepts—so `D` rejects. If it rejects, the oracle said it rejects—so `D` accepts. Logic shatters.

This classic self-referential proof, published by Alan Turing in 1936, establishes the single most famous negative result in computer science.

### Theorem 1: $A_{\text{TM}}$ is undecidable

Recall the acceptance language from [[TOC-03.03]]:

$$A_{\text{TM}} = \{\langle M, w \rangle : M \text{ is a TM and } M \text{ accepts } w\}$$

**Proof.** Assume for contradiction that $A_{\text{TM}}$ is decidable, so some decider $H$ always halts with:

$$H(\langle M, w \rangle) = \begin{cases} \text{accept} & \text{if } M \text{ accepts } w, \\ \text{reject} & \text{if } M \text{ does not accept } w. \end{cases}$$

Using $H$ as a subroutine, construct a new TM $D$ that takes a single machine description $\langle M \rangle$ as input:

```pseudo
D(<M>):
    1. Run the decider H on input <M, <M>>.
    2. If H accepts, REJECT.
    3. If H rejects, ACCEPT.
```

Because $H$ is guaranteed to halt on every input, $D$ is also a decider. Now evaluate $D$ on **its own description** $\langle D \rangle$:

- If $D$ accepts $\langle D \rangle$, then by step 3, $H(\langle D, \langle D \rangle \rangle)$ must have rejected—meaning $D$ does *not* accept $\langle D \rangle$. Contradiction!
- If $D$ rejects $\langle D \rangle$, then by step 2, $H(\langle D, \langle D \rangle \rangle)$ must have accepted—meaning $D$ *does* accept $\langle D \rangle$. Contradiction!

No assumption except the existence of $H$ was made. Therefore **$A_{\text{TM}}$ is undecidable**.

> [!picture] Seeing the diagonal table
> Imagine a table whose rows are all TMs $M_1, M_2, \dots$ and whose columns are their encodings $\langle M_1 \rangle, \langle M_2 \rangle, \dots$. Entry $(i, j)$ is `accept` if $M_i$ accepts $\langle M_j \rangle$, and `reject` (or loop) otherwise. Because $H$ decides every cell, $D$ computes the *flipped main diagonal*. So $D$ must appear as some row $M_k$—yet entry $(k, k)$ disagrees with itself!

### Corollary: $\overline{A_{\text{TM}}}$ is not Turing-recognisable

We already proved $A_{\text{TM}}$ is Turing-recognisable using the universal Turing machine $U$ ([[TOC-03.03]]). By Post's theorem ([[TOC-03.04]]), if $\overline{A_{\text{TM}}}$ were also Turing-recognisable, then $A_{\text{TM}}$ would be decidable—contradiction! Hence **$\overline{A_{\text{TM}}}$ is unrecognisable**.

### Theorem 2: The halting problem $HALT_{\text{TM}}$ is undecidable

Define the halting problem:

$$HALT_{\text{TM}} = \{\langle M, w \rangle : M \text{ is a TM and } M \text{ halts on } w\}$$

(Whether $M$ accepts or rejects $w$ does not matter—only whether it eventually stops instead of looping forever.)

**Proof by reduction from $A_{\text{TM}}$.** Assume for contradiction that a decider $R$ exists for $HALT_{\text{TM}}$. Build a decider $S$ for $A_{\text{TM}}$:

```pseudo
S(<M, w>):
    1. Run R on <M, w>.
    2. If R rejects (so M would loop forever on w), REJECT.
    3. If R accepts (so M is guaranteed to halt on w),
       simulate M on w until it halts:
         if M accepts, ACCEPT;
         if M rejects, REJECT.
```

Step 3 cannot loop forever because step 1 already verified that $M$ halts on $w$! Therefore $S$ halts on every input and decides $A_{\text{TM}}$—contradicting Theorem 1. Hence **$HALT_{\text{TM}}$ is undecidable**.

Note that $HALT_{\text{TM}}$ *is* Turing-recognisable: simply simulate $M$ on $w$ and accept if $M$ enters either $q_{\text{acc}}$ or $q_{\text{rej}}$. Thus $\overline{HALT_{\text{TM}}}$ (the set of programs that loop forever) is also unrecognisable.

### What about a direct proof for $HALT_{\text{TM}}$?

You can also prove $HALT_{\text{TM}}$ directly by defining `D(M)` to run `R(M, M)`: if `R` says `M` halts on `M`, enter an infinite loop; if `R` says `M` loops, immediately halt. Running `D(D)` yields an immediate contradiction!

> [!pause] Check your understanding
> Does the undecidability of the halting problem mean you can never prove a *specific* program (like `merge_sort`) halts?
>
> <details class="answer">
> <summary>Show answer</summary>
> Not at all! You can prove millions of specific programs halt (using loop invariants, ranking functions, and well-founded orderings). What is impossible is building a *single* general algorithm that correctly decides halting for *every* arbitrary program without ever looping or making an error.
> </details>
