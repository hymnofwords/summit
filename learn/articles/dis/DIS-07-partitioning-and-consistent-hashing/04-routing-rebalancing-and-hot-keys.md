---
id: DIS-07.04
title: "Request routing, secondary indexes and hot keys"
level: L2
hard: false
prereqs: ["DIS-07.02"]
cues: ["request routing", "gossip routing", "coordinator", "secondary index", "scatter-gather", "hot key", "tail latency", "rebalancing"]
---

Once keys are mapped to partitions, a real production cluster still faces three operational challenges: **finding the right node**, **querying by non-shard columns**, and **surviving viral hot keys**.

### Three ways clients route to the right shard

```text
1. Proxy / Routing Tier:   Client ---> [ Stateless Router ] ---> Shard Node
2. Peer-to-peer Gossip:    Client ---> Any Shard Node       ---> Owner Shard
3. Partition-aware Client: Client (caches topology map!)    ---> Owner Shard directly!
```

| Pattern | Hops | Example systems |
|---|---|---|
| **Dedicated routing tier** | 2 | MongoDB `mongos`, Vitess `vtgate`, Twemproxy |
| **Any-node forwarding (gossip)** | 1–2 | Cassandra, Dynamo, Riak |
| **Smart client** | **1** | Kafka producers/consumers, Redis Cluster |

In all three designs, **topology consensus** (ZooKeeper / etcd / KRaft / gossip) tracks which node owns each shard — and **epoch/version numbers** let nodes reject stale-routed requests (`MOVED` redirect in Redis Cluster!).

### Secondary indexes: local vs global

Sharding by `user_id` makes `WHERE user_id = 42` trivial. What about `WHERE email = 'a@b.com'`?
1. **Local (document-partitioned) index:** Each shard indexes *only its own local rows*.
   - **Fast writes** (single shard!).
   - **Slow reads (scatter-gather):** Query must fan out to **ALL $N$ shards** and wait for the **slowest tail shard** (`p99` worsens dramatically as $N$ grows!).
2. **Global (term-partitioned) index:** The secondary index itself is *separately sharded* by `email`.
   - **Fast reads** (hit 1 index shard!).
   - **Complex writes:** Updating one row touches both the data shard *and* a different index shard — typically updated **asynchronously** (eventually consistent!) or via 2PC/Raft.

### Surviving hot keys and tail latency

Consistent hashing balances *keys* uniformly — **not *traffic*!** A single celebrity tweet or ticket-drop SKU (`product_id = 'concert'`) can hammer one shard with 100× the traffic of all other shards combined.

Standard hot-key defenses:
- **In-process L1 caching + request coalescing (singleflight):** Cache viral reads inside each app server for 1–5 s; coalesce 1,000 concurrent misses into **1** DB call.
- **Read replicas:** Scatter hot reads across multiple followers ([[DIS-05.01]]).
- **Write salting / sharded counters:** Split one hot write counter into `S` independent sub-keys (`likes#0 .. likes#9`) updated randomly and summed on read (or asynchronously).
- **Dynamic hot-key detection & splitting:** Monitor per-key QPS (`top-K` Count-Min Sketch) to isolate runaway keys onto dedicated shards.

> [!watch] Why manual vs automatic rebalancing matters
> Fully automatic shard movement on brief network blips can trigger **rebalancing storms** — moving terabytes across saturated links while the cluster is already overloaded! Production systems (Cassandra, Kafka, Bigtable) add **grace delays** before declaring a node dead, **throttle transfer bandwidth**, and require **human confirmation** (or bounded concurrency) on massive topology drops.

<details class="answer">
<summary>Check: Suppose a cluster has 100 shards and each shard individually answers a local-index query in 10 ms median and 200 ms at p99 (`1%` slow chance). Roughly what is the probability a *scatter-gather* query hitting all 100 shards hits at least one slow shard?</summary>

Probability *all 100* are faster than p99: $0.99^{100} \approx 0.366$. Therefore, **$1 - 0.366 \approx \mathbf{63.4\%}$** of all scatter-gather queries suffer the 200 ms tail delay! Tail-latency amplification makes avoiding fan-out (via shard keys or global indexes) vital at scale.
</details>
