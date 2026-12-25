## The 60-second version

Relational databases excel at general-purpose queries, joins, and strong ACID guarantees. Non-relational (**NoSQL**) stores exist because specialized workloads—massive sequential writes, self-contained nested documents, multi-region high availability, or deep relationship traversals—sometimes gain dramatic speed or operational simplicity by **trading away joins, strict schemas, or strong global consistency**.

```text
Key-Value (Redis, RocksDB)       -> key -> opaque bytes (caches, LSM-trees!)
Document (MongoDB, CouchDB)      -> id  -> nested JSON/BSON aggregate
Wide-Column (Cassandra, Scylla)  -> (partition_key, clustering_key) -> sparse columns
Graph (Neo4j, Dgraph)            -> nodes + typed directed edges (index-free adjacency)
```

- Start with a relational database by default; adopt NoSQL when your *access pattern* or *scale bottleneck* matches a store's core strength ([[DB-08.01]]).
- **LSM-trees** turn random writes into fast sequential appends (`WAL -> MemTable -> immutable SSTables`), using **Bloom filters** and **compaction** to keep reads fast ([[DB-08.02]]).
- **Document** stores co-locate naturally nested aggregates (avoiding joins when fetched whole); **wide-column** stores design tables strictly around *query partition keys* ([[DB-08.03]]).
- **Graph** stores shine on variable-depth multi-hop traversals (`friend-of-friend-of-friend`) via **index-free adjacency** ($O(\text{degree})$ per hop instead of repeated index joins) ([[DB-08.04]]).
- Always inspect **read/write/space amplification**, query flexibility, and **consistency guarantees** (strong vs eventual vs causal) before committing ([[DB-08.05]]).

## Use this when

**Sustained random write throughput overwhelms a B+tree.** Append-only **LSM-trees** (RocksDB, Cassandra, LevelDB) dramatically cut write I/O ([[DB-08.02]]).

**Data is a self-contained tree loaded and saved whole** (product catalog specs, CMS pages, user prefs). A document store—or PostgreSQL `JSONB`!—avoids awkward multi-table joins ([[DB-08.03]]).

**You write millions of time-series or inbox rows per second across a cluster.** Wide-column stores partition data cleanly across nodes using `(partition_key, clustering_key)` ([[DB-08.03]]).

**Core queries traverse arbitrary-depth networks** (fraud rings, permissions graphs, route planning, recommendations). A graph database keeps traversal cost proportional to visited edges, not table size ([[DB-08.04]]).

**Not this topic:** full-text relevance search lives in [[DB-09]]; relational schema design lives in [[DB-03]]; PostgreSQL's `JSONB` + GIN indexing already covers many lightweight document use cases ([[DB-04]]).

### Start with the question

A reading app needs to reopen your last page and recommend books your friends liked. Both features use the same people and books. Why might they favour different ways of organising data?

A saved page is a direct lookup using a reader and book together as the key. A recommendation follows relationships from you to friends and from friends to books. Drawing those steps makes a graph attractive. A relational database can also answer both questions. Compare the frequent operations before adding a second store.

## When you're stuck on a problem like this

Ask three clarifying questions before picking any non-relational store:

1. **What are my top 5 queries?** Unlike relational design ("model the data first, ask any question later"), wide-column and document designs demand **"design around known access patterns first."**
2. **Do I need many-to-many joins or cross-aggregate ACID transactions?** If yes, a document or wide-column store will push painful join/consistency logic back into your application code!
3. **Is "schema-less" really true?** Data *always* has a schema—the choice is only **schema-on-write** (DB enforces it) vs **schema-on-read** (your application discovers unexpected missing fields at 3 AM).

## Cheat card

| model | primary strength | main weakness | flagship examples |
|---|---|---|---|
| Relational (B+tree) | flexible queries, joins, strong ACID | write-heavy random I/O, harder horizontal sharding | PostgreSQL, SQLite, MySQL |
| Key-Value (RAM / LSM) | ultra-fast point lookup / high write rate | no rich ad-hoc secondary queries | Redis, RocksDB, DynamoDB |
| Document | co-located nested aggregates, flexible fields | awkward cross-document joins & multi-doc updates | MongoDB, CouchDB |
| Wide-Column | massive horizontal write scale, ordered slices | one table per query pattern; no joins | Cassandra, ScyllaDB, Bigtable |
| Graph | fast multi-hop / cyclic traversals | large analytical global scans; tricky sharding | Neo4j, Amazon Neptune |

**LSM-tree vs B+tree (RUM Trade-off):**
- **B+trees** favour **lower read amplification** (and predictable in-place updates).
- **LSM-trees** favour **lower write amplification & higher compression** (sequential SSTable writes), paying slightly higher read fan-out mitigated by Bloom filters and compaction.
