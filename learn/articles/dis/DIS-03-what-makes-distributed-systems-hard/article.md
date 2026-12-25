## The 60-second version

On one computer, memory either works or the machine panics loudly. In a **distributed system**, parts fail independently and silently over an unreliable network:

- **Partial failure & fault models:** You cannot distinguish a crashed node from a slow node or a dropped reply — *silence is ambiguous*. Fault models escalate from **crash-stop** → **crash-recovery** → **Byzantine** (arbitrary/malicious) ([[DIS-03.01]]).
- **Network timing models:** Real networks are neither purely **synchronous** (bounded delays) nor hopelessly **asynchronous** (unbounded delays where consensus is impossible via **FLP**). Engineers design for **partial synchrony** (eventually bounded delays after GST) — guaranteeing *safety* always and *liveness* once stable ([[DIS-03.02]]).
- **Two Generals & delivery guarantees:** No protocol over a lossy link achieves common knowledge of commit (**Two Generals' problem**). **"Exactly-once delivery" is impossible** on unreliable networks; real systems combine **at-least-once retries** with **idempotent receivers** to achieve *effectively-once state transitions* ([[DIS-03.03]]).
- **Failure detection & split-brain:** Heartbeats and **phi-accrual detectors** estimate suspicion rather than certainty. **Leases alone are NOT safe** under GC/OS pauses — protect shared storage with monotonically increasing **fencing tokens** checked *by the storage server* ([[DIS-03.04]]).

## Use this when

**A developer proposes a "distributed lock" or leader lease in Redis/ZooKeeper to prevent duplicate writes.** Ask what happens if the lock holder pauses for 30 s (GC stop-the-world) and resumes writing after the lease expired — add a **fencing token**! ([[DIS-03.04]]).

**Designing webhooks, payment APIs, or message queues.** Assume every message may be delivered **zero, one, or many times** and out of order — enforce **idempotency keys** ([[DIS-03.03]]).

**Two nodes both think they are primary after a brief network partition.** Classic **split-brain** — requires quorum-based election plus fencing ([[DIS-03.04]], [[DIS-06]]).

**Not this topic:** logical/vector clocks live in [[DIS-04]]; replication/quorums live in [[DIS-05]]; Raft/Paxos live in [[DIS-06]].

### Did the order arrive?

You send an order and hear nothing. Perhaps the request vanished. Perhaps the shop recorded the order and the reply vanished. What can you safely conclude from the timeout alone?

Only that a reply failed to arrive in time. Give the order a unique reference before sending it and reuse that reference on a retry. If the shop records the reference and result together with the order, it can recognise a repeat and return the original result without creating another order.

## When you're stuck on a problem like this

Ask the four adversarial distributed-systems questions against every design.

1. **What if this message is delayed 30 s, duplicated, or dropped right *before* vs right *after* the server committed?** ([[DIS-03.01]], [[DIS-03.03]]).
2. **What if this process pauses for 10 s (GC, VM live-migration, swap storm) while believing it still holds a lease?** ([[DIS-03.04]]).
3. **What if the network partitions asymmetrically** (`A` reaches `B`, `B` reaches `C`, yet `A` cannot reach `C`)? ([[DIS-03.01]]).
4. **What if clocks jump backward or forward?** ([[DIS-04.01]]).

### Three small cases

**A payment client times out after 5 s and retries `POST /charge`. The customer is billed twice.** The first request succeeded; only the reply was dropped. Require a client-generated `Idempotency-Key` committed inside the same DB transaction as the charge.

**A cluster elects a second primary while the first is stuck in a 15 s JVM GC pause.** Both primaries write to shared storage simultaneously, corrupting state. Have the lock service emit a monotonic **fencing token** and force storage to reject stale tokens.

**Health checks mark a node "healthy" while user requests fail.** **Gray failure**: the `/health` endpoint checks only HTTP liveness, not the stalled disk or saturated DB pool. Check critical end-to-end dependencies and track peer/client error signals.

## Cheat card

- **Eight Fallacies (Deutsch/Gosling):** Network is reliable, latency is zero, bandwidth is infinite, network is secure, topology doesn't change, there is one administrator, transport cost is zero, network is homogeneous.
- **Fault models:** Crash-stop < Crash-recovery (needs durable disk) < Omission < **Byzantine** (requires `3f + 1` nodes).
- **Network models:** Synchronous (safety+liveness easy), Asynchronous (FLP kills consensus), **Partially synchronous** (safety ALWAYS, liveness after GST).
- **Delivery semantics:** At-most-once (no retry), At-least-once (retry until ACK → dupes), **Effectively-once** (at-least-once + idempotent deduplication).
- **Phi accrual detector:** $\phi(t) = -\log_{10} P_{\text{later}}(t)$ — continuous suspicion score adapting to real network jitter.
- **Safety vs Liveness:** Safety = *"nothing bad ever happens"*; Liveness = *"something good eventually happens."*
