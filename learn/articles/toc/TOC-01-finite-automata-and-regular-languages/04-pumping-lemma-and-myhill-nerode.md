---
id: TOC-01.04
title: "Pumping lemma and Myhill-Nerode"
level: L3
hard: true
prereqs: ["TOC-01.01", "MTH-02"]
cues: ["pumping lemma for regular languages", "proving non-regularity", "Myhill-Nerode theorem", "distinguishing extensions", "indistinguishability equivalence", "DFA minimisation", "Hopcroft algorithm", "table-filling algorithm", "unique minimum DFA"]
---

> [!story] The pigeonhole trap
> Imagine a DFA with $p$ states reading a string of length $p$. As it steps through the start state and $p$ transitions, it visits $p + 1$ states. By the **pigeonhole principle**, at least one state must be visited twice. The loop between those two visits can be skipped or repeated arbitrarily many times, and the automaton cannot tell the difference.

This single observation gives us a sharp boundary between what finite memory can and cannot compute.

### The pumping lemma for regular languages

**Theorem (Pumping Lemma).** If $L$ is a regular language, then there exists an integer $p \ge 1$ (the **pumping length**) such that every string $s \in L$ with $|s| \ge p$ can be split into three substrings $s = xyz$ satisfying:

1. $|xy| \le p$,
2. $|y| \ge 1$ (so $y \neq \varepsilon$), and
3. $xy^i z \in L$ for every integer $i \ge 0$.

Condition 1 holds because we look at the *first* repeated state within the first $p$ characters (visits $0, 1, \dots, p$). Condition 2 guarantees the loop consumes at least one character. Condition 3 lets us repeat the loop $i$ times (including $i = 0$, removing $y$ altogether).

To prove $L$ is **not** regular by contradiction, play the adversarial quantifier game:

1. Assume $L$ is regular, so an adversary hands you some pumping length $p \ge 1$ (you cannot choose $p$!).
2. **You** pick a clever string $s \in L$ with $|s| \ge p$ (usually defined in terms of $p$).
3. The **adversary** chooses *any* valid split $s = xyz$ with $|xy| \le p$ and $|y| \ge 1$.
4. **You** pick an integer $i \ge 0$ (often $i = 0$ or $i = 2$) and show $xy^i z \notin L$ for *every* legal split.

#### Worked proof: $L = \{0^n 1^n : n \ge 0\}$ is not regular

Suppose for contradiction $L$ is regular with pumping length $p$. Choose $s = 0^p 1^p \in L$; clearly $|s| = 2p \ge p$. For any split $s = xyz$ with $|xy| \le p$ and $|y| \ge 1$, the substring $y$ consists solely of `0`s: say $y = 0^k$ with $k \ge 1$. Pumping up with $i = 2$ produces $xy^2 z = 0^{p+k} 1^p$. Since $p + k \neq p$, we have $xy^2 z \notin L$, a contradiction. Therefore $L$ is not regular.

> [!watch] Pumping fails on some non-regular languages
> The pumping lemma is only a *necessary* condition. Non-regular languages exist that still satisfy the lemma (for instance, $\{c^k 0^n 1^n : k \ge 1, n \ge 0\} \cup \{0^m 1^n : m, n \ge 0\}$ with $p = 1$, because any string starting with `c` can pump `c`, and strings without `c` are unrestricted). When the pumping lemma gets awkward, use Myhill-Nerode instead.

### The Myhill-Nerode theorem

For any language $L \subseteq \Sigma^*$, define the **indistinguishability relation** $\equiv_L$ on strings $x, y \in \Sigma^*$:

$$x \equiv_L y \iff \forall z \in \Sigma^*,\; (xz \in L \iff yz \in L)$$

Two prefixes are equivalent if no **distinguishing extension** $z$ can separate them. Clearly $\equiv_L$ is an equivalence relation (reflexive, symmetric, transitive). Its number of equivalence classes is called the **index** of $\equiv_L$.

**Theorem (Myhill-Nerode).** A language $L$ is regular if and only if $\equiv_L$ has a finite index $k$. Moreover:

1. Every DFA recognising $L$ has at least $k$ states.
2. There is a **unique** (up to state renaming) minimum DFA recognising $L$, and it has exactly $k$ states: its states are the equivalence classes $[x]$, start state is $[\varepsilon]$, transitions are $\delta([x], a) = [xa]$, and accepting states are $\{[x] : x \in L\}$.

Notice how clean Myhill-Nerode makes non-regularity proofs! For $L = \{0^n 1^n : n \ge 0\}$, consider the infinite set of prefixes $\{0^0, 0^1, 0^2, \dots\}$. For any $i \neq j$, the extension $z = 1^i$ separates them: $0^i 1^i \in L$ while $0^j 1^i \notin L$. Thus $\equiv_L$ has infinitely many classes, so $L$ is not regular. No adversarial pumping game required!

### Minimising a DFA

To minimise a DFA $M = (Q, \Sigma, \delta, q_0, F)$:

1. **Remove unreachable states** using BFS/DFS from $q_0$.
2. **Partition refinement (or table-filling):** Start with two equivalence classes: accepting states $F$ and non-accepting states $Q \setminus F$. Repeatedly split any class $B$ if two states $p, q \in B$ transition on some symbol $a \in \Sigma$ into *different* current classes. Stop when no class splits.
3. Merge each final class into a single state.

Naive table-filling runs in $O(|\Sigma| \cdot |Q|^2)$ time. **Hopcroft's algorithm** always refines using the *smaller* half of each split block, achieving $O(|\Sigma| \cdot |Q| \log |Q|)$ time—the fastest known general DFA minimisation algorithm.

> [!pause] Check your understanding
> Prove that $L = \{a^{n^2} : n \ge 0\}$ (unary strings whose length is a perfect square) is not regular using the pumping lemma.
>
> <details class="answer">
> <summary>Show answer</summary>
> Assume pumping length $p$. Pick $s = a^{p^2} \in L$. Any split $s = xyz$ with $|xy| \le p$ and $|y| \ge 1$ has $1 \le |y| \le p$. Then $|xy^2 z| = p^2 + |y|$, which satisfies $p^2 < p^2 + |y| \le p^2 + p < p^2 + 2p + 1 = (p+1)^2$. Since it lies strictly between consecutive squares, $xy^2 z \notin L$.
> </details>
