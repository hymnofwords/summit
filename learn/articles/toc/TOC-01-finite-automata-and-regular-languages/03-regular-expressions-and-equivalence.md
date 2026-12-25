---
id: TOC-01.03
title: "Regular expressions and equivalence"
level: L3
hard: false
prereqs: ["TOC-01.02"]
cues: ["regular expression", "Kleene star", "Kleene theorem", "Thompson construction", "GNFA", "state elimination", "regular operations", "closure under concatenation", "reversal of regular language"]
---

> [!story] From wiring diagrams to algebra
> Automata feel like circuit diagrams: boxes, arrows, and states. **Regular expressions** feel like algebra: formulas built from symbols, union, concatenation, and repetition. Stephen Kleene proved in 1956 that these two worlds have identical expressive power—every formula compiles to an automaton, and every automaton reduces to a formula.

### Formal syntax and semantics

Given an alphabet $\Sigma$, the **regular expressions** over $\Sigma$ and the languages they denote are defined recursively:

| expression $R$ | language $L(R)$ | meaning |
|---|---|---|
| $a \in \Sigma$ | $\{a\}$ | single symbol |
| $\varepsilon$ | $\{\varepsilon\}$ | empty string |
| $\emptyset$ | $\emptyset$ | empty language (no strings) |
| $R_1 \cup R_2$ (often `R1\|R2`) | $L(R_1) \cup L(R_2)$ | union (choice) |
| $R_1 \circ R_2$ (often `R1R2`) | $\{xy : x \in L(R_1), y \in L(R_2)\}$ | concatenation |
| $R_1^*$ | $\bigcup_{k=0}^\infty L(R_1)^k$ | Kleene star (zero or more) |

Operator precedence from highest to lowest is: Kleene star ($^*$), concatenation, union ($\cup$). Note the crucial distinction between $\emptyset$ (contains 0 strings) and $\varepsilon$ (contains 1 string, of length 0): $L(\emptyset^*) = \{\varepsilon\}$, while $L(R \emptyset) = \emptyset$.

Common shorthand includes $R^+ = RR^*$ (one or more), $R? = R \cup \varepsilon$ (optional), and $\Sigma$ for the union of all single symbols in the alphabet.

### Direction 1: Regular expression to NFA (Thompson's construction)

We prove by structural induction on $R$ that every regular expression has an equivalent NFA. In **Thompson's construction**, every intermediate NFA maintains a clean invariant: exactly one start state and exactly one accepting state (no outgoing edges from the accept state, no incoming edges to the start state).

- **Base cases:** For $a \in \Sigma$, create two states $s \xrightarrow{a} t$. For $\varepsilon$, create $s \xrightarrow{\varepsilon} t$. For $\emptyset$, create two states $s$ and $t$ with no transition between them.
- **Union ($R_1 \cup R_2$):** Create a new start $s$ and new accept $t$. Add $\varepsilon$-edges from $s$ to both $N_1$'s and $N_2$'s starts, and from both accept states to $t$.
- **Concatenation ($R_1 R_2$):** Add an $\varepsilon$-edge from $N_1$'s accept state to $N_2$'s start state (or merge them). Start is $N_1$'s start; accept is $N_2$'s accept.
- **Kleene star ($R_1^*$):** Create new start $s$ and accept $t$. Add $\varepsilon$-edges: $s \to s_1$ (enter loop), $s \to t$ (skip entirely for $\varepsilon$), $t_1 \to s_1$ (repeat), and $t_1 \to t$ (exit).

Notice the resulting NFA has at most $2|R|$ states and at most $4|R|$ transitions—strictly linear in the size of the regex. That is why Thompson's construction combined with active-set simulation guarantees $O(|R| \cdot |w|)$ matching time on any input string $w$.

### Direction 2: DFA/NFA to regular expression (state elimination / GNFA)

To go back from an automaton to a regular expression, convert the automaton into a **generalised NFA (GNFA)** where transition labels may be arbitrary regular expressions instead of single symbols.

1. Add a new start state $q_{\text{start}}$ with an $\varepsilon$-edge to the old start state (no incoming edges to $q_{\text{start}}$).
2. Add a new single accept state $q_{\text{accept}}$ with $\varepsilon$-edges from every old accept state (no outgoing edges from $q_{\text{accept}}$).
3. Merge any parallel edges $u \xrightarrow{R_1} v$ and $u \xrightarrow{R_2} v$ into $u \xrightarrow{R_1 \cup R_2} v$.
4. Repeatedly pick any internal state $q_{\text{rip}} \notin \{q_{\text{start}}, q_{\text{accept}}\}$ and eliminate it. For every ordered pair $(q_i, q_j)$ of remaining states ($q_i \neq q_{\text{accept}}, q_j \neq q_{\text{start}}$) such that edges $q_i \xrightarrow{R_1} q_{\text{rip}}$, $q_{\text{rip}} \xrightarrow{R_2} q_{\text{rip}}$, and $q_{\text{rip}} \xrightarrow{R_3} q_j$ exist, update the direct edge label $R_4$ from $q_i$ to $q_j$ to:

$$R_4' = R_4 \cup (R_1 R_2^* R_3)$$

(If no direct edge existed, treat $R_4 = \emptyset$; if $q_{\text{rip}}$ has no self-loop, treat $R_2 = \emptyset$ so $R_2^* = \varepsilon$.)
5. When only $q_{\text{start}}$ and $q_{\text{accept}}$ remain, the single regex on the edge $q_{\text{start}} \to q_{\text{accept}}$ recognises the exact original language.

> [!watch] Watch the exponential formula blow-up
> Although every DFA yields an equivalent regex, state elimination can produce a regex of size $2^{\Omega(n)}$ in the worst case because each ripped state duplicates expressions across pairs $(q_i, q_j)$. The order of state elimination strongly affects output length.

### More closure properties for free

Thompson's construction immediately proves regular languages are closed under **union**, **concatenation**, and **Kleene star** (in addition to complement, intersection, and difference from [[TOC-01.01]]). **Reversal** $L^R = \{w^R : w \in L\}$ is also regular: take an NFA for $L$, reverse every transition arrow, make the old start the single accepting state, and add a new start with $\varepsilon$-edges to all old accepting states.

> [!pause] Check your understanding
> Apply the state-elimination formula to a 2-state DFA (plus new start and accept) representing binary strings with an even number of `1`s: `s -> q0` ($\varepsilon$), `q0 -> q0` (`0`), `q0 -> q1` (`1`), `q1 -> q0` (`1`), `q1 -> q1` (`0`), `q0 -> t` ($\varepsilon$). What regex do you get after ripping `q1` then `q0`?
>
> <details class="answer">
> <summary>Show answer</summary>
> Ripping `q1` adds the self-loop `1 0* 1` onto `q0` (joining the existing `0` loop), giving `q0` a total self-loop of `(0 ∪ 10*1)`. Then ripping `q0` gives `(0 ∪ 10*1)*`, which matches all binary strings with an even number of `1`s.
> </details>
