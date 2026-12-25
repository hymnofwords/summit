---
id: NET-05.04
title: "Sliding window, flow control, SACK and RTT estimation"
level: L2
hard: true
prereqs: ["NET-05.03"]
cues: ["flow control", "rwnd", "zero window probe", "window scaling", "SACK", "RTT estimation", "Jacobson Karels", "SRTT", "RTTVAR", "RTO", "Karn's algorithm"]
---

Once a TCP connection enters `ESTABLISHED`, it must solve three continuous control problems: never overwhelm the receiver's memory (**flow control**), recover cleanly from out-of-order drops (**SACK**), and set retransmission timeouts that adapt to changing latency (**RTO**).

### Flow control and the receive window (`rwnd`)

Every TCP header advertises `rwnd` — the exact number of free bytes currently available in the receiver's socket buffer:

```text
rwnd = RcvBuffer - (LastByteRcvd - LastByteRead)
```

The sender enforces the hard invariant:

$$\text{LastByteSent} - \text{LastByteAcked} \le \min(\text{rwnd}, \text{cwnd})$$

where `rwnd` protects the **receiver** (flow control) and `cwnd` protects the **network** (congestion control, [[NET-06]]).

Two classic edge cases arise:
1. **Zero-window deadlock:** If the receiving app pauses reading, `rwnd` drops to `0` and the sender stops. When the app later drains data, the receiver sends a window-update ACK — **what if that ACK is lost?** Both sides would wait forever! So the sender periodically emits tiny 1-byte **zero-window probes (ZWP)** forcing the receiver to report its current `rwnd`.
2. **Silly window syndrome:** A tiny free space triggers 1-byte sends with 40 bytes of headers. Receivers avoid advertising tiny windows until a threshold frees up (Clark's solution), and senders wait to coalesce small writes (**Nagle's algorithm** — note its nasty interaction with delayed ACKs in [[NET-09.04]]!).

### Window Scaling (RFC 7323)

The 16-bit `Window` header field tops out at **65,535 bytes**. On a 1 Gbps path with 100 ms RTT, the Bandwidth-Delay Product is $10^9 \times 0.1 / 8 = 12.5\text{ MB}$ — so a 64 KB window wastes **99.5% of the link**! During the `SYN`/`SYN-ACK` handshake, both sides negotiate a **Window Scale shift count** $s \in [0, 14]$, multiplying the advertised `Window` by $2^s$ (allowing windows up to **1 GiB**).

### Selective Acknowledgements (SACK)

Cumulative ACKs alone tell a sender *only* the first missing hole. With **SACK (RFC 2018)**, the receiver attaches up to 3–4 `(left_edge, right_edge)` blocks inside TCP options describing *contiguous out-of-order byte ranges already buffered*. For example, receiving `0–999` and `2000–2999` triggers `ACK=1000, SACK=[2000, 3000)`. The sender knows to retransmit *only* `1000–1999`, avoiding redundant re-sends during burst losses.

### Adaptive RTT estimation (Jacobson/Karels, RFC 6298)

Set `RTO` too low and healthy packets get retransmitted spuriously; set it too high and real losses stall the connection. TCP tracks both a smoothed mean **`SRTT`** and a deviation **`RTTVAR`** using exponential weighted moving averages (`α = 1/8`, `β = 1/4`):

```python
class TcpRttEstimator:
    def __init__(self, clock_granularity=0.001):
        self.srtt = None
        self.rttvar = None
        self.g = clock_granularity
        self.rto = 1.0  # RFC 6298 initial RTO = 1 s

    def update(self, sample_rtt: float):
        if self.srtt is None:
            self.srtt = sample_rtt
            self.rttvar = sample_rtt / 2.0
        else:
            alpha, beta = 1/8, 1/4
            self.rttvar = (1 - beta) * self.rttvar + beta * abs(self.srtt - sample_rtt)
            self.srtt = (1 - alpha) * self.srtt + alpha * sample_rtt
        self.rto = max(1.0, self.srtt + max(self.g, 4 * self.rttvar))  # Linux min is ~0.2 s
        return self.rto
```

Every time a timeout actually fires without an ACK, TCP **doubles `RTO`** (exponential backoff) to prevent aggravating congestion.

> [!why] Karn's algorithm: handling retransmission ambiguity
> Suppose a sender sends segment `S`, times out, retransmits `S`, and then receives an ACK for `S`. Did that ACK match the *original* transmission (meaning RTT was just slightly above RTO) or the *retransmission* (meaning RTT was very short)? Sampling it either way corrupts `SRTT`. **Karn's algorithm** enforces a simple rule: **ignore RTT samples from any retransmitted segment**, unless TCP **Timestamps (RFC 7323)** explicitly echo which transmission produced the ACK.

<details class="answer">
<summary>Check: Suppose `SRTT = 100 ms`, `RTTVAR = 10 ms`, and a new spike sample `R = 220 ms` arrives (with `G = 1 ms`). Ignoring minimum clamp, what are the new `RTTVAR`, `SRTT`, and `RTO`?</summary>

- `RTTVAR = 0.75 * 10 + 0.25 * |100 - 220| = 7.5 + 30 = 37.5 ms`
- `SRTT = 0.875 * 100 + 0.125 * 220 = 87.5 + 27.5 = 115.0 ms`
- `RTO = 115.0 + 4 * 37.5 = 265.0 ms`
Notice how `4 * RTTVAR` jumps quickly to cushion against jitter!
</details>
