---
id: DB-08.05
title: "Choosing a data model and consistency trade-offs"
level: L4
hard: false
prereqs: ["DB-08.03", "DB-08.04"]
cues: ["CAP theorem", "PACELC", "eventual consistency", "strong consistency", "quorum", "R + W > N", "read-your-writes", "tunable consistency", "decision matrix"]
---

Picking a database is rarely about "which one is fastest on a marketing benchmark." It is about matching **data shape**, **query flexibility**, **failure/consistency semantics**, and **operational burden**.

### CAP and PACELC in plain English

When a distributed database replicates data across servers, a **network partition** (`P`) can temporarily cut servers off from one another. **Brewer's CAP theorem** states that during a partition, a replicated store must choose between:
- **CP (Consistency):** refuse writes/reads on the minority side so clients never see stale/divergent data (sacrifices availability). Examples: `etcd`, ZooKeeper, Spanner.
- **AP (Availability):** keep accepting reads/writes on both sides and reconcile conflicts later (sacrifices linearizability). Examples: Cassandra, Dynamo-style stores.

Because networks are healthy 99.9% of the time, Daniel Abadi extended CAP into **PACELC**:
> **P**artition? Choose **A**vailability or **C**onsistency. **E**lse (normal operation): choose **L**atency or **C**onsistency!

### Tunable quorums ($R + W > N$)

Dynamo-style wide-column and KV stores replicate every key across $N$ nodes and let each query tune consistency:
- Write succeeds when **$W$** replicas acknowledge it.
- Read queries **$R$** replicas and picks the newest timestamp.
- If **$R + W > N$** (e.g., $N=3, W=2, R=2$), the read and write sets overlap by at least one node—guaranteeing the reader sees the latest written version! (Setting $W=1, R=1$ maximizes speed but gives **eventual consistency**—stale reads until background replication/anti-entropy catches up!)

*(Caution: even $R+W>N$ does not automatically guarantee strict linearizability without consensus or read-repair during concurrent writes and node failures!)*

### Client-centric consistency anomalies to watch

If a store uses eventual consistency (or async read replicas!), users notice jarring bugs:
- **Read-your-writes violation:** user edits their profile bio, refreshes, and sees the *old* bio (served by a lagging replica). Fix: route a user's own reads to the leader for a few seconds after a write.
- **Monotonic read violation:** user sees comment A, refreshes, hits an older replica, and comment A vanishes! Fix: sticky replica routing per user session.

### Practical database selection checklist

| question | leans relational (PostgreSQL/SQLite) | leans specialized NoSQL |
|---|---|---|
| Do queries change unpredictably? | **yes** (ad-hoc joins & SQL) | no (fixed access patterns) |
| Are multi-row invariants critical (money, inventory)? | **yes** (strict ACID) | risky without extra work |
| Write rate > 100k random inserts/sec sustained? | strained on 1 node | **LSM / wide-column shines** |
| Sub-millisecond ephemeral cache / counters / queues? | overkill | **Redis / in-memory KV** |
| Deep variable-depth graph path matching? | awkward at >3 hops | **native Graph DB** |
| Ranked full-text search with typos & facets? | basic (`tsvector`) | **Search engine ([[DB-09]])** |
| Analytics aggregating billions of historical rows? | slow row scans | **Columnar OLAP (ClickHouse / DuckDB)** |

> [!pause] Pause and check
> A distributed store has replication factor $N = 3$. If you configure `W = 1, R = 2`, is overlap guaranteed? What trade-off did you make compared to `W = 2, R = 2`?
> <details class="answer">
> <summary>Reveal answer</summary>
> $R + W = 3$, which is **not** strictly greater than $N = 3$—so reads and writes are **not** guaranteed to overlap! You get ultra-fast, highly available writes (only 1 node must be up), at the risk of stale reads (and losing the write if that 1 node crashes before replicating). `W = 2, R = 2` guarantees overlap ($4 > 3$) and survives 1 node failure for both reads and writes.
> </details>
