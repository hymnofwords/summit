---
id: DB-02.01
title: "Relational algebra and join semantics"
level: L2
hard: false
prereqs: ["DB-01"]
cues: ["relational algebra", "selection sigma", "projection pi", "cartesian product", "theta join", "equijoin", "natural join", "bag semantics", "set semantics", "closure property", "semi join", "anti join"]
---

> [!story] The mathematical backbone behind SQL
> Before SQL existed as a product, Edgar Codd wrote down a compact algebra of operations on relations. Because every operator takes one or two relations and returns a new relation, operations can be nested arbitrarily deeply—just like arithmetic expressions. That single property, **closure**, explains why SQL lets you join tables, wrap the result in a subquery, group it, and join it again.

SQL is declarative: you say *what* answer you want. **Relational algebra** is procedural: it gives an exact sequence of algebraic transformations from input tables to output rows. Query optimisers ([[DB-07]]) translate SQL into relational algebra trees, apply equivalence laws to reorder operators cheaply, and then pick physical algorithms for each node.

![Venn diagrams comparing INNER, LEFT, RIGHT, and FULL OUTER joins between relations A and B, showing which rows survive and where NULL fills unmatched sides.](img/overview.svg)

### Core unary and binary operators

In pure relational algebra, a relation $R$ is a **set** of tuples (no duplicate rows, no guaranteed order). Five core operators plus rename $\rho$ form a functionally complete basis:

| operator | notation | meaning | SQL equivalent |
|---|---|---|---|
| Selection | $\sigma_P(R)$ | keep rows satisfying predicate $P$ | `WHERE P` |
| Projection | $\pi_{A_1,\dots,A_k}(R)$ | keep listed columns (deduplicating in set algebra) | `SELECT DISTINCT A1, ..., Ak` |
| Cartesian product | $R \times S$ | pair every row of $R$ with every row of $S$ | `CROSS JOIN` |
| Union | $R \cup S$ | rows in $R$ or $S$ (same schema) | `UNION` |
| Set difference | $R - S$ | rows in $R$ and not in $S$ | `EXCEPT` |
| Rename | $\rho_{x}(R)$ | rename relation or attributes | `AS x` |

Derived operators such as intersection ($R \cap S = R - (R - S)$) and join are defined directly from these primitives.

### Defining joins algebraically

A **theta join** filters a Cartesian product with an arbitrary boolean condition $\theta$:

$$R \text{ ⋈}_\theta S = \sigma_\theta(R \times S)$$

For example, finding books paired with their own authors is `books ⋈`<sub>`books.author_id = authors.id`</sub> `authors`.

- **Equijoin:** a theta join where $\theta$ uses only equality comparisons (`=`). Both join columns remain in the output.
- **Natural join (`R ⋈ S`):** an equijoin on all columns sharing the same name, keeping only one copy of each shared column. It is concise in mathematics but risky in production SQL because adding a column with a colliding name silently changes the join condition.
- **Semijoin (`R ⋉`<sub>$\theta$</sub> `S`):** returns rows of $R$ that have *at least one* match in $S$, without duplicating $R$'s rows and without adding $S$'s columns. Written in SQL with `WHERE EXISTS (...)`.
- **Antijoin (`R ▷`<sub>$\theta$</sub> `S`):** returns rows of $R$ that have *no* match in $S$. Written with `WHERE NOT EXISTS (...)`.

> [!why] Why SQL uses bag semantics instead of set semantics
> Deduplicating every intermediate result requires sorting or hashing, which is expensive. SQL therefore operates on **bags** (multisets): duplicate rows are preserved unless you explicitly ask for `DISTINCT`, `UNION`, `INTERSECT`, or `EXCEPT`. In bag semantics, `SELECT price FROM books` returns one row per book rather than collapsing identical prices.

### Algebraic equivalences that preserve answers

Two expressions are equivalent if they produce the exact same relation for every valid database state. Three laws matter constantly when reading and writing queries:

1. **Selection pushdown:** $\sigma_{P_R}(R \text{ ⋈}_\theta S) \equiv \sigma_{P_R}(R) \text{ ⋈}_\theta S$ when $P_R$ references only attributes of $R$. Filtering early shrinks the input to the join.
2. **Commutativity and associativity of inner joins:** `R ⋈ S ≡ S ⋈ R` and `(R ⋈ S) ⋈ T ≡ R ⋈ (S ⋈ T)`. The optimiser can reorder inner joins freely to minimise intermediate row counts.
3. **Outer joins are NOT associative or commutative in general.** Swapping or regrouping `LEFT JOIN` clauses can turn a `NULL`-padded row into a dropped row and change the result silently.

### Worked check: trace the cardinality

Suppose table `authors` has 4 rows and `books` has 6 rows (5 with a matching `author_id`, 1 with `NULL`).

- `authors` $\times$ `books` produces $4 \times 6 = 24$ rows.
- `authors ⋈`<sub>`id = author_id`</sub> `books` produces 5 rows (the book with `NULL` author has no match).
- `authors ⋉`<sub>`id = author_id`</sub> `books` returns the 3 authors who have written at least one book—*not* 5 rows.

> [!pause] Pause and check
> Why does an author with two books appear only once in `authors ⋉ books` but twice in `authors ⋈ books`?
> <details class="answer">
> <summary>Reveal answer</summary>
> The semijoin `⋉` only tests existence of a match in `books` and projects columns solely from `authors`, preserving `authors`'s original row multiplicity. An inner join `⋈` emits one output tuple for every matching pair `(author, book)`.
> </details>
