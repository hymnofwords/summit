---
id: NET-06.01
title: "Why queues collapse: BDP, Little's Law and fairness"
level: L2
hard: false
prereqs: ["NET-05.04"]
cues: ["congestion collapse", "bufferbloat", "BDP", "Bandwidth-Delay Product", "Little's Law", "Jain's fairness index", "Kleinrock optimal point", "goodput"]
---

In October 1986, the early internet experienced a catastrophic **congestion collapse**: throughput on a key link dropped by a factor of $1000\times$ (from 32 kbps down to **40 bps**!). Why? Hosts kept aggressively retransmitting packets that were sitting in full router queues, filling the link with duplicate copies of already-lost work. Van Jacobson's congestion control saved the internet by teaching end hosts to back off.

![TCP Reno congestion window sawtooth showing slow start, congestion avoidance, fast recovery, and RTO timeout reset](img/overview.svg)

### Congestion control vs flow control

Both cap how many unacknowledged bytes a sender may keep in flight (`min(rwnd, cwnd)`), yet they solve completely different problems:
- **Flow control (`rwnd`):** Protects **one receiver's** memory buffer. Explicitly signaled by the peer in every TCP header.
- **Congestion control (`cwnd`):** Protects **shared routers and links** inside the network. Historically *inferred* indirectly from packet loss or rising RTT.

### Goodput, delay and Kleinrock's optimal operating point

Picture a single bottleneck link of capacity $C$ shared by several flows.
- **Below $C$:** Throughput rises linearly with offered load, and queueing delay stays near zero.
- **At $C$ (the knee):** The link hits 100% utilization with minimal queue depth. This is the **Kleinrock optimal operating point**, where inflight data equals exactly one **Bandwidth-Delay Product (BDP)**:
  $$\text{BDP} = C \times \text{RTT}_{\min}$$
- **Above $C$ (the cliff):** Throughput cannot exceed $C$, so excess packets pile up in router buffers. **Latency explodes**, retransmissions waste bandwidth, and **goodput** (useful unique bytes delivered per second) plunges.

**Little's Law** relates average queue occupancy $L$, arrival rate $\lambda$, and mean waiting time $W$:

$$L = \lambda \cdot W$$

If a router buffer holds 2 MB on a 10 Mbps (1.25 MB/s) uplink, a filled buffer adds $W = 2 / 1.25 = \mathbf{1.6\text{ seconds}}$ of pure queueing delay to *every single packet* — the phenomenon known as **bufferbloat**!

### BDP worked examples

| Link capacity $C$ | Base $\text{RTT}_{\min}$ | $\text{BDP}$ (bits) | $\text{BDP}$ (bytes) | 1500 B packets |
|---|---|---|---|---|
| 10 Mbps | 20 ms | 200 kb | 25 KB | ~17 |
| 100 Mbps | 50 ms | 5 Mb | 625 KB | ~417 |
| 1 Gbps | 80 ms | 80 Mb | 10 MB | ~6,667 |
| 10 Gbps | 100 ms | 1 Gb | 125 MB | ~83,333 |

Any single TCP flow needs `min(cwnd, rwnd) >= BDP` simply to keep the pipe busy without stalling.

### Measuring fairness: Jain's Fairness Index

When $n$ competing flows share bottleneck capacity $C$ and achieve rates $x_1, x_2, \dots, x_n$, **Jain's Fairness Index** quantifies equality:

$$J(x_1, \dots, x_n) = \frac{\left(\sum_{i=1}^n x_i\right)^2}{n \sum_{i=1}^n x_i^2}$$

Properties:
- $J = 1$: perfectly fair (all flows get $C/n$).
- $J = 1/n$: maximally unfair (one greedy flow captures everything).
- For example, two flows getting `(90, 10)` yield $J = 100^2 / (2 \times 8200) \approx 0.61$.

Classic congestion control aims to be **distributed** (no central coordinator), **efficient** (high utilization), **low-delay** (short queues), **fair** ($J \approx 1$), and **convergent** (quickly adapts when flows join or leave).

<details class="answer">
<summary>Check: A 400 Mbps link has a 25 ms round-trip time and a bloated router queue holding 2.5 MB of packets when saturated. What is the BDP, and how much queueing delay does the full buffer add?</summary>

- Rate in bytes/s: $400 \times 10^6 / 8 = 50\text{ MB/s}$.
- $\text{BDP} = 50\text{ MB/s} \times 0.025\text{ s} = \mathbf{1.25\text{ MB}}$.
- Extra queueing delay from a full 2.5 MB buffer: $2.5\text{ MB} / 50\text{ MB/s} = \mathbf{50\text{ ms}}$ (tripling effective RTT from 25 ms to 75 ms!).
</details>
