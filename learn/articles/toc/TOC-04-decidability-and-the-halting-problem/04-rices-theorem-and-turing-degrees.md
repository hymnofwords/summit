---
id: TOC-04.04
title: "Rice's theorem and Turing degrees"
level: L5
hard: true
prereqs: ["TOC-04.03"]
cues: ["Rice's theorem", "semantic property", "syntactic property", "non-trivial property", "Turing reducibility", "oracle Turing machine", "Turing degrees", "arithmetical hierarchy", "jump operator"]
---

> [!story] The one-line hammer for program analysis
> Checking whether a program's source code contains a `for` loop takes milliseconds. Checking whether a program ever outputs a negative number, ever calls a dead function, or always accepts palindromes is **impossible** in general. Henry Gordon Rice proved in 1953 that this isn't bad luck—it is a universal law covering *every* non-trivial property of what a program computes.

### Rice's theorem

Let $\mathcal{P}$ be a property of Turing-machine descriptions, expressed as a language of encodings $P = \{\langle M \rangle : M \text{ has property } \mathcal{P}\}$. Call $P$ a **semantic property** (a property of the *language* $L(M)$, not the code of $M$) if:

$$L(M_1) = L(M_2) \implies (\langle M_1 \rangle \in P \iff \langle M_2 \rangle \in P)$$

Call $P$ **non-trivial** if there exists at least one TM $M_{\text{yes}}$ with $\langle M_{\text{yes}} \rangle \in P$ and at least one TM $M_{\text{no}}$ with $\langle M_{\text{no}} \rangle \notin P$.

**Theorem (Rice, 1953).** Every non-trivial semantic property of Turing-recognisable languages is **undecidable**.

#### Complete proof (in 8 lines!)

Without loss of generality, assume the empty language $\emptyset$ does **not** satisfy $P$ (if $\emptyset$ satisfies $P$, apply the proof to $\overline{P}$ instead, since decidability is closed under complement). Because $P$ is non-trivial, there exists some TM $T$ such that $\langle T \rangle \in P$ (so $L(T) \neq \emptyset$).

We reduce $A_{\text{TM}} \le_m P$. Given $\langle M, w \rangle$, output $\langle M' \rangle$ where $M'$ ignores nothing and behaves on input $x$ as:

```pseudo
M'(x):
    1. Run M on w. (Ignore x while doing this.)
    2. If M accepts w, simulate T on x and accept iff T accepts x.
```

Check the two cases:
- If $M$ accepts $w$, then $L(M') = L(T)$, so $\langle M' \rangle \in P$ (because $P$ is semantic and $\langle T \rangle \in P$).
- If $M$ does *not* accept $w$ (rejects or loops), then $M'$ never reaches step 2, so $L(M') = \emptyset$, and hence $\langle M' \rangle \notin P$.

Thus $\langle M, w \rangle \in A_{\text{TM}} \iff \langle M' \rangle \in P$. Since $A_{\text{TM}}$ is undecidable, $P$ is undecidable!

### When Rice's theorem applies—and when it doesn't

| question about a TM $M$ | applies? | decidable? |
|---|---|---|
| Is $L(M)$ regular / context-free / finite? | **Yes** | undecidable |
| Is $L(M) = \emptyset$ or $L(M) = \Sigma^*$? | **Yes** | undecidable |
| Does $M$ accept the specific string `"01"`? | **Yes** | undecidable |
| Does $M$ contain exactly 17 states? | No (syntactic) | **decidable** |
| Does $M$ move left within 100 steps on input `""`? | No (depends on run) | **decidable** |
| Does $M$ accept some string in at most 500 steps? | No (time-bounded) | **decidable** |
| Is $M$ the *minimum-state* TM for its language? | No (depends on $|Q|$) | undecidable (not by Rice) |
| Is $L(M)$ either empty or non-empty? | No (trivial!) | **decidable** (always yes) |

> [!watch] Two inputs are not Rice's theorem directly
> Rice's theorem strictly concerns properties of a **single** language $L(M)$. For $EQ_{\text{TM}} = \{\langle M_1, M_2 \rangle : L(M_1) = L(M_2)\}$, fix one machine $M_1$ with a known language (say $M_\emptyset$) to get the single-machine slice $E_{\text{TM}}$—then Rice's theorem kills the slice, hence $EQ_{\text{TM}}$ is undecidable too!

### Beyond undecidability: oracles and Turing degrees

Is every undecidable problem equally hard? Not at all! An **oracle Turing machine** $M^B$ is a TM equipped with a magical black-box subroutine that answers membership queries "$x \in B$?" in a single step.

We say $A$ is **Turing reducible** to $B$, written $A \le_T B$, if there exists an oracle decider $M^B$ that decides $A$. Unlike mapping reducibility, Turing reducibility allows *multiple* queries and negating answers (so $\overline{A_{\text{TM}}} \le_T A_{\text{TM}}$, even though $\overline{A_{\text{TM}}} \not\le_m A_{\text{TM}}$!).

Define equivalence $A \equiv_T B \iff (A \le_T B \text{ and } B \le_T A)$. The equivalence classes are called **Turing degrees**—a rich hierarchy of levels of uncomputability:
- **Degree $\mathbf{0}$:** all decidable problems.
- **Degree $\mathbf{0}'$ (the halting jump):** $A_{\text{TM}}$, $HALT_{\text{TM}}$, $E_{\text{TM}}$, and PCP are all Turing-equivalent to one another!
- **Strictly higher ($\mathbf{0}''$):** Give a machine an oracle for $HALT_{\text{TM}}$, and consider *its* own halting problem $HALT_{\text{TM}}^{HALT_{\text{TM}}}$. The exact same diagonalisation proves it is strictly harder than $\mathbf{0}'$—and $EQ_{\text{TM}}$ sits right here in $\mathbf{0}''$! Repeating this **Turing jump** builds an infinite ladder of ever-harder uncomputable problems.

> [!pause] Check your understanding
> Is the property $P = \{\langle M \rangle : M \text{ has at least one useless state never entered on any input}\}$ covered by Rice's theorem?
>
> <details class="answer">
> <summary>Show answer</summary>
> **No**, because it is **not** a semantic property! Two TMs can recognise the exact same language $L(M)$, one with an extra unreachable dead state and one without. (It *is* undecidable, because testing whether a state is reachable can reduce from $A_{\text{TM}}$—just attach an unreachable accepting step after calling $M(w)$—so undecidability still holds, just not directly from Rice's theorem.)
> </details>
