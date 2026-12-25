## The 60-second version

SQL lets you write *what* you want without saying *how* to fetch it. The database's **query optimiser** converts your SQL into a relational algebra tree, applies safe algebraic rewrites, estimates row counts from **table statistics**, compares physical algorithms (scans, sorts, joins) using a **cost model**, and executes the winning plan.

```text
SQL string -> Parser -> Binder/Semantic Check -> Logical Plan (Rewrites)
           -> Cost-Based Optimiser (Join Order + Physical Operators)
           -> Executor (Volcano / Vectorized / Compiled) -> Result rows
```

- Understand every stage of compilation and execution—and why logical rewrites (predicate/projection pushdown, constant folding) run before cost search ([[DB-07.01]]).
- Physical execution relies on **Volcano (tuple-at-a-time)**, **vectorized (batch-at-a-time)**, or **JIT-compiled** models, plus **external merge sort** and hash aggregation for data larger than RAM ([[DB-07.02]]).
- Pick the right join algorithm: **Index Nested-Loop** for tiny outer inputs, **Sort-Merge** for pre-sorted/huge ranges, and **Hash Join** (build smaller side in RAM, probe larger side) for large equijoins ([[DB-07.03]]).
- Cardinality estimation mistakes (skewed data, correlated predicates) are the #1 reason an optimiser picks a disastrous plan ([[DB-07.04]]).
- Read `EXPLAIN ANALYZE` from the **deepest node upward**, looking first for massive gaps between **estimated rows** and **actual rows** ([[DB-07.05]]).

## Use this when

**A query that ran in 5 ms suddenly takes 12 seconds after data grew.** Compare `EXPLAIN ANALYZE` estimates vs actual row counts—often stale stats or a plan flip from Hash Join to Nested Loop ([[DB-07.04]], [[DB-07.05]]).

**A join spills temporary files to disk.** `work_mem` is too small for the hash table or external sort—or an unselective predicate let too many rows reach the join ([[DB-07.02]], [[DB-07.03]]).

**Optimising an analytical query engine.** Switching from Volcano iterator calls to vectorized SIMD column batches eliminates per-tuple virtual dispatch overhead ([[DB-07.02]]).

**You want to know *why* adding an index didn't speed up a query.** Check whether the optimiser estimated high selectivity, whether the query sorted/spilled anyway, or whether a sequential scan actually costs less I/O ([[DB-07.04]], [[DB-07.05]]).

**Not this topic:** designing composite and covering B+tree indexes lives in [[DB-04]]; SQL query syntax lives in [[DB-02]].

### Which table should shrink first?

You want titles borrowed yesterday from a million-row loan history. Only forty loans happened yesterday. Would you look up the book for every loan before checking its date?

For an inner join, a filter using only the loan date can run first. Just forty rows then need matching book records. A date index might even find those rows directly. When reading a query plan, compare how many rows enter and leave each step. A small answer can hide a huge intermediate result.

## When you're stuck on a problem like this

Follow this 5-step `EXPLAIN ANALYZE` triage:

1. **Find the node where `actual time` jumps sharply** (remember `total time` is cumulative from children upward!).
2. **Compare `rows=` (planned) with `actual rows=`** (and note `loops=` — multiply `actual rows * loops`!). A 10×–1000× mismatch means stale stats or correlated columns ([[DB-07.04]]).
3. **Spot red flags:** `Seq Scan` with huge `Rows Removed by Filter`, `Nested Loop` with outer `rows=50000`, `Sort Method: external merge Disk`, `Hash Batches > 1` ([[DB-07.05]]).
4. **Fix the root cause:** run `ANALYZE`, add composite/extended statistics, rewrite non-sargable predicates, add a covering index, or adjust `work_mem`.
5. **Re-run `EXPLAIN (ANALYZE, BUFFERS)`** and compare `shared hit + read` block counts, not just noisy wall-clock timing.

## Cheat card

| join algorithm | requirement | best when | typical cost ($M, N$ pages) |
|---|---|---|---|
| Block Nested-Loop | any predicate | tiny tables / non-equijoin | $O(M \cdot N / B)$ |
| Index Nested-Loop | index on inner join key | tiny outer, selective inner | $O(|R| \cdot \text{height})$ |
| Sort-Merge Join | equijoin | inputs already sorted / huge spilled data | $O(\text{sort}(M) + \text{sort}(N) + M + N)$ |
| Hash Join | equijoin (`=`) | unsorted large inputs; smaller fits RAM | $O(M + N)$ (ideal 1-pass) |

**Rule of thumb for `EXPLAIN (ANALYZE, BUFFERS)`:**
- Read inside-out (children feed parents).
- `loops=K` means that node ran $K$ times—its reported `actual rows` and `time` are **per loop** in PostgreSQL!
- A single huge **cardinality error** ruins every operator above it.
