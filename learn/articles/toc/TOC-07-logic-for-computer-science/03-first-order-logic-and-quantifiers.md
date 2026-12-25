---
id: TOC-07.03
title: "First-order logic and quantifiers"
level: L4
hard: false
prereqs: ["TOC-07.01"]
cues: ["first-order logic", "predicate logic", "quantifiers", "universal quantifier", "existential quantifier", "bound vs free variables", "structure model", "unification", "Skolemisation", "Gödel completeness", "undecidability of FOL"]
---

> [!story] Breaking past propositional blinders
> Propositional logic can encode *"Socrates is a man"* (`p`) and *"If Socrates is a man, Socrates is mortal"* (`p -> q`), yet it has no way to express *"Every human is mortal"* without writing a separate rule for all 8 billion people. **First-order logic (FOL)** unlocks variables, relations, functions, and quantifiers so a single finite sentence quantifies over infinite domains.

### Syntax: terms, formulas, and quantifiers

A first-order signature specifies:
- **Constant symbols** (e.g. `0`, `alice`) and **function symbols** of arity $k$ (e.g. `succ(x)`, `plus(x, y)`), which build **terms** naming domain objects.
- **Predicate (relation) symbols** of arity $k$ (e.g. `Prime(x)`, `Edge(u, v)`, `=`), which combine terms into **atomic formulas**.
- Logical connectives ($\neg, \land, \lor, \to, \leftrightarrow$) plus **quantifiers**:
  - **Universal:** $\forall x\, \phi$ ("for every object $x$ in the domain, $\phi$ holds").
  - **Existential:** $\exists x\, \phi$ ("there exists at least one object $x$ in the domain such that $\phi$ holds").

A variable occurrence is **bound** if it lies inside the scope of a matching quantifier $\forall x$ or $\exists x$, and **free** otherwise. A formula with no free variables is a **sentence**.

#### Quantifier idioms and order

- **"Every $A$ is a $B$":** $\forall x\, (A(x) \to B(x))$ (uses $\to$, *never* $\land$!).
- **"Some $A$ is a $B$":** $\exists x\, (A(x) \land B(x))$ (uses $\land$, *never* $\to$!).
- **Quantifier negation:** $\neg \forall x\, \phi \equiv \exists x\, \neg \phi$ and $\neg \exists x\, \phi \equiv \forall x\, \neg \phi$.
- **Order matters when quantifiers differ:**
  - $\forall x\, \exists y\, (y > x)$ is **true** in $\mathbb{N}$ (every number has a larger one).
  - $\exists y\, \forall x\, (y > x)$ is **false** in $\mathbb{N}$ (no single maximum number exists!).

### Semantics: structures (models)

To evaluate a first-order sentence, provide a **structure (interpretation)** $\mathcal{M}$ consisting of:
1. A non-empty **domain** (universe) $D$ of objects.
2. An interpretation mapping each constant to an element of $D$, each $k$-ary function to a map $D^k \to D$, and each $k$-ary predicate to a relation $R \subseteq D^k$.

A sentence $\phi$ is **valid** ($\models \phi$) if it holds in *every* structure $\mathcal{M}$ (for example, $\forall x\, P(x) \to \exists x\, P(x)$, because domains are non-empty!).

### Automated reasoning: unification and Skolemisation

To lift resolution ([[TOC-07.02]]) to FOL (powering **Prolog** and theorem provers):
1. **Prenex normal form:** pull all quantifiers to the front (renaming bound variables to avoid capture).
2. **Skolemisation:** remove existential quantifiers! For $\forall x_1 \dots \forall x_k\, \exists y\, \phi$, replace $y$ with a fresh **Skolem function** $f(x_1, \dots, x_k)$ asserting "some witness depending on $x_1, \dots, x_k$." (If $k = 0$, introduce a fresh **Skolem constant** $c$.) Then drop all $\forall$ quantifiers (implicitly universal).
3. **Unification (Robinson's algorithm):** Given two terms like `P(x, f(y))` and `P(a, f(g(x)))`, find the **most general unifier (MGU)** substitution $\sigma$ making them identical: here $\{x \mapsto a,\; y \mapsto g(a)\}$! (Always perform the **occurs check** so `x` isn't unified with `f(x)`, creating an infinite term!)

### Three landmark theorems of FOL

- **Gödel's Completeness Theorem (1929):** FOL has a sound and complete proof system—a sentence is semantically valid ($\models \phi$) **if and only if** it has a finite formal proof ($\vdash \phi$). Thus validity is **Turing-recognisable** (semi-decidable)!
- **Church–Turing Undecidability (1936):** Unlike propositional SAT (decidable in NP), **first-order validity is undecidable**! (One can encode Turing-machine computation histories directly as a FOL sentence.)
- **Compactness Theorem:** A (possibly infinite) set of FOL sentences $\Gamma$ is satisfiable iff every *finite* subset of $\Gamma$ is satisfiable.

> [!pause] Check your understanding
> Express "every student passed at least one exam" using `Student(x)`, `Exam(y)`, and `Passed(x, y)`.
>
> <details class="answer">
> <summary>Show answer</summary>
> $\forall x\, \bigl(\text{Student}(x) \to \exists y\, (\text{Exam}(y) \land \text{Passed}(x, y))\bigr)$. Notice `Student` uses $\to$ under $\forall$, while `Exam` uses $\land$ under $\exists$!
> </details>
