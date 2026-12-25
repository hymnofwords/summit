---
id: DIS-06.02
title: "Raft leader election, terms and vote safety"
level: L2
hard: true
prereqs: ["DIS-06.01"]
cues: ["Raft", "term", "Follower", "Candidate", "Leader", "RequestVote", "election timeout", "split vote", "log up-to-date", "Pre-Vote"]
---

**Raft** (Ongaro & Ousterhout, 2014) achieves the exact same safety and fault tolerance as Multi-Paxos while decomposing consensus into three understandable pieces: **leader election**, **log replication**, and **safety**.

### Roles and monotonic terms

Every node is always in one of three states:
- **Follower:** Passive; responds to RPCs from leaders and candidates.
- **Candidate:** Actively campaigning to become leader for a new **term**.
- **Leader:** Handles all client requests and sends periodic heartbeats (`AppendEntries` with empty entries).

Time divides into consecutively numbered **terms** (logical epochs, acting like Lamport clocks!). Each node persists **`currentTerm`** and **`votedFor`** on durable disk before answering RPCs. **Core invariant: at most one leader per term.** If any node receives an RPC with a higher `term`, it immediately updates `currentTerm`, clears `votedFor`, and reverts to **Follower**.

### Leader election and randomized timeouts

1. If a Follower hears no heartbeat for its **election timeout** (chosen randomly per node, e.g., **`150–300 ms`**), it assumes the leader died.
2. It increments `currentTerm`, switches to **Candidate**, votes for *itself*, and broadcasts **`RequestVote(term, candidateId, lastLogIndex, lastLogTerm)`** to all peers.
3. A peer grants its vote (**at most once per term!**) if and only if:
   - `candidate.term >= currentTerm`
   - It has not yet voted for someone else in this term (`votedFor is None or candidateId`)
   - **Election Restriction:** Candidate's log is **at least as up-to-date** as the voter's own log (see `is_up_to_date` below).
4. If the Candidate collects votes from a **majority ($\lfloor N/2 \rfloor + 1$)**, it becomes **Leader** and immediately sends heartbeats to establish authority.
5. If two Candidates split the vote evenly, neither reaches a majority; each waits its *own fresh random timeout* and starts a higher term — breaking symmetry fast!

```python
def is_up_to_date(cand_last_term, cand_last_idx, my_last_term, my_last_idx) -> bool:
    if cand_last_term != my_last_term:
        return cand_last_term > my_last_term
    return cand_last_idx >= my_last_idx
```

> [!why] Why the Election Restriction eliminates log catch-up during election
> Because every committed entry lives on a **majority**, and any newly elected leader collected votes from a **majority**, those two majorities overlap in at least one voter! Since that voter rejects any candidate with a less up-to-date log, the **Election Safety + Up-to-Date rule guarantees the winner holds EVERY committed entry** — log flow goes strictly **one way: Leader → Follower!**

> [!watch] Disruptive isolated nodes and Pre-Vote
> Suppose Node 5 is partitioned off, cannot reach anyone, and keeps timing out — bumping its `currentTerm` to `999`. When the partition heals, Node 5 forces the healthy Leader (term `42`) to step down immediately! **Pre-Vote** fixes this: a node first checks *"Would a majority even vote for me?"* without incrementing `currentTerm` or forcing the current leader down.

<details class="answer">
<summary>Check: Voter V's last log entry is `(term=3, index=5)`. Candidate A has `(term=2, index=9)`, and Candidate B has `(term=3, index=4)`. Can V vote for either?</summary>

**Neither!** Candidate A has a *lower* last term (`2 < 3`), even though its log is longer! Candidate B ties on term (`3 == 3`) with a shorter index (`4 < 5`). Both fail Raft's up-to-date rule.
</details>
