---
id: TOC-03.04
title: "Deciders, recognisers and enumerators"
level: L4
hard: false
prereqs: ["TOC-03.03"]
cues: ["decidable language", "Turing-recognisable", "recursively enumerable", "co-Turing-recognisable", "Post theorem", "enumerator", "recursive language", "semi-decidable"]
---

> [!picture] Two ways to answer a question
> Suppose you want to know whether a program has a bug on *some* input. If you run the program on inputs one by one, you will eventually catch a bug if one exists—you get a definite **yes**. If there is no bug, you search forever and never know for sure. That difference separates **recognisable** from **decidable**.

### Decidable vs Turing-recognisable languages

Every TM $M$ defines a language $L(M) = \{w \in \Sigma^* : M \text{ accepts } w\}$. Because a TM can accept, reject, or loop forever on input $w$, we get two fundamental classes:

- A language $L$ is **Turing-recognisable** (also called **recursively enumerable (RE)** or **semi-decidable**) if there exists a TM $M$ such that $L(M) = L$. On $w \in L$, $M$ must accept; on $w \notin L$, $M$ may either reject **or loop forever**.
- A language $L$ is **Turing-decidable** (also called **decidable** or **recursive**) if there exists a TM $M$ (a **decider**) such that $L(M) = L$ *and $M$ halts on every input* $w \in \Sigma^*$.

A language $L$ is **co-Turing-recognisable** if its complement $\overline{L} = \Sigma^* \setminus L$ is Turing-recognisable.

Clearly every decidable language is both recognisable and co-recognisable (just swap $q_{\text{acc}}$ and $q_{\text{rej}}$ in the decider). The converse is a foundational theorem!

### Post's theorem (the complement characterisation)

**Theorem.** A language $L$ is decidable if and only if both $L$ and $\overline{L}$ are Turing-recognisable.

**Proof ($\Leftarrow$).** Suppose TM $M_1$ recognises $L$ and TM $M_2$ recognises $\overline{L}$. Build a decider $D$ that takes input $w$ and simulates $M_1(w)$ and $M_2(w)$ **in parallel** (interleaving one step of $M_1$ with one step of $M_2$—a technique called *dovetailing*):

- If $M_1$ accepts $w$, $D$ halts and **accepts**.
- If $M_2$ accepts $w$, $D$ halts and **rejects**.

Since every string $w \in \Sigma^*$ lies in *either* $L$ *or* $\overline{L}$, exactly one of $M_1(w)$ or $M_2(w)$ is guaranteed to accept in finite time. Thus $D$ halts on every input and decides $L$!

> [!why] Why this matters for undecidability
> Immediately after proving $A_{\text{TM}}$ is recognisable ([[TOC-03.03]]) and undecidable ([[TOC-04.02]]), Post's theorem tells us for free that $\overline{A_{\text{TM}}}$ is not even Turing-recognisable! No algorithm can even list all pairs $\langle M, w \rangle$ where $M$ fails to accept $w$.

### Enumerators

An **enumerator** is a TM with an attached write-only printer tape. It takes no input, runs forever (or halts), and occasionally prints strings from $\Sigma^*$. The language enumerated by $E$ is the set of all strings it eventually prints (duplicates allowed, order arbitrary).

**Theorem.** A language $L$ is Turing-recognisable if and only if some enumerator enumerates $L$.

- **Enumerator $\to$ Recogniser:** On input $w$, run $E$ and compare each printed string to $w$. If $w$ ever appears, accept. (If $w \notin L$, this loops forever, which is allowed for a recogniser.)
- **Recogniser $\to$ Enumerator:** Let $s_1, s_2, s_3, \dots$ be a computable list of all strings in $\Sigma^*$ (e.g. in shortlex order). We cannot run $M(s_1)$ to completion before starting $M(s_2)$ because $M(s_1)$ might loop! Instead, **dovetail** in stages:

```pseudo
for stage i = 1, 2, 3, ...:
    for j = 1 to i:
        simulate M on s_j for exactly i steps
        if M accepts s_j:
            print s_j
```

Any string $s_k \in L$ is accepted by $M$ in some finite number of steps $t$, so it is guaranteed to be printed no later than stage $i = \max(k, t)$.

### Closure properties of decidable and recognisable languages

| operation | decidable? | recognisable? |
|---|---|---|
| union $L_1 \cup L_2$ | Yes | Yes (dovetail both machines) |
| intersection $L_1 \cap L_2$ | Yes | Yes (run one, then the other) |
| concatenation $L_1 L_2$ | Yes | Yes (dovetail all splits $w = uv$) |
| Kleene star $L^*$ | Yes | Yes (dovetail all partitions) |
| complement $\overline{L}$ | Yes | **No** (witness: $A_{\text{TM}}$) |

Notice also that if a language is **decidable**, an enumerator can print it in **strictly increasing lexicographical order** (just test $s_1, s_2, \dots$ in order using the decider). Conversely, any infinite language enumerated in strictly increasing order is decidable!

> [!pause] Check your understanding
> If $L$ is enumerable in strictly increasing shortlex order (and $L$ is infinite), why is $L$ decidable?
>
> <details class="answer">
> <summary>Show answer</summary>
> On input $w$, run the enumerator until it prints either $w$ (accept) or any string strictly greater than $w$ in shortlex order (reject—because $w$ can never appear later). Since $L$ is infinite, the enumerator is guaranteed to eventually surpass $w$, so this decider always halts.
> </details>
