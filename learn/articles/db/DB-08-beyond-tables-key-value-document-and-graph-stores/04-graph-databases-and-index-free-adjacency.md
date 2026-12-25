---
id: DB-08.04
title: "Graph databases and index-free adjacency"
level: L4
hard: false
prereqs: ["DB-08.01", "GR-01"]
cues: ["graph database", "property graph", "RDF", "triple store", "index-free adjacency", "Cypher", "multi-hop query", "Neo4j", "social graph", "recursive CTE vs graph DB"]
---

Almost any dataset can be expressed in tables—even a social network (`users`, `follows(follower_id, followee_id)`). What breaks relational databases is **deep, variable-length relationship traversals**: *"Find friends-of-friends-of-friends who bought the same book"* or *"Detect circular payment loops of length 3–6 across accounts."*

### Two graph data models

1. **Labeled Property Graph (LPG)** — used by **Neo4j**, Amazon Neptune, Memgraph:
   - **Nodes** carry labels (`:Person`, `:Account`) and key-value properties (`{name: "Mira"}`).
   - **Edges (relationships)** are directed, typed (`:FOLLOWS`, `:TRANSFERRED`), and *also* carry properties (`{since: 2024, amount: 500}`).
2. **RDF / Triple Store** — used in knowledge graphs and Semantic Web (SPARQL):
   - Every fact is a `(subject, predicate, object)` triple (e.g., `(Mira, knows, Jonas)`), using globally unique URIs and supporting formal ontologies.

### Querying with Cypher (pattern matching)

Instead of nesting five SQL `JOIN`s or verbose `WITH RECURSIVE` queries, Cypher draws graph patterns directly with ASCII art:

```text
// People within 1 to 3 hops who also bought 'River Maps'
MATCH (me:Person {name: 'Mira'})-[:KNOWS*1..3]->(friend:Person)-[:BOUGHT]->(b:Book {title: 'River Maps'})
WHERE friend <> me
RETURN DISTINCT friend.name;
```

### The core secret: index-free adjacency

Why is a native graph database dramatically faster on 4-hop traversals than a relational database?

- **Relational DB:** each hop looks up matching IDs in a B+tree index on the junction table: **cost grows as $O(\log N)$ per hop** (multiplied across branching factor $d$: $O(d^k \log N)$), and queries often touch scattered index pages for tables of size $N$.
- **Native Graph DB (index-free adjacency):** once you locate the starting node (`Mira`), every node stores **direct physical memory/disk pointers to its incident edges and neighbour nodes** (like an adjacency list persisted on disk, [[GR-01]])! Following each edge takes **$O(1)$** pointer chasing—**independent of the total number of nodes $N$ in the graph!**

| hop depth / query type | relational DB (B+tree joins) | native graph DB (index-free adjacency) |
|---|---|---|
| 1-hop lookup | fast (~0.2 ms) | fast (~0.1 ms) |
| 3–6 hop traversal on 100M nodes | slows sharply (huge intermediate joins) | fast (touches only local neighbourhood!) |
| global aggregate (`SUM(price)` over all books) | **much faster** (sequential/column scan) | slow (pointer chasing across scattered nodes) |
| sharding across 50 servers | straightforward by tenant/key | **hard** (edges cross shards = slow network hops!) |

> [!watch] Beware "supernodes"
> A celebrity account with 50 million `:FOLLOWS` edges destroys traversal latency in *every* graph database—expanding one step explodes into 50 million neighbours. Mitigate with directional filtering, edge-type partitioning, or capped traversals.

### When SQL `WITH RECURSIVE` is enough

If your graph is a modest tree (org chart, nested folders, bill of materials) or has $< 10^6$ edges with shallow queries, PostgreSQL's `WITH RECURSIVE` ([[DB-02.04]]) avoids operating a second database entirely! Reach for a dedicated graph engine when **multi-hop cyclic path queries** are central to your product.

> [!pause] Pause and check
> Why is **index-free adjacency** difficult to preserve when horizontally sharding a graph across dozens of servers?
> <details class="answer">
> <summary>Reveal answer</summary>
> Index-free adjacency relies on following direct local memory/disk pointers between adjacent nodes in $O(1)$. When a neighbour lives on a *different machine*, every cross-shard edge becomes a millisecond network RPC—unless the graph partitions cleanly into disconnected communities (which real social/web graphs rarely do).
> </details>
