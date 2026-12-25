---
id: DIS-05.04
title: "Leaderless replication, Dynamo quorums and Merkle trees"
level: L3
hard: true
prereqs: ["DIS-04.03", "DIS-05.01"]
cues: ["leaderless replication", "Dynamo", "quorum", "W + R > N", "sloppy quorum", "hinted handoff", "read repair", "anti-entropy", "Merkle tree"]
---

Amazon's **Dynamo** paper (2007) — inspiring Cassandra, Riak, and ScyllaDB — discarded the leader completely. **Any replica** can accept reads or writes from clients and coordinate fan-out across the $N$ replicas owning that key.

### Strict quorums: $W + R > N$

For a key stored on **$N$** replicas:
- A write succeeds once **$W$** replicas acknowledge it.
- A read queries **$R$** replicas and picks the newest version (via version vector or timestamp).

By the **pigeonhole principle**, whenever **$W + R > N$** (and $W > N/2$ to prevent concurrent write overlap), the read set and write set **share at least one up-to-date replica**! Typical setting: $N = 3, W = 2, R = 2$ (tolerates 1 dead node for both reads and writes).

| Profile | $(N, W, R)$ | Behavior |
|---|---|---|
| Balanced | `(3, 2, 2)` | Tolerates 1 down node for reads and writes |
| Fast reads | `(3, 3, 1)` | Reads hit 1 local replica; **any single down node blocks writes** |
| Fast writes | `(3, 1, 3)` | Writes return fast; **any single down node blocks reads** |

### Sloppy quorums and hinted handoff

During a severe outage when fewer than $W$ home replicas are reachable, **sloppy quorums** accept writes on *other* temporary healthy nodes (**hinted handoff**), recording metadata *"Deliver to Node C once it recovers."* Availability stays blazingly high — at the cost of breaking strict `W + R > N` overlap until hints drain back!

### Healing stale replicas: read repair and Merkle trees

1. **Read repair:** When a coordinator reads `v2` from two replicas and stale `v1` from the third, it immediately pushes `v2` back to the lagging replica.
2. **Anti-entropy with Merkle trees:** Read repair never fixes cold keys nobody reads. Background tasks compare **Merkle trees** (binary hash trees where each leaf hashes a key-value pair and each parent hashes its children's hashes).
   - Compare **root hashes**: identical → entire key range matches in **1 message!**
   - Different → descend *only* into mismatched subtrees, locating the exact differing keys in **$O(\log K)$ messages** rather than scanning gigabytes across the wire!

> [!hard] Subtle trap: `W + R > N` does NOT guarantee linearizability!
> Even with `N = 3, W = 2, R = 2` and **zero** node failures:
> 1. Client A writes `x = 2` to replicas `{1, 2, 3}`. Replica 1 commits `x = 2` *first*, while 2 and 3 haven't received it yet.
> 2. Client B reads from `{1, 2}` → sees `x = 2`!
> 3. Client C reads from `{2, 3}` (neither node has received `x = 2` yet) → **sees stale `x = 1` *after* B already saw `2`!**
> Achieving true linearizability over quorums requires a **second write-back phase** (Attiya–Bar-Noy–Dolev / ABD algorithm) or consensus (**Raft/Paxos**).

<details class="answer">
<summary>Check: Two replicas hold 1,000,000 keys each, and only **1 key** differs between them. How many hash exchanges does a binary Merkle tree need to pinpoint that key?</summary>

$\log_2(1{,}000{,}000) \approx \mathbf{20}$ levels — comparing 2 hashes per level (~40 tiny hashes total) instead of transferring all 1,000,000 records!
</details>
