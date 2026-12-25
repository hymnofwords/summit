## The 60-second version

A **finite automaton** is the simplest model of a computer: it reads an input string one symbol at a time, updates a state drawn from a finite set $Q$, and accepts or rejects when the string ends. Because it has only $O(1)$ memory (which state it is currently in), it cannot count arbitrarily high.

A **deterministic finite automaton (DFA)** has exactly one transition for every `(state, symbol)` pair ([[TOC-01.01]]). A **nondeterministic finite automaton (NFA)** may branch into several states at once or jump along $\varepsilon$-transitions without consuming input. Remarkably, **subset construction** converts any $n$-state NFA into an equivalent DFA with at most $2^n$ states, so DFAs and NFAs recognise the exact same class of **regular languages** ([[TOC-01.02]]).

**Regular expressions** describe the same languages declaratively using union, concatenation, and Kleene star; **Kleene's theorem** proves equivalence via Thompson's construction and state elimination ([[TOC-01.03]]). Finally, the **pumping lemma** lets you prove languages like $\{0^n 1^n\}$ are not regular, while the **Myhill-Nerode theorem** characterises regularity exactly and gives the unique minimum DFA ([[TOC-01.04]]).

## Use this when

**Building a lexer, protocol validator, or streaming matcher** that must run in strict $O(n)$ time and $O(1)$ working memory per input character ([[TOC-01.01]]).

**Compiling regular expressions safely** without catastrophic backtracking. NFA simulation runs in $O(nm)$ time, avoiding the exponential blow-up of naive backtracking regex engines ([[TOC-01.02]], [[TOC-01.03]]).

**Deciding whether finite memory suffices** for a parsing or validation problem before attempting to write a regex ([[TOC-01.04]]).

**Minimising a state machine** generated from specifications or composed by product construction ([[TOC-01.04]]).

**Not this topic:** matching arbitrarily nested parentheses, HTML tags, or arithmetic expressions requires a stack and belongs to context-free grammars ([[TOC-02]]). Substring search algorithms like KMP build specialised automata on strings ([[STR-01]]).

### How much of the past matters?

A machine must accept a string if it contains an even number of ones. After reading a thousand symbols, what would you need to tell a friend so they could finish the job?

Tell them just even or odd. A zero leaves that answer alone and a one flips it. Start in even because zero ones have appeared. These two possible messages are the states of the machine. Try the empty string too. It ends where it starts, so the machine accepts it.

## When you're stuck on a problem like this

1. **Identify what the machine must remember** after reading a prefix $x$. If finitely many equivalence classes suffice, those classes are your DFA states ([[TOC-01.01]], [[TOC-01.04]]).
2. **Try an NFA first.** Guessing where a pattern begins or branching on alternatives is usually far smaller and clearer than tracking all partial matches deterministically ([[TOC-01.02]]).
3. **Use product construction** for intersection, union, or difference of two regular languages: states are pairs $(q_1, q_2) \in Q_1 \times Q_2$.
4. **Watch for unbounded counting.** If accepting depends on matching two unbounded counts, suspect non-regularity and test the pumping lemma or find infinitely many pairwise distinguishable prefixes ([[TOC-01.04]]).
5. **Convert regex to DFA only when needed.** On small patterns, minimising the DFA after subset construction keeps tables compact; on large patterns, simulate the active NFA state set directly.

### Three classic pitfalls

**Forgetting the dead state in a DFA.** Every `(state, symbol)` pair needs a defined transition. Missing transitions are implicit transitions to a non-accepting trap state that loops to itself on every symbol.

**Misusing the pumping lemma backwards.** The pumping lemma gives a *necessary* condition for regularity, not a sufficient one. Passing the pumping test does not prove a language is regular; failing it proves it is not.

**Confusing regex features with regular languages.** Backreferences like `(.*)\1` in programming-language regex libraries recognise non-regular languages and make matching NP-complete.

### Testing your intuition on a language

Ask: "If someone reads a prefix $x$ and hands me only a finite note summarizing what happened, what must be on that note so I can finish deciding $xz \in L$ for any suffix $z$?" For "binary strings divisible by 5", the note only needs `value mod 5` (5 states). For "strings of `a`s followed by the same number of `b`s", no finite note can store an unbounded count of `a`s.

## Cheat card

| concept | definition / result |
|---|---|
| DFA | 5-tuple $(Q, \Sigma, \delta, q_0, F)$ with $\delta: Q \times \Sigma \to Q$ |
| NFA | $\delta: Q \times (\Sigma \cup \{\varepsilon\}) \to \mathcal{P}(Q)$ |
| subset construction | $n$-state NFA $\to$ DFA with $\le 2^n$ states |
| regular operations | union $\cup$, concatenation $\cdot$, Kleene star $^*$ |
| closure properties | closed under $\cup, \cap, \cdot, ^*, \overline{L}, L^R$, difference, homomorphism |
| pumping lemma | $\exists p \ge 1, \forall s \in L, |s| \ge p: s = xyz, |y| \ge 1, |xy| \le p, xy^iz \in L$ |
| Myhill-Nerode | $L$ regular $\iff$ finite index of equivalence $\equiv_L$ |
| DFA minimisation | Hopcroft's algorithm runs in $O(|\Sigma| \cdot |Q| \log |Q|)$ |

**Check you have it.** You should be able to design a DFA for binary strings divisible by 3, convert a 3-state NFA to a DFA by subset construction, turn an NFA into a regex via state elimination, and prove $\{a^n b^n : n \ge 0\}$ is not regular using both the pumping lemma and Myhill-Nerode.
