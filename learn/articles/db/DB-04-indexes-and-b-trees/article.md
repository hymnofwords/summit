## The 60-second version

Without an index, finding one row among ten million means reading every disk page of the table ($O(N)$ I/O). A database **index** is a separate, ordered data structure—almost always a **B+tree**—whose high fan-out keeps trees only 3–4 pages tall even for hundreds of millions of rows, turning scans into $O(\log_B N)$ page reads.

```text
           [  50  |  120  ]                 <- root page (pinned in RAM)
          /       |        \
   [10|25|40]  [60|90]   [140|200]          <- internal routing pages
     |           |          |
[leaf] <-> [leaf] <-> [leaf] <-> [leaf]     <- doubly-linked sorted leaves + row pointers
```

- Databases read and write fixed-size **pages** (4–16 KiB) cached in a RAM **buffer pool**, so latency is dominated by page faults, not CPU instructions ([[DB-04.01]]).
- **B+trees** store values only in doubly-linked leaves, maximizing internal fan-out and making range scans fast ([[DB-04.02]]).
- **Composite indexes** obey the **leftmost-prefix rule** (equality columns before range columns); **covering indexes** enable index-only scans ([[DB-04.03]]).
- Choose hash indexes for pure equality, bitmap/BRIN for huge ordered append-only tables, and GIN/GiST for arrays, JSON, full-text, or spatial data ([[DB-04.04]]).
- Every index speeds reads but slows writes (**write amplification**), consumes RAM/disk, and demands periodic maintenance ([[DB-04.05]]).

## Use this when

**A query filters, joins, or sorts on a non-primary column of a large table.** Check `EXPLAIN` for sequential scans and add a matching B+tree index ([[DB-04.02]], [[DB-04.03]]).

**A composite query with `WHERE a = ? AND b > ?` still scans too many rows.** Check column order in the index—`a` (equality) must precede `b` (range) ([[DB-04.03]]).

**A query hits the index and still spends 90% of its time fetching table pages.** Include the few remaining projected columns to make it a **covering index** ([[DB-04.03]]).

**A column holds arrays, JSON documents, or geographic points.** Standard B+trees cannot answer containment or nearest-neighbour queries; use GIN or GiST ([[DB-04.04]]).

**Inserts or updates slow down dramatically as a table grows.** Audit unused, duplicate, or low-selectivity indexes and avoid random UUIDv4 primary keys on clustered tables ([[DB-04.05]]).

**Not this topic:** full-text relevance ranking uses inverted indexes ([[DB-09]]); write-heavy key-value engines often replace B+trees with LSM-trees ([[DB-08]]); join algorithms live in [[DB-07]].

### Why a range can be cheap

A librarian needs every catalogue entry from Patel through Rao. Finding Patel is only the beginning. What would make the rest of the search easy?

In a B+ tree the upper pages guide you to the first matching leaf. Entries in that leaf are ordered, and linked leaves let you keep reading until you pass Rao. You pay for one descent and a walk through the relevant pages. If nearly every entry qualifies, scanning the whole table might still be cheaper.

## When you're stuck on a problem like this

Diagnose why an index isn't being used or isn't fast enough:

1. **Is the predicate *sargable* (search-argument-able)?** Wrapping an indexed column in a function (`WHERE LOWER(email) = ...` or `WHERE YEAR(created_at) = 2026`) breaks B+tree ordering. Rewrite as a range or add an expression index ([[DB-04.05]]).
2. **Does the query match the leftmost prefix?** An index on `(a, b, c)` helps `a`, `(a, b)`, and `(a, b, c)`—not `b` alone ([[DB-04.03]]).
3. **Is selectivity high enough?** Returning 35% of the table via random heap lookups is slower than one sequential scan; the optimiser rightly ignores the index ([[DB-04.05]]).
4. **Watch implicit type casts and leading wildcards.** `LIKE '%son'` cannot use a standard B+tree; `varchar_col = 123` may cast every row.

### Quick index selection table

| query pattern | best index type |
|---|---|
| `=`, `<`, `<=`, `>`, `BETWEEN`, `ORDER BY`, `LIKE 'pre%'` | B+tree (default) |
| exact `=` only, no range/sort needed | Hash (or B+tree in practice) |
| low-cardinality analytical filters (`status`, `gender`) | Bitmap / partial index |
| huge time-ordered append-only log | BRIN (block range index) |
| array contains, JSON key/value, full-text tokens | GIN (inverted index) |
| intervals, polygons, nearest-neighbour | GiST / R-tree |

## Cheat card

**Height math:** With branching factor $B \approx 500$ keys per 8–16 KiB page, a 4-level B+tree indexes $500^3 = 125\text{ million}$ rows (root + 2 internal levels + leaf = 4 reads, and the top 2–3 levels usually sit warm in RAM -> **1 disk read**!).

**Leftmost-prefix rule for `(a, b, c)`:**
- Uses index well: `a = 1`, `a = 1 AND b = 2`, `a = 1 AND b > 5`, `a = 1 ORDER BY b`.
- Stops narrowing after first range: `a > 1 AND b = 2` (range on `a` blocks exact seek on `b`).
- Cannot seek directly: `b = 2`, `c = 3`, `LIKE '%abc'`.

**Rule of thumb (equality -> sort -> range):** Put equality columns first, then `ORDER BY` columns if possible, then range columns last, and non-search projected columns in `INCLUDE (...)`.
