---
id: DB-02.03
title: "Grouping, aggregates and HAVING"
level: L2
hard: false
prereqs: ["DB-02.02"]
cues: ["GROUP BY", "HAVING", "COUNT DISTINCT", "SUM", "AVG", "MIN", "MAX", "NULL in aggregates", "conditional aggregation", "FILTER WHERE", "ROLLUP", "CUBE", "GROUPING SETS"]
---

Grouping turns detail rows into summary rows. Conceptually, `GROUP BY k1, k2` partitions the input bag (after `FROM`/`JOIN`/`WHERE`) into buckets sharing identical values of `(k1, k2)`—with all `NULL`s placed together in a single bucket—and then evaluates aggregate functions once per bucket.

### How standard aggregates treat `NULL` and empty input

| function | ignores `NULL`? | result on empty table (no `GROUP BY`) | result when all values are `NULL` |
|---|---|---|---|
| `COUNT(*)` | counts all rows | `0` | row count |
| `COUNT(col)` | yes | `0` | `0` |
| `COUNT(DISTINCT col)` | yes | `0` | `0` |
| `SUM(col)` | yes | `NULL` | `NULL` |
| `AVG(col)` | yes (divides by non-null count!) | `NULL` | `NULL` |
| `MIN(col)` / `MAX(col)` | yes | `NULL` | `NULL` |

> [!watch] `AVG` skips `NULL`, not zero
> If ratings are `(5, 3, NULL)`, `AVG(rating)` returns `4.0` ($8/2$), not `2.67` ($8/3$). When a missing value genuinely means zero, write `AVG(COALESCE(rating, 0))`.

Similarly, watch out for integer division across SQL dialects: in PostgreSQL and SQLite, `AVG(int_col)` returns a decimal/float, whereas `SUM(a) / COUNT(*)` performs integer truncation unless you cast (`SUM(a) * 1.0 / COUNT(*)`).

### `WHERE` versus `HAVING`

- `WHERE` runs **before** grouping and decides which individual rows enter the buckets. It cannot reference aggregate functions.
- `HAVING` runs **after** grouping and decides which buckets appear in the output. It can reference grouping columns and aggregate expressions.

```sql
SELECT department, COUNT(*) AS seniors, AVG(salary) AS avg_senior_salary
FROM employees
WHERE years_exp >= 5            -- filter rows first (reduces work)
GROUP BY department
HAVING COUNT(*) >= 3;           -- keep only departments with 3+ seniors
```

Never put a non-aggregate filter such as `department = 'Eng'` into `HAVING` when it could live in `WHERE`. Filtering early avoids hashing or sorting irrelevant rows and enables index scans.

### The single-value rule (functional dependence)

Standard SQL forbids selecting an ungrouped column outside an aggregate:

```sql
-- INVALID in strict SQL: which title should be shown for each author?
SELECT author_id, title, MAX(price)
FROM books
GROUP BY author_id;
```

Even if some older engines permit it, the value returned for `title` is arbitrary and nondeterministic. To find the *book* with the maximum price per author, use a window function (`ROW_NUMBER()`) or a correlated subquery—see [[DB-02.04]] and [[DB-02.05]].

### Conditional aggregation (pivoting in SQL)

Instead of scanning a table three times with separate queries or self-joins, fold conditions inside aggregates using `CASE WHEN` (portable across all SQL engines) or `FILTER (WHERE ...)` (standard SQL, supported by PostgreSQL and SQLite):

```sql
SELECT
    customer_id,
    COUNT(*) AS total_orders,
    SUM(CASE WHEN status = 'paid' THEN total ELSE 0 END) AS paid_revenue,
    COUNT(*) FILTER (WHERE status = 'refunded') AS refund_count
FROM orders
GROUP BY customer_id;
```

One pass computes every metric simultaneously, and `ELSE 0` ensures customers with zero paid orders receive `0` rather than `NULL`.

### Multi-level summaries: `ROLLUP`, `CUBE`, and `GROUPING SETS`

Analytical reports often need both detail rows and subtotals. Rather than writing multiple `UNION ALL` queries:

- `GROUP BY ROLLUP (region, category)` computes `(region, category)`, `(region)`, and `()` (grand total).
- `GROUP BY CUBE (region, category)` computes all $2^k$ subsets: `(region, category)`, `(region)`, `(category)`, and `()`.
- `GROUP BY GROUPING SETS ((region), (category), ())` lists the exact groupings you want.

Because rolled-up columns appear as `NULL`, use the `GROUPING(col)` function (returns `1` for a subtotal placeholder, `0` for a real data `NULL`) to distinguish subtotals from genuine missing values.

> [!pause] Pause and check
> Without `GROUP BY`, `SELECT COUNT(*) FROM books WHERE price > 10000` returns one row `(0)`. What does `SELECT SUM(price) FROM books WHERE price > 10000` return, and what if you add `GROUP BY author_id`?
> <details class="answer">
> <summary>Reveal answer</summary>
> Without `GROUP BY`, `SUM(price)` returns one row containing `NULL`. With `GROUP BY author_id`, zero buckets are formed so the query returns **zero rows**.
> </details>
