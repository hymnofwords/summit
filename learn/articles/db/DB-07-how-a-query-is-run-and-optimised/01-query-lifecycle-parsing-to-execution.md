---
id: DB-07.01
title: "Query lifecycle: parsing to execution"
level: L3
hard: false
prereqs: ["DB-02"]
cues: ["query lifecycle", "SQL parser", "AST", "binder", "logical plan", "physical plan", "rule-based optimization", "cost-based optimization", "predicate pushdown", "projection pushdown", "constant folding", "System R"]
---

Every time you send a `SELECT` statement to a relational database, it behaves remarkably like a **compiler**—except instead of compiling to machine code for one dataset, it compiles to a data-flow execution plan tailored to the exact sizes and distributions of your tables right now.

![Query processing pipeline from raw SQL through Parser, Rewriter, Cost Optimiser, Physical Plan, and Executor, fed by the system catalog and table statistics.](img/overview.svg)

### The five stages of a query

1. **Lexer & Parser:** turns raw SQL text into an Abstract Syntax Tree (AST) and rejects syntax errors.
2. **Binder / Analyzer (Semantic Check):** resolves table names, column names, views, types, and permissions against the **system catalog** (`pg_class`, `sqlite_master`). Turns `SELECT *` into explicit columns and rejects unknown identifiers or ambiguous join columns.
3. **Logical Optimiser (Heuristic / Rule-Based Rewrites):** transforms the relational algebra tree into a logically equivalent tree that is *almost always* cheaper—without consulting table sizes yet.
4. **Physical Optimiser (Cost-Based Search):** explores alternative **join orders**, **access paths** (sequential vs index vs bitmap scan), and **physical operator algorithms** (hash vs sort-merge vs nested-loop), picking the plan with the lowest estimated cost.
5. **Executor:** runs the winning physical plan tree and streams result tuples back to the client.

### Key logical rewrites (rule-based)

| rewrite | example | why it helps |
|---|---|---|
| **Predicate pushdown** | move `WHERE r.year = 2026` *below* `R JOIN S` | shrinks join input dramatically |
| **Projection pushdown** | drop unused columns immediately after scanning | smaller tuples = smaller sorts, hashes, and network transfers |
| **Constant folding** | `WHERE age > 10 + 8` $\to$ `WHERE age > 18` | avoids recomputing per row and enables index seeks |
| **Redundant predicate / join elimination** | drop `WHERE 1 = 1`; simplify `A LEFT JOIN B` if `B` is unused and unique | removes pointless work |
| **Subquery decorrelation** | turn `EXISTS (...)` into a semijoin | enables Hash/Merge Join instead of row-by-row nested execution |

### Why join ordering is hard (and how optimisers solve it)

Inner joins are commutative and associative, so joining $N$ tables has up to $\frac{(2(N-1))!}{(N-1)!}$ possible join tree shapes (and $(N!)$ for left-deep trees alone)! For $N = 10$ tables, $10! = 3{,}628{,}800$ left-deep orders.

The classic **System R** (Selinger, 1979) optimiser solves this using **dynamic programming** ([[DP-01]]):
- Memoize the cheapest plan for every subset $S$ of tables (size $1, 2, \dots, N$), **also tracking "interesting orders"** (plans that happen to emerge sorted on a join or `GROUP BY` column, even if slightly costlier locally, because they save a sort later!).
- When queries join $>12$–$15$ tables, exact DP becomes too slow, so engines like PostgreSQL switch to randomized search (**GEQO**—genetic query optimiser).

> [!why] Prepared statements vs parameter-sensitive plans
> Parsing and planning a simple query can take longer than running it! **Prepared statements** parse once and can reuse the plan—*but* watch out for **parameter sniffing / generic plan traps**: a plan optimized for `status = 'rare'` (index scan) can be terrible for `status = 'common'` (sequential scan). Modern engines blend custom plans (first few calls) with generic plans when costs agree.

> [!pause] Pause and check
> Why does predicate pushdown *sometimes* fail to push a filter below an outer join?
> <details class="answer">
> <summary>Reveal answer</summary>
> Pushing a filter on the *right* (nullable) side of a `LEFT JOIN` below the join changes which rows appear! Actually, putting `r.x = 5` inside `WHERE` (above the join) already eliminates `NULL`-padded rows (converting it to an inner join, which allows pushdown). By contrast, a filter on the right table *inside `ON`* can be pushed down to scan the right table early, while a filter on the *left* table inside `ON` **cannot** be pushed down because unmatched left rows must still survive padded with `NULL`.
> </details>
