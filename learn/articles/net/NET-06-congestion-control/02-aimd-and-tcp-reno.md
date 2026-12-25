---
id: NET-06.02
title: "AIMD, Slow Start and TCP Reno"
level: L2
hard: false
prereqs: ["NET-06.01"]
cues: ["AIMD", "TCP Reno", "slow start", "congestion avoidance", "ssthresh", "fast retransmit", "fast recovery", "sawtooth", "Mathis formula"]
---

How do two competing senders sharing an unseen bottleneck converge to an equal share using *only* binary congestion signals ("no loss" vs "loss")? Chiu and Jain (1989) proved geometrically that **AIMD (Additive Increase, Multiplicative Decrease)** always converges directly to both **efficiency** and **fairness**:

- **Additive Increase:** When no loss occurs, increase sending rate slowly (`+a` per RTT), moving both senders diagonally toward the capacity line `x1 + x2 = C`.
- **Multiplicative Decrease:** On congestion, cut rate proportionally (`×b`, e.g., `0.5`), pulling the unfair flow down *twice as far* as the smaller flow in absolute terms!

Alternating these steps forces any starting pair `(x1, x2)` to oscillate around the fair intersection `(C/2, C/2)`.

### TCP Reno's three phases

**TCP Reno (RFC 5681)** maintains two state variables: congestion window **`cwnd`** (bytes allowed in flight) and slow-start threshold **`ssthresh`** (initially large).

1. **Slow Start (`cwnd < ssthresh`):** Starts at `IW = 10 MSS` (RFC 6928; older specs used `1–4 MSS`). For every ACK of new data, **`cwnd += 1 MSS`**, which **doubles `cwnd` every RTT** (`10 → 20 → 40 → 80 MSS`). Not actually slow — just exponentially probing upward until `cwnd >= ssthresh` or loss hits!
2. **Congestion Avoidance (`cwnd >= ssthresh`):** Linear additive increase of **`+1 MSS` per RTT** (`cwnd += MSS * MSS / cwnd` per ACK).
3. **Loss response (distinguishing mild vs severe congestion):**
   - **3 duplicate ACKs (Fast Retransmit / Fast Recovery):** Later packets are still arriving, so the pipe is *not* completely dead! Retransmit the missing segment immediately without waiting for RTO, set **`ssthresh = cwnd / 2`**, and cut **`cwnd = ssthresh`** (inflating briefly for extra dupACKs during recovery, then exiting to congestion avoidance).
   - **RTO Timeout (severe congestion):** Nothing is getting through. Set **`ssthresh = cwnd / 2`**, slash **`cwnd = 1 MSS`**, and restart Slow Start.

```python
def simulate_reno(init_cwnd=10, ssthresh=64, loss_at_cwnd=80, steps=20):
    cwnd = init_cwnd
    mode = "SS"
    trace = []
    for rtt in range(1, steps + 1):
        trace.append((rtt, round(cwnd, 1), ssthresh, mode))
        if cwnd >= loss_at_cwnd:
            # Simulate 3 dupACKs (fast recovery)
            ssthresh = max(2, cwnd / 2)
            cwnd = ssthresh
            mode = "CA"
        elif cwnd < ssthresh:
            cwnd = min(cwnd * 2, ssthresh)
            mode = "CA" if cwnd >= ssthresh else "SS"
        else:
            cwnd += 1
    return trace

for row in simulate_reno(steps=12):
    print(f"RTT {row[0]:2d}: cwnd={row[1]:4.1f} ssthresh={row[2]:4.1f} ({row[3]})")
```

### The sawtooth and the Mathis throughput bound

Because Reno increases linearly by `+1 MSS/RTT` and halves from peak $W_{\max}$ to $W_{\max}/2$ upon loss, average window is $\frac{3}{4} W_{\max}$. Every sawtooth cycle sends roughly $\frac{3}{8} W_{\max}^2$ packets before suffering 1 loss, giving loss probability $p \approx \frac{8}{3 W_{\max}^2}$ and the famous **Mathis formula**:

$$\text{Throughput}_{\text{Reno}} \approx \frac{1.22 \cdot \text{MSS}}{\text{RTT} \cdot \sqrt{p}}$$

Notice the brutal implication on high-speed long-distance networks! Suppose `MSS = 1460 B`, `RTT = 100 ms`, and packet loss is a tiny $p = 0.0001$ (0.01%):

$$\text{Throughput} \approx \frac{1.22 \times 1460 \times 8}{0.1 \times 0.01} \approx \mathbf{14.2\text{ Mbps}}$$

Even on a **10 Gbps** link, 0.01% random loss caps Reno at 14 Mbps — it takes **over an hour** after one halving to climb back to 10 Gbps by `+1 MSS` per 100 ms RTT!

> [!watch] RTT unfairness in Reno
> Notice throughput scales as $1/\text{RTT}$. Two flows sharing the same congested router — one at 10 ms RTT and one at 100 ms RTT — experience the same loss rate $p$, yet the 10 ms flow grows its window $10\times$ faster and grabs **10× the bandwidth**!

<details class="answer">
<summary>Check: If a TCP Reno flow with `cwnd = 40 MSS` and `ssthresh = 64 MSS` receives 3 duplicate ACKs, what are its new `ssthresh` and steady-state post-recovery `cwnd`?</summary>

`ssthresh` drops to `40 / 2 = 20 MSS`, and after exiting fast recovery `cwnd` settles at `20 MSS`, entering **Congestion Avoidance** (`+1 MSS` per RTT).
</details>
