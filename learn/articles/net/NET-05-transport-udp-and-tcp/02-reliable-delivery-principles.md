---
id: NET-05.02
title: "Principles of reliable delivery: stop-and-wait, GBN and SR"
level: L2
hard: false
prereqs: ["NET-05.01"]
cues: ["reliable data transfer", "stop-and-wait", "Go-Back-N", "Selective Repeat", "sliding window", "ARQ", "sequence number wrap", "utilization"]
---

How do you build a **reliable, ordered channel** on top of IP, which can drop, corrupt, duplicate, or reorder any packet? Every transport protocol (TCP, QUIC, SCTP, HDLC) relies on the same three building blocks: **checksums** (detect corruption), **sequence numbers + ACKs** (detect loss/duplicates and restore order), and **retransmission timers** (recover from silence).

### Stop-and-Wait and why pipelining is mandatory

In **Stop-and-Wait (rdt3.0)**, the sender transmits 1 packet (with alternating 1-bit sequence number `0` or `1`) and **waits for its ACK** before sending the next.

Calculate link utilization on a **1 Gbps** transcontinental link (`RTT = 30 ms`, packet size `L = 1500 B = 12,000 bits`):
- Transmission time: $T_{\text{trans}} = L / R = 12{,}000 / 10^9 = 12\text{ }\mu\text{s} = 0.012\text{ ms}$.
- Utilization:
$$U = \frac{T_{\text{trans}}}{\text{RTT} + T_{\text{trans}}} = \frac{0.012}{30.012} \approx 0.0004 = \mathbf{0.04\%!}$$

The sender stays idle **99.96%** of the time! Fixing this requires **pipelining**: keeping up to $W$ unacknowledged packets in flight simultaneously, raising utilization to $\min(1, W \cdot T_{\text{trans}} / (\text{RTT} + T_{\text{trans}}))$.

### Go-Back-N (GBN) vs Selective Repeat (SR)

Both pipelined protocols slide a window of size $W$ across sequence space `[0, 2^k - 1]`:

| Feature | Go-Back-N (GBN) | Selective Repeat (SR) |
|---|---|---|
| Sender window $W_s$ | Up to $2^k - 1$ | Up to $2^{k-1}$ |
| Receiver window $W_r$ | **1** (discards out-of-order!) | $W_s$ (buffers out-of-order!) |
| ACK type | **Cumulative** (`ACK n` means "all up to `n` received") | **Individual** (`ACK n` confirms only packet `n`) |
| Timers at sender | **1 timer** (oldest unACKed packet) | 1 logical timer per in-flight packet |
| On single packet loss | Retransmits lost packet **plus all subsequent sent packets** | Retransmits **only the lost packet** |
| Max window bound | $W_s \le 2^k - 1$ | $W_s + W_r \le 2^k$ |

### Why sequence space bounds matter (wrap-around ambiguity)

Suppose we use $k = 2$ bits of sequence numbers (`0, 1, 2, 3`).

- In **Go-Back-N** with $W_s = 4$ (violating $2^k - 1 = 3$): Sender sends `0, 1, 2, 3`. Receiver accepts all 4, advances expected to `0`, and sends ACKs — **all 4 ACKs are lost**. Sender times out and retransmits `0`. Receiver cannot tell whether `0` is a **retransmission** of old `0` or a **brand-new** packet `0`! Setting $W_s \le 2^k - 1$ guarantees old and new sequence ranges never overlap.
- In **Selective Repeat** with $W_s = W_r = 3$ (violating $W_s + W_r \le 4$): Sender sends `0, 1, 2`. Receiver accepts them and slides its window forward to `[3, 0, 1]`. If all ACKs are lost, sender times out and resends `0` — which sits *right inside* the receiver's new window `[3, 0, 1]` and gets falsely accepted as a brand-new packet! Keeping $W_s + W_r \le 2^k$ (usually $W_s = W_r \le 2^{k-1}$) prevents this bug completely.

> [!picture] Real-world TCP is a hybrid
> TCP combines **cumulative ACKs** (cheap, resilient to lost ACKs) with **receiver out-of-order buffering** (avoiding discarding valid data), plus **SACK (Selective Acknowledgements)** options so the sender retransmits *only* the missing holes — getting the best of both GBN and SR!

<details class="answer">
<summary>Check: To achieve full utilization on a 100 Mbps link with 40 ms RTT and 1250-byte packets, what minimum window size $W$ is needed?</summary>

$T_{\text{trans}} = (1250 \times 8) / 10^8 = 100\text{ }\mu\text{s} = 0.1\text{ ms}$. Required packets in flight: $W = (\text{RTT} + T_{\text{trans}}) / T_{\text{trans}} = 40.1 / 0.1 = \mathbf{401\text{ packets}}$ (about 500 KB in flight — the Bandwidth-Delay Product).
</details>
