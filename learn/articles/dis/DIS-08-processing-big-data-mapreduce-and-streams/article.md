## The 60-second version

Processing terabytes or millions of events per second moves computation *to* the data and decouples failure recovery from manual retries.

- **MapReduce:** Pure **`map`** emits `(k, v)` pairs; **combiners** pre-aggregate locally when **commutative + associative**; **shuffle & sort** groups all values per key across the network; **`reduce`** folds each group. **Speculative execution** defeats slow **stragglers** ([[DIS-08.01]]).
- **Fault tolerance & Spark:** HDFS/GFS gives **data locality**; deterministic pure tasks let MapReduce re-run any crashed task cleanly. MapReduce wastes I/O flushing every stage to disk; **Spark** pipelines DAGs in memory via **RDD lineage recomputation** ([[DIS-08.02]]).
- **Streams & event time:** Never confuse **event time** (when it happened) with **processing time** (when it arrived!). Group unbounded data with **tumbling, sliding, or session windows**, track progress using **watermarks**, and handle **late arrivals** with allowed lateness / triggers ([[DIS-08.03]]).
- **Append-only logs (Kafka):** Kafka stores ordered, immutable, disk-backed **partitions** read by independent **consumer groups** via numeric **offsets**, enabling replay and durable stream-state recovery (RocksDB + changelog topic) ([[DIS-08.04]]).
- **Checkpointing & exactly-once:** **Apache Flink** injects **Chandy–Lamport barriers** to snapshot operator state + offsets consistently without stopping. Pair with **idempotent or 2PC transactional sinks** for true end-to-end **effectively-once** output. **Kappa** unifies batch + stream onto one replayable log ([[DIS-08.05]]).

## Use this when

**A MapReduce/Spark job finishes 99% of tasks in 2 minutes, then waits 30 minutes on 1 reducer.** Classic **data skew** (one giant key like `null` or a bot user!) — add **salted two-stage aggregation** ([[DIS-08.01]]).

**Streaming dashboards miss mobile events uploaded after going offline in a tunnel.** You windowed on **processing time** instead of **event time** with **watermarks** and allowed lateness ([[DIS-08.03]]).

**Replaying last month's events to fix a bug in analytics logic.** Store events in a retained **log (Kafka)** / object store and re-consume from offset `0` (**Kappa architecture**) ([[DIS-08.04]], [[DIS-08.05]]).

### Counting words across classrooms

Each classroom counts words in a different chapter. One reports five appearances of river and another reports seven. How can you compute the book total without shipping every page to one person?

Send pairs containing a word and its local count. Group all pairs with the same word, then add their counts. River gets twelve. This works because adding partial counts preserves every occurrence. For a live stream, also agree on a time window so everyone knows which arrivals belong in that total.

## When you're stuck on a problem like this

Isolate batch vs stream bottlenecks cleanly.

1. **Can you use a combiner?** Sum/min/max/count: **Yes**. Raw median or exact mean without `(sum, count)`: **No**! ([[DIS-08.01]]).
2. **MapReduce/Spark running slow?** Check **shuffle bytes written** — push filters and aggregations *before* wide shuffles ([[DIS-08.02]]).
3. **Kafka consumer lag growing steadily?** Remember max parallelism inside one consumer group equals the **number of partitions**! Adding consumers past `num_partitions` leaves them idle ([[DIS-08.04]]).
4. **Flink checkpoint timeouts under backpressure?** Barriers stall behind huge queues in **aligned mode** — enable **unaligned checkpoints** ([[DIS-08.05]]).

### Batch vs Stream architectures

| Feature | MapReduce | Spark (Batch/Micro-batch) | Flink (True Streaming) |
|---|---|---|---|
| Data model | Bounded files | Bounded RDD/DataFrame DAG | Unbounded event streams |
| Intermediate state | Flushed to HDFS | In-memory (spill if needed) | Managed local state (RocksDB) |
| Typical latency | Minutes–hours | Seconds | Milliseconds |
| Fault tolerance | Re-run task from HDFS | **RDD lineage** recompute | **Chandy–Lamport checkpoints** |

## Cheat card

- **Combiner requirement:** Associative + commutative (and same input/output types as mapper output).
- **Window types:** Tumbling (fixed, non-overlapping), Sliding/Hopping (fixed, overlapping), Session (gap-based per key).
- **Watermark `W(t)`:** Assertion *"no more events with `event_time < t` are expected"* (heuristic balancing latency vs completeness!).
- **Kafka rule:** Total ordering **inside one partition**, NOT across partitions. Max active consumers per group = **partition count**.
- **Lambda vs Kappa:** Lambda = parallel Batch + Speed layers (duplicated logic!); Kappa = single Stream engine replaying a retained log.
