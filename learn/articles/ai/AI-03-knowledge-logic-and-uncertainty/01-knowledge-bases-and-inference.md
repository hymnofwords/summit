---
id: AI-03.01
title: "Knowledge bases and inference"
level: L4
hard: false
prereqs: ["TOC-07.01", "TOC-07.03"]
cues: ["knowledge base", "KB", "Horn clause", "definite clause", "forward chaining", "backward chaining", "modus ponens", "expert system", "ontology", "monotonic vs non-monotonic reasoning", "qualification problem"]
---

> [!story] Separating facts from the reasoning engine
> Early AI engineers discovered that hard-coding `if/else` trees into a program creates an unmaintainable tangle whenever a new rule arrives. Instead, **knowledge-based agents** keep a declarative **knowledge base (KB)** of logical sentences separate from a generic **inference engine** that asks `KB ⊨ query?`. Adding domain expertise means editing sentences, not rewriting control flow.

![Bayesian network DAG linking Cloudy, Sprinkler, Rain, and Wet Grass with a conditional probability table](img/overview.svg)

### Horn clauses and definite clauses

General propositional/first-order entailment is NP-complete / undecidable ([[TOC-07]]). Restricting rules to **definite clauses** restores **linear-time** inference!

A **definite clause** is a disjunction with **exactly one** positive literal, which reads naturally as an `if-then` rule:

$$(\neg P_1 \lor \neg P_2 \lor \dots \lor \neg P_k \lor Q) \;\equiv\; (P_1 \land P_2 \land \dots \land P_k) \to Q$$

(A **Horn clause** allows *at most* one positive literal—so it also includes pure negative integrity constraints like $\neg A \lor \neg B$, meaning "not both $A$ and $B$.") A single positive fact $Q$ is simply a definite clause with $k = 0$ premises.

### Forward chaining vs backward chaining

Both algorithms apply **Modus Ponens** repeatedly (if $P_1, \dots, P_k$ are known and $P_1 \land \dots \land P_k \to Q$ is in KB, conclude $Q$), and both are **sound and complete** for propositional definite clauses!

- **Forward chaining (data-driven):** Start with all known facts in an agenda queue. Pop a fact $p$, decrement the remaining unsatisfied premise count of every rule containing $p$ in its body, and whenever a rule's count hits **0**, push its head $Q$ onto the agenda. Stop when the query $q$ is derived or the agenda empties.
  - *Complexity:* **$O(|\text{KB}|)$ linear time**!
  - *Best when:* you have fresh sensor data and want to derive all consequences (e.g. reactive rules engines, business triggers, Datalog bottom-up evaluation).

- **Backward chaining (goal-driven):** Start from the query $q$. If $q$ is already a known fact, succeed. Otherwise, pick a rule whose head is $q$ and recursively prove every premise $P_1, \dots, P_k$ in its body (maintaining a cycle-detection set so loops like `A -> B` and `B -> A` don't recurse infinitely).
  - *Best when:* you have one specific hypothesis to check and a vast knowledge base (e.g. **Prolog**, medical differential diagnosis).

```pseudo
function forward_chain(KB, query):
    count = { rule: number of premises in rule.body }
    inferred = set()
    agenda = queue of all known fact symbols in KB
    while agenda not empty:
        p = agenda.pop()
        if p == query: return true
        if p not in inferred:
            inferred.add(p)
            for each rule in rules_using[p]:
                count[rule] -= 1
                if count[rule] == 0:
                    agenda.push(rule.head)
    return false
```

### Why pure logic struggles in the real world

Classical logic hits three sharp walls outside clean puzzles:
1. **Laziness:** Listing every exception to a rule ("the car starts *unless* the battery is dead, *unless* there's a potato in the tailpipe, *unless*...") is endless.
2. **Theoretical ignorance:** Medicine and science don't always have complete exception-free laws.
3. **Practical ignorance:** Even when rules exist, you rarely have time to run every diagnostic test!

Pure logic is **monotonic**—adding new facts never retracts an old conclusion. Real-world reasoning is **non-monotonic** (seeing a penguin retracts "it can fly") and graded by confidence. Probability theory solves all three gracefully ([[AI-03.02]]).

> [!pause] Check your understanding
> Given definite clauses `A`, `B`, `A ∧ B -> C`, `C -> D`, and `E -> D`, which symbols does forward chaining infer when querying `D`, versus backward chaining starting from `D` (if `E -> D` fails)?
>
> <details class="answer">
> <summary>Show answer</summary>
> Forward chaining pops `A`, `B`, fires `A ∧ B -> C`, pops `C`, fires `C -> D`, and stops at `D` (never touching `E`). Backward chaining tries `C -> D` (proves `C` via `A` and `B`) or tries `E -> D` (fails on `E`, backtracks to `C -> D`). Both succeed soundly and completely.
> </details>
