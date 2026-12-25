---
id: DB-07.02
title: "Physical operators: scans, sorts and aggregates"
level: L4
hard: false
prereqs: ["DB-07.01"]
cues: ["Volcano model", "iterator model", "vectorized execution", "materialization model", "external merge sort", "hash aggregate", "sort aggregate", "push vs pull", "JIT compilation", "SIMD"]
---

Once the optimiser chooses a physical plan tree, the **executor** must actually run it—moving potentially billions of rows through operators like `Scan`, `Filter`, `Sort`, `Aggregate`, and `Join`.

### Three execution models

1. **Volcano / Iterator Model (pull, tuple-at-a-time):** Every operator implements `open()`, `next()`, and `close()`. The root pulls one tuple at a time from its children:
   ```pseudo
   while (tuple = root.next()) != EOF:
       emit(tuple)
   ```
   - *Pros:* composable, tiny memory footprint (pipelined!), works naturally with `LIMIT 10`. Used by PostgreSQL, SQLite, MySQL.
   - *Cons:* millions of virtual function calls and CPU cache misses when scanning billions of rows.
2. **Materialization Model (whole result at a time):** Each operator reads *all* inputs from its children, runs a tight loop, and emits the full output table to its parent. Great for small OLTP queries; terrible memory usage for huge analytical scans.
3. **Vectorized Execution (batch-at-a-time):** Like Volcano, except `next()` returns a **columnar batch of 1,024–4,096 values** at a time! Tight loops over contiguous arrays maximize CPU L1/L2 cache locality and unlock **SIMD** vector instructions. This powers DuckDB, ClickHouse, Snowflake, and Velox.

*(Modern engines like Hyper and PostgreSQL also add **JIT compilation** via LLVM to fuse expressions into native machine code for CPU-bound queries.)*

### Pipeline breakers and memory budgets

Streaming operators (`Filter`, `Project`, `Index Scan`) emit rows immediately in $O(1)$ RAM. **Blocking operators** (`Sort`, `Hash Join build`, `Hash Aggregate`) must consume an entire input before emitting their first row!

### External merge sort (sorting bigger than RAM)

Suppose you must sort 20 GiB of data using only a 256 MiB memory budget ($B$ buffer pages):

1. **Pass 0 (Create sorted runs):** read $B$ pages at a time into RAM, sort them (e.g., quicksort / timsort), and write sorted *runs* to temporary disk files. That creates $R = \lceil N / B \rceil$ sorted runs.
2. **Passes $1, 2, \dots$ ($K$-way merge):** reserve 1 buffer page for output and $K = B - 1$ pages for input—merging $B - 1$ sorted runs at a time with a min-heap priority queue into longer sorted runs until 1 single sorted output remains!

Total passes = $1 + \lceil \log_{B-1}(N / B) \rceil$. Because each pass reads and writes every page once, total I/O is $2N \cdot (\text{passes})$. With $B = 1000$ pages (8 MiB), **just 2 passes sort 1,000,000 pages (8 GiB)!**

### Aggregation: Hash Aggregate vs GroupAggregate (Sort)

- **Hash Aggregate:** builds an in-memory hash table keyed by the `GROUP BY` columns, updating running accumulators (`sum`, `count`) in $O(1)$ per row. Fast and needs no sorted input—*as long as the distinct groups fit in RAM* (otherwise spills to partitioned temp files!).
- **Sort + GroupAggregate:** sorts input by `GROUP BY` keys (or reuses an existing index order!) and aggregates adjacent identical keys in $O(1)$ extra memory. Essential when groups exceed RAM or output must be sorted anyway.

> [!pause] Pause and check
> Why is `SELECT * FROM huge_table ORDER BY ts DESC LIMIT 10` *much* cheaper than sorting the whole table?
> <details class="answer">
> <summary>Reveal answer</summary>
> The executor uses a **top-N heapsort** (a bounded heap of size 10 in RAM) instead of a full external merge sort! Each row is compared against the 10th-best element seen so far in $O(\log 10)$, requiring practically zero RAM and zero temp-disk I/O. (And if an index on `ts` exists, it simply reads the last 10 entries directly!)
> </details>
