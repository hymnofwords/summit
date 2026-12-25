---
id: TOC-04.03
title: "Mapping reducibility and undecidable problems"
level: L5
hard: true
prereqs: ["TOC-04.02"]
cues: ["mapping reducibility", "many-one reduction", "A <=m B", "emptiness problem E_TM", "regularity problem REGULAR_TM", "equivalence problem EQ_TM", "Post Correspondence Problem", "PCP undecidable"]
---

> [!story] Passing the buck to a harder problem
> Once you know a single problem ($A_{\text{TM}}$) is undecidable, you rarely need another diagonalisation proof. Instead, you show that *if* a new problem $B$ had a decider, you could exploit it to build a decider for $A_{\text{TM}}$. That technique—**reducibility**—turns one impossibility theorem into an entire landscape of undecidable problems.

### Computable functions and mapping reducibility

A function $f: \Sigma^* \to \Sigma^*$ is **computable** if some Turing machine halts on every input $w$ leaving exactly $f(w)$ on its tape.

Language $A$ is **mapping reducible** (or **many-one reducible**) to language $B$, written $A \le_m B$, if there exists a computable function $f: \Sigma^* \to \Sigma^*$ such that for every string $w \in \Sigma^*$:

$$w \in A \iff f(w) \in B$$

Notice the symmetry of the biconditional: yes-instances must map to yes-instances, and no-instances must map to no-instances! Also, $f$ must **always halt**—it cannot solve $A$ by looping.

**Key theorems of mapping reducibility:**
1. If $A \le_m B$ and $B$ is **decidable**, then $A$ is decidable. (Contrapositive: if $A$ is undecidable, then $B$ is undecidable.)
2. If $A \le_m B$ and $B$ is **Turing-recognisable**, then $A$ is Turing-recognisable. (Contrapositive: if $A$ is *unrecognisable*, then $B$ is unrecognisable!)
3. $A \le_m B \iff \overline{A} \le_m \overline{B}$. (The exact same function $f$ reduces the complements!)

> [!watch] Never reduce in the wrong direction
> Showing $B \le_m A_{\text{TM}}$ only proves $B$ is "no harder than $A_{\text{TM}}$"—it tells you nothing about whether $B$ is undecidable! (Even $\emptyset \le_m A_{\text{TM}}$ is trivial.) To prove $B$ is undecidable, always reduce **$A_{\text{TM}}$ (known undecidable) $\le_m B$ (new target)**.

### Classic undecidable TM problems

#### Emptiness: $E_{\text{TM}} = \{\langle M \rangle : L(M) = \emptyset\}$

We show $A_{\text{TM}} \le_m \overline{E_{\text{TM}}}$ (which implies $E_{\text{TM}}$ is undecidable and, even better, shows $\overline{A_{\text{TM}}} \le_m E_{\text{TM}}$ so **$E_{\text{TM}}$ is unrecognisable**!).

Define the computable function $f(\langle M, w \rangle) = \langle M_{M,w} \rangle$, where the helper machine $M_{M,w}$ behaves on input $x$ as follows:

```pseudo
M_{M,w}(x):
    1. If x != w, REJECT.
    2. If x == w, run M on w; ACCEPT if M accepts.
```

Crucial check: $f$ does **not** run $M$ on $w$! It merely prints the code of $M_{M,w}$ with $\langle M \rangle$ and $w$ hard-coded inside it, so $f$ always halts quickly. Now check the two cases:
- If $\langle M, w \rangle \in A_{\text{TM}}$ ($M$ accepts $w$), then $L(M_{M,w}) = \{w\} \neq \emptyset$, so $\langle M_{M,w} \rangle \in \overline{E_{\text{TM}}}$.
- If $\langle M, w \rangle \notin A_{\text{TM}}$, then $L(M_{M,w}) = \emptyset$, so $\langle M_{M,w} \rangle \in E_{\text{TM}}$.

Therefore $E_{\text{TM}}$ is **undecidable and unrecognisable** (while $\overline{E_{\text{TM}}}$ is recognisable by dovetailing $M$ on all strings!).

#### Equivalence: $EQ_{\text{TM}} = \{\langle M_1, M_2 \rangle : L(M_1) = L(M_2)\}$

$EQ_{\text{TM}}$ is **neither Turing-recognisable nor co-Turing-recognisable**!
- Since $E_{\text{TM}} \le_m EQ_{\text{TM}}$ via $\langle M \rangle \mapsto \langle M, M_\emptyset \rangle$ (where $M_\emptyset$ immediately rejects every input), and $E_{\text{TM}}$ is unrecognisable, $EQ_{\text{TM}}$ is unrecognisable.
- To show $\overline{EQ_{\text{TM}}}$ is unrecognisable, reduce $\overline{A_{\text{TM}}} \le_m \overline{EQ_{\text{TM}}}$ by mapping $\langle M, w \rangle \mapsto \langle M_1, M_2 \rangle$ where $M_1$ rejects all inputs and $M_2(x)$ ignores $x$ and runs $M(w)$: then $L(M_1) = L(M_2) \iff M$ does not accept $w$! (So actually $A_{\text{TM}} \le_m \overline{EQ_{\text{TM}}}$? Wait—careful with polarity! If $M$ accepts $w$, $L(M_2) = \Sigma^* \neq \emptyset = L(M_1)$, so $\langle M_1, M_2 \rangle \in \overline{EQ_{\text{TM}}}$. Thus $\overline{A_{\text{TM}}} \le_m EQ_{\text{TM}}$! And to prove $\overline{EQ_{\text{TM}}}$ is unrecognisable, map $\langle M, w \rangle$ so $L(M_1) = L(M_2)$ when $M$ *accepts* $w$—set $M_1$ to accept *everything* ($\Sigma^*$), and $M_2(x)$ runs $M(w)$! Then $\langle M, w \rangle \in \overline{A_{\text{TM}}} \iff L(M_2) = \emptyset \neq \Sigma^* = L(M_1) \iff \langle M_1, M_2 \rangle \in \overline{EQ_{\text{TM}}}$.) That proves *neither* $EQ_{\text{TM}}$ nor its complement is recognisable!

### Post Correspondence Problem (PCP): undecidability without machines

Undecidability isn't limited to programs talking about programs. In **PCP**, you are given a finite set of dominoes $\left\{\left[\frac{t_1}{b_1}\right], \dots, \left[\frac{t_k}{b_k}\right]\right\}$ where $t_i, b_i \in \Sigma^+$ are non-empty strings. Can you arrange a non-empty sequence of dominoes (repeats allowed) so the concatenated top string equals the concatenated bottom string?

By constructing dominoes that force any match to spell out an accepting computation history $C_0 \# C_1 \# \dots \# C_m$ of $M$ on $w$, we obtain $A_{\text{TM}} \le_m \text{PCP}$. Thus **PCP is undecidable**—and reducing *from* PCP proves CFG ambiguity, CFG universality ($ALL_{\text{CFG}}$), and matrix mortality are all undecidable!

> [!pause] Check your understanding
> In the proof of $A_{\text{TM}} \le_m \overline{E_{\text{TM}}}$, what mistake happens if you try to make $f(\langle M, w \rangle)$ first simulate $M$ on $w$ and then output a fixed yes/no machine?
>
> <details class="answer">
> <summary>Show answer</summary>
> $M$ might **loop forever** on $w$! Then $f$ would fail to halt, violating the requirement that a mapping reduction function must be total and computable on every input.
> </details>
