---
id: NET-06.04
title: "AQM, ECN and data-centre congestion control"
level: L3
hard: true
prereqs: ["NET-06.01", "NET-06.02"]
cues: ["AQM", "Drop-Tail", "RED", "CoDel", "FQ-CoDel", "ECN", "RFC 3168", "DCTCP", "incast", "global synchronization"]
---

End hosts cannot solve bufferbloat or fairness alone while routers sit silently forwarding through giant FIFO **Drop-Tail** queues. **Active Queue Management (AQM)** and **Explicit Congestion Notification (ECN)** bring routers into the feedback loop.

### Why Drop-Tail fails

A Drop-Tail queue simply buffers packets until completely full, then drops every new arrival. Two pathologies follow:
1. **Standing queues (bufferbloat):** Under CUBIC/Reno, the queue stays nearly 100% full continuously, adding hundreds of milliseconds to every flow — even tiny SSH keystrokes or DNS lookups.
2. **Global synchronization:** When full, Drop-Tail hits *many* flows simultaneously; all halve `cwnd` together, the link empties briefly, then all ramp up together — oscillating inefficiently.

### From RED to CoDel and FQ-CoDel

- **RED (Random Early Detection):** Probabilistically drops packets once average queue length crosses a threshold `min_th`, signaling *before* the buffer overflows. Hard to tune static byte thresholds across varying link speeds.
- **CoDel (Controlled Delay, RFC 8289):** Measures packet **sojourn time** (actual time spent waiting inside the queue!) instead of queue length in bytes — making it **parameterless across link speeds**. If minimum sojourn stays above `target = 5 ms` continuously for `interval = 100 ms`, CoDel drops (or ECN-marks) one packet and schedules subsequent marks on a $1/\sqrt{k}$ curve until latency falls back below 5 ms.
- **FQ-CoDel (Fair Queueing + CoDel):** Combines CoDel with per-flow hash queues using deficit round-robin. **Sparse interactive flows** (DNS, VoIP, TCP ACKs, SSH) jump straight to the front ahead of bulk uploads, cutting interactive latency by **10–100×**!

### Explicit Congestion Notification (ECN, RFC 3168)

Instead of throwing away a packet just to say "slow down", routers flip **two bits in the IP header** (`01`/`10` = ECN-Capable Transport → `11` = **Congestion Experienced, CE**):

1. Sender marks outgoing packets `ECT(0)` or `ECT(1)`.
2. Congested router sets **`CE` (`11`)** instead of dropping the packet.
3. Receiver sees `CE` and echoes **`ECE`** in every returning TCP `ACK`.
4. Sender reduces `cwnd` once per RTT and replies with **`CWR`** (Congestion Window Reduced) to stop the receiver's `ECE` flag.

Zero packets lost, zero retransmissions needed, instant congestion feedback!

### Data-centre TCP (DCTCP) and incast

Inside a cloud data centre, RTT is **microseconds** (~10–100 µs), switch buffers are tiny shared SRAM pools, and workloads are dominated by **partition/aggregate** queries: one frontend asks 100 storage shards simultaneously, and all 100 reply at once — **TCP incast**. All replies slam into the single switch port facing the frontend, overflowing the buffer and triggering catastrophic **RTO timeouts** (hundreds of milliseconds, $1000\times$ normal RTT!).

**DCTCP** improves on classic ECN with two surgical changes:
1. **Instantaneous marking:** Switches mark `CE` whenever queue depth exceeds a shallow threshold $K$ (e.g., 20–65 packets).
2. **Proportional backoff:** Instead of cutting `cwnd` by a blunt 50% upon *any* `CE` mark, DCTCP measures the exact **fraction $F$ of marked bytes** each RTT, smooths it into $\alpha \leftarrow (1 - g)\alpha + g F$, and scales `cwnd` smoothly:
   $$\text{cwnd} \leftarrow \text{cwnd} \cdot \left(1 - \frac{\alpha}{2}\right)$$

Light congestion ($\alpha = 0.05$) cuts `cwnd` by just **2.5%**, keeping switch queues ultra-shallow (microsecond latency!) *and* sustaining 100% link utilization without incast collapse.

<details class="answer">
<summary>Check: Why does CoDel measure packet sojourn time instead of queue length in packets or bytes?</summary>

A 100-packet queue represents 120 ms of delay on a 10 Mbps link, yet only 0.12 ms on a 10 Gbps link. Measuring sojourn time (milliseconds spent waiting) makes CoDel automatically adapt to changing link rates (such as Wi-Fi or cellular) without manual retuning.
</details>
