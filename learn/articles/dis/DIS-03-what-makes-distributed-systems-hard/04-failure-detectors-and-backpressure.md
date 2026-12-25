---
id: DIS-03.04
title: "Failure detectors, leases, fencing tokens and gray failures"
level: L2
hard: true
prereqs: ["DIS-03.01", "DIS-03.02"]
cues: ["heartbeat", "phi accrual", "failure detector", "lease", "split-brain", "fencing token", "process pause", "gray failure"]
---

Even though silence is ambiguous, distributed systems still need practical heuristics to decide *when* to fail over from a slow or crashed peer — and ironclad safety guards when those guesses inevitably turn out **wrong**.

### Heartbeats and the Phi Accrual Failure Detector

Simple binary heartbeats (*"no ping for 5 s → DEAD!"*) force a painful trade-off:
- Too short → **false positives** trigger needless leader elections during tiny jitter spikes.
- Too long → slow outage detection.

The **$\phi$ Accrual Failure Detector** (Hayashibara et al., 2004, used in Cassandra and Akka) outputs a **continuous suspicion level $\phi$** instead of a boolean! It tracks the sliding window of recent inter-arrival heartbeat intervals (modeling them with a normal or exponential distribution) and computes:

$$\phi(t_{\text{now}}) = -\log_{10}\bigl(P_{\text{later}}(t_{\text{now}} - t_{\text{last}})\bigr)$$

Interpretation:
- $\phi = 1$ → 10% chance the heartbeat is just late.
- $\phi = 2$ → 1% chance.
- $\phi = 8$ → $10^{-8}$ chance — **almost certainly dead!**

Because $\phi$ adapts automatically to the cluster's measured network jitter, different subsystems can pick different thresholds (e.g., $\phi = 3$ to avoid routing reads there; $\phi = 8$ to trigger expensive shard re-replication).

### Why leases alone do NOT prevent split-brain

A classic buggy architecture tries to guarantee single-writer safety with a **time-based lock/lease**:
1. Client 1 acquires lease `L` (TTL = 10 s).
2. Client 1 hits a **15-second stop-the-world GC pause** (or VM live-migration freeze, or kernel disk stall) right before calling `storage.write(x)`.
3. At `t = 10 s`, lease expires. Lock service grants lease `L` to **Client 2**, which writes `y`.
4. At `t = 15 s`, Client 1 **wakes up completely oblivious** (even checking its own clock beforehand was *before* the pause!) and overwrites `y` with stale `x`!

### Fencing tokens: the real safety fix

The **lock service** hands out a strictly **monotonically increasing integer token** with every lease grant (e.g., `token = 33`, then `34`), and **the storage server itself enforces monotonicity**:

```text
Client 1 -- gets lease (token=33) -- [15 s GC PAUSE] ----------------\
                                                                      v
Client 2 -- gets lease (token=34) --> Storage.write(34, "Y") [OK!]   write(33, "X")
                                      Storage sets max_token = 34     [REJECTED: 33 < 34!]
```

Notice the profound shift: **safety no longer depends on wall-clock timing or GC pauses**! Even if Client 1 sleeps for an hour and wakes up hallucinating leadership, the storage engine deterministically rejects token `33` because it already saw `34`.

### Gray failures

Binary crash models miss the nastiest cloud failure mode: **gray failures** (Huang et al., 2017) — nodes that stay *partially alive*. Examples: a failing SSD returning reads 100× slower, a NIC dropping 5% of packets, or an overloaded host whose `/health` HTTP check still returns `200 OK` while user transactions time out. Catching gray failures requires **observing from the perspective of real client traffic** (outlier detection, tail-latency tracking, circuit breaking, and hedging slow idempotent reads).

<details class="answer">
<summary>Check: If Client 1 checks `if time.now() < lease_expiry:` immediately before sending `storage.write()`, does that eliminate the stale-writer split-brain bug?</summary>

**No!** The OS can preempt or GC-pause Client 1 *between* checking `time.now()` and sending the packet — or the network can delay the packet after it leaves Client 1. Only a **fencing token** checked atomically at the storage server closes that window.
</details>
