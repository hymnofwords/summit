---
id: TOC-01.01
title: "DFAs and regular languages"
level: L2
hard: false
prereqs: ["MTH-02", "STR-01"]
cues: ["deterministic finite automaton", "DFA 5-tuple", "transition function", "regular language", "product construction", "closure properties of regular languages", "divisibility DFA", "extended transition function", "dead state"]
---

> [!story] The turnstile with a short memory
> A subway turnstile is a tiny computer. It sits in one of two states: `locked` or `unlocked`. Inserting a coin moves it to `unlocked`; pushing the bar moves it back to `locked`. It does not remember how many coins you inserted last Tuesday, or whether you are the hundredth passenger today. That deliberate amnesia is the defining feature of a finite automaton.

When you feed a string to a **deterministic finite automaton (DFA)**, the machine starts in a fixed initial state, reads symbols strictly left to right without ever backing up, and changes state according to a fixed lookup table. Because the set of states is finite, the machine processes a string of length $n$ in $O(n)$ steps using $O(1)$ working memory.

![Three-state DFA accepting binary strings ending in 01](img/overview.svg)

### Formal definition

A DFA is a 5-tuple $M = (Q, \Sigma, \delta, q_0, F)$ where:

- $Q$ is a finite, non-empty set of **states**.
- $\Sigma$ is a finite input **alphabet** (such as $\{0, 1\}$ or ASCII bytes).
- $\delta: Q \times \Sigma \to Q$ is the total **transition function**: from every state and on every input symbol, there is exactly one next state.
- $q_0 \in Q$ is the **start state**.
- $F \subseteq Q$ is the set of **accepting** (or final) states.

To run $M$ on a full string $w \in \Sigma^*$, define the **extended transition function** $\hat{\delta}: Q \times \Sigma^* \to Q$ inductively:

$$\hat{\delta}(q, \varepsilon) = q, \qquad \hat{\delta}(q, wa) = \delta(\hat{\delta}(q, w), a)$$

Here $\varepsilon$ denotes the empty string. The **language recognised by $M$** is $L(M) = \{w \in \Sigma^* : \hat{\delta}(q_0, w) \in F\}$. A language $L \subseteq \Sigma^*$ is called **regular** if there exists some DFA $M$ such that $L(M) = L$.

> [!watch] Missing transitions are a trap
> Because $\delta$ is a total function, every `(state, symbol)` pair must have a destination. In diagrams, omitted arrows imply a transition to a non-accepting **dead state** (also called a sink or trap state) that loops to itself on every symbol in $\Sigma$. Forgetting this dead state causes bugs when complementing a DFA.

### Designing DFAs by tracking invariants

The cleanest way to design a DFA is to give each state a precise English meaning describing what holds about the prefix read so far.

Consider $L = \{w \in \{0,1\}^* : w \text{ interpreted in binary is divisible by } 3\}$ (with $\varepsilon$ treated as $0$, or excluding $\varepsilon$ if you want non-empty strings). As bits arrive from most significant to least significant, appending bit $b \in \{0, 1\}$ transforms the integer value $v$ into $2v + b$. Under modulo 3 arithmetic, the only invariant needed is $r = v \bmod 3 \in \{0, 1, 2\}$.

| current state $r$ | on input `0` ($2r \bmod 3$) | on input `1` ($(2r+1) \bmod 3$) | accepting? |
|---:|---:|---:|---|
| `q0` (rem 0) | `q0` | `q1` | yes |
| `q1` (rem 1) | `q2` | `q0` | no |
| `q2` (rem 2) | `q1` | `q2` | no |

Starting at `q0`, tracing `110` (6 in binary) yields `q0 -> q1 -> q0 -> q0`, which accepts. Tracing `101` (5) yields `q0 -> q1 -> q2 -> q2`, which rejects.

```python
def accepts_dfa(transitions, start, accepting, word):
    state = start
    for ch in word:
        state = transitions[(state, ch)]
    return state in accepting
```

### Product construction and closure properties

Regular languages are closed under Boolean operations, and DFAs let us prove this constructively:

- **Complement ($\overline{L} = \Sigma^* \setminus L$):** Keep $Q, \Sigma, \delta, q_0$ identical and replace $F$ with $Q \setminus F$. This works *only* because a DFA is deterministic and total; flipping accepting states on an NFA breaks!
- **Union ($L_1 \cup L_2$) and intersection ($L_1 \cap L_2$):** Given DFAs $M_1 = (Q_1, \Sigma, \delta_1, q_{0,1}, F_1)$ and $M_2 = (Q_2, \Sigma, \delta_2, q_{0,2}, F_2)$, build the **product automaton** with state set $Q = Q_1 \times Q_2$, start state $(q_{0,1}, q_{0,2})$, and transition $\delta((q_1, q_2), a) = (\delta_1(q_1, a), \delta_2(q_2, a))$. For union, set $F = (F_1 \times Q_2) \cup (Q_1 \times F_2)$. For intersection, set $F = F_1 \times F_2$. For set difference $L_1 \setminus L_2$, set $F = F_1 \times (Q_2 \setminus F_2)$.

The product machine has $|Q_1| \cdot |Q_2|$ states, though many pairs may be unreachable from the start state and can be pruned with a simple BFS or DFS.

> [!pause] Check your understanding
> How many states do you need in a product DFA recognising strings over $\{0,1\}$ that both have an even number of `0`s and represent a binary number divisible by 3?
>
> <details class="answer">
> <summary>Show answer</summary>
> At most $2 \times 3 = 6$ states, tracking `(parity_of_zeros, value_mod_3)`. Because both coordinates can reach every combination (check starting from `(0,0)`: `0` goes to `(1,0)`, `1` goes to `(0,1)`, etc.), all 6 states are reachable and needed.
> </details>
