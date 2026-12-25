## The 60-second version

Real database questions rarely live in a single table. **Joins** combine rows from two relations according to a matching predicate, **grouping** collapses sets of rows into summary rows, **subqueries** and **CTEs** compose multi-step questions, and **window functions** compute rankings and running totals without discarding individual rows.

```sql
WITH author_totals AS (
    SELECT author_id, COUNT(*) AS book_count, SUM(price) AS total_value
    FROM books
    WHERE author_id IS NOT NULL
    GROUP BY author_id
)
SELECT a.name, COALESCE(t.book_count, 0) AS books,
       RANK() OVER (ORDER BY COALESCE(t.total_value, 0) DESC) AS sales_rank
FROM authors a
LEFT JOIN author_totals t ON t.author_id = a.id;
```

- Relational algebra defines selection $\sigma$, projection $\pi$, Cartesian product $\times$, join `⋈`, and grouping $\gamma$ as closed operations on relations ([[DB-02.01]]).
- Choose `INNER`, `LEFT`, `RIGHT`, `FULL OUTER`, `CROSS`, or self joins by deciding which unmatched rows must survive ([[DB-02.02]]).
- `WHERE` filters individual rows before grouping; `HAVING` filters whole groups after aggregation ([[DB-02.03]]).
- Use `EXISTS` / `NOT EXISTS` for semi-joins and anti-joins, and `WITH` (CTEs) to factor readable intermediate relations ([[DB-02.04]]).
- Window functions (`OVER (PARTITION BY ... ORDER BY ...)`) add per-group context while preserving every row ([[DB-02.05]]).

## Use this when

**A report needs columns from two or more tables.** Pick the right join type and check cardinality so rows neither vanish nor multiply unexpectedly ([[DB-02.02]]).

**Totals or averages are suspiciously high.** A one-to-many join duplicated rows before `SUM` or `COUNT`. Pre-aggregate each child table in a CTE or subquery first ([[DB-02.03]], [[DB-02.04]]).

**You need "top N per group", running totals, or row-to-row comparisons.** Window functions solve these cleanly in one pass without clumsy self-joins ([[DB-02.05]]).

**You need "find rows with no matching record".** Reach for `NOT EXISTS` or a `LEFT JOIN ... WHERE right.id IS NULL` anti-join rather than `NOT IN`, which fails silently when `NULL` appears ([[DB-02.04]]).

**A nested query has become impossible to read.** Refactor independent steps into named Common Table Expressions (`WITH`) and inspect each step's grain ([[DB-02.04]]).

**Not this topic:** choosing table shapes and keys belongs in [[DB-03]], and making joins physically fast with indexes, hash joins, or sort-merge joins belongs in [[DB-04]] and [[DB-07]].

### The class with zero submissions

Asha submits twice and Ben submits nothing. You want a report listing every student and the number of submissions. An inner join gives two rows for Asha. Where did Ben go?

An inner join needs a matching submission. Start with students and use a left join to keep Ben's row with empty submission fields. Group by student ID and count the non-null submission IDs. Counting whole rows would give Ben one because the join kept a place for him.

## When you're stuck on a problem like this

Follow the grain of the data from input tables to output rows:

1. **Name the grain of the final answer.** One row per order, per customer-month, or per product?
2. **Trace the multiplicity of every join.** Label each edge $1:1$, $1:N$, or $N:M$. Joining a $1:N$ table multiplies the left row count by $N$ ([[DB-02.02]]).
3. **Separate row filters from group filters.** Conditions on raw columns belong in `WHERE` (or in `ON` for an outer join's right table); conditions on aggregates belong in `HAVING` ([[DB-02.03]]).
4. **Decide whether detail rows must survive.** If you need both an item's price and its category average, use a window function instead of `GROUP BY` ([[DB-02.05]]).
5. **Test `NULL` and empty-group edge cases.** Does a customer with zero orders stay? Does a `NULL` in a subquery break `NOT IN`?

### Multiplicity sanity check

| join pattern | row count risk | safe pattern |
|---|---|---|
| `orders JOIN customers` ($N:1$) | keeps order count (or drops orphans) | check foreign key `NOT NULL` |
| `orders JOIN order_items` ($1:N$) | multiplies orders by items per order | never `SUM(orders.total)` after joining items |
| `orders JOIN payments JOIN shipments` | Cartesian fan-out ($p \times s$ rows per order) | aggregate payments and shipments separately, then join |

## Cheat card

| construct | preserves unmatched rows? | changes row count? |
|---|---|---|
| `INNER JOIN` | neither side | matches only (can multiply on $1:N$ / $N:M$) |
| `LEFT OUTER JOIN` | left side (right filled with `NULL`) | at least left table's rows |
| `FULL OUTER JOIN` | both sides | union of matches and unmatched rows |
| `CROSS JOIN` | N/A (every pair) | $|R| \times |S|$ |
| `GROUP BY` | collapses rows per key | one row per distinct group |
| `OVER (...)` | keeps every input row | unchanged |
| `UNION` / `UNION ALL` | combines two compatible results | deduplicates / keeps duplicates |

**Logical SQL execution order:** `FROM` / `JOIN` -> `WHERE` -> `GROUP BY` -> `HAVING` -> window functions -> `SELECT` -> `DISTINCT` -> `UNION` / `INTERSECT` / `EXCEPT` -> `ORDER BY` -> `LIMIT` / `OFFSET`.

**Five classic traps.**
1. Placing a right-table filter in `WHERE` after a `LEFT JOIN`, turning it into an `INNER JOIN`.
2. Using `COUNT(*)` after a `LEFT JOIN` instead of `COUNT(r.id)` (counts the `NULL`-padded row as 1).
3. Using `NOT IN (subquery)` when the subquery can yield `NULL` (returns zero rows).
4. Referencing a `SELECT` alias in `WHERE` or `HAVING` (standard SQL evaluates `SELECT` later).
5. Forgetting `ROWS BETWEEN ...` vs default `RANGE BETWEEN ...` in window frames when ties exist.
