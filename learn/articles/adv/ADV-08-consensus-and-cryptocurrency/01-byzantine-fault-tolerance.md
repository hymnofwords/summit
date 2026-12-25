---
id: ADV-08.01
title: "Byzantine fault tolerance (why 3f + 1?)"
level: L4
hard: false
prereqs: []
cues: ["Byzantine fault tolerance", "BFT", "3f+1", "safety", "liveness", "quorum intersection", "FLP impossibility"]
---

In a distributed ledger, **Byzantine** nodes don't merely crash—they actively **lie, send conflicting votes to different peers, and collude**!

![Blockchain block-header hash chain with Merkle root over transactions and SPV inclusion proof](img/overview.svg)

Every consensus protocol promises two core properties:
- **Safety:** Two honest nodes **never finalize conflicting blocks** (*"nothing bad happens"*).
- **Liveness:** Valid transactions **eventually get finalized** (*"something good eventually happens"*).

### Why BFT needs $n \ge 3f + 1$ nodes to tolerate $f$ liars!

1. **Liveness requires quorum size $\le n - f$:** What if all $f$ faulty nodes go completely **silent**? The remaining **$n - f$ honest nodes** must be able to proceed alone!
2. **Safety requires any two quorums to overlap in $\ge 1$ HONEST node:** Two quorums of size $n - f$ overlap in at least:
   $$(n - f) + (n - f) - n = n - 2f$$
   nodes. In the worst case, **all $f$ Byzantine nodes** sit inside that overlap! To guarantee **at least 1 honest node** witnesses both votes and blocks double-voting:
   $$n - 2f > f \implies \mathbf{n \ge 3f + 1}!$$

*(Check with $n = 3, f = 1$: two quorums of size 2 overlap in **only 1 node**—if that 1 node is the liar, it tells Alice `"Commit X"` and Bob `"Commit Y"`, splitting reality forever!)*

### Worked table: quorum math for real committee sizes

| Faults tolerated ($f$) | Minimum nodes ($n = 3f + 1$) | Quorum size ($2f + 1$) | Min overlap between any 2 quorums | Min *honest* nodes in overlap |
|---|---|---|---|---|
| 1 | **4** | 3 | 2 | 1 |
| 2 | **7** | 5 | 3 | 1 |
| 10 | **31** | 21 | 11 | 1 |
| 33 | **100** | 67 | 34 | 1 |

*(Notice the classic **33% threshold**: if Byzantine stake or nodes reach $1/3$, they can halt liveness by refusing to sign—and above $1/3$, they can equivocate to break safety!)*

### FLP impossibility & how real BFT protocols sidestep it

In 1985, Fischer, Lynch, and Paterson (**FLP**) proved a startling theorem: in a **purely asynchronous** network (where messages can be delayed arbitrarily long, with no clock bounds), **no deterministic protocol can guarantee both safety and liveness against even 1 single crash failure!**

Production BFT systems escape FLP using two practical models:

1. **Partial synchrony (`PBFT`, `Tendermint`, `HotStuff`):** Assume the network eventually stabilizes within an unknown delay bound $\Delta$. **Safety holds ALWAYS** (even during total network chaos!), while **liveness resumes** once messages arrive within $\Delta$! (Modern **HotStuff** reduces PBFT's $O(n^2)$ all-to-all broadcast down to **$O(n)$** using a leader + threshold signatures!)
2. **Randomization (common coins):** Asynchronous BFT protocols (like **HoneyBadgerBFT**) use threshold signatures as unpredictable coin flips to break symmetry with probability 1!

### Crash-fault vs Byzantine vs Nakamoto consensus

| Family | Fault model | Tolerated fraction | Finality | Example |
|---|---|---|---|---|
| **CFT** (`Raft`, `Paxos`) | Crash-only (no lying!) | `< 50%` ($2f + 1$) | Deterministic (instant) | `etcd`, ZooKeeper |
| **Classical BFT** (`PBFT`, `HotStuff`) | Byzantine (active lies!) | `< 33.3%` ($3f + 1$) | Deterministic (1–2 rounds) | Cosmos, Aptos, ETH finality |
| **Nakamoto PoW** | Byzantine + Sybil open entry | `< 50%` hash power | **Probabilistic** | Bitcoin |

### Check yourself

<details class="answer">
<summary>Why do 3 nodes fail to tolerate even 1 Byzantine liar under asynchronous/partial-synchrony BFT?</summary>

With $n = 3, f = 1$, a quorum must be size 2 (to stay live if 1 node crashes). Two quorums `{A, L}` and `{L, B}` overlap in **only the liar `L`**—who can tell `A` to commit `X` and `B` to commit `Y` with zero contradiction detected!
</details>

<details class="answer">
<summary>How do partially synchronous BFT protocols like PBFT and Tendermint live with FLP impossibility?</summary>

They prioritize **deterministic safety at all times** (never finalizing conflicting blocks even during severe network partitions), and guarantee **liveness only after** the network enters a period of bounded message delay ($\Delta$).
</details>
