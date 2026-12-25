---
id: DB-04.03
title: "Clustered, composite and covering indexes"
level: L3
hard: false
prereqs: ["DB-04.02"]
cues: ["clustered index", "secondary index", "composite index", "leftmost prefix", "covering index", "index-only scan", "INCLUDE", "partial index", "filtered index", "key lookup", "double lookup"]
---

Knowing how a single B+tree works is half the picture. Real schema tuning revolves around how **primary storage**, **multi-column keys**, and **projected columns** interact.

### Clustered versus secondary (non-clustered) indexes

- A **clustered index** (called an *index-organized table* in MySQL InnoDB and SQLite `WITHOUT ROWID`) stores the **actual table rows** inside the B+tree's leaf pages, sorted by the primary key. A table can have **only one** clustered order. Range scans over the primary key are blazing fast because adjacent rows sit physically adjacent on disk.
- A **heap table** (PostgreSQL's default) stores rows in unordered heap pages, and **every** index—including the primary key index—is a separate B+tree pointing to `(page_id, slot_index)` tuples.
- A **secondary index** points to the row location. In InnoDB, secondary index leaves store the **primary key value** (not a physical slot pointer), so a secondary lookup performs a **double lookup**: secondary B+tree $\to$ PK value $\to$ clustered B+tree. (This is another reason to keep primary keys small!)

### Composite indexes and the leftmost-prefix rule

A **composite index** indexes multiple columns concatenated in order, e.g., `(country, city, created_at)`. Keys are sorted lexicographically: first by `country`, then ties broken by `city`, then ties broken by `created_at`.

Because of lexicographic order, the index serves any **leftmost prefix**:

| query `WHERE` clause | how `(country, city, created_at)` is used |
|---|---|
| `country = 'IN'` | full index seek |
| `country = 'IN' AND city = 'Pune'` | full index seek |
| `country = 'IN' AND city = 'Pune' AND created_at >= '2026-01-01'` | full index seek + tight range |
| `country = 'IN' AND created_at >= '2026-01-01'` | seeks `country = 'IN'` only; filters `created_at` across all cities |
| `city = 'Pune'` | **cannot seek** (leading column missing!) |

> [!why] Equality first, then sort, then range
> Think of a phone book sorted by `(last_name, first_name)`. Finding `last_name = 'Rao' AND first_name = 'Mira'` jumps straight to one spot. Finding `last_name > 'M' AND first_name = 'Mira'` hits every last name from N to Z, where `Mira` is scattered randomly! Place **`=`** predicates before **`<, >, BETWEEN`** predicates in composite indexes.

### Covering indexes and index-only scans

When a query runs `SELECT email FROM users WHERE country = 'IN'`, an ordinary index on `(country)` finds matching row pointers and then jumps to the main table page for every single match (**heap lookup** / random I/O).

A **covering index** holds *every column needed by the query*—in `WHERE`, `JOIN`, `ORDER BY`, and `SELECT`:

```sql
CREATE INDEX idx_users_country_email
ON users (country) INCLUDE (email);
```

Using `INCLUDE (email)` (PostgreSQL, SQL Server) places `email` as a **payload column only inside the leaf pages**, keeping internal routing pages compact while allowing an **index-only scan**—zero table page lookups! (In PostgreSQL, the *visibility map* also verifies the page contains only tuples visible to all transactions before skipping the heap.)

### Partial (filtered) indexes

If 98% of orders are `status = 'completed'` and your worker queue constantly queries `WHERE status = 'pending'`, indexing the whole table wastes 98% of space. A **partial index** indexes only matching rows:

```sql
CREATE INDEX idx_orders_pending
ON orders (created_at)
WHERE status = 'pending';
```

The index stays tiny, fits completely in RAM, and adds zero write overhead when completed orders are updated or inserted.

> [!pause] Pause and check
> Given query `SELECT id, total FROM orders WHERE status = 'paid' AND created_at >= '2026-01-01' ORDER BY created_at DESC LIMIT 20`, what is the optimal index definition?
> <details class="answer">
> <summary>Reveal answer</summary>
> `CREATE INDEX idx_orders_paid_recent ON orders (status, created_at DESC) INCLUDE (id, total);` — equality column `status` first, range/sort column `created_at DESC` second (eliminating the sort step!), and `INCLUDE (id, total)` for an index-only scan.
> </details>
