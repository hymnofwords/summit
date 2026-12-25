## The 60-second version

**Flow control** (`rwnd`) stops a fast sender from drowning a slow *receiver*. **Congestion control** (`cwnd`) stops all senders collectively from drowning shared *routers* inside the network.

- **Queueing and collapse:** When offered load approaches bottleneck capacity $C$, router queues explode and retransmissions create a **congestion collapse** cliff. Optimal operating point sits at one **Bandwidth-Delay Product (BDP)** of data in flight — enough to keep the pipe full, without building bloated queues ([[NET-06.01]]).
- **AIMD and TCP Reno:** Classic TCP doubles `cwnd` each RTT in **slow start**, grows linearly (`+1 MSS/RTT`) in **congestion avoidance**, halves `cwnd` on **3 duplicate ACKs** (fast retransmit/recovery), and resets `cwnd = 1 MSS` on timeout ([[NET-06.02]]).
- **Modern internet CC:** Reno recovers too slowly on high-BDP links (e.g., 10 Gbps across oceans). **CUBIC** (Linux default) recovers via a time-based cubic curve independent of RTT, while **BBR** estimates bottleneck bandwidth (`BtlBw`) and min propagation RTT (`RTprop`) to pace packets without filling buffers ([[NET-06.03]]).
- **Router cooperation:** **Drop-Tail** queues cause **bufferbloat** and synchronized drops. **FQ-CoDel** isolates flows and bounds queueing delay; **ECN** marks packets instead of dropping them; **DCTCP** uses ECN fractions for microsecond-scale data-centre queues ([[NET-06.04]]).

## Use this when

**Interactive traffic (SSH, gaming, calls) lags terribly during an upload.** Classic **bufferbloat** — large FIFO router buffers fill completely under loss-based CC. Enable **FQ-CoDel** or **CAKE** SQM on the router ([[NET-06.01]], [[NET-06.04]]).

**A 10 Gbps long-haul transfer stalls far below line rate.** Check packet loss vs the Mathis bound and whether Reno or small socket buffers (`rmem_max`/`wmem_max`) are throttling `cwnd` ([[NET-06.02]], [[NET-06.03]]).

**Designing distributed RPC fan-out / storage reads.** Many servers replying simultaneously to one client overflow a switch port buffer — **TCP incast** ([[NET-06.04]]).

**Not this topic:** TCP handshake, sequence numbers, and Jacobson/Karels RTO formulas live in [[NET-05]].

### Why a bigger queue can feel slower

A link can send ten packets each second. Twenty packets are already waiting when yours joins the back. Even if nothing gets lost, how long before yours reaches the front?

At ten departures per second the packets ahead take about two seconds to clear. Doubling the queue capacity lets more packets wait, while the link still sends ten per second. Congestion control adjusts how much senders put into the network so the queue has a chance to drain.

## When you're stuck on a problem like this

Diagnose throughput vs latency bottlenecks using `ss -ti` (Linux) and packet traces.

1. **Measure idle vs loaded RTT.** If `ping` jumps from 15 ms to 400 ms during a download, queues are bloated ([[NET-06.01]]).
2. **Compute BDP.** Multiply bottleneck bandwidth (bytes/s) by base RTT (s). Verify both `cwnd` and `rwnd` (and OS socket buffer limits) reach at least `BDP` ([[NET-06.01]]).
3. **Check retransmission count and CC algorithm.** On Linux, `ss -ti` prints `cubic` vs `bbr`, `cwnd`, `ssthresh`, `rtt`, and `retrans`. Frequent `cwnd` collapses on low-loss links hint at middlebox policing or buffer drops ([[NET-06.02]], [[NET-06.03]]).
4. **Watch for RTT unfairness.** Under Reno/CUBIC, a flow with 10 ms RTT grabs far more share than a competing flow with 100 ms RTT on the same link ([[NET-06.02]]).

### Three small cases

**A server pushes 1 Gbps easily in-region (1 ms RTT) but only 20 Mbps cross-ocean (150 ms RTT).** BDP jumps from 125 KB to 18.75 MB. With default socket buffers or tiny 0.1% loss under Reno, throughput collapses. Increase TCP buffer limits and use CUBIC or BBR.

**Video calls freeze whenever someone backs up photos over home DSL.** A multi-second bloated uplink queue delays voice packets behind huge upload frames. Turning on FQ-CoDel drops queueing latency below 10 ms immediately.

**Microservice p99 latency spikes to 200 ms whenever 50 shards answer simultaneously.** Switch buffer overflow causes TCP incast and 200 ms RTO timeouts. Mitigate with paced responses, ECN/DCTCP, larger switch buffers, or lowering `RTO_min`.

### Algorithm comparison

| Algorithm | Signal | Window/Rate update | Key strength |
|---|---|---|---|
| **Reno** | Packet loss | +1 MSS/RTT, ×0.5 on 3 dupACK | Simple, foundational |
| **CUBIC** | Packet loss | Cubic function of time $t$ since loss | Scales to high-BDP WANs |
| **BBR** | Delivery rate + min RTT | Pacing at `BtlBw`, inflight ≈ `k·BDP` | Low latency, resilient to random loss |
| **DCTCP** | ECN mark fraction $\alpha$ | Multiplicative cut `(1 - α/2)` | Shallow queues in data centres |

## Cheat card

- **Little's Law:** $L = \lambda \cdot W$ (bytes in flight = rate × delay).
- **Bandwidth-Delay Product:** $\text{BDP} = B \times \text{RTT}_{\min}$.
- **Jain's Fairness Index:** $J(x_1,\dots,x_n) = \frac{(\sum x_i)^2}{n \sum x_i^2} \in [\tfrac{1}{n}, 1]$ (`1` = perfectly fair).
- **Reno events:**
  - Slow start: `cwnd += 1 MSS` per ACK (doubles per RTT) until `cwnd >= ssthresh`.
  - Congestion avoidance: `cwnd += MSS² / cwnd` per ACK (`+1 MSS` per RTT).
  - 3 duplicate ACKs: `ssthresh = cwnd / 2`, `cwnd = ssthresh + 3 MSS` (fast recovery).
  - Timeout: `ssthresh = cwnd / 2`, `cwnd = 1 MSS` (slow start).
- **Mathis steady-state Reno bound:** $\text{Throughput} \approx \frac{1.22 \cdot \text{MSS}}{\text{RTT} \cdot \sqrt{p}}$.
- **ECN bits:** IP `01`/`10` = ECT capable, `11` = CE (Congestion Experienced); TCP `ECE` echoes to sender, `CWR` confirms cut.
