---
id: TOC-01.02
title: "NFAs and subset construction"
level: L2
hard: false
prereqs: ["TOC-01.01"]
cues: ["nondeterministic finite automaton", "NFA", "epsilon transition", "subset construction", "powerset construction", "epsilon closure", "NFA simulation", "regular language equivalence", "state blow-up"]
---

> [!picture] Two ways to think about nondeterminism
> Think of an NFA either as **cloning itself** whenever multiple arrows leave a state (accepting if at least one surviving clone finishes in an accepting state), or as an **oracle guesser** that magically chooses the winning branch whenever a valid accepting path exists. Both views give the exact same definition of acceptance.

Designing a DFA directly for "the third symbol from the end is `1`" requires tracking the last three symbols ($2^3 = 8$ states). With a **nondeterministic finite automaton (NFA)**, you only need 4 states: loop on `0` or `1` in `q0`, guess that the current `1` is the third-from-last symbol and step to `q1`, then step on any symbol to `q2`, and any symbol to accepting state `q3`.

### Formal definition of an NFA (with $\varepsilon$-transitions)

An NFA is a 5-tuple $N = (Q, \Sigma, \delta, q_0, F)$ where:

- $\delta: Q \times \Sigma_\varepsilon \to \mathcal{P}(Q)$ maps each state and input symbol (or $\varepsilon$, the empty string) to a **set** of next states (possibly $\emptyset$).
- Here $\Sigma_\varepsilon = \Sigma \cup \{\varepsilon\}$, and $\mathcal{P}(Q)$ is the power set of $Q$.

An NFA accepts string $w = y_1 y_2 \dots y_m$ (where each $y_i \in \Sigma_\varepsilon$) if there exists a sequence of states $r_0, r_1, \dots, r_m \in Q$ such that:

1. $r_0 = q_0$,
2. $r_{i+1} \in \delta(r_i, y_{i+1})$ for all $0 \le i < m$, and
3. $r_m \in F$.

Because a missing transition simply returns $\emptyset$, dead branches vanish automatically without needing an explicit sink state.

### Epsilon closure

For any set of states $S \subseteq Q$, the **$\varepsilon$-closure** $E(S)$ is the set of all states reachable from some state in $S$ by following zero or more $\varepsilon$-transitions. You compute $E(S)$ with a standard graph BFS/DFS over the $\varepsilon$-edges.

### Subset construction (Rabin–Scott powerset construction)

Every NFA can be converted into an equivalent DFA by tracking the **exact set of NFA states** that could be active simultaneously. Given $N = (Q, \Sigma, \delta, q_0, F)$, define the DFA $D = (Q', \Sigma, \delta', q'_0, F')$ as follows:

- $Q' = \mathcal{P}(Q)$ (in practice, construct only subsets reachable from $q'_0$).
- $q'_0 = E(\{q_0\})$.
- For every subset $R \subseteq Q$ and symbol $a \in \Sigma$:

$$\delta'(R, a) = \bigcup_{r \in R} E(\delta(r, a))$$

- $F' = \{R \subseteq Q : R \cap F \neq \emptyset\}$.

```pseudo
function subset_construction(N):
    q0_prime = eps_closure({N.start})
    worklist = queue([q0_prime])
    seen = {q0_prime}
    delta_prime = {}
    while worklist not empty:
        R = worklist.pop()
        for a in N.alphabet:
            next_set = empty set
            for r in R:
                for t in N.delta(r, a):
                    next_set = next_set union eps_closure({t})
            delta_prime[(R, a)] = next_set
            if next_set not in seen:
                seen.add(next_set)
                worklist.push(next_set)
    F_prime = {R in seen : R intersects N.accepting is non-empty}
    return DFA(seen, N.alphabet, delta_prime, q0_prime, F_prime)
```

> [!why] Why subset construction is correct
> By induction on $|w|$, after reading any string $w$, the DFA state $R = \hat{\delta}'(q'_0, w)$ equals the exact set of states reachable in $N$ from $q_0$ along paths spelling $w$ (including $\varepsilon$-steps). Therefore $R \cap F \neq \emptyset$ if and only if at least one accepting path exists in $N$.

### The exponential blow-up is unavoidable

If $N$ has $n$ states, $D$ has at most $2^n$ states. Can we always do better? No. For $L_k = \{w \in \{0,1\}^* : \text{the } k\text{-th symbol from the end is } 1\}$:

- An NFA recognises $L_k$ with $k + 1$ states.
- Any equivalent DFA needs at least $2^k$ states: two distinct length-$k$ strings $u, v \in \{0,1\}^k$ differ at some position $j$ from the left ($1 \le j \le k$). Appending $0^{j-1}$ puts the differing bit at position $k$ from the end, so one of $u 0^{j-1}, v 0^{j-1}$ is in $L_k$ and the other is not. Thus all $2^k$ prefixes must lead to distinct DFA states.

### Simulating an NFA directly without building the DFA

In software, you rarely need to materialise all $2^n$ DFA states. To test whether an $m$-state NFA accepts a string of length $n$, simply maintain the current active state set $S \subseteq Q$ (stored as a bitmask or array of size $m$). After each symbol, compute $\bigcup_{r \in S} E(\delta(r, a))$. Each step takes $O(|Q| + |E|)$ time, giving worst-case $O(n \cdot |Q|^2)$ (or $O(n \cdot (|Q| + |E|))$ with careful deduplication) with zero exponential blow-up. This is the exact technique Russ Cox popularised for fast, ReDoS-proof regex engines.

> [!pause] Check your understanding
> Can you convert an NFA to a DFA for its complement $\overline{L(N)}$ by simply flipping the NFA's accepting states before running subset construction?
>
> <details class="answer">
> <summary>Show answer</summary>
> No. An NFA accepts if *some* path ends in $F$. Flipping $F$ to $Q \setminus F$ checks whether *some* path ends in a non-accepting state, which is usually true even for strings in $L(N)$! You must determinise with subset construction first, *then* flip $F'$ to $Q' \setminus F'$.
> </details>
