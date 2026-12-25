---
id: DIS-06.03
title: "Raft log replication, Figure 8 safety and snapshots"
level: L3
hard: true
prereqs: ["DIS-06.02"]
cues: ["AppendEntries", "Log Matching Property", "Raft Figure 8", "commitIndex", "ReadIndex", "log compaction", "snapshot", "joint consensus"]
---

Once elected, the Raft leader accepts client writes, appends each command as a `(term, index, command)` entry in its durable log, and replicates it with **`AppendEntries` RPCs**.

### The Log Matching Property (induction check)

Every `AppendEntries` carries **`(prevLogIndex, prevLogTerm)`** — the entry immediately *before* the new ones. A follower **rejects** the RPC unless its own log matches both `prevLogIndex` and `prevLogTerm`. On rejection, the leader decrements `nextIndex[follower]` and retries earlier entries until finding the exact divergence point, then overwrites the follower's conflicting uncommitted tail!

This simple consistency check preserves the **Log Matching Property**:
- If two logs contain an entry with the same `index` and `term`, they store the **same command** (each leader writes at most one entry per index per term).
- **AND** all preceding entries (`1 .. index - 1`) in both logs are **identical** (by induction backward via `prevLogIndex/prevLogTerm`).

### The subtle Figure 8 bug: committing old-term entries

When is a log entry safely **committed** (guaranteed never to be overwritten by any future leader)? A natural intuition says *"whenever a majority of nodes store it."* **In Raft, that rule has a lethal bug!**

Trace **Figure 8** from the Raft paper (5 nodes `S1..S5`):
1. `S1` (leader in term 2) writes entry **`X` (term 2)** at index 2 on `S1` and `S2`, then crashes.
2. `S5` wins election for term 3 (from `S3, S4, S5`), writes **`Y` (term 3)** at index 2 locally, then crashes before replicating `Y`.
3. `S1` restarts, wins election for **term 4** (from `S1, S2, S3`!), and replicates **`X` (term 2)** to `S3`. Now `X` sits on a **majority (`S1, S2, S3`)**!
4. If `S1` wrongly commits `X` (term 2) directly and crashes: **`S5` can STILL win election for term 5** (from `S2, S3, S4`, because `S5`'s last term is **`3 > 2`**!). `S5` overwrites index 2 across `S1, S2, S3` with **`Y` (term 3)**, **erasing a committed entry!**

**Raft's ironclad fix:** A leader **NEVER** directly commits entries from *previous* terms by counting replicas. It **ONLY** commits entries from its **own current term** once replicated on a majority. Older-term entries (like `X`) become committed *indirectly* once a current-term entry (term 4) commits after them!

### Linearizable reads, snapshots and membership changes

- **Linearizable reads without a log entry:** Serving reads directly from the leader's memory risks returning stale data if the leader was secretly partitioned and replaced! Use **`ReadIndex`**: record current `commitIndex`, confirm leadership via 1 round of heartbeat ACKs from a majority, wait until `lastApplied >= readIndex`, then read!
- **Log compaction (snapshots):** Logs cannot grow forever. Each server periodically snapshots its applied state machine to disk and discards earlier log entries (`InstallSnapshot` RPC catches up far-lagging followers).
- **Membership changes:** Changing from 3 nodes to 5 nodes naively risks creating two disjoint majorities (`2` old vs `3` new). Raft changes **one server at a time** (or uses **joint consensus** `C_old,new`) so every transition overlaps majorities safely.

<details class="answer">
<summary>Check: Why does `ReadIndex` in Raft avoid writing a read entry to disk while still guaranteeing linearizability?</summary>

It confirms via a majority heartbeat round that no newer leader has taken over (preventing stale partitioned-leader reads), then waits until the local state machine has applied up to `commitIndex` recorded before the heartbeat. Zero disk fsyncs per read!
</details>
