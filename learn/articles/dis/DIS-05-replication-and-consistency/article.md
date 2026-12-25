## The 60-second version

Systems **replicate** data across multiple machines for fault tolerance, read scaling, and lower geo-latency. Every replication design answers one hard question: **when replicas disagree, what do clients see?**

- **Single-leader replication:** All writes go to one leader and stream via WAL/row/logical logs to followers (**async**, **semi-sync**, or **sync**). Fast and clean, yet failover risks lost writes and **split-brain** ([[DIS-05.01]]).
- **Session guarantees under lag:** Async followers serve stale data, causing confusing anomalies. Fix UX with **read-your-writes**, **monotonic reads**, and **monotonic writes** ([[DIS-05.02]]).
- **Multi-leader & CRDTs:** Multiple writable regions tolerate WAN outages, creating **concurrent write conflicts**. **LWW** silently drops data; **CRDTs** (G-Counter, PN-Counter, OR-Set) mathematically guarantee convergence via **commutative, associative, idempotent** merges ([[DIS-05.03]]).
- **Leaderless quorums (Dynamo):** Clients write to `W` and read from `R` of `N` replicas (`W + R > N`), repairing staleness via **read repair** and **Merkle tree anti-entropy**. Watch out: `W + R > N` alone does **not** guarantee linearizability! ([[DIS-05.04]]).
- **Consistency models & CAP/PACELC:** **Linearizability** acts like one single copy with real-time order; **serializability** governs multi-key transactions. **CAP** forces CP vs AP during partitions; **PACELC** adds the everyday Latency vs Consistency trade-off when healthy ([[DIS-05.05]]).

## Use this when

**A user updates their profile, refreshes the page, and sees the old name.** Async replica lag violated **read-your-writes** — route that user's reads to the leader briefly or track a write LSN/timestamp ([[DIS-05.02]]).

**Designing collaborative editors or offline-first apps.** Avoid fragile LWW timestamps; use **CRDTs** or OT ([[DIS-05.03]]).

**Choosing `N, W, R` in Cassandra/DynamoDB.** Ensure `W + R > N` for overlap, yet remember **sloppy quorums**, clock skew, and concurrent writes can still serve stale reads unless using lightweight transactions / Raft ([[DIS-05.04]], [[DIS-05.05]]).

**Someone claims "our system is CP, not AP" from CAP.** Ask what it trades off when there is **NO partition** — Latency or Consistency (**PACELC**)? ([[DIS-05.05]]).

### Where did my edit go?

You change your display name, refresh the page and see the old name. A minute later the new one returns. Sketch two copies of your profile and let the update reach only the first.

The save can finish on the first copy while the refresh reads the second. Once the update travels across, both agree. A service promising read-your-writes can direct your next read to a copy that has already seen your change. Other visitors might still see the older version.

## When you're stuck on a problem like this

Diagnose consistency anomalies systematically.

1. **Single-object vs multi-object?** Single-register real-time order = **linearizability**; multi-row transaction isolation = **serializability** (both = **strict serializability**) ([[DIS-05.05]]).
2. **Trace replication lag before blaming caching.** Compare primary LSN vs follower replay LSN ([[DIS-05.01]], [[DIS-05.02]]).
3. **Check whether a conflict resolution policy silently drops writes.** Wall-clock LWW *will* lose data under NTP skew or concurrent updates ([[DIS-05.03]]).
4. **Verify quorum edge cases.** With `N=3, W=2, R=2`, did a failed write land on **1 node** (partial write) before timing out, letting one reader see the new value and another see the old value? ([[DIS-05.04]]).

### Replication architectures compared

| Architecture | Writes go to | Conflict handling | Outage tolerance |
|---|---|---|---|
| **Single-leader** | 1 leader | Avoided (serialized at leader) | Failover needed on leader loss |
| **Multi-leader** | Several leaders (e.g., 1/region) | Mandatory (LWW / CRDT / app merge) | High (regions accept writes independently) |
| **Leaderless (Dynamo)** | Any coordinator → `W` replicas | Mandatory (version vectors / LWW / CRDT) | High (no single point of failure) |

## Cheat card

- **Replication modes:** Async (fast, can lose writes on failover), Semi-sync (1 sync follower + rest async), Full sync (stalls if any follower dies).
- **Session guarantees:** Read-your-writes, Monotonic reads (never travel back in time), Monotonic writes (preserve order), Writes-follow-reads.
- **State-based CRDT (CvRDT) merge laws:** **Commutative** ($a \sqcup b = b \sqcup a$), **Associative** ($(a \sqcup b) \sqcup c = a \sqcup (b \sqcup c)$), **Idempotent** ($a \sqcup a = a$) — a join-semilattice!
- **Quorum condition:** $W + R > N$ (strict quorum overlap).
- **CAP:** During a **P**artition, choose **C**onsistency (linearizability) or **A**vailability (every non-failing node responds).
- **PACELC:** if **P**, choose **A** or **C**; **E**lse, choose **L**atency or **C**.
- **Strict serializability** = Linearizability + Serializability (e.g., Spanner, CockroachDB).
