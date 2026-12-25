---
id: DIS-04.01
title: "Physical clocks, NTP, leap seconds and TrueTime"
level: L1
hard: false
prereqs: ["DIS-03.01"]
cues: ["physical clock", "quartz drift", "NTP", "RFC 5905", "monotonic clock", "leap second", "leap smear", "TrueTime", "Spanner", "commit wait"]
---

Every server motherboard measures time with a tiny **quartz crystal oscillator** — cheap, noisy, and surprisingly sensitive to temperature. Typical quartz drift is **10–100 parts per million (ppm)**, losing or gaining roughly **1 to 8 seconds per day** without external sync!

![Lamport logical clocks and happens-before message arrows across three processes P1, P2, and P3](img/overview.svg)

### Time-of-day vs monotonic clocks

Every OS exposes **two completely different clocks**:
- **Time-of-day (wall) clock (`CLOCK_REALTIME`):** Reports UTC calendar time. NTP continuously slews it, and big corrections (or leap seconds!) can **jump it forward OR backward**! Never use it to time durations or TTLs.
- **Monotonic clock (`CLOCK_MONOTONIC`):** Guaranteed never to move backward (counts steady ticks since boot). Its absolute value is meaningless across machines, making it perfect for **timeouts, backoff, and latency measurements**.

### NTP (Network Time Protocol, UDP 123)

NTP organizes servers into **strata**: Stratum 0 (atomic clocks / GPS receivers) → Stratum 1 (directly attached servers) → Stratum 2/3 (client pools). To estimate offset despite network delay, a client records four timestamps across one exchange:

```text
Client (local clock)                NTP Server (true UTC)
  t1 (send request)  -------------> t2 (receive request)
  t4 (recv reply)    <------------- t3 (send reply)
```

Assuming roughly symmetric one-way path delays:
- **Round-trip network delay:** $\delta = (t_4 - t_1) - (t_3 - t_2)$
- **Estimated clock offset** (add to client clock to match server):
  $$\theta = \frac{(t_2 - t_1) + (t_3 - t_4)}{2}$$

Notice the fundamental bound: because one-way delay could lie anywhere in $[0, \delta]$, **true offset error is bounded by $\pm \delta/2$** under asymmetric routing! **Marzullo's algorithm** intersects multiple servers' uncertainty intervals to reject outlier ("falseticker") servers. Over the public internet, NTP typically holds clocks within **1–50 ms** (tighter inside LANs; PTP IEEE 1588 achieves **microseconds** with NIC hardware timestamping).

### Leap seconds and leap smearing

Earth's rotation slows unevenly, so **UTC** occasionally inserts a **leap second** (`23:59:59 → 23:59:60 → 00:00:00`). Classic Unix clocks replay `23:59:59` twice, causing famous outages in schedulers, databases, and JVM spinloops. Major clouds (Google, AWS) apply **leap smearing**: spreading that 1 extra second smoothly across 12–24 hours by slowing clock ticks by ~0.001%, keeping timestamps strictly monotonic.

### TrueTime (Google Spanner): embracing uncertainty

Ordinary APIs return a single lie (`now() -> 12:00:00.123`). Google Spanner's **TrueTime** API explicitly admits clock uncertainty by returning an **interval**:
`TT.now() -> [earliest, latest]` where real physical time is guaranteed to lie inside the bracket (`ε = (latest - earliest) / 2`, typically **1–7 ms** via redundant **GPS + rubidium atomic clocks** in every data centre!).

To guarantee **external consistency (strict serializability)**:
1. Pick commit timestamp `s = TT.now().latest`.
2. **Commit wait:** Literally sleep until `TT.after(s)` is true (waiting out $\sim 2\epsilon$, just a few ms) *before* releasing locks or reporting success to the client!

Any subsequent transaction anywhere on Earth reads `TT.now().earliest > s`, guaranteeing its timestamp is strictly greater — **turning clock physics into a mathematical ordering guarantee!**

<details class="answer">
<summary>Check: An NTP exchange records `t1 = 100.000`, `t2 = 100.040`, `t3 = 100.044`, `t4 = 100.020`. What are $\delta$ and $\theta$?</summary>

- $\delta = (100.020 - 100.000) - (100.044 - 100.040) = 0.020 - 0.004 = \mathbf{0.016\text{ s (16 ms)}}$.
- $\theta = \frac{(0.040) + (0.024)}{2} = \mathbf{+0.032\text{ s (+32 ms)}}$ (client clock is running 32 ms behind the server!).
</details>
