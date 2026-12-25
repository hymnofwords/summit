---
id: DB-05.04
title: "Serializability and conflict graphs"
level: L4
hard: true
prereqs: ["DB-05.03"]
cues: ["serializability", "conflict serializability", "view serializability", "precedence graph", "serialization graph", "conflict equivalence", "recoverability", "cascadeless schedule", "strict schedule"]
---

What does it mathematically mean for a concurrent interleaving of transactions (a **schedule** $S$) to be "correct"?

A **serial schedule** runs transactions strictly back-to-back with zero overlap (e.g., all of $T_1$, then all of $T_2$). Any serial schedule preserves every business invariant by definition—because each transaction sees a consistent state. A concurrent schedule $S$ is **serializable** if its final effect is identical to *some* serial order of the same committed transactions.

*(Notice: serializability does NOT require a specific order—if $T_1$ and $T_2$ start simultaneously, either $T_1 \to T_2$ or $T_2 \to T_1$ is valid!)*

### Conflicting operations and conflict equivalence

Two operations $o_i$ (from $T_i$) and $o_j$ (from $T_j$, $i \neq j$) **conflict** if:
1. They access the **same data item** $x$, AND
2. **At least one of them is a write** (`R-W`, `W-R`, or `W-W`).

Two reads (`R-R`) on the same item never conflict—you can swap their order freely without changing what either sees.

Two schedules $S_1$ and $S_2$ are **conflict equivalent** if one can be transformed into the other by repeatedly swapping adjacent **non-conflicting** operations. A schedule is **conflict serializable** if it is conflict equivalent to some serial schedule.

### The precedence (serialization) graph test

To test whether a schedule $S$ is conflict serializable in polynomial time:

1. Create one vertex $T_i$ for each committed transaction.
2. Add a directed edge **$T_i \to T_j$** whenever an operation in $T_i$ precedes and **conflicts with** an operation in $T_j$:
   - $R_i(x)$ before $W_j(x)$ (**rw-antidependency**)
   - $W_i(x)$ before $R_j(x)$ (**wr-read dependency**)
   - $W_i(x)$ before $W_j(x)$ (**ww-overwrite dependency**)
3. **Theorem:** $S$ is conflict serializable **if and only if the precedence graph is acyclic (a DAG)**! Any topological sort of the graph gives an equivalent serial order ([[GR-03]]).

### Worked example: two schedules side by side

**Schedule A:** `R1(X), W1(X), R2(X), W2(X), R1(Y), W1(Y), R2(Y), W2(Y)`
- Conflicts on `X`: $T_1$ before $T_2$ $\implies$ edge $T_1 \to T_2$.
- Conflicts on `Y`: $T_1$ before $T_2$ $\implies$ edge $T_1 \to T_2$.
- Graph: `T1 -> T2` (acyclic!). Equivalent serial order: **$T_1$, then $T_2$**.

**Schedule B:** `R1(X), W1(X), R2(X), W2(X), R2(Y), W2(Y), R1(Y), W1(Y)`
- Conflicts on `X`: $T_1 \to T_2$.
- Conflicts on `Y`: $T_2 \to T_1$.
- Graph: `T1 <-> T2` (**cycle!**). **Not conflict serializable.**

**Write skew in the graph!** Recall our two doctors (`Alice = x`, `Bob = y`):
`R1(x), R1(y), R2(x), R2(y), W1(x), W2(y)`
- $R_1(y)$ precedes $W_2(y)$ $\implies$ edge $T_1 \to T_2$.
- $R_2(x)$ precedes $W_1(x)$ $\implies$ edge $T_2 \to T_1$.
- **Cycle!** That rw-antidependency cycle (`T1 -rw-> T2 -rw-> T1`) is the exact signature that **Serializable Snapshot Isolation (SSI)** detects and breaks in [[DB-06.03]]!

### View serializability and recoverability

- **View serializability** is slightly broader than conflict serializability (allowing schedules with "blind writes" that yield the same reads-from and final-write effects), but testing it is **NP-complete**, so real databases enforce conflict serializability (or stronger strictness).
- **Recoverable schedule:** no transaction commits until every transaction whose written data it read has committed.
- **Cascadeless (ACA) schedule:** transactions read *only* committed data (prevents **cascading aborts** where aborting $T_1$ forces aborting $T_2, T_3, \dots$).
- **Strict schedule:** no transaction reads *or overwrites* an item written by an uncommitted transaction. Makes crash rollback trivial: just restore the pre-image!

> [!pause] Pause and check
> Draw the precedence graph for `R1(A), R2(A), W1(B), W2(A), R1(B)`. Is it conflict serializable? If yes, give an equivalent serial order.
> <details class="answer">
> <summary>Reveal answer</summary>
> Conflicts: `R1(A)` precedes `W2(A)` $\implies T_1 \to T_2$. (`R2(A)` and `R1(A)` do not conflict; `W1(B)` and `R1(B)` are in the same transaction.) No other cross-transaction conflicts exist! The graph has only `T1 -> T2` (acyclic), so it **is** conflict serializable, equivalent to **$T_1$ followed by $T_2$**.
> </details>
