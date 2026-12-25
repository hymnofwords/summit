---
id: DB-04.05
title: "Write amplification and index tuning"
level: L4
hard: false
prereqs: ["DB-04.04"]
cues: ["write amplification", "sargable", "expression index", "unused index", "duplicate index", "index bloat", "fillfactor", "cardinality", "selectivity", "EXPLAIN ANALYZE", "covering vs bloat"]
---

If indexes make reads 1,000× faster, why not index every single column? Because indexes are **materialised, sorted copies of your data** that must be kept consistent on every write—and they compete fiercely for your buffer pool RAM.

### The true cost of an extra index

1. **Write amplification:** Every `INSERT` and `DELETE` must modify the table *plus every single index* on that table (an `UPDATE` touching an indexed column deletes the old entry and inserts the new one; in PostgreSQL MVCC, even updating a *non-indexed* column may append new index entries unless HOT—Heap-Only Tuple—optimization applies). Adding 10 indexes can cut insert throughput by 5–10×.
2. **Buffer pool displacement:** Index pages occupy RAM. Evicting hot table pages or other hot indexes degrades overall system throughput.
3. **Storage, backup, and replication cost:** Indexes can easily exceed the size of the table itself and generate extra Write-Ahead Log (WAL) bytes.
4. **Online creation overhead:** Building an index on a large production table must use non-blocking syntax (e.g., `CREATE INDEX CONCURRENTLY` in PostgreSQL) to avoid locking out writers.

### Writing sargable predicates

A predicate is **sargable** (*Search ARGument ABLE*) if the query planner can translate it into B+tree boundary seeks rather than evaluating an expression on every row.

| non-sargable (breaks B+tree) | sargable rewrite |
|---|---|
| `WHERE YEAR(created_at) = 2026` | `WHERE created_at >= '2026-01-01' AND created_at < '2027-01-01'` |
| `WHERE price * 1.1 > 500` | `WHERE price > 500 / 1.1` |
| `WHERE LOWER(email) = 'a@b.com'` | add expression index `ON users (LOWER(email))` |
| `WHERE id::text = '42'` | `WHERE id = 42` |
| `WHERE COALESCE(status, 'new') = 'new'` | `WHERE status = 'new' OR status IS NULL` |

> [!watch] Foreign keys do NOT auto-create indexes in PostgreSQL!
> MySQL InnoDB automatically indexes foreign key columns, but **PostgreSQL and SQLite do not**. Deleting a parent row checks every child table referencing it—without an index on the child's FK column, that check triggers a **full table scan** of the child table! Always explicitly index foreign-key columns used in joins or cascading deletes.

### Auditing redundant and bloated indexes

- **Redundant prefix indexes:** if you have `(a, b, c)`, a separate index on `(a)` or `(a, b)` is almost always redundant (unless `(a)` is much narrower and heavily scanned).
- **Unused indexes:** query DBMS statistics views (`pg_stat_user_indexes` where `idx_scan = 0` over a full business cycle—being careful not to drop `UNIQUE` constraint indexes or rare month-end report indexes!).
- **Low-selectivity trap:** an index on a boolean `is_deleted` where 99% of rows are `false` rarely helps querying `false`—but a **partial index** `WHERE is_deleted = true` helps querying the rare 1% dramatically.
- **Page fragmentation / bloat:** heavy deletes and updates leave sparse leaf pages. Configure `fillfactor` (e.g., `fillfactor = 80` or `90`) on update-heavy B+trees to leave room for local splits, and rebuild/repack bloated indexes offline or concurrently when page density drops sharply.

### A disciplined tuning workflow

1. Capture slow queries and measure with `EXPLAIN ANALYZE` ([[DB-07]]).
2. Check missing FK indexes and leading-prefix matches for the top latency/CPU queries.
3. Verify the new index actually drops total buffer reads (`shared hit + read`)—not just theoretical cost.
4. Measure write overhead on bulk ingest or OLTP benchmarks.
5. Periodically prune unused and duplicate indexes.

> [!pause] Pause and check
> An application runs `SELECT * FROM invoices WHERE amount + tax > 1000`. It has a B+tree index on `amount` and another on `tax`, yet `EXPLAIN` shows a sequential scan. Why, and what are two possible fixes?
> <details class="answer">
> <summary>Reveal answer</summary>
> The expression `amount + tax` is non-sargable with respect to separate indexes on `amount` and `tax`—the tree cannot bound `amount` without knowing `tax`. Fixes: (1) create an **expression index** `ON invoices ((amount + tax))` (or a stored generated column + index), or (2) if the table is small or `amount + tax > 1000` matches most rows anyway, accept the sequential scan.
> </details>
