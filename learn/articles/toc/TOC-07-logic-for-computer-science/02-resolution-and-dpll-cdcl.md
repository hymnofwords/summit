---
id: TOC-07.02
title: "Resolution and DPLL/CDCL"
level: L4
hard: false
prereqs: ["TOC-07.01"]
cues: ["propositional resolution", "refutation complete", "empty clause", "DPLL algorithm", "unit propagation", "pure literal elimination", "CDCL", "conflict-driven clause learning", "two-watched literals", "SAT solver"]
---

> [!story] The quiet revolution inside SAT solvers
> `3-SAT` is NP-complete ([[TOC-05.03]]), yet modern software and hardware verification engineers feed SAT solvers formulas with **millions of variables**—and routinely get exact answers in seconds. That miracle comes from pairing one ancient inference rule (**resolution**) with clever algorithmic engineering (**CDCL**).

### Propositional resolution

When a formula is in CNF, view it as a *set* of clauses, where each clause is a *set* of literals. The **resolution rule** takes two clauses containing complementary literals $x$ and $\neg x$, and merges everything else into a new implied clause (the **resolvent**):

$$\frac{C \lor x \qquad D \lor \neg x}{C \lor D}$$

Special cases:
- If $C$ and $D$ are both empty, resolving unit clauses $(x)$ and $(\neg x)$ produces the **empty clause $\square$** (which represents `False`!).
- **Soundness:** Any assignment satisfying both $C \lor x$ and $D \lor \neg x$ must satisfy $C \lor D$ (since one of $x, \neg x$ is false).
- **Refutation completeness:** A clause set $S$ is unsatisfiable **if and only if** repeated resolution derives $\square$.

*(Be careful: only resolve on **one** variable at a time! Resolving $(p \lor q)$ and $(\neg p \lor \neg q)$ gives $(q \lor \neg q)$, a useless tautology—never $\square$.)*

#### Worked refutation

Show $\{p \lor q,\; \neg p \lor q,\; \neg q\}$ is unsatisfiable:
1. Resolve $(p \lor q)$ and $(\neg p \lor q)$ on $p$ $\to$ $(q)$.
2. Resolve $(q)$ and $(\neg q)$ on $q$ $\to$ $\square$. Contradiction!

### DPLL: practical backtracking SAT solving

Naive resolution explodes in memory by storing too many derived clauses. The **Davis–Putnam–Logemann–Loveland (DPLL, 1962)** algorithm searches assignments recursively with two instant deduction rules:

1. **Unit propagation:** If a clause has **only one** unassigned literal $\ell$ (all other literals in it are already `false`), $\ell$ is *forced* to be `true`! Propagate this immediately, which often triggers a chain reaction of further forced assignments.
2. **Pure literal elimination:** If variable $x$ appears *only* positively (or *only* negatively) across all remaining unsatisfied clauses, assign it to satisfy all those clauses at once.

```pseudo
function DPLL(clauses, assignment):
    simplify clauses using unit propagation and pure literals
    if clauses contains an empty clause: return UNSAT
    if clauses is empty (all satisfied): return assignment
    x = choose an unassigned variable
    if DPLL(clauses and (x), assignment with x=true) succeeds:
        return result
    return DPLL(clauses and (not x), assignment with x=false)
```

### CDCL: why modern solvers are 1,000,000x faster

**Conflict-Driven Clause Learning (CDCL, late 1990s — GRASP, MiniSat, Kissat, CaDiCaL)** supercharges DPLL with four breakthroughs:

1. **Implication graph & clause learning:** Track *which* unit clause forced each assignment. Whenever a conflict hits, trace the conflict back to a cut (typically the **First Unique Implication Point, 1-UIP**) and derive a **learned clause** via resolution that forbids the root cause of the conflict—not just the single leaf assignment!
2. **Non-chronological backtracking (backjumping):** Instead of popping one level up the search stack, jump directly back to the *second-highest decision level* appearing in the learned clause, pruning vast dead subtrees instantly.
3. **Two-watched literals (2WL):** To detect unit clauses in near-$O(1)$ amortized time without scanning every clause on every assignment, watch just **two** non-false literals per clause. Only inspect a clause when one of its two watched literals becomes `false`! Backtracking requires **zero** work to un-watch!
4. **Adaptive heuristics & restarts:** Pick branching variables using **VSIDS** (Variable State Independent Decaying Sum—favouring variables active in recent conflicts) and periodically **restart** the search while keeping all learned clauses!

> [!why] CDCL is really a resolution proof engine
> Every learned clause in CDCL is derived by valid resolution steps from the input clauses. So when a CDCL solver outputs `UNSAT`, it can also emit a machine-checkable resolution proof certificate (DRAT format) verifying there were no solver bugs!

> [!pause] Check your understanding
> Apply unit propagation to `{(a ∨ b), (¬a ∨ c), (¬b), (¬c ∨ d)}`. What forced assignments follow?
>
> <details class="answer">
> <summary>Show answer</summary>
> `(¬b)` forces `b = false`. Then `(a ∨ b)` becomes unit `(a)`, forcing `a = true`. Then `(¬a ∨ c)` becomes unit `(c)`, forcing `c = true`. Finally `(¬c ∨ d)` becomes unit `(d)`, forcing `d = true`. Every clause is satisfied with zero branching!
> </details>
