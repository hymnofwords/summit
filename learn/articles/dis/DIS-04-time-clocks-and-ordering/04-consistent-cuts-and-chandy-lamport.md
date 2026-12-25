---
id: DIS-04.04
title: "Consistent cuts and Chandy–Lamport distributed snapshots"
level: L3
hard: true
prereqs: ["DIS-04.02"]
cues: ["consistent cut", "global snapshot", "Chandy-Lamport", "FIFO channel", "marker message", "in-flight messages", "causal broadcast"]
---

Suppose you want to back up a running distributed bank (or checkpoint a live stream processor, or detect a distributed deadlock) **without pausing the entire cluster**. Simply asking every node *"save your balance at 12:00:00"* fails catastrophically:
- At `12:00:00`, Node A sends \$100 to Node B (deducting from A).
- Node B receives \$100 at `11:59:59.99` (slightly fast clock) and snapshots **with** the \$100; Node A snapshots **without** deducting it → **\$100 created out of thin air!**
- Or Node A snapshots *after* sending, and Node B snapshots *before* receiving → **\$100 vanished!**

### Global states and consistent cuts

A **cut** $C$ partitions each node's timeline into past ("recorded") and future. A cut is **consistent** if it is closed under happens-before:
$$\forall e, e': \quad (e' \to e \;\land\; e \in C) \implies e' \in C$$

In plain English: **never record receiving a message without also recording sending it!** A message sent *before* the cut and received *after* the cut is **in-flight** — and a true global snapshot must record both node states *plus* the exact set of in-flight messages!

### The Chandy–Lamport snapshot algorithm (1985)

Requires **FIFO point-to-point channels** (such as TCP streams) and zero global clock sync. Any initiator node kicks off a snapshot:

1. **Record own state** immediately and set a flag `recorded = true`.
2. **Send a special `MARKER` message** along *every* outgoing channel before sending any further application messages.
3. **Upon receiving the FIRST `MARKER` on incoming channel $c$:**
   - Record own state immediately (`recorded = true`).
   - Mark channel $c$'s recorded in-flight log as **empty `[]`** (FIFO guarantees nothing sent before A's cut remains behind the marker!).
   - Begin **logging all application messages arriving on every *other* incoming channel** $c' \ne c$.
   - Broadcast `MARKER` out of *all* outgoing channels.
4. **Upon receiving a subsequent `MARKER` on incoming channel $c'$:**
   - Stop logging on $c'$ — those logged messages are **precisely the in-flight state of channel $c'$**!

### Worked conservation-of-money trace

Nodes `A` and `B` each start with **\$500** (total = **\$1,000**).
1. `A` initiates snapshot: records `A = $500`, sends `MARKER` on `A -> B`.
2. Simultaneously, `B` sends **\$100** to `A` (`B` now has **\$400**).
3. `B` receives `A`'s `MARKER` *before* `A` receives `B`'s \$100 message. `B` records `B = $400`, marks channel `A -> B` as empty (`[]`), and sends `MARKER` on `B -> A`.
4. `A` receives `B`'s **\$100** message *before* `B`'s `MARKER` (having already recorded `A = $500`), so `A` logs **`in-flight(B -> A) = [$100]`**.
5. `A` receives `B`'s `MARKER` and stops logging `B -> A`.

**Total captured snapshot:** `A ($500) + B ($400) + in-flight(A->B: $0) + in-flight(B->A: $100) =` **\$1,000 exact!**

> [!why] Why Chandy–Lamport powers Apache Flink
> Real-world stream processors ([[DIS-08.05]]) inject **checkpoint barriers** right into Kafka/TCP data streams using exact Chandy–Lamport semantics — snapshotting terabytes of stateful aggregations across thousands of machines while processing millions of events per second!

<details class="answer">
<summary>Check: What breaks in Chandy–Lamport if an underlying network channel is *non-FIFO* (e.g., raw UDP where a `MARKER` can overtake an earlier data message)?</summary>

The `MARKER` could arrive *before* an application message that was actually sent **before** the sender's snapshot! The receiver stops logging channel state early, permanently omitting that message from the snapshot and violating consistency.
</details>
