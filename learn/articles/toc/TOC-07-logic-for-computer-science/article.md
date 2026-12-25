## The 60-second version

Logic turns informal reasoning into precise, checkable symbols. **Propositional logic** combines atomic true/false variables with connectives ($\neg, \land, \lor, \to, \leftrightarrow$); every formula converts cleanly into **CNF** (using De Morgan's laws or the linear-size Tseitin transform) so we can test satisfiability and entailment ([[TOC-07.01]]).

**Resolution** gives a single sound and refutation-complete inference rule on clauses. Modern **DPLL/CDCL SAT solvers** pair unit propagation with conflict-driven clause learning and two-watched literals, routinely solving NP-complete formulas with millions of variables in seconds ([[TOC-07.02]]).

**First-order logic (FOL)** adds variables, predicates, functions, and quantifiers ($\forall, \exists$), enabling expressive specifications about objects and relations—at the cost of losing decidability ([[TOC-07.03]]). Finally, **Hoare logic** applies logic directly to code using triples $\{P\}\; C\; \{Q\}$, letting you formally prove loop invariants and total correctness via weakest preconditions ([[TOC-07.04]]).

## Use this when

**Encoding constraints, hardware verification, scheduling, or package dependency resolution** into a SAT/SMT solver ([[TOC-07.01]], [[TOC-07.02]]).

**Formalising database queries (SQL/Datalog), type systems, or mathematical specifications** that require quantifiers over domains ([[TOC-07.03]]).

**Proving a tricky loop or binary search correct**—and guaranteeing termination—without missing off-by-one bugs ([[TOC-07.04]]).

**Not this topic:** probabilistic reasoning under uncertainty belongs to [[AI-03]]. Theoretical NP-completeness of SAT belongs to [[TOC-05]].

### Who gets to choose the book?

Every student has read some book. Does that guarantee there is one book every student has read? Try a class of two where Ana read only Dune and Jo read only Emma.

The first claim lets you choose a book after learning the student's name. The second asks you to pick one book before anyone names a student. Our class satisfies the first claim and fails the second. When quantifiers feel abstract, read them left to right and ask what information each choice can use.

## When you're stuck on a problem like this

1. **To test entailment $\Gamma \models \phi$, negate the conclusion** and ask a SAT/resolution solver if $\Gamma \cup \{\neg \phi\}$ is unsatisfiable (proof by refutation) ([[TOC-07.01]], [[TOC-07.02]]).
2. **Use Tseitin transformation instead of distributive expansion** when converting arbitrary circuits to CNF—naive distribution can explode exponentially ([[TOC-07.01]]).
3. **Careful with quantifier order!** $\forall x\, \exists y\, P(x, y)$ ("everyone has someone they love") is strictly weaker than $\exists y\, \forall x\, P(x, y)$ ("there is one person loved by everyone") ([[TOC-07.03]]).
4. **Compute Hoare preconditions backwards** from the postcondition `{Q}` up through assignments and branches ([[TOC-07.04]]).

### Three classic pitfalls

**Confusing syntactic entailment ($\vdash$) with semantic entailment ($\models$).** $\Gamma \vdash \phi$ means there is a formal *proof* using inference rules; $\Gamma \models \phi$ means every truth assignment/model satisfying $\Gamma$ also satisfies $\phi$. Soundness says $\vdash \implies \models$; completeness says $\models \implies \vdash$.

**Forgetting a loop variant for total correctness.** A Hoare loop invariant only proves *partial* correctness ("if it terminates, the answer is right"). To guarantee termination, exhibit a non-negative integer expression that strictly decreases on every iteration.

**Misreading implication with a false premise.** `False -> False` and `False -> True` are both **true**! Thus $\forall x\, (P(x) \to Q(x))$ holds vacuously when $P(x)$ is false; never write $\forall x\, (P(x) \land Q(x))$ when you meant "every $P$ is a $Q$".

## Cheat card

| concept | rule / formula |
|---|---|
| implication | $A \to B \equiv \neg A \lor B$ |
| De Morgan | $\neg(A \land B) \equiv \neg A \lor \neg B$, $\quad \neg(A \lor B) \equiv \neg A \land \neg B$ |
| entailment | $\Gamma \models \phi \iff \Gamma \cup \{\neg \phi\}$ is unsatisfiable |
| resolution rule | $(C \lor x), (D \lor \neg x) \vdash (C \lor D)$ |
| quantifier negation | $\neg \forall x\, P(x) \equiv \exists x\, \neg P(x)$, $\quad \neg \exists x\, P(x) \equiv \forall x\, \neg P(x)$ |
| Hoare triple | $\{P\}\; C\; \{Q\}$: if $P$ holds before $C$ and $C$ terminates, $Q$ holds after |
| assignment axiom | $\{Q[x \mapsto E]\}\; x := E\; \{Q\}$ |
| while invariant rule | $\{I \land B\}\; C\; \{I\} \implies \{I\}\; \text{while } B \text{ do } C\; \{I \land \neg B\}$ |

**Check you have it.** You should be able to convert any formula to CNF, derive the empty clause by resolution, negate nested first-order quantifiers, and prove a summing loop correct using a Hoare invariant and termination variant.
