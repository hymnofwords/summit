---
id: DIS-05.01
title: "Leader-based replication, logs and failover hazards"
level: L2
hard: false
prereqs: ["DIS-03.01", "DB-01"]
cues: ["single-leader replication", "sync vs async replication", "semi-synchronous", "WAL shipping", "logical replication", "failover", "split-brain"]
---

The simplest and most widely deployed replication architecture (PostgreSQL, MySQL, MongoDB, Kafka partitions, Redis) is **single-leader (primary–backup) replication**: **one leader** accepts all writes, appends them to a sequential log, and streams that log to one or more **followers** (read replicas).

![Leader-based replication comparing synchronous and asynchronous followers and the stale read window](img/overview.svg)

### Synchronous, semi-synchronous and asynchronous

| Mode | When leader returns `OK` to client | Write latency | Data-loss risk on leader crash | Availability impact of 1 dead follower |
|---|---|---|---|---|
| **Asynchronous** | Immediately after local WAL `fsync` | 1 local disk flush (~0.5–2 ms) | **High** — unshipped tail is lost | None — writes continue normally |
| **Synchronous (all)** | Only after *every* follower persists the write | Local + slowest follower RTT | **Zero** | **Catastrophic** — cluster halts writes |
| **Semi-synchronous** | After **1 follower** (or a **majority quorum**) confirms | Local + fastest sync follower RTT | **Zero** for single-leader crash | Low if remaining replicas stay online |

Consider a concrete latency budget: a leader in `us-east-1` replicates to `F1` in the same region (2 ms RTT) and `F2` in `eu-west-1` (80 ms RTT). Under **async** mode, every write returns in ~1 ms, but if the leader dies during a 10,000 writes/sec burst while `F1` lags by 40 ms, up to **400 acknowledged writes** vanish. Under **all-sync** mode, every write pays the full 80 ms transatlantic RTT and freezes completely if the transoceanic link blips. Under **semi-sync** mode with `F1` marked synchronous and `F2` async, writes commit in ~3 ms and survive a sudden crash of the leader with zero committed data loss (though if the *entire* `us-east-1` region disappears, `F2` can still lag behind).

### Replication log formats

How does the leader describe changes to followers?
1. **Statement-based:** Sends raw SQL (`INSERT INTO ...`). Breaks on non-deterministic functions (`NOW()`, `RAND()`), auto-increment ordering across concurrent transactions, and side-effecting triggers! Modern systems mostly reserve this for deterministic DDL.
2. **Write-Ahead Log (WAL) shipping:** Streams exact low-level byte changes to B-tree pages (Postgres physical replication). Very fast and compact, yet tightly couples leader and follower to identical storage-engine versions and CPU architecture — you cannot stream Postgres 16 physical pages into Postgres 17!
3. **Logical (row-based) replication:** Streams `(table, row_id, old_values, new_values)` records derived from the WAL (or MySQL's row-based binlog). Decouples engine versions (**zero-downtime major upgrades** and schema filtering!), works across heterogeneous consumers, and powers Change Data Capture (CDC) pipelines into Kafka or search indexes. The cost is higher log volume for bulk `UPDATE` statements touching millions of rows.

### Setting up a new follower without downtime

Copying a multi-terabyte leader cannot lock out writers. Production databases bootstrap replicas via a four-step **snapshot + log catch-up** protocol:
1. Take a consistent point-in-time snapshot of the leader without blocking reads/writes.
2. Record the exact log position at the snapshot boundary (e.g., PostgreSQL **LSN** `0/4A10F800` or MySQL **binlog file + offset** / GTID set).
3. Restore the snapshot onto the new follower node.
4. Connect to the leader and request every log entry strictly *after* that recorded LSN; once lag approaches zero, the replica is caught up and serves traffic.

### Why automatic failover is terrifying

Promoting a new leader after the old one dies looks easy until four real-world hazards strike:
1. **Lost writes & conflicting LSNs:** Under async replication, old leader `L1` acknowledged writes `101–105` that never reached follower `F1`. `F1` is promoted as new leader `L2` and accepts *new* writes `101–105`. When `L1` reconnects, it holds **conflicting writes at identical offsets** — typically resolved by truncating/discarding `L1`'s un-replicated writes (`pg_rewind`). Any external system (like a payment receipt email or cache invalidation) that already saw `L1`'s discarded write `103` is now permanently inconsistent with the database!
2. **Split-brain:** During a network partition, both `L1` and newly promoted `L2` believe they are leader and accept diverging writes (solved by consensus quorums in [[DIS-06]] + fencing tokens in [[DIS-03.04]]).
3. **Too-sensitive timeout:** Triggering failover during a brief GC pause or load spike dumps extra election, connection-storm, and catch-up load onto an already struggling cluster — turning a 5-second hiccup into a full outage!
4. **Replication lag after promotion:** If the newly elected leader was an async replica lagging behind, or if clients immediately hit remaining lagging followers after failover, users suddenly observe disappearing rows or stale reads (explored in [[DIS-05.02]]).

```text
Crash + failover timeline (async replication):
  L1: [w100][w101][w102][w103]  X (crashes before shipping 101..103)
  F1: [w100]  ----> promoted to L2: [w100][w101'][w102']
  L1 restarts -> sees divergent timeline at offset 101 -> truncates 101..103!
```

<details class="answer">
<summary>Check: Why do PostgreSQL and MySQL commonly configure *semi-synchronous* replication instead of fully synchronous replication across all followers?</summary>

With fully synchronous replication, losing *any single* follower stalls every write globally (turning $N$ replicas into a reliability *liability*!). Semi-synchronous replication guarantees at least one up-to-date backup copy exists for durable failover while allowing the remaining followers to fall briefly behind without blocking writes.
</details>
