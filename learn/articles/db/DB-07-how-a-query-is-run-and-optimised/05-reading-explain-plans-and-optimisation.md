---
id: DB-07.05
title: "Reading EXPLAIN plans and optimisation"
level: L4
hard: false
prereqs: ["DB-07.04"]
cues: ["EXPLAIN", "EXPLAIN ANALYZE", "BUFFERS", "Seq Scan", "Index Only Scan", "Bitmap Heap Scan", "actual rows", "loops", "shared hit", "shared read", "Rows Removed by Filter", "N+1 query"]
---

Never guess why a SQL query is slow. Ask the database directly with `EXPLAIN` (shows the planned tree without running it) or **`EXPLAIN (ANALYZE, BUFFERS)`** (actually *executes* the query and reports real timings, row counts, and buffer I/O!).

*(Warning: `EXPLAIN ANALYZE` really executes `INSERT`/`UPDATE`/`DELETE`—wrap mutating statements in `BEGIN; EXPLAIN ANALYZE ...; ROLLBACK;`!)*

### Walkthrough: dissecting a real PostgreSQL plan

```text
Limit  (cost=1254.32..1254.35 rows=10 width=64) (actual time=84.12..84.14 rows=10 loops=1)
  Buffers: shared hit=420 read=8910
  -> Sort  (cost=1254.32..1279.10 rows=9912 width=64) (actual time=84.11..84.12 rows=10 loops=1)
       Sort Key: o.created_at DESC
       Sort Method: top-N heapsort  Memory: 27kB
       -> Hash Join  (cost=38.00..1040.20 rows=9912 width=64) (actual time=0.80..79.40 rows=18400 loops=1)
            Hash Cond: (o.customer_id = c.id)
            -> Seq Scan on orders o  (cost=0.00..850.00 rows=9912 width=40) (actual time=0.05..62.10 rows=18400 loops=1)
                 Filter: (status = 'paid'::text)
                 Rows Removed by Filter: 281600
            -> Hash  (cost=25.50..25.50 rows=1000 width=32) (actual time=0.72..0.72 rows=1000 loops=1)
                 Buckets: 1024  Batches: 1  Memory Usage: 71kB
                 -> Seq Scan on customers c  (cost=0.00..25.50 rows=1000 width=32) (actual time=0.01..0.35 rows=1000 loops=1)
Planning Time: 0.45 ms
Execution Time: 84.30 ms
```

Read **bottom-up / inside-out**—children feed rows into parents:
1. `Seq Scan on customers` reads 1,000 rows in 0.35 ms.
2. `Hash` builds a 71 KiB hash table in **1 batch** (fits completely in RAM—good!).
3. `Seq Scan on orders` reads **300,000 rows** (18,400 kept + **281,600 removed by filter**!)—taking **62 ms** and reading **8,910 pages from disk**! Notice the estimated `rows=9912` vs `actual rows=18400` (~2× off).
4. `Hash Join` joins `orders` against `customers` in 79 ms cumulative.
5. `Sort` uses `top-N heapsort` (only 27 KiB RAM—good!) and `Limit` emits 10 rows.

**Targeted fix:** add `CREATE INDEX idx_orders_paid_created ON orders (status, created_at DESC) INCLUDE (customer_id, total);` — scanning stops after **just 10 index entries**! Execution drops from 84 ms (9,330 pages) to **~0.1 ms (4 pages)**.

### High-signal red flags in any EXPLAIN plan

| pattern you see | what it means | typical fix |
|---|---|---|
| `rows=5` vs `actual rows=50000` | massive cardinality error | `ANALYZE`, extended stats, simplify complex expressions |
| `Seq Scan` with huge `Rows Removed by Filter` | missing/non-sargable index | add matching B+tree index; fix `WHERE` expression |
| `Sort Method: external merge Disk` | sort exceeded `work_mem` | index in sort order, filter earlier, or raise `work_mem` |
| `Hash ... Batches: 16` | hash join spilled to disk | filter smaller side earlier or raise `work_mem` |
| `Nested Loop` with outer `rows=50000` | 50k repeated child loops | inspect `loops=50000`! Fix bad stats or add join index |
| `shared hit=200000` (huge buffer count) | query churns CPU/RAM even if cached | reduce scanned rows with covering/partial index |

> [!watch] Don't forget the N+1 query problem!
> Sometimes every single SQL query looks fast (0.3 ms) in `EXPLAIN`, yet the web page takes 2 seconds because the ORM ran **1 query for 500 posts + 500 separate queries for each post's author**. Check query *count* per request before micro-optimising individual queries—fix with a `JOIN` or `WHERE id IN (...)` batch load!

### SQLite quick equivalent

In SQLite, run `EXPLAIN QUERY PLAN SELECT ...;` and look for `SCAN table` (full scan—bad on big tables) vs `SEARCH table USING INDEX ...` / `USING COVERING INDEX ...` vs `USE TEMP B-TREE FOR ORDER BY` (extra sort).

> [!pause] Pause and check
> In PostgreSQL `EXPLAIN ANALYZE`, a child node prints `(actual time=0.02..0.05 rows=4 loops=10000)`. Roughly how much *total* time did that child node spend, and how many total rows did it emit?
> <details class="answer">
> <summary>Reveal answer</summary>
> PostgreSQL prints `actual time` and `rows` **averaged per loop**! Multiply by `loops=10000`: it emitted roughly **$4 \times 10{,}000 = 40{,}000$ rows** and consumed **$0.05 \times 10{,}000 = 500\text{ ms}$** (half a second!) inside that single loop.
> </details>
