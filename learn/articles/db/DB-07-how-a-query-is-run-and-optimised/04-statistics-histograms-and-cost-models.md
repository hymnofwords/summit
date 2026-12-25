---
id: DB-07.04
title: "Statistics, histograms and cost models"
level: L4
hard: true
prereqs: ["DB-07.03"]
cues: ["cardinality estimation", "selectivity", "histogram", "equi-width", "equi-depth", "most common values", "MCV", "NDV", "cost model", "ANALYZE", "correlated columns", "independence assumption"]
---

A query optimiser's physical plan is only as good as its guesses about **how many rows** each operator will emit. Choosing between an Index Scan and a Sequential Scan, or a Nested-Loop Join and a Hash Join, depends entirely on **cardinality estimation**!

### What statistics does `ANALYZE` collect?

Scanning every row at query time would be too slow, so background jobs (or manual `ANALYZE`) sample each table and store compact summaries in the catalog:
- **`N_tuples` & `N_pages`:** total row count and disk page count.
- **`NDV` (Number of Distinct Values):** estimated via HyperLogLog or sampling.
- **`null_frac`:** fraction of `NULL` values.
- **Most Common Values (MCV list):** top $k$ frequent values alongside their exact frequencies—vital for heavily skewed columns like `country = 'IN'` (60% of rows) vs `country = 'IS'` (0.01%).
- **Histograms:** divide remaining values into buckets so range predicates (`price BETWEEN 100 AND 200`) can estimate selectivity accurately.
  - **Equi-width histogram:** equal value intervals (poor on skewed data).
  - **Equi-depth (quantile) histogram:** each bucket holds roughly the **same number of rows**—much tighter accuracy on skewed distributions!
- **Physical correlation:** measures how closely row order on disk matches index key order (PostgreSQL `correlation` in $[-1, +1]$). Near $\pm 1$ means range index scans become sequential I/O!

### Estimating selectivity (and where it goes wildly wrong)

Let selectivity $s \in [0, 1]$ be the fraction of rows satisfying a predicate:
- Equality `col = v` (uniform assumption, if not in MCV): $s \approx 1 / \text{NDV}$.
- Range `col < v`: sum fractions of histogram buckets below `v` plus linear interpolation inside the straddling bucket.
- Conjunction `P1 AND P2`: under the **independence assumption**, $s(P_1 \land P_2) \approx s(P_1) \cdot s(P_2)$.
- Disjunction `P1 OR P2`: $s(P_1 \lor P_2) \approx s(P_1) + s(P_2) - s(P_1) \cdot s(P_2)$.

> [!watch] The #1 cause of catastrophic query plans: correlated columns
> Suppose a table holds 1,000,000 cars with 100 makes and 10 models per make.
> Query: `WHERE make = 'Honda' AND model = 'Civic'`.
> Assuming independence, the optimiser multiplies $(1/100) \times (1/1000) = 1/100{,}000 \implies$ **estimates 10 rows**, when in reality **10,000 rows** match (1,000× underestimate!). Thinking only 10 rows survive, it picks an **Index Nested-Loop Join**—and executes 10,000 random index probes instead of one clean Hash Join!
>
> **Fixes:** multi-column **extended statistics** (PostgreSQL `CREATE STATISTICS ... (dependencies, ndistinct, mcv) ON make, model FROM cars`), keeping `ANALYZE` fresh after bulk loads.

### The cost model

Cost models compute a weighted unitless score combining I/O and CPU:

$$\text{Cost} = w_{\text{seq}} \cdot P_{\text{seq}} + w_{\text{rand}} \cdot P_{\text{rand}} + w_{\text{cpu}} \cdot N_{\text{tuples}}$$

Notice PostgreSQL's defaults: `seq_page_cost = 1.0`, `random_page_cost = 4.0` (tuned historically for spinning HDDs!). On modern NVMe SSDs where random reads are much closer to sequential reads, operators often lower `random_page_cost` to `1.1`–`1.5` so the planner doesn't unfairly avoid good indexes.

*(Errors compound multiplicatively across joins: a 10× error at scan level can become a 10,000× error three joins higher!)*

> [!pause] Pause and check
> Why do databases store both an **MCV list** AND a **histogram** on the same column instead of just a histogram?
> <details class="answer">
> <summary>Reveal answer</summary>
> Histograms smooth values across buckets, which severely underestimates exact equality spikes (e.g., `status = 'completed'` occupying 95% of rows). Pulling the most frequent discrete values out into the MCV list lets equality queries read exact frequencies while the histogram accurately models the smoother long tail for ranges!
> </details>
