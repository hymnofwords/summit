---
id: DIS-06.05
title: "Two-Phase Commit (2PC) and Byzantine consensus (PBFT)"
level: L3
hard: true
prereqs: ["DIS-06.01", "DB-01"]
cues: ["two-phase commit", "2PC", "3PC", "atomic commit", "coordinator blocking", "PBFT", "Byzantine fault tolerance", "3f + 1"]
---

Two neighboring protocols are routinely confused with Raft/Paxos: **Two-Phase Commit (2PC)** (cross-shard atomic transactions) and **PBFT** (consensus when nodes may *lie maliciously*).

### Two-Phase Commit (2PC): atomic commit, NOT fault-tolerant consensus

Suppose a transfer debits Shard A and credits Shard B: **either both commit, or both abort**. A single **coordinator** drives 2PC:

```text
Phase 1 (Prepare / Vote):
  Coordinator ---> Shard A, B : "PREPARE tx42"  (shards acquire locks, write undo/redo to disk!)
  Coordinator <--- Shard A, B : "VOTE_YES" or "VOTE_NO"

Phase 2 (Commit / Abort):
  If ALL voted YES (and coordinator fsyncs COMMIT):
     Coordinator ---> Shard A, B : "COMMIT tx42" (shards release locks & ACK)
  Else:
     Coordinator ---> Shard A, B : "ABORT tx42"
```

> [!watch] Why 2PC is a *blocking* protocol
> If a shard votes **`VOTE_YES`** and then the **coordinator crashes**, that shard is **trapped indefinitely**! It *cannot* abort unilaterally (the coordinator might have told the other shard `COMMIT`), nor can it commit unilaterally (maybe the other shard voted `VOTE_NO`). All held database row locks stay frozen until the coordinator recovers!
> **3PC** adds a non-blocking pre-commit phase, yet still breaks under arbitrary network partitions! **How Spanner/CockroachDB fix 2PC:** Run the *coordinator* itself on top of a **replicated Raft/Paxos group**, eliminating the single point of failure!

### PBFT: surviving malicious (Byzantine) nodes

In **crash-only** consensus (Raft/Paxos), nodes never lie, so $N = 2f + 1$ suffices. In **Byzantine** environments (untrusted parties, adversarial networks, blockchains), up to $f$ nodes can send *conflicting signed messages* ("equivocation") to split honest nodes!

**Minimum node bound $N \ge 3f + 1$:**
- $f$ Byzantine nodes might stay completely silent — so quorum size must be at most $N - f$ to maintain liveness.
- Any two quorums of size $N - f$ overlap in at least $N - 2f$ nodes.
- Because up to $f$ nodes inside that overlap could lie, we need **at least $f + 1$ honest nodes** in the overlap (so $N - 2f \ge f + 1 \implies \mathbf{N \ge 3f + 1}$)!
- With $N = 3f + 1$ and quorum **$Q = 2f + 1$**: e.g., tolerating $f = 1$ traitor needs **$4$ nodes** and quorum `3`.

**PBFT (Castro & Liskov, 1999)** replaces Raft's 1-phase `AppendEntries` with **three phases** under a leader (Primary) using signed messages:
1. **`PRE-PREPARE` (1 → N):** Primary assigns sequence number `s` to request `m`.
2. **`PREPARE` (N × N all-to-all):** Backups broadcast `PREPARE(v, s, hash(m))`. Collecting **$2f$ matching prepares** proves no honest node accepted a conflicting message at `(view, s)`.
3. **`COMMIT` (N × N all-to-all):** Replicas broadcast `COMMIT`. Collecting **$2f + 1$ matching commits** guarantees durability even across a **view change** (replacing a malicious primary!).

Because `PREPARE` and `COMMIT` are $O(N^2)$ all-to-all messages, classic PBFT shines in small permissioned clusters ($4\text{–}30$ nodes), while newer protocols (HotStuff, Tendermint) route votes through the leader with threshold signatures to lower complexity to $O(N)$.

<details class="answer">
<summary>Check: In a 3-node Byzantine system ($N = 3, f = 1$), why is consensus impossible?</summary>

Suppose `A` says `"0"`, `B` says `"1"`, and traitor `C` whispers `"0"` to `A` and `"1"` to `B`! To `A`, `{A, C}` looks like a valid 2-of-3 majority for `0`; to `B`, `{B, C}` looks like a valid 2-of-3 majority for `1`. Agreement breaks — proving $N \ge 4$ is mathematically required for $f = 1$.
</details>
