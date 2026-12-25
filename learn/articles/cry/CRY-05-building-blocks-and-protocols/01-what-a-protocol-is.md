---
id: CRY-05.01
title: "What a protocol is, and who plays"
level: L1
hard: false
prereqs: [CRY-01.05]
cues: ["what is a protocol", "Alice Bob Mallory", "arbitrated protocol", "self enforcing protocol", "cheating"]
---

A **protocol** is a series of steps, involving two or more parties, designed to get a task done. Everyone must know the steps and agree to follow them, every case must have a rule, and no step may be skipped.

The cast: Alice and Bob want to work together; **Eve** only listens (a passive cheat); **Mallory** changes, adds and drops messages (an active one). A cheat may also be one of the players.

| kind | who keeps it honest | house sale |
|---|---|---|
| **arbitrated** | a trusted helper takes part | a lawyer holds deed and money and swaps them |
| **adjudicated** | a judge looks only if there is a dispute | contract signed; court if broken |
| **self-enforcing** | the steps themselves | swap arranged so that neither side can cheat |

A trusted helper is convenient, but costs money, can be a bottleneck and is a target. Self-enforcing protocols are the goal and are not always possible.

#### Example: one cuts, the other chooses

Two people share a cake. One cuts, the other picks first. The cutter's best move is to cut evenly. No judge is needed.

> [!watch] Designing only for honest players
> Ask at every step what a player gains by lying, stopping or replaying.

### Check yourself

<details class="answer">
<summary>Which kind uses a judge only after a dispute?</summary>

Adjudicated.
</details>

<details class="answer">
<summary>Who is stronger, Eve or Mallory?</summary>

Mallory.
</details>
