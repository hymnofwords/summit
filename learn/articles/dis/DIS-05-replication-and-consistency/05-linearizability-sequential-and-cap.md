---
id: DIS-05.05
title: "Linearizability, serializability, CAP and PACELC"
level: L3
hard: true
prereqs: ["DIS-05.04", "DIS-04.02"]
cues: ["linearizability", "serializability", "strict serializability", "sequential consistency", "causal consistency", "CAP theorem", "PACELC", "Jepsen"]
---

"Strong consistency" means five different things to five different engineers. Using precise formal definitions prevents multi-million-dollar architectural mistakes.

### Linearizability vs serializability vs weaker models

| Model | Scope | Key guarantee |
|---|---|---|
| **Strict serializability** (External consistency) | Multi-key transactions | Serial order **respecting real-time** invocation/return order (Spanner, CockroachDB) |
| **Linearizability** (Strong consistency) | Single register / object | Acts as **one single copy**: once *any* read returns `v`, every subsequent real-time read returns `v` or newer! |
| **Serializability** | Multi-key transactions | Equivalent to *some* serial order — **may reorder non-overlapping transactions against real time!** |
| **Sequential consistency** | Single/multi object | All nodes agree on *one* global order respecting each client's program order — **ignores real-time across clients** |
| **Causal consistency** | Multi-object | Causally related ops (`a → b`) seen in same order everywhere; concurrent ops may differ across nodes (**strongest model available during partitions!**) |
| **Eventual consistency** | Single/multi object | Replicas converge eventually if writes stop |

Visual test for **linearizability** (checked automatically by **Jepsen**): every operation occupies a real-time interval `[invoke_time, return_time]`. A history is linearizable **if and only if** you can pick one single **linearization point** inside each operation's interval such that the resulting sequential order satisfies the object's spec!

```text
Client A:  |--- write(x, 1) ---|
Client B:           |--- read(x) -> 1 ---|
Client C:                                  |--- read(x) -> 0 ---|   <-- VIOLATES linearizability!
```
Because B's read returned `1`, the linearization point of `write(x, 1)` *must* sit before B's read finished; since C's read started strictly *after* B finished, C **cannot** legally read `0`!

### The CAP theorem (Brewer / Gilbert–Lynch, 2002)

During a **network partition (P)** between two sides of a cluster, **no distributed read/write register can simultaneously guarantee both**:
- **Consistency (C)** — specifically **linearizability**.
- **Availability (A)** — every request arriving at a *non-crashed* node returns a valid non-error response (without waiting indefinitely for the partition to heal).

**Proof sketch:** Partition `N1` from `N2` (both start with `x = 0`). Client writes `x = 1` to `N1`. To stay **Available**, `N1` must return `OK`. Now Client 2 reads `x` from isolated `N2`. To stay **Available**, `N2` must reply immediately — yet it cannot know about `x = 1`, so it returns `0`, **violating linearizability!** Only two choices exist: reject/block requests on the minority side (**CP**) or serve potentially stale values (**AP**).

> [!watch] Stop saying "pick 2 of 3 (CA, CP, AP)"
> You **cannot choose "CA"** on any real distributed network — **partitions (P) are physical facts, not an engineering knob!** Real databases choose CP vs AP *when a partition happens* — and still make a huge trade-off when everything is healthy!

### PACELC (Abadi, 2012): the everyday trade-off

**PACELC** completes the picture:
> *If there is a **P**artition, choose **A**vailability or **C**onsistency; **E**lse (normal healthy operation!), choose **L**atency or **C**onsistency.*

| Database | Classification | Meaning |
|---|---|---|
| DynamoDB (default), Cassandra, Riak | **PA / EL** | Available during partitions; fast local reads when healthy |
| CockroachDB, Spanner, etcd, ZooKeeper | **PC / EC** | Quorum consistency during partitions; always pay sync RTT when healthy |
| MongoDB (default w:majority / r:local) | **PC / EL** | CP under failover, low-latency reads when healthy |

<details class="answer">
<summary>Check: What is the key difference between *linearizability* and *serializability*?</summary>

**Linearizability** is a **real-time** recency guarantee on *individual operations/objects* (no stale reads after a write finishes). **Serializability** is a **transaction isolation** guarantee across *multiple keys* (no anomalies like write skew), without necessarily matching real-time wall order. Combining both gives **strict serializability**.
</details>
