---
id: DB-08.01
title: "Why NoSQL and the polyglot landscape"
level: L3
hard: false
prereqs: ["DB-01"]
cues: ["NoSQL", "polyglot persistence", "object-relational impedance mismatch", "scale-up vs scale-out", "sharding", "schema-on-write", "schema-on-read", "Not Only SQL"]
---

For thirty years after 1970, relational databases handled almost every serious workload. In the mid-2000s, massive web platforms (Google's Bigtable, Amazon's Dynamo) hit limits where single-server B+tree engines struggled with global distribution, explosive write volumes, and rigid table migrations. Out of that wave came the **NoSQL** ("Not Only SQL") movement.

![Side-by-side comparison of four NoSQL data models: Key-Value, Document, Wide-Column, and Graph, illustrating their internal structures and primary workloads.](img/overview.svg)

### Three real pressures that drove NoSQL

1. **Horizontal write scale (scale-out vs scale-up):** Adding more CPU and RAM to one server hits physical and cost ceilings. Splitting relational tables with cross-table joins and ACID transactions across 100 commodity servers is notoriously hard—many NoSQL stores sacrifice joins and cross-partition transactions so data can be **sharded** cleanly by partition key.
2. **Object-relational impedance mismatch:** Applications think in nested objects, lists, and graphs (e.g., an invoice with nested line items and shipping metadata). Shredding one document across 6 normalized tables—and reassembling it with 5 joins on every page load—can feel clumsy when the document is always fetched whole.
3. **Flexible, evolving shapes:** Logging pipelines, product catalogs (laptops have RAM and screen size; shirts have fabric and size), and CMS content vary wildly per item without needing sparse 200-column tables.

### The myth of "schema-less"

No database truly lacks a schema. The real distinction is **when** the schema is checked:
- **Schema-on-write (relational):** the database refuses rows violating types, `NOT NULL`, or constraints before saving them.
- **Schema-on-read (document / key-value):** the database stores whatever JSON/bytes you hand it, and *your application code* implicitly assumes fields exist when reading them back.

> [!watch] Schema-on-read shifts bugs forward to runtime
> Changing a field from `price: 500` to `price: {amount: 500, currency: "INR"}` in a document store silently leaves old records in the old format. Every reader must handle both versions—often for years—unless you run background migrations anyway!

### Polyglot persistence—and its hidden cost

**Polyglot persistence** means picking the best storage tool for each distinct subsystem: e.g., PostgreSQL for core orders/billing, Redis for session caching and rate limits, and Elasticsearch for full-text product search.

That works well *when each extra store solves a concrete bottleneck*. Every additional database introduces:
- Another backup/restore story, upgrade cycle, monitoring dashboard, and on-call skillset.
- **Dual-write consistency headaches** (updating PostgreSQL *and* Elasticsearch/Redis without losing updates if one call fails—usually solved via Change Data Capture or a transactional outbox!).

> [!why] Why "boring SQL first" wins most projects
> Modern PostgreSQL already supports `JSONB` with GIN indexes, full-text search, geospatial queries (PostGIS), vector similarity (`pgvector`), and terabytes of data on one machine. Reach for a specialized NoSQL engine when you have **evidence**—not hype—that your workload outgrows a relational store.

> [!pause] Pause and check
> Suppose a web app needs strict ACID transactions for orders *and* sub-second autocomplete across product descriptions. Should you move orders to a search engine or document DB, or keep two stores synchronized?
> <details class="answer">
> <summary>Reveal answer</summary>
> Keep PostgreSQL as the **single source of truth** for orders and products (preserving ACID integrity), and replicate product text asynchronously (e.g., via CDC or an outbox worker) into a search engine—or use PostgreSQL's built-in `tsvector` + GIN / `pg_trgm` if catalog scale permits!
> </details>
