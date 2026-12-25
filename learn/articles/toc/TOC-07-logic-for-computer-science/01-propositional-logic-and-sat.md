---
id: TOC-07.01
title: "Propositional logic and SAT"
level: L3
hard: false
prereqs: ["MTH-02"]
cues: ["propositional logic", "truth table", "tautology", "contradiction", "satisfiable", "semantic entailment", "CNF", "DNF", "Tseitin transformation", "De Morgan laws", "equivalence rules"]
---

> [!story] Truth tables don't scale, syntax does
> With 3 Boolean variables, a truth table has $2^3 = 8$ rows—trivial to check by hand. With 300 variables (a tiny CPU module), a truth table has $2^{300}$ rows—far more than the atoms in the observable universe. Formal logic separates *meaning* (truth assignments) from *manipulation* (algebraic rewriting and normal forms), giving algorithms a fighting chance.

![Resolution refutation derivation tree resolving clauses down to the empty clause](img/overview.svg)

### Syntax and semantics

**Propositional formulas** are built from atomic variables $p, q, r, \dots$ and connectives:

| connective | symbol | truth condition |
|---|---|---|
| negation | $\neg p$ | true iff $p$ is false |
| conjunction | $p \land q$ | true iff both are true |
| disjunction | $p \lor q$ | true iff at least one is true |
| implication | $p \to q$ | false **only** when $p$ is true and $q$ is false ($\equiv \neg p \lor q$) |
| biconditional | $p \leftrightarrow q$ | true iff $p$ and $q$ have the same value |

A **valuation** (or model) $v$ assigns each variable a truth value in $\{T, F\}$. Evaluating $\phi$ under $v$ classifies every formula into one of three categories:
- **Valid (tautology):** true under *every* valuation (e.g. $p \lor \neg p$).
- **Satisfiable:** true under *at least one* valuation (e.g. $p \land \neg q$).
- **Unsatisfiable (contradiction):** false under *every* valuation (e.g. $p \land \neg p$).

Notice the duality: **$\phi$ is valid $\iff \neg \phi$ is unsatisfiable**.

A set of premises $\Gamma$ **semantically entails** $\phi$, written $\Gamma \models \phi$, if every valuation satisfying all formulas in $\Gamma$ also satisfies $\phi$. Checking entailment reduces directly to unsatisfiability:

$$\Gamma \models \phi \iff \Gamma \cup \{\neg \phi\} \text{ is unsatisfiable}$$

### Logical equivalences and normal forms

A **literal** is a variable $x$ or its negation $\neg x$.
- **Conjunctive normal form (CNF):** an AND ($\land$) of clauses, where each clause is an OR ($\lor$) of literals: e.g. $(p \lor \neg q) \land (\neg p \lor r)$.
- **Disjunctive normal form (DNF):** an OR ($\lor$) of terms, where each term is an AND ($\land$) of literals.

Every propositional formula can be converted into an **logically equivalent** CNF formula in four steps:
1. Eliminate $\leftrightarrow$ via $(A \leftrightarrow B) \equiv (A \to B) \land (B \to A)$.
2. Eliminate $\to$ via $(A \to B) \equiv \neg A \lor B$.
3. Push $\neg$ inward using **De Morgan's laws** ($\neg(A \land B) \equiv \neg A \lor \neg B$, $\neg(A \lor B) \equiv \neg A \land \neg B$) and double-negation elimination ($\neg\neg A \equiv A$).
4. Distribute $\lor$ over $\land$: $A \lor (B \land C) \equiv (A \lor B) \land (A \lor C)$.

> [!watch] Step 4 can explode exponentially!
> Converting $(x_1 \land y_1) \lor (x_2 \land y_2) \lor \dots \lor (x_n \land y_n)$ to equivalent CNF by distribution produces **$2^n$ clauses**!

### The Tseitin transformation (linear-size CNF)

When you only need to preserve **satisfiability** (not exact equivalence on auxiliary variables), the **Tseitin transformation** produces an **equisatisfiable** CNF formula of strictly **$O(|\phi|)$ size**!

Assign a fresh variable $g_i$ to every internal logic gate (subformula) of $\phi$, assert the tiny local CNF equivalence connecting $g_i$ to its inputs, and assert the root gate $g_{\text{root}}$ is true:

| gate definition | local CNF clauses |
|---|---|
| $g \leftrightarrow \neg a$ | $(\neg g \lor \neg a) \land (g \lor a)$ |
| $g \leftrightarrow (a \land b)$ | $(\neg g \lor a) \land (\neg g \lor b) \land (g \lor \neg a \lor \neg b)$ |
| $g \leftrightarrow (a \lor b)$ | $(\neg g \lor a \lor b) \land (g \lor \neg a) \land (g \lor \neg b)$ |

Every gate adds at most 3 short clauses—zero exponential blow-up! This is the universal front end for circuit verification and SAT solvers ([[TOC-07.02]]).

> [!pause] Check your understanding
> Which of the three classic properties—valid, satisfiable, unsatisfiable—describes the formula $(p \to q) \leftrightarrow (\neg q \to \neg p)$ (contraposition)?
>
> <details class="answer">
> <summary>Show answer</summary>
> **Valid (a tautology)**! Expand both sides: $p \to q \equiv \neg p \lor q$, and $\neg q \to \neg p \equiv q \lor \neg p$. They are identical under every truth assignment.
> </details>
