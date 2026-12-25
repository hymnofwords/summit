---
id: CMP-02.02
title: "NFA to DFA and Hopcroft minimization"
level: L3
hard: true
prereqs: ["CMP-02.01"]
cues: ["NFA", "DFA", "Thompson construction", "epsilon closure", "subset construction", "powerset construction", "Hopcroft minimization", "transition table", "ReDoS"]
---

> [!story] Turning a fuzzy treasure map into a deterministic flowchart
> A regular expression tells you *what* matches, not how to scan a megabyte of source code in a single pass. **Thompson's construction** translates the regex into a tiny graph with free "teleport" arrows ($\varepsilon$-NFA). **Subset construction** fuses all states you could possibly inhabit simultaneously into a single concrete state (DFA). **Hopcroft's algorithm** then merges redundant twins until the machine is as small as mathematically possible.

By Kleene's theorem, regular expressions, NFAs, and DFAs recognise the **exact same class of languages**. Tools like `flex`, `lex`, and `re2c` compile token specs through this exact three-stage pipeline.

### Stage 1: Thompson's construction (Regex → $\varepsilon$-NFA)

Ken Thompson (1968) constructs an NFA inductively with **exactly one start state** and **one accept state** per sub-expression, connected by free $\varepsilon$-transitions (consuming no input):
- Literal `a`: `s --a--> f`
- Concatenation `RS`: merge accept state of `R` with start state of `S`
- Alternation `R|S`: new start branches via $\varepsilon$ to both starts; both accepts merge via $\varepsilon$ to a new accept
- Kleene star `R*`: new start jumps via $\varepsilon$ to `R.start` or directly to `new_accept`; `R.accept` loops back via $\varepsilon$ to `R.start` or exits to `new_accept`

Result: an NFA with at most $2|r|$ states and $O(|r|)$ transitions—built in linear time!

### Stage 2: Subset (powerset) construction ($\varepsilon$-NFA → DFA)

Simulating an NFA directly tracks the *set* of all currently reachable states simultaneously (which takes $O(|r| \cdot n)$ time—immune to catastrophic backtracking!). To execute in **$O(n)$ time independent of regex size**, precompute every reachable set as a single **DFA state**:

- **`ε-closure(S)`:** all NFA states reachable from `S` by following zero or more $\varepsilon$-edges (found via DFS/BFS).
- **`move(S, c)`:** all NFA states reachable from any state in `S` on character `c`.

```pseudo
start = epsClosure({nfa.start})
worklist = [start]
dfaStates = {start}

while worklist not empty:
    T = worklist.pop()
    for each char c in alphabet:
        U = epsClosure(move(T, c))
        if U is empty: continue
        if U not in dfaStates:
            dfaStates.add(U)
            worklist.push(U)
        dfa.trans[T, c] = U
```

A DFA state `T` is **accepting** if it contains *at least one* NFA accepting state (if it contains several, priority selects the earliest rule—[[CMP-02.03]]). Note: worst-case DFA size is **$2^{|Q|}$ states** (e.g. matching "the $k$-th character from the end is `1`"), though practical token sets rarely blow up.

### Stage 3: Hopcroft's DFA minimization

Myhill–Nerode theory proves every regular language has a **unique minimal DFA** (up to state renaming). **Hopcroft's algorithm** (1971) finds it in **$O(|\Sigma|\cdot|Q|\log|Q|)$** time by **partition refinement**:

1. Start with coarse equivalence classes: accepting states partitioned by *token kind*, plus one class for non-accepting states.
2. Repeatedly pick a splitter class `A` and character `c`: if two states in some class `B` transition on `c` to *different* outcomes (one lands inside `A`, the other outside `A`), **split `B`** into two smaller classes.
3. Repeat until no class can be split; collapse each remaining equivalence class into one DFA state.

### Space vs speed: transition table compression

A raw DFA table for 256 bytes × 500 states is `500 * 256 = 128 KB` (fits in L2 cache!). For full Unicode (`1,114,112` code points), raw rows explode. Real lexer generators compress tables using **character equivalence classes** (grouping all `a`–`z` digits/letters that behave identically into ~30–60 columns) plus **row/comb compression** (`base`, `next`, `check` arrays).

> [!watch] Watch out: backtracking regexes vs DFAs (ReDoS)
> Naive backtracking regex engines (PCRE, JS, Python `re`) try paths recursively on an NFA and can take **$O(2^n)$ time** on patterns like `(a+)+b` fed `"aaaa...c"`—a vulnerability called **ReDoS**. DFA-based lexers (and NFA simulators like RE2 / Rust `regex`) guarantee strict **$O(n)$** scanning!

> [!pause] Pause and check
> When combining three token rules (`IF`, `IDENT`, `INT`) into one master NFA before running subset construction, how is a DFA state handled if it contains accept states for *both* `IF` and `IDENT` (after reading `"if"`)?

<details class="answer">
<summary>Answer</summary>

The DFA state keeps the **highest-priority** accepting rule (the one declared first in the lexer specification)—here `IF`, because keywords are listed before generic `IDENT`.
</details>
