---
id: DIS-08.05
title: "Checkpointing, end-to-end exactly-once and Kappa architecture"
level: L3
hard: true
prereqs: ["DIS-04.04", "DIS-08.03", "DIS-08.04"]
cues: ["Flink", "checkpoint barrier", "aligned vs unaligned checkpoint", "savepoint", "exactly-once sink", "Lambda architecture", "Kappa architecture"]
---

Restarting a stateful stream pipeline without **losing events OR double-counting aggregates** requires capturing a **globally consistent cut** across Kafka source offsets, internal operator states, and external output sinks simultaneously.

### Flink's Chandy–Lamport checkpoint barriers

Apache Flink adapts **Chandy–Lamport snapshots** ([[DIS-04.04]]) directly into streaming dataflows! Periodically (e.g., every 10–60 s), the coordinator tells all source operators to record their current **Kafka partition offsets** and inject a lightweight **`CHECKPOINT BARRIER n`** into every data stream:

```text
Stream A:  ... [e4] [e3] |BARRIER n| [e2] [e1] --->
Stream B:  ... [x7] [x6] |BARRIER n| [x5] [x4] --->  [ Stateful Join ]
```

- **Aligned checkpoint:** When barrier `n` arrives on Stream A *before* Stream B, the operator briefly **buffers** newer records on Stream A until barrier `n` arrives on Stream B too. The moment all inputs align, it snapshots its local RocksDB state asynchronously to S3/HDFS, emits barrier `n` downstream, and drains the buffer!
- **Unaligned checkpoint (under backpressure):** When heavy backpressure stalls barrier alignment, Flink lets barriers **overtake** buffered in-flight records — storing those in-flight buffers directly inside the checkpoint state (matching classic Chandy–Lamport channel logging!) so checkpoints still finish fast!
- **Savepoints:** Manually triggered checkpoints for **zero-downtime code upgrades**, rescaling parallelism, or cluster migration.

### End-to-end "exactly-once" (effectively-once) output

Checkpointing guarantees internal operator state is updated **exactly once** per input record across crashes — **but what about writing to Postgres, S3, or Kafka?** Two patterns close the loop:
1. **Idempotent sinks:** `UPSERT` by deterministic key (`(window_start, user_id)`). Safe under replay!
2. **Two-Phase Commit (2PC) transactional sinks:** On checkpoint `n` *pre-commit*, write results inside a staging transaction (hidden from downstream readers); only when the coordinator confirms *every* operator finished checkpoint `n` do sinks issue final `COMMIT`! (In Kafka, readers enable `isolation.level=read_committed`.)

### Lambda vs Kappa architecture

| Architecture | Design | Trade-off |
|---|---|---|
| **Lambda** (Marz) | Run **Batch layer** (Hadoop/Spark, slow & exact) + **Speed layer** (Storm/Flink, fast & approximate), merge in serving layer | **Two codebases** doing the same logic in different frameworks — constant drift & bugs! |
| **Kappa** (Kreps) | **One single streaming engine** backed by a retained replayable log (Kafka / Iceberg). Need to recompute history? Spin up a v2 job from offset `0`! | Dramatically simpler ops & single codebase (dominant modern pattern) |

<details class="answer">
<summary>Check: If a Flink job has internal exactly-once checkpointing enabled, yet writes totals using `UPDATE stats SET total = total + delta` to an external database with no transaction ID, is the output still exactly-once on failure?</summary>

**No!** If the job crashes *after* updating the external DB row and *before* the checkpoint finishes, recovery replays those events and adds `delta` a **second time**. True end-to-end exactly-once requires either an **idempotent upsert** (`SET total = new_total`) or a **2PC transactional sink**.
</details>
