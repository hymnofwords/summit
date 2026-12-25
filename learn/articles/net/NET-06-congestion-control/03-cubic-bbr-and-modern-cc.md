---
id: NET-06.03
title: "CUBIC, BBR and modern congestion control"
level: L3
hard: true
prereqs: ["NET-06.02"]
cues: ["CUBIC", "RFC 9438", "BBR", "BtlBw", "RTprop", "pacing", "high-BDP", "loss-based vs model-based", "ProbeBW", "ProbeRTT"]
---

TCP Reno's linear `+1 MSS/RTT` climb breaks down catastrophically on modern gigabit WAN links. Two major replacements dominate the internet today: **CUBIC** (default in Linux, macOS, and Windows) and **BBR** (developed by Google for YouTube/QUIC and widely deployed on servers).

### CUBIC (RFC 9438): time-based cubic growth

CUBIC replaces Reno's RTT-dependent linear ramp with a **cubic function of elapsed time $t$** since the last congestion event:

$$W_{\text{cubic}}(t) = C(t - K)^3 + W_{\max}, \quad \text{where } K = \sqrt[3]{\frac{W_{\max}(1 - \beta)}{C}}$$

Standard constants: multiplicative decrease factor $\beta = 0.7$ (cuts only **30%**, gentler than Reno's 50%) and scaling constant $C = 0.4$.

Watch the shape of that curve:
1. **Fast concave climb:** Immediately after cutting from $W_{\max}$ to $0.7 W_{\max}$, the curve rises *rapidly* to reclaim lost bandwidth.
2. **Gentle plateau around $W_{\max}$:** Near time $t = K$, slope flattens out near zero — probing carefully right around the last known capacity!
3. **Accelerating convex probe:** If no loss occurs past $K$, the cubic slope accelerates upward again to discover newly freed bandwidth.

Because $W_{\text{cubic}}(t)$ depends on wall-clock time $t$ rather than ACK arrival speed, CUBIC drastically reduces Reno's **RTT unfairness** and scales smoothly to 10–100 Gbps long-haul links while staying Reno-friendly on low-BDP paths.

### BBR: model-based congestion control

Both Reno and CUBIC are **loss-based**: they deliberately push queues until **packets drop**, guaranteeing full buffers (high latency) on deep-buffered links and collapsing on wireless links with random non-congestion loss.

**BBR (Bottleneck Bandwidth and Round-trip Propagation time)** builds an explicit physical model of the path using two continuously measured parameters:
- **`BtlBw`:** Maximum delivery rate observed over a recent windowed interval (e.g. 6–10 RTTs).
- **`RTprop`:** Minimum round-trip time observed over a longer window (e.g. 10 seconds), approximating true unloaded propagation delay.

BBR operates directly at **Kleinrock's optimal point** (`pacing_rate = BtlBw`, `inflight ≈ 2 × BDP`) — **keeping router queues near empty** while achieving full throughput!

### BBR's four operating states

```text
  Startup ---> Drain ---> ProbeBW (steady state cycle) <---> ProbeRTT
```

1. **Startup:** Exponentially ramps sending rate (gain `~2.89×`) until delivery rate stops growing, discovering `BtlBw` fast.
2. **Drain:** Briefly paces slower (`< 1×`) to drain the small queue created during Startup.
3. **ProbeBW:** Spends most of its life here, cycling pacing gain gently (e.g., `1.25×` for 1 RTT to probe for more bandwidth, `0.75×` to drain, then `1.0×` steady pacing for 6 RTTs).
4. **ProbeRTT:** Every ~10 s if `RTprop` hasn't refreshed, briefly cuts inflight data to a tiny floor (4 packets in BBRv1) for ~200 ms so queues drain completely and a clean unloaded `RTprop` is sampled.

> [!watch] BBRv1 vs BBRv2/v3 trade-offs
> Classic BBRv1 ignored packet loss completely, which made it unfairly bully CUBIC flows in shallow buffers and suffer high retransmission rates when sharing tight links. **BBRv2 and BBRv3** incorporate ECN and packet-loss bounds into their inflight caps, restoring fairness alongside CUBIC while keeping latency dramatically lower than loss-based algorithms.

<details class="answer">
<summary>Check: Why does BBR perform far better than CUBIC on a lossy cellular link with 2% random radio drops?</summary>

CUBIC interprets every dropped packet as congestion and repeatedly shrinks `cwnd` by 30%, keeping the link underutilized. BBR paces according to measured *delivery rate* (`BtlBw`) and *minimum RTT* (`RTprop`), recognizing that capacity hasn't shrunk and keeping throughput high.
</details>
