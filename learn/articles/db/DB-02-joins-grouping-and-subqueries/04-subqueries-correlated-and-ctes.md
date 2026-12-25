---
id: DB-02.04
title: "Subqueries, correlated queries and CTEs"
level: L3
hard: true
prereqs: ["DB-02.03"]
cues: ["subquery", "scalar subquery", "correlated subquery", "EXISTS", "NOT EXISTS", "NOT IN NULL trap", "ANY", "ALL", "CTE", "WITH clause", "recursive CTE", "WITH RECURSIVE", "derived table"]
---

A **subquery** is a `SELECT` nested inside another query. Depending on its shape and where it appears, it returns a single value, a single column, or an entire derived table.

### Three shapes of subquery

1. **Scalar subquery** (returns at most 1 row, 1 column): legal in `SELECT` lists or `WHERE` comparisons. If it returns 0 rows, SQL evaluates it to `NULL`; if it returns >1 row, the database raises a runtime error.
2. **Column subquery** (1 column, many rows): used with `IN`, `NOT IN`, `ANY`/`SOME`, or `ALL`.
3. **Table subquery (derived table)** in `FROM`: must have an alias in most engines (`FROM (SELECT ...) AS t`).

### Uncorrelated versus correlated subqueries

An **uncorrelated** subquery does not reference the outer query; it can be evaluated once. A **correlated** subquery references a column from the outer row and logically executes once per outer row:

```sql
-- Books priced above their own author's average price
SELECT b.title, b.author_id, b.price
FROM books b
WHERE b.price > (
    SELECT AVG(b2.price)
    FROM books b2
    WHERE b2.author_id = b.author_id
);
```

Modern optimisers try to **decorrelate** correlated subqueries into joins or hash aggregates ([[DB-07]]), though complex predicates can force nested-loop evaluation if no supporting index exists.

### `EXISTS`, `NOT EXISTS`, and the `NOT IN` trap

Use `EXISTS` / `NOT EXISTS` to test whether *at least one* matching row exists. Because SQL stops scanning the inner query as soon as it finds the first match, `EXISTS` expresses semijoins and antijoins directly and cleanly.

```sql
-- Safe anti-join: authors with no books
SELECT a.id, a.name
FROM authors a
WHERE NOT EXISTS (
    SELECT 1 FROM books b WHERE b.author_id = a.id
);
```

> [!watch] Why `NOT IN` silently returns zero rows
> Compare `WHERE a.id NOT IN (SELECT b.author_id FROM books b)`. Remember our table has *Old Songs* with `author_id = NULL`. For author `1`, SQL expands `1 NOT IN (1, 2, 3, NULL)` as:
> `1 <> 1 AND 1 <> 2 AND 1 <> 3 AND 1 <> NULL`
> Even for author `4` (Lin Wei, who has no books), `4 <> NULL` is `UNKNOWN`, so `TRUE AND TRUE AND TRUE AND UNKNOWN` evaluates to `UNKNOWN`. The query returns **zero rows**—no error, no warning!
>
> **Rule:** prefer `NOT EXISTS` (or `LEFT JOIN ... WHERE right.key IS NULL`) whenever the inner column is not guaranteed `NOT NULL`.

### Common Table Expressions (CTEs)

A **CTE** (`WITH name AS (...)`) gives a name to a query step before the main `SELECT`. It turns inside-out nested subqueries into top-to-bottom pipelines. Note that modern PostgreSQL and SQLite may inline (push filters into) a non-recursive CTE unless it is referenced multiple times or marked `MATERIALIZED`.

### Recursive CTEs for graphs and hierarchies

Standard SQL cannot express arbitrary-depth loops—except with **`WITH RECURSIVE`**. It pairs an *anchor* member (base case) with a *recursive* member referencing the CTE itself via `UNION ALL` (or `UNION` to stop cycles):

```sql
WITH RECURSIVE org_tree AS (
    -- Anchor: start at CEO
    SELECT id, name, manager_id, 0 AS depth
    FROM employees
    WHERE manager_id IS NULL

    UNION ALL

    -- Recursive step: direct reports of current frontier
    SELECT e.id, e.name, e.manager_id, t.depth + 1
    FROM employees e
    JOIN org_tree t ON e.manager_id = t.id
    WHERE t.depth < 20                -- safety guard against bad data
)
SELECT * FROM org_tree ORDER BY depth, name;
```

In general graphs with possible cycles, use `UNION` (not `UNION ALL`) or track a visited path array/string to guarantee termination.

> [!pause] Pause and check
> Does `WHERE x IN (1, 2, NULL)` suffer from the same problem as `NOT IN`?
> <details class="answer">
> <summary>Reveal answer</summary>
> Only partially: `IN` expands to `x = 1 OR x = 2 OR x = NULL`. For `x = 1`, `TRUE OR UNKNOWN` is `TRUE`, so matches still succeed. However, rows matching neither `1` nor `2` evaluate to `UNKNOWN` (not `FALSE`), which acts like `FALSE` inside `WHERE`—so positive `IN` still works as expected, while negating it (`NOT (x IN ...)` / `NOT IN`) breaks completely.
> </details>
