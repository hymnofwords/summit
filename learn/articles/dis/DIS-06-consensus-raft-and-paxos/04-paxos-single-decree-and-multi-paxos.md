---
id: DIS-06.04
title: "Paxos: single-decree and Multi-Paxos"
level: L3
hard: true
prereqs: ["DIS-06.01"]
cues: ["Paxos", "Lamport", "Prepare", "Promise", "Accept", "Accepted", "ballot number", "quorum intersection", "livelock", "Multi-Paxos"]
---

Lamport's **Paxos** (1998/2001) is the foundational single-decree consensus algorithm. Whereas Raft couples leader election tightly to contiguous logs, Paxos works on **one arbitrary slot at a time** with **no designated leader required for safety**.

### Roles and ballot numbers

Nodes play three logical roles (often co-located on every server):
- **Proposers:** Advocate client values with globally unique, strictly increasing **ballot/proposal numbers `n`** (e.g., `(counter, node_id)`).
- **Acceptors ($2f + 1$):** Fault-tolerant memory; persist `max_promised_n`, `accepted_n`, and `accepted_val` to disk.
- **Learners:** Learn which value achieved a majority quorum.

### The two-phase Single-Decree Paxos protocol

**Phase 1 (`Prepare` / `Promise`):** Proposer picks a fresh higher ballot `n` and sends `Prepare(n)` to a majority of acceptors.
- Acceptor checks: if `n > max_promised_n`, set `max_promised_n = n` and reply **`Promise(n, accepted_n, accepted_val)`** (*"I promise never to accept any ballot `< n`, and here is the highest-numbered value I already accepted, if any"*). Otherwise reject.

**Phase 2 (`Accept` / `Accepted`):** Once the proposer receives `Promise` from a **majority quorum $Q_1$**:
- **Crucial safety rule:** If *any* acceptor in $Q_1$ returned a previously accepted value, the proposer **MUST pick the `accepted_val` associated with the HIGHEST `accepted_n`**! Only if *all* acceptors in $Q_1$ returned `null` may the proposer choose its own client value `v`.
- Send `Accept(n, v)` to acceptors. Each acceptor accepts and persists `(n, v)` iff `n >= max_promised_n`, replying `Accepted(n, v)`.
- Once a **majority $Q_2$** replies `Accepted`, value `v` is **chosen (decided)**!

### Why Paxos is unconditionally safe (proof sketch)

Suppose value $v$ was chosen at ballot $n$ by quorum $Q_{\text{chosen}}$. Consider any *later* ballot $n' > n$ whose proposer collected promises from quorum $Q'$.
1. **Quorum intersection:** Both $Q_{\text{chosen}}$ and $Q'$ are majorities, so some acceptor **$a \in Q_{\text{chosen}} \cap Q'$** belongs to *both*!
2. Acceptor $a$ must have accepted $(n, v)$ *before* promising $n'$ (otherwise $a$'s promise would have blocked $n < n'$).
3. Therefore, $Q'$ reports at least one accepted value with ballot $\ge n$.
4. By induction on ballot numbers, the highest-numbered accepted value reported in $Q'$ **must still be $v$** — so proposer $n'$ is **forced to re-propose $v$**! QED.

### Dueling proposers (livelock) and Multi-Paxos

If Proposer 1 (`n=1`) sends `Prepare`, then Proposer 2 (`n=2`) sends `Prepare` before P1 sends `Accept`, P1's `Accept(1)` is rejected; P1 retries `Prepare(3)`, preempting P2's `Accept(2)` forever (**livelock**!). Real deployments prevent this with randomized backoff and a **distinguished stable leader**.

**Multi-Paxos** optimizes repeated log slots (`slot 1, 2, 3, ...`) by letting a stable leader execute **Phase 1 ONCE for all future slots** simultaneously! Steady-state commits then take just **Phase 2 (`Accept` → `Accepted`): 1 RTT per write**, matching Raft exactly!

<details class="answer">
<summary>Check: In Single-Decree Paxos, Proposer P receives promises from 3 of 5 acceptors: `(null)`, `(ballot=2, "A")`, and `(ballot=5, "B")`. What value MUST P send in `Accept`?</summary>

P **MUST propose `"B"`** — the value associated with the **highest accepted ballot number (`5 > 2`)**. Proposing `"A"` or a brand-new value `"C"` could overwrite an already-chosen `"B"`.
</details>
