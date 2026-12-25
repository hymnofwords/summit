## The 60-second version

**Consensus** gets a group of unreliable nodes to agree on **one single immutable sequence of decisions** — the engine behind etcd, ZooKeeper, CockroachDB, Spanner, and Kafka KRaft.

- **Specification & FLP:** Consensus requires **Agreement**, **Validity**, **Integrity**, and **Termination**, powering **Replicated State Machines (RSM)**. **FLP (1985)** proves no deterministic protocol guarantees all properties in pure asynchrony; **Raft and Paxos** stay unconditionally *safe* and regain *liveness* using partial synchrony + randomization ([[DIS-06.01]]).
- **Raft leader election:** Nodes are **Follower**, **Candidate**, or **Leader** in monotonically increasing **terms**. **Randomized election timeouts** prevent split votes; the **log up-to-date restriction** guarantees any elected leader already holds *every* committed entry ([[DIS-06.02]]).
- **Raft log replication & safety:** Leaders replicate via `AppendEntries`, enforce the **Log Matching Property**, and **never directly commit entries from previous terms** (the famous **Figure 8** bug!). Snapshots bound log growth ([[DIS-06.03]]).
- **Paxos & Multi-Paxos:** Single-decree Paxos runs **Phase 1 (`Prepare`/`Promise`)** to learn any prior accepted value and **Phase 2 (`Accept`/`Accepted`)** to propose it — safety falls directly out of **majority quorum intersection**! **Multi-Paxos** runs Phase 1 once per leader for 1-RTT steady-state commits ([[DIS-06.04]]).
- **2PC vs Consensus & BFT:** **Two-Phase Commit (2PC)** achieves *atomic commit across shards*, **not** fault-tolerant consensus (coordinator crash **blocks** participants!). **PBFT** tolerates $f$ malicious Byzantine nodes using **$3f + 1$** nodes and 3 voting phases ([[DIS-06.05]]).

## Use this when

**Building a configuration store, distributed lock service, or linearizable metadata layer.** Use a battle-tested **Raft** library (`etcd`, `braft`, `openraft`) — *never* roll your own consensus from scratch! ([[DIS-06.02]], [[DIS-06.03]]).

**Sizing a fault-tolerant cluster.** Always deploy an **odd number** of voters: `3` nodes tolerate `1` failure, `5` nodes tolerate `2` failures (`4` nodes also only tolerate `1` while increasing quorum latency!) ([[DIS-06.01]], [[DIS-06.04]]).

**Choosing between 2PC and Raft.** **Raft** replicates *one* logical state machine across identical copies; **2PC** coordinates an atomic commit across *different* shards/databases (real systems like Spanner run **2PC over Raft groups**!) ([[DIS-06.05]]).

### Why three votes out of five?

Five servers split into groups of three and two that cannot talk. If two votes could elect a leader, both groups could choose one. What changes when three votes are required?

Only the larger group can gather three. More generally, any two groups of three drawn from five share at least one voter. With one vote per server per term, that overlap prevents two leaders from winning the same term in Raft. Keeping committed entries safe also requires rules about which logs can win.

## When you're stuck on a problem like this

Trace safety invariants rather than message timings.

1. **Check majority quorum math:** Any two majorities of size $\lfloor N/2 \rfloor + 1$ intersect in at least 1 node! That single shared node carries history forward across leader changes ([[DIS-06.04]]).
2. **Stale leader reads!** A partitioned old leader serving local reads *without* a quorum check (**ReadIndex**) or bounded leader lease violates linearizability ([[DIS-06.03]]).
3. **Election livelock on asymmetric partitions.** Enable **Pre-Vote** (Raft thesis §9.6) so isolated nodes do not bump cluster `term` numbers needlessly ([[DIS-06.02]]).
4. **Did you fsync before replying `ACK`?** Replying `voteGranted` or `AppendEntries success` *before* persisting `currentTerm`, `votedFor`, and log entries to durable disk breaks safety on reboot! ([[DIS-06.02]], [[DIS-06.03]]).

### Raft vs Paxos vs 2PC vs PBFT

| Protocol | Fault model | Min nodes for $f$ | Steady-state commit | Primary role |
|---|---|---|---|---|
| **Raft** | Crash-recovery | $2f + 1$ | 1 RTT (leader) | Replicated log / RSM |
| **Multi-Paxos** | Crash-recovery | $2f + 1$ | 1 RTT (leader) | Replicated log / RSM |
| **2PC** | None (blocking!) | N/A (all shards) | 2 RTT | Atomic commit across shards |
| **PBFT** | **Byzantine** | **$3f + 1$** | 3 phases ($O(n^2)$ msgs) | Untrusted multi-party consensus |

## Cheat card

- **Quorum size (crash):** $Q = \lfloor N / 2 \rfloor + 1$. `3→2`, `5→3`, `7→4`.
- **Quorum size (Byzantine):** $N = 3f + 1$, quorum $Q = 2f + 1$ (intersection $\ge f + 1$, containing $\ge 1$ honest node!).
- **Raft log up-to-date check:** Candidate wins iff `(lastLogTerm > mine) OR (lastLogTerm == mine AND lastLogIndex >= mine)`.
- **Raft Figure 8 rule:** A leader ONLY commits entries from its **current term** by majority counting; older-term entries get committed *indirectly* once a current-term entry after them commits.
- **Paxos rule:** If any acceptor in Phase 1 promise quorum accepted a value, proposer **must** propose the value with the **highest accepted ballot number**!
