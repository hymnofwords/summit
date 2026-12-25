---
id: DIS-06.01
title: "Consensus specification, RSM and FLP intuition"
level: L2
hard: true
prereqs: ["DIS-03.02", "DIS-05.05 (forward)"]
cues: ["consensus", "agreement", "validity", "termination", "state machine replication", "RSM", "FLP", "bivalent configuration"]
---

Nearly every hard coordination problem — electing one leader, maintaining a lock table, replicating a SQL database transaction log — reduces to **consensus**: a set of $N$ nodes propose values and must irrevocably agree on **one value**.

![Raft consensus state machine showing Follower, Candidate, and Leader transitions with elections and AppendEntries](img/overview.svg)

### Formal specification of consensus

1. **Agreement (safety):** No two correct nodes decide different values.
2. **Validity (safety):** The decided value must have been *proposed* by some node (rules out trivial `"always decide 0"`).
3. **Integrity (safety):** Each node decides at most once.
4. **Termination (liveness):** Every non-crashed node *eventually* decides some value.

### Replicated State Machines (RSM)

Running single-shot consensus once decides one value. Chaining consensus instances into an **append-only ordered log** (`slot 1, slot 2, slot 3, ...`) builds a **Replicated State Machine (RSM)**:
- Every replica starts in the identical initial state.
- Every replica feeds the **exact same sequence of committed commands** into a **deterministic** state machine.
- Therefore, all replicas stay **bit-for-bit identical** — surviving up to $f$ crashes out of $2f + 1$ nodes!

(Determinism matters: commands must NOT call `rand()` or `time.now()` inside the apply loop — the leader embeds timestamps or random seeds directly *into* the log entry!)

### Why FLP impossibility holds (proof intuition)

In 1985, **Fischer, Lynch, and Paterson (FLP)** proved no *deterministic* consensus protocol in a *purely asynchronous* network can guarantee Agreement, Validity, and Termination if **even 1 node may crash**.

Think of the cluster's global state as a game tree:
- **Univalent (`0`-valent or `1`-valent):** Regardless of future message timings, the outcome is already locked in as `0` (or `1`).
- **Bivalent:** Depending on which message arrives first, the cluster could still end up deciding `0` **or** `1`.

FLP shows two steps:
1. By validity, there exists an **initial bivalent configuration** (flipping inputs node-by-node transitions from forced-`0` to forced-`1`; the boundary pair yields a bivalent start!).
2. From *any* bivalent state, an adversary scheduling message delays can always **delay one critical message** so the cluster lands in *another* bivalent state forever — preventing termination!

### Three ways real systems circumvent FLP

| Escape hatch | How it bypasses FLP | Examples |
|---|---|---|
| **Partial synchrony** (timeouts + leaders) | Guarantees **safety always**, liveness once network stabilizes after GST | Raft, Paxos, PBFT |
| **Randomization** | Breaks adversary symmetry (randomized election timeouts, threshold coin flips) → terminates with probability 1! | Raft backoff, Ben-Or, HoneyBadgerBFT |
| **Stronger failure detectors** | Hardware/watchdog or assumptions beyond pure asynchrony | Synchronous avionics buses |

<details class="answer">
<summary>Check: Why must a Raft cluster deploy 5 nodes instead of 4 nodes to tolerate 2 simultaneous crashes?</summary>

Majority quorum requires strictly more than half: for $N = 4$, quorum is `3`, so losing `2` nodes leaves only `2 < 3` (no quorum — **tolerates only 1 crash**!). For $N = 5$, quorum is `3`, so losing `2` nodes leaves `3 >= 3` (**tolerates 2 crashes**).
</details>
