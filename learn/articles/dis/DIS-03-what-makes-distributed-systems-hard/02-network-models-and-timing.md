---
id: DIS-03.02
title: "Network timing models, safety, liveness and FLP"
level: L2
hard: true
prereqs: ["DIS-03.01"]
cues: ["synchronous model", "asynchronous model", "partially synchronous", "GST", "link models", "safety and liveness", "FLP impossibility"]
---

To prove whether a distributed algorithm *actually works*, we must state our assumptions about **message delays** and **link behavior** precisely.

### Three timing models

| Model | Message delay & clock assumptions | Realism & power |
|---|---|---|
| **Synchronous** | Known strict upper bound $\Delta$ on message delay and processing step | Unrealistic on real WANs/VMs (GC pauses violate $\Delta$!). Consensus is easy. |
| **Asynchronous** | **No upper bound** on delay (messages arrive eventually, arbitrarily late) | Extremely conservative. **FLP impossibility** proves deterministic consensus is impossible with even 1 crash! |
| **Partially synchronous** | Runs asynchronously until an unknown **Global Stabilization Time (GST)**, after which delay stays $\le \Delta$ | **The practical sweet spot** (Dwork–Lynch–Stockmeyer, 1988). Matches real networks experiencing temporary outages/spikes. |

### Safety vs liveness

Every distributed specification splits into two orthogonal properties (Alpern & Schneider):
- **Safety:** *"Nothing bad ever happens"* (e.g., two nodes never decide different values; no lost committed write). If violated, you can point to a **finite counterexample trace**.
- **Liveness:** *"Something good eventually happens"* (e.g., every client request eventually returns a response; a leader is eventually elected). A violation requires an **infinite trace** (e.g., livelocking forever).

> [!why] The golden rule of partially synchronous systems (Raft, Paxos, PBFT)
> **Guarantee SAFETY unconditionally, even in full asynchrony.** Guarantee **LIVENESS only when the network becomes stable (after GST)**. During a wild network blip, a Raft cluster may pause accepting writes (temporarily giving up liveness) rather than ever splitting its brain and corrupting data (preserving safety!).

### Link failure models

Protocols also specify what guarantees the network channel provides:
- **Fair-loss link:** Messages may drop or reorder, yet sending infinitely often delivers infinitely often (models UDP/IP).
- **Stubborn link:** Retransmits forever until acknowledged (delivers at least once, may duplicate infinitely).
- **Perfect link:** Exactly-once delivery without duplication or corruption between non-crashed nodes (built on stubborn links + sender-ID deduplication, assuming bounded crashes).
- **Authenticated link:** Receiver cryptographically verifies sender identity (MAC / TLS).

### Intuition for FLP impossibility (1985)

Fischer, Lynch, and Paterson proved a landmark result: **in a purely asynchronous network, NO deterministic consensus protocol can guarantee both safety and liveness if even a single node may crash.**

Why? Because in an asynchronous system, **no node can ever distinguish a crashed node from one that is merely paused for a million years**. An adversary scheduling message delays can forever keep the system teetering on an undecided (**bivalent**) knife-edge — holding back the tie-breaking message until the protocol stalls or splits. (We walk through the proof intuition and how **randomization** and **partial synchrony** sidestep FLP in [[DIS-06.01]].)

<details class="answer">
<summary>Check: If a distributed database violates safety during a network partition versus pausing writes (violating liveness temporarily), which error is far more severe in practice?</summary>

Violating **safety** (e.g., double-spending money, losing committed writes, diverging replicas) causes **permanent data corruption** that often requires manual cleanup or backups. Temporarily pausing writes hurts availability during the partition and self-heals once the partition closes.
</details>
