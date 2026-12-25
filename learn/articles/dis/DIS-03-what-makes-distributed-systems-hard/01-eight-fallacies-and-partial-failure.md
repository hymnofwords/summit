---
id: DIS-03.01
title: "The eight fallacies, partial failure and fault models"
level: L1
hard: false
prereqs: ["NET-01"]
cues: ["partial failure", "eight fallacies", "Deutsch", "ambiguity of silence", "crash-stop", "crash-recovery", "Byzantine fault", "asymmetric partition"]
---

A single-machine program enjoys a comforting fiction: memory reads finish predictably, function calls execute once or crash the entire process cleanly, and a single hardware clock ticks monotonically. Distributed systems shatter every one of those assumptions.

![Partial failure ambiguity timeline comparing network partition, slow GC-paused node, and crashed node timeouts](img/overview.svg)

### The eight fallacies of distributed computing

First listed by L. Peter Deutsch and James Gosling at Sun Microsystems, these false assumptions cause the majority of real-world production outages:

1. **The network is reliable** (packets drop, NICs reset, switches reboot).
2. **Latency is zero** (cross-region RTTs are tens to hundreds of milliseconds — $10^6\times$ slower than L1 cache).
3. **Bandwidth is infinite** (replication storms and snapshots saturate links).
4. **The network is secure** (spoofing, eavesdropping, compromised nodes).
5. **Topology doesn't change** (autoscaling, failovers, BGP flaps, DHCP churn).
6. **There is one administrator** (multi-cloud, third-party SaaS, ISP peering).
7. **Transport cost is zero** (serialization, TLS CPU, egress billing).
8. **The network is homogeneous** (mixed CPUs, endianness, OS versions, skewed clocks).

### Partial failure and the ambiguity of silence

On a single box, failure is typically **total**: a bad pointer segfaults the whole process. Across a network, failure is **partial** and **non-deterministic**: node `A` sends a request to node `B` and hears nothing back. **At least six indistinguishable events look identical to `A`:**

```text
1. Request dropped on the way to B     (B never saw it)
2. Request queued at a congested link  (B will see it in 10 s)
3. B crashed BEFORE executing          (no side effect)
4. B crashed AFTER executing           (side effect committed!)
5. B is alive, just frozen (GC/swap)   (will reply later)
6. Reply dropped on the way back to A  (side effect committed!)
```

Because silence is fundamentally ambiguous, distributed protocols *cannot* simply assume a silent node is dead — they must remain safe even if it wakes back up ten seconds later.

### Node fault models (weakest to strongest)

| Model | Allowed node behavior | Nodes needed to tolerate $f$ faults |
|---|---|---|
| **Crash-stop (fail-stop)** | Halts permanently; other nodes reliably detect crash | $f + 1$ (replication) |
| **Crash-recovery** | Crashes & restarts later (loses volatile RAM, keeps fsynced disk!) | $2f + 1$ (consensus, e.g., Raft/Paxos) |
| **Omission** | Alive, silently drops some inbound/outbound messages | $2f + 1$ |
| **Byzantine** | Arbitrary behavior: lies, equivocates, sends conflicting messages, colludes | **$3f + 1$** (e.g., PBFT, blockchains) |

Inside one trusted organization's data centre, **crash-recovery** dominates (though bit flips and bugs still happen, mitigated by CRC-32C checksums and fuzz testing!). Across mutually untrusting organizations or public blockchains, **Byzantine** models are required.

<details class="answer">
<summary>Check: Why is an asymmetric network partition (A can reach B, B can reach C, A cannot reach C) harder than a clean two-way split?</summary>

Health checks and failure views contradict each other across nodes! For example, `B` believes everyone is healthy while `A` votes to replace `C` and `C` keeps answering `B` — triggering repeated election storms and livelock unless protocols use quorum-verified **Pre-Vote** phases (used in Raft).
</details>
