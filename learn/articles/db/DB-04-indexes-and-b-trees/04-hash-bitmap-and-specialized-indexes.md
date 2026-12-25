---
id: DB-04.04
title: "Hash, bitmap and specialized indexes"
level: L4
hard: false
prereqs: ["DB-04.03"]
cues: ["hash index", "bitmap index", "BRIN", "GIN", "GiST", "R-tree", "spatial index", "Bloom filter", "trigram index", "LIKE wildcard"]
---

B+trees handle 90% of relational workloads, but their strict 1D total ordering cannot answer every question efficiently. Databases ship specialized index structures for exact lookups, multi-dimensional shapes, low-cardinality analytics, and massive append-only logs.

### Hash indexes

A **hash index** hashes the key into a bucket pointing to row IDs, giving **$O(1)$** average lookup time for exact equality (`=`).

**Limitations:**
- Cannot answer range queries (`<`, `>`, `BETWEEN`), prefix searches (`LIKE 'abc%'`), or `ORDER BY`.
- Cannot serve partial composite key prefixes.
- Historically weaker crash recovery/replication in older engines (though modern PostgreSQL hash indexes are WAL-logged).

In practice, B+trees are so shallow (3–4 levels with upper levels cached) that hash indexes win meaningfully only on very long keys where hashing avoids storing wide internal separator keys.

### Bitmap indexes

In analytical (OLAP) warehouses with millions of rows and **low-cardinality columns** (e.g., `region` with 5 values, `plan_tier` with 3 values), a **bitmap index** stores one bit-vector per distinct value—bit $i$ is `1` if row $i$ holds that value.

Combining filters `WHERE region = 'West' AND plan_tier = 'Pro' AND active = true` becomes a lightning-fast **bitwise `AND`** executed directly on CPU vector registers! Bitmaps compress brilliantly with run-length encoding (e.g., Roaring Bitmaps) but suffer terrible lock contention under heavy concurrent row-level writes, so they dominate read-heavy warehouses rather than OLTP apps.

*(Note: PostgreSQL also performs **in-memory bitmap index scans** dynamically—collecting matching TIDs from two separate B+trees, bitwise-AND/ORing them in RAM, and then fetching heap pages in sorted physical order to turn random I/O into sequential I/O!)*

### BRIN (Block Range Index)

For a 10-billion-row sensor or event table appended chronologically, even a B+tree on `created_at` takes tens of gigabytes. A **BRIN** index stores only the **`(min, max)`** summary for each contiguous range of pages (e.g., every 128 pages = 1 MiB):

- Index size shrinks by **100× to 1,000×** (megabytes instead of gigabytes!).
- Querying a one-day slice skips every block range whose `[min, max]` does not overlap the target day.
- Works poorly if rows are randomly shuffled with respect to the indexed column.

### GIN (Generalized Inverted Index)

A B+tree maps *one row $\to$ one key*. A **GIN** index maps *many elements inside one value $\to$ list of matching rows* (the same inverted index used in search engines, [[DB-09]]). Use GIN for:
- Arrays (`tags @> ARRAY['sql']`).
- JSONB documents (`payload @> '{"role":"admin"}'`).
- Full-text search (`tsvector @@ to_tsquery(...)`).
- **Trigram (`pg_trgm`)** substring indexes so even **`LIKE '%needle%'`** uses an index!

### GiST and R-trees (spatial and range indexes)

**R-trees** (implemented inside PostgreSQL's **GiST** framework) organize multi-dimensional bounding boxes—rectangles in 2D space or intervals `[start, end)`. They answer:
- "Which cafes lie within 2 km of `(lat, lon)`?"
- "Which bookings overlap `[14:00, 16:00)`?" (Powering `EXCLUDE USING gist` constraints to forbid double-booked rooms directly in the database!)
- Nearest-neighbour (`ORDER BY location <-> point LIMIT 5`).

| index | key shape | supports ranges? | write cost |
|---|---|---|---|
| B+tree | totally ordered scalar/tuple | yes | moderate |
| Hash | exact scalar equality | no | low–moderate |
| Bitmap | low-cardinality OLAP columns | limited | high (avoid in OLTP) |
| BRIN | naturally correlated append-only | yes (coarse) | tiny |
| GIN | composite sets (arrays, JSON, text) | no | higher (buffered pending list) |
| GiST / R-tree | geometric, ranges, vectors | overlap / k-NN | moderate–high |

> [!pause] Pause and check
> Why can a standard B+tree accelerate `LIKE 'alpha%'` but NOT `LIKE '%alpha'` or `LIKE '%alpha%'`?
> <details class="answer">
> <summary>Reveal answer</summary>
> A B+tree orders strings lexicographically from the **first** character onward. `'alpha%'` corresponds to one contiguous range (`'alpha' <= s < 'alphb'`). Patterns with a leading wildcard can start with any letter, scattering matches across the entire leaf level. Use a **trigram (GIN)** index or a reversed-string index (for suffix-only matches).
> </details>
