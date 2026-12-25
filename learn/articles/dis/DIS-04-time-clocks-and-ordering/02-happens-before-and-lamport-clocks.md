---
id: DIS-04.02
title: "Happens-before and Lamport logical clocks"
level: L2
hard: false
prereqs: ["DIS-04.01"]
cues: ["happens-before", "Lamport clock", "logical clock", "partial order", "concurrent events", "total order", "causal ordering"]
---

In his classic 1978 paper, Leslie Lamport argued that distributed systems rarely care what time *the sun* says — they care about **causality**: could event $a$ have influenced event $b$?

### The happens-before relation ($\to$)

The **happens-before** relation is the smallest **irreflexive, transitive partial order** satisfying three rules:
1. **Same process:** If $a$ and $b$ occur on the same node and $a$ executes before $b$, then $a \to b$.
2. **Message passing:** If $a$ is sending message $m$ and $b$ is receiving $m$, then $a \to b$.
3. **Transitivity:** If $a \to b$ and $b \to c$, then $a \to c$.

If neither $a \to b$ nor $b \to a$, the events are **concurrent** ($a \parallel b$): neither could possibly have caused the other, and no wall-clock difference changes that logical fact!

### Lamport scalar clock algorithm

Each node $i$ maintains one single integer counter `L_i`, initialized to `0`:
1. **Before each local event (or message send):** `L_i = L_i + 1`. Attach `L_i` to any outgoing message `m`.
2. **Upon receiving `(m, ts)`:** `L_i = max(L_i, ts) + 1`.

**Clock Condition Theorem:**
$$a \to b \implies L(a) < L(b)$$

**Warning — the converse is FALSE!** Seeing `L(a) = 3` and `L(b) = 7` does **not** prove $a \to b$; they might be completely concurrent (`a || b`). A single integer collapses an entire multi-node dependency graph onto one number line, discarding whether two events actually communicated.

### Worked trace across three nodes

Three nodes `A`, `B`, `C` start at `0`:

| Step | Event | Rule applied | New timestamp |
|---|---|---|---|
| 1 | `A` local `a1` | `L_A += 1` | `L(a1) = 1` |
| 2 | `A` sends `m1` (`a2`) | `L_A += 1`, send `(m1, 2)` | `L(a2) = 2` |
| 3 | `C` local `c1` | `L_C += 1` | `L(c1) = 1` |
| 4 | `B` receives `(m1, 2)` (`b1`) | `max(0, 2) + 1` | `L(b1) = 3` |
| 5 | `B` sends `m2` (`b2`) | `L_B += 1`, send `(m2, 4)` | `L(b2) = 4` |
| 6 | `C` receives `(m2, 4)` (`c2`) | `max(1, 4) + 1` | `L(c2) = 5` |

Check: $a_2 \to b_1 \to b_2 \to c_2$ has timestamps `2 < 3 < 4 < 5`. Now notice `a1 (1)` and `c1 (1)` — or even if `C` did 3 local events (`c1:1, c2:2, c3:3`), `L(a1) = 1 < L(c3) = 3` **even though `a1 || c3`!**

### Total ordering via deterministic tie-breaking

By comparing pairs `(L(a), node_id(a))` lexicographically (assuming unique node IDs), we obtain a **strict total order** consistent with causality — widely used in **distributed mutual exclusion** and **unique sortable IDs / Hybrid Logical Clocks (HLC)**. Note: Lamport total order is *consistent* with causality, *not* with real-world external time if two users act without communicating first.

<details class="answer">
<summary>Check: If node X sends a message with timestamp `10` to node Y whose clock is currently `4`, what timestamp does Y assign to the receive event?</summary>

`L_Y = max(4, 10) + 1 = 11`. Notice how jumping past `10` guarantees `L(send) < L(receive)`.
</details>
