---
id: NET-05.05
title: "Head-of-line blocking and QUIC"
level: L3
hard: false
prereqs: ["NET-05.03", "NET-05.04"]
cues: ["head-of-line blocking", "QUIC", "RFC 9000", "HTTP/3", "0-RTT", "connection migration", "Connection ID", "middlebox ossification"]
---

TCP has served the internet brilliantly for forty years, yet two fundamental architectural limits make it struggle on modern mobile and multiplexed web workloads. **QUIC (RFC 9000)** solves both by rebuilding transport semantics cleanly on top of **UDP**.

### TCP head-of-line (HoL) blocking

Suppose a browser multiplexes three independent resources — `style.css` (stream 1), `app.js` (stream 2), and `logo.png` (stream 3) — inside **one TCP connection** (as HTTP/2 does). Because TCP presents a **single strictly ordered byte stream**, its kernel *cannot* expose bytes `500–999` until byte `499` arrives intact.

If one packet carrying bytes for `style.css` drops in transit, packets carrying complete data for `app.js` and `logo.png` sit trapped inside the OS receive buffer until the missing packet is retransmitted one RTT later. Under modest packet loss (2–5% on congested cellular networks), multiplexed HTTP/2 over TCP can perform *worse* than opening multiple separate TCP connections!

### Why not just evolve TCP? (Middlebox ossification)

Firewalls, corporate NATs, and carrier gateways inspect and rewrite TCP headers. Over decades, these **middleboxes ossified** the TCP wire format: new TCP options or flags are routinely dropped, modified, or reset by deployed hardware. Upgrading TCP itself across the public internet proved painfully slow.

QUIC bypasses ossification by running inside **UDP** payloads and **encrypting almost the entire transport header** (packet numbers, ACK frames, stream IDs, flow-control frames) with **TLS 1.3** — leaving middleboxes unable to tamper with or ossify future extensions.

### Key innovations in QUIC (RFC 9000)

```text
Legacy stack:   HTTP/2 -> TLS 1.3 -> TCP -> IP          (separate handshakes, HoL)
QUIC stack:     HTTP/3 -> QUIC (streams + TLS 1.3) -> UDP -> IP
```

1. **Per-stream independence:** QUIC multiplexes many lightweight bidirectional and unidirectional **streams** inside one connection. Each stream has its own byte offsets and flow-control window, so a dropped packet only stalls the specific stream(s) carried in that packet — **zero cross-stream HoL blocking**.
2. **Integrated 1-RTT / 0-RTT handshake:** Combining transport setup and TLS 1.3 key exchange cuts cold connection latency from `2–3 RTT` (TCP + TLS) down to **`1 RTT`** — and **`0 RTT`** on resumed connections (with replay-attack caveats requiring idempotent requests!).
3. **Connection migration:** TCP ties connections rigidly to the 4-tuple `(src IP, src port, dst IP, dst port)`. Walk from Wi-Fi to 5G and your IP changes, killing every TCP socket. QUIC identifies connections with a cryptographic **64+ bit Connection ID (CID)**, letting sessions survive IP/NAT changes seamlessly.
4. **Monotonic packet numbers:** QUIC *never reuses* a packet number on retransmission! A brand-new packet number carries the retransmitted stream frame, permanently eliminating TCP's retransmission ambiguity and enabling far cleaner RTT and loss detection ([[NET-06]]).
5. **UDP amplification defense:** Before confirming the client's source IP, a QUIC server limits replies to **at most 3× the bytes received** so spoofed UDP packets cannot turn servers into DDoS amplifiers.

<details class="answer">
<summary>Check: Does QUIC eliminate head-of-line blocking *within* a single stream?</summary>

No. Within one individual stream, bytes are still delivered strictly in order, so a lost byte stalls later bytes *of that same stream*. What QUIC eliminates is **cross-stream** HoL blocking — unrelated streams continue delivering immediately.
</details>
