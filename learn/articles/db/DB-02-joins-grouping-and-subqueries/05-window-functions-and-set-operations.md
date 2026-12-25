---
id: DB-02.05
title: "Window functions and set operations"
level: L4
hard: true
prereqs: ["DB-02.04"]
cues: ["window function", "OVER", "PARTITION BY", "ORDER BY in window", "ROW_NUMBER", "RANK", "DENSE_RANK", "LAG", "LEAD", "NTILE", "ROWS BETWEEN", "RANGE BETWEEN", "running total", "top N per group", "UNION", "INTERSECT", "EXCEPT"]
---

`GROUP BY` collapses rows: ten orders become one total. A **window function** performs a calculation across a set of related rows—the *window*—while **keeping every original row intact**. It runs logically after `WHERE`, `GROUP BY`, and `HAVING`, and before `ORDER BY` and `LIMIT`.

### Anatomy of `OVER (...)`

```sql
func_name(...) OVER (
    [PARTITION BY col1, ...]          -- splits rows into independent groups
    [ORDER BY col2, ...]              -- defines order inside each partition
    [frame_clause]                    -- which rows relative to current row
)
```

Omit `PARTITION BY` to treat the entire result set as one window.

### Ranking functions: ties change everything

Suppose three scores in a partition are `100, 100, 80`:

| function | output | tie behaviour |
|---|---|---|
| `ROW_NUMBER()` | `1, 2, 3` | arbitrary tie-break unless `ORDER BY` is unique |
| `RANK()` | `1, 1, 3` | ties share rank; gaps follow |
| `DENSE_RANK()` | `1, 1, 2` | ties share rank; no gaps |
| `NTILE(k)` | buckets `1..k` | divides rows into `k` roughly equal groups |

The canonical **top-N-per-group** pattern wraps `ROW_NUMBER()` (or `DENSE_RANK()` if ties should all be kept) in a CTE because window functions cannot appear inside `WHERE`:

```sql
WITH ranked AS (
    SELECT department, name, salary,
           DENSE_RANK() OVER (PARTITION BY department ORDER BY salary DESC) AS rnk
    FROM employees
)
SELECT department, name, salary
FROM ranked
WHERE rnk <= 3;
```

### Value navigation: `LAG`, `LEAD`, `FIRST_VALUE`, `LAST_VALUE`

- `LAG(col, offset, default)` reads `offset` rows *before* the current row in the partition (default `offset = 1`).
- `LEAD(col, offset, default)` reads `offset` rows *after*.

```sql
SELECT day, revenue,
       revenue - LAG(revenue, 1, 0) OVER (ORDER BY day) AS day_over_day_delta
FROM daily_sales;
```

### Window frames: `ROWS` versus `RANGE`

When you write `SUM(amount) OVER (ORDER BY day)`, SQL supplies a **default frame**:

`RANGE BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW`

> [!watch] `RANGE` merges ties; `ROWS` counts physical rows
> If two sales occur on `2026-05-01` for `100` and `50`, `RANGE` puts *both* peers into the current row's frame, so both rows display `150` as the running total. `ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW` accumulates strictly row by row (`100`, then `150`).
>
> For **moving averages**, always specify `ROWS`:
> `AVG(temp) OVER (ORDER BY ts ROWS BETWEEN 6 PRECEDING AND CURRENT ROW)`.
>
> And beware `LAST_VALUE(x) OVER (ORDER BY ts)`: with the default frame ending at `CURRENT ROW`, it just returns `x` itself! Add `ROWS BETWEEN UNBOUNDED PRECEDING AND UNBOUNDED FOLLOWING` to see the true partition end.

### Set operations: `UNION`, `INTERSECT`, `EXCEPT`

Set operations combine two `SELECT` statements with the same number of columns and compatible types (column names come from the first query):

| operator | result | keeps duplicates? |
|---|---|---|
| `UNION` | rows in A or B | no (deduplicates via sort/hash) |
| `UNION ALL` | rows in A or B | yes (faster; just concatenates) |
| `INTERSECT` | rows in both A and B | no (`INTERSECT ALL` uses min multiplicity) |
| `EXCEPT` | rows in A and not in B | no (`EXCEPT ALL` subtracts multiplicity) |

Default to `UNION ALL` whenever duplicates cannot happen or should be kept—skipping deduplication avoids an expensive sort or hash step. Note also that SQL set operations treat two `NULL`s as equal when deduplicating, matching, or subtracting (unlike `=` in `WHERE`).

> [!why] Why SQL can't use `WHERE ROW_NUMBER() OVER (...) = 1`
> Logical execution evaluates `WHERE` before window functions exist. If you filtered before ranking, the rank would change. Wrapping in a CTE or derived table forces window evaluation first, then filters on the resulting column. (A few engines like DuckDB and BigQuery add a convenience `QUALIFY` clause as syntactic sugar for this exact wrap.)

> [!pause] Pause and check
> Why does `SUM(x) OVER (ORDER BY id)` yield a deterministic running total while `SUM(x) OVER (ORDER BY created_date)` can give surprising jumps on duplicate dates?
> <details class="answer">
> <summary>Reveal answer</summary>
> The default window frame is `RANGE BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW`. If `id` is unique, there are no peer ties so `RANGE` equals `ROWS`. When `created_date` has duplicate values, all rows sharing that date are peers and included together in the running sum on every tied row. Specify `ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW` (plus a deterministic tie-breaker in `ORDER BY`) to make it row-by-row.
> </details>
