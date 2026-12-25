---
id: NET-05.03
title: "The TCP header, handshake and state machine"
level: L2
hard: false
prereqs: ["NET-05.02"]
cues: ["TCP header", "RFC 9293", "three-way handshake", "ISN", "four-way teardown", "TIME_WAIT", "CLOSE_WAIT", "MSL", "SYN flood", "RST"]
---

**TCP (Transmission Control Protocol, RFC 9293, IP Protocol `6`)** provides a reliable, ordered, full-duplex **byte stream** between two endpoints. Every byte in each direction carries a 32-bit sequence number.

### The 20-byte TCP header

```text
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|          Source Port          |       Destination Port        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                        Sequence Number                        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                    Acknowledgment Number                      |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|  Data |       |C|E|U|A|P|R|S|F|                               |
| Offset| Rsrvd |W|C|R|C|S|S|Y|I|            Window             |
|       |       |R|E|G|K|H|T|N|N|                               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|           Checksum            |         Urgent Pointer        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                    Options (0..40 bytes)                      |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

- **Sequence Number (32 bits):** Byte offset of the *first* payload byte in this segment.
- **Acknowledgment Number (32 bits):** The **next byte expected** (cumulative ACK — all bytes strictly below `ack` arrived intact).
- **Data Offset (4 bits):** Header length in 32-bit words (`5` = 20 B; max `15` = 60 B).
- **Control flags:** `SYN` (synchronize ISN), `ACK` (ack field valid), `FIN` (no more data from sender), `RST` (abort immediately), `PSH` (deliver buffered bytes promptly), `ECE`/`CWR` (ECN congestion signaling), `URG` (rarely used).
- **Window (16 bits):** Advertised receive buffer space (`rwnd`), scaled left by the Window Scale option negotiated during handshake.
- **Common options:** `MSS` (max segment payload, typically 1460 B on Ethernet), `Window Scale` (up to `2^14`), `SACK Permitted` / `SACK`, and `Timestamps` (RTT measurement + PAWS wrap protection).

### Three-way handshake (opening a connection)

Why 3 packets instead of 2? Both sides must agree on their **cryptographically random Initial Sequence Numbers (ISNs)** (preventing old delayed segments and spoofing attacks) and confirm bidirectional reachability:

```text
Client (CLOSED)                         Server (LISTEN)
   |--- SYN, seq=x ------------------------>|   (Client: SYN_SENT)
   |<-- SYN+ACK, seq=y, ack=x+1 ------------|   (Server: SYN_RCVD)
   |--- ACK, seq=x+1, ack=y+1 ------------->|   (Both: ESTABLISHED)
```

Notice the accounting rule: **`SYN` and `FIN` each consume 1 sequence number** (even with zero payload); pure **`ACK` consumes 0**.

> [!watch] SYN flood DoS and SYN cookies
> Each arriving `SYN` normally allocates kernel memory in `SYN_RCVD`. Attackers flood spoofed `SYN`s to exhaust the backlog queue. **SYN cookies** eliminate state during the handshake by cryptographically encoding the `MSS` and timestamp directly into the server's chosen ISN `y`, allocating socket memory only when the valid final `ACK` returns.

### Four-way teardown and `TIME_WAIT`

Because TCP is full-duplex, each direction closes independently (**half-close** is legal):

```text
Active Closer (A)                       Passive Closer (B)
   |--- FIN, seq=u ------------------------>|   A: FIN_WAIT_1, B: CLOSE_WAIT
   |<-- ACK, ack=u+1 -----------------------|   A: FIN_WAIT_2
   |    (B finishes sending remaining data) |
   |<-- FIN, seq=v -------------------------|   B: LAST_ACK
   |--- ACK, ack=v+1 ---------------------->|   A: TIME_WAIT,  B: CLOSED
   |    (A waits 2 * MSL, then CLOSED)      |
```

Why must the **active closer** linger in **`TIME_WAIT`** for **$2 \times \text{MSL}$** (Maximum Segment Lifetime, commonly 60 s on Linux)?
1. **Reliable final ACK:** If `A`'s final `ACK` is lost, `B` retransmits `FIN`. While in `TIME_WAIT`, `A` can re-send the `ACK` instead of issuing an ugly `RST`.
2. **Drain stale packets:** Ensures delayed duplicate segments from the closed connection expire in the network before a new connection reuses the exact same 4-tuple.

### Key TCP states at a glance

| State | Meaning |
|---|---|
| `LISTEN` | Server socket passively awaiting `SYN` |
| `SYN_SENT` / `SYN_RCVD` | Handshake in progress |
| `ESTABLISHED` | Data flowing normally in both directions |
| `FIN_WAIT_1` / `FIN_WAIT_2` | Local side sent `FIN`, waiting for peer's `FIN` |
| `CLOSE_WAIT` | Peer sent `FIN`; **waiting for local app to call `close()`** |
| `TIME_WAIT` | Active closer waiting `2 × MSL` after final `ACK` |
| `CLOSED` | No state allocated |

<details class="answer">
<summary>Check: Client sends `SYN` with `seq=1000`. Server replies `SYN+ACK` with `seq=5000, ack=1001`. Client sends `ACK` (`ack=5001`) followed by 200 bytes of HTTP GET. What are `seq` and `ack` of the server's ACK?</summary>

Client's 200-byte payload occupies bytes `1001..1200`, so the next byte expected from the client is **`1201`**. Server's `ACK` has **`seq=5001, ack=1201`**.
</details>
