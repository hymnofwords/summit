---
id: DIS-08.04
title: "Append-only logs, Kafka and stateful stream processing"
level: L2
hard: false
prereqs: ["DIS-07.01", "DIS-05.01"]
cues: ["Kafka", "commit log", "topic", "partition", "offset", "consumer group", "log compaction", "RocksDB", "changelog topic"]
---

Traditional message queues (RabbitMQ, SQS) delete a message the instant a worker acknowledges it — great for competing-consumer work queues, terrible when *multiple* downstream services (analytics, fraud, search, ML feature stores) need to read and **replay** the same event history! **Apache Kafka** (and Pulsar, Redpanda) replaces destructive queues with a **distributed, replicated, append-only commit log**.

### Topics, partitions and offsets

```text
Topic "payments" split into 3 partitions (ordered, immutable byte arrays):
  P0: [0][1][2][3][4][5] --->  (append only! sequential disk I/O!)
  P1: [0][1][2][3]       --->
  P2: [0][1][2][3][4][5][6] ->
```

- **Key routing:** Producers hash the record key (e.g., `user_id`) to pick a partition, guaranteeing **strict ordering for all events sharing a key** (there is **no global order across partitions**!). Null keys round-robin or use sticky batching for maximum throughput.
- **Offsets:** Each consumer tracks its own integer cursor (`offset`) — zero per-message deletion! Reading from offset `0` replays days, months, or years of history cleanly, making recovery from a buggy deployment as simple as fixing the code and resetting the group's offset.
- **Consumer groups:** Multiple independent services read the *exact same topic* simultaneously without interfering. Within **one** consumer group, Kafka assigns **each partition to exactly one consumer** (so **max parallelism = number of partitions!**).
- **Retention policies:** Old segments are reclaimed either by **time/size** (e.g., delete segments older than 7 days or above 100 GB) OR by **log compaction** (background process preserves the *latest* value per key and tombstones `value = null` — ideal for database CDC snapshots and lookup tables!).

### Why append-only logs achieve extreme throughput

Kafka saturates modern hardware by refusing to do random disk seeks or per-message book-keeping:
1. **Sequential append-only I/O:** Appending to segment files lets OS page caches stay hot and disk writes coalesce into large contiguous bursts.
2. **Batching and compression:** Producers compress hundreds of records together (LZ4 or Zstd), cutting both network bandwidth and broker CPU per event.
3. **Zero-copy `sendfile`:** When serving followers or consumers, brokers transfer bytes directly from the OS page cache to the NIC socket buffer without copying payloads into JVM heap memory or garbage-collecting them.
4. **In-Sync Replicas (`ISR`) and `acks`:** A producer sets `acks=0` (fire-and-forget), `acks=1` (leader local write only — risks losing acknowledged events on leader failover), or `acks=all` combined with `min.insync.replicas=2` on a replication-factor-3 topic so every acknowledged write survives a single broker crash.

### Consumer group rebalance and hot-partition pitfalls

| Operational hazard | Root cause | Typical mitigation |
|---|---|---|
| **Idle consumers** | More instances in one group than topic partitions | Partition ahead (e.g., 12–64 partitions) or match workers to partitions |
| **Stop-the-world rebalance** | Slow message processing exceeds `max.poll.interval.ms` | Use incremental cooperative rebalance + bound batch size (`max.poll.records`) |
| **Hot partition lag** | Skewed key (one celebrity/bot tenant generates 40% of events) | Add salted sub-keys (`tenant#0..7`) when strict global key order isn't required |
| **Out-of-order after key change** | Partition count expanded while hashing `hash(key) % P` | Drain old topics or treat partition expansion carefully |

### Stateful stream processing and changelog recovery

Stateless transforms (`filter`, `map`) are trivial because each record is processed in isolation. Real streaming joins and rolling aggregations (`sum(amount) per user over 24 h`) hold **gigabytes or terabytes of state**! Keeping that state in a remote database kills throughput via network RTTs per event and creates contention on hot keys.

Modern engines (Flink, Kafka Streams) store state **locally right beside the CPU** in an embedded **RocksDB** LSM-tree — while backing every mutation up to a compacted **Kafka changelog topic** (or durable object-store checkpoint). For example, if a Kafka Streams task tracking 10 million user balances crashes on host `B1`, the orchestrator assigns its partition and RocksDB task ID to host `B2`. `B2` replays the compacted changelog (or loads a warm **standby replica** already synced on `B2`), verifies its committed input offset, and resumes processing without querying an external DB!

```text
Input topic P2  -->  Stream task (RocksDB local state)  -->  Output topic
                            |
                            +--> compacted changelog topic (for fast failover)
```

<details class="answer">
<summary>Check: A Kafka topic has 6 partitions, and a single consumer group scales up to 10 worker instances. How many workers actually consume messages?</summary>

**6 workers.** Kafka assigns at most one consumer per partition inside a single consumer group to preserve per-partition ordering, leaving the extra **4 workers completely idle** until the topic's partition count is increased.
</details>
