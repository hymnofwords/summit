---
id: DIS-08.02
title: "MapReduce fault tolerance, data locality and Spark DAGs"
level: L2
hard: false
prereqs: ["DIS-08.01"]
cues: ["data locality", "HDFS", "GFS", "deterministic tasks", "disk barrier", "Spark", "RDD", "lineage", "narrow vs wide dependency"]
---

At 1,000+ commodity servers, **at least one machine fails virtually every hour**. MapReduce turns fault tolerance from an afterthought into a simple consequence of **immutability and pure determinism**.

### Data locality and worker failure recovery

Distributed filesystems (**GFS / HDFS**) split giant files into replicated **64–128 MB blocks** (typically **3 copies**: one local, one on a second node in the same rack, and one on a different rack). Instead of pulling terabytes over congested spine switches to idle CPUs, the MapReduce scheduler tries to place each map task in priority order: **node-local** (same host holds the block), **rack-local** (same Top-of-Rack switch, avoiding the spine), or **off-rack** (*moving computation to data*). On a 1,000-node cluster where cross-rack bisection bandwidth is $10\times$ scarcer than local NVMe/HDD read bandwidth, achieving 95%+ node- or rack-local scheduling cuts shuffle-free scan time by nearly an order of magnitude.

When failures strike, recovery exploits where each stage's outputs live:

| Failure scenario | Output location | Recovery action | Why it is safe |
|---|---|---|---|
| **Running map task fails** | Not finished | Reset to `idle`, reschedule on another replica host | Output temp file is ignored until atomic rename |
| **Completed map task's host dies** | Worker's local disk (lost!) | Reset **completed** map tasks on that host to `idle`, rerun & notify reducers | Map output is un-replicated, so reducers can no longer fetch it |
| **Completed reduce task's host dies** | Replicated HDFS (3 copies) | **Do nothing** — output remains durable | HDFS replicas survive single-host loss |
| **Coordinator (Master) dies** | In-memory task table | Restore from periodic checkpoint or abort/restart job | Classic MR had a single master; YARN/Spark HA use ZooKeeper standby |

Why must map and reduce functions be **deterministic and side-effect-free**? With **speculative execution** (launching a backup copy of a straggler task on another machine), two attempts for the same split may race. Each attempt writes to a task-attempt temporary file (such as `part-00042.attempt_2.tmp`); the coordinator accepts whichever attempt finishes first, performs an **atomic rename** to `part-00042`, and kills the duplicate. If tasks mutated external databases or depended on `random()`/`time()`, duplicate attempts would produce silent corruption or non-reproducible totals.

### Numeric example: why classic MapReduce stalls on iterative jobs

Suppose PageRank runs **20 iterations** over a 100 GB web graph on 100 workers. Each iteration writes 100 GB of intermediate state to HDFS with $3\times$ replication (**300 GB written across disk and network**), plus reads 100 GB back on the next iteration. Across 20 iterations:
- **Classic MapReduce:** reads $20 \times 100\text{ GB} = 2\text{ TB}$ and writes $20 \times 300\text{ GB} = 6\text{ TB}$ to durable storage — spending roughly 85–95% of wall time on serialization, replication, and job-startup overhead!
- **Apache Spark (in-memory DAG):** reads the 100 GB graph from HDFS **once**, caches the immutable graph edges in cluster RAM, and passes compact rank vectors across iterations without writing 6 TB of redundant intermediate HDFS checkpoints.

### Why Apache Spark replaced classic MapReduce

**Apache Spark (Zaharia et al., 2012)** generalizes linear Map→Reduce into an **arbitrary DAG of transformations** over **RDDs (Resilient Distributed Datasets)** / DataFrames kept **in memory**:

- **Narrow dependency** (e.g., `map`, `filter`, `flatMap`, `mapPartitions`): each output partition depends on **1** parent partition → **pipelined inside one stage in RAM**, zero shuffle! Losing 1 partition recomputes *only that 1 slice* via its **lineage graph** instead of restoring a replicated snapshot.
- **Wide dependency** (e.g., `groupByKey`, `reduceByKey`, `join`, `sort`): each output partition reads from **many** parent partitions → forces a **shuffle boundary** where upstream tasks spill sorted/partitioned buffers to local disk so downstream tasks can fetch them (prefer `reduceByKey` over `groupByKey` so Spark inserts a local map-side combiner automatically!).

```text
Stage 1 (narrow pipeline, zero shuffle)      Stage 2 (after wide shuffle)
  [P0] -> map -> filter ---\                  /--> [R0] -> save
  [P1] -> map -> filter ----+-- shuffle() ---+---> [R1] -> save
  [P2] -> map -> filter ---/                  \--> [R2] -> save
```

A subtle failure mode remains in Spark: **long lineage chains**. If an iterative loop builds 500 wide/narrow dependencies without ever calling `checkpoint()`, losing one executor late in the job can trigger a **cascading recomputation** back to the start. Periodically materializing a checkpoint (or persisting intermediate RDDs in `MEMORY_AND_DISK`) caps recovery cost without paying MapReduce's per-step disk barrier.

<details class="answer">
<summary>Check: In Spark, why is `reduceByKey(add)` vastly faster and safer from OOM than `groupByKey().mapValues(sum)`?</summary>

`groupByKey()` shuffles **every single raw `(k, v)` pair** across the network and buffers full lists in reducer RAM (OOM on skewed keys!). `reduceByKey()` applies a **map-side combiner** first, collapsing millions of duplicates down to one tiny partial sum per key *before* shuffling.
</details>
