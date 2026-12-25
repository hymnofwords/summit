---
id: NET-02.05
title: "Wi-Fi (IEEE 802.11) and CSMA/CA"
level: L2
hard: false
prereqs: ["NET-02.01", "NET-02.04"]
cues: ["Wi-Fi", "802.11", "CSMA/CA", "hidden terminal", "exposed terminal", "RTS/CTS", "NAV", "SIFS", "DIFS", "WPA3", "OFDM"]
---

Wireless LANs (**IEEE 802.11**, branded Wi-Fi) cannot simply copy Ethernet's CSMA/CD. Two fundamental physics constraints break collision detection on radio:

1. **Self-deafness:** A transmitter's own radio signal is millions of times stronger than an incoming frame from across the room, drowning out any collision detection while sending.
2. **Incomplete visibility:** Radio attenuation creates **hidden** and **exposed** terminals where two stations cannot hear each other even though they interfere at a shared receiver.

### Hidden and exposed terminals

```text
Hidden terminal:     A ---> [ AP ] <--- C
   A and C are both in range of AP, but out of range of each other.
   Carrier sense at A thinks the channel is idle even while C transmits.

Exposed terminal:    A <--- B    C ---> D
   B wants to send to A while C sends to D.
   B hears C and unnecessarily defers, even though both transfers could succeed.
```

Because collisions cannot be detected mid-frame, Wi-Fi uses **CSMA/CA (Collision Avoidance)** with mandatory **positive link-layer acknowledgements (ACKs)**. If a sender does not receive an ACK after a short wait, it assumes a collision or radio fade happened and triggers binary exponential backoff.

### Interframe spaces and backoff mechanics

802.11 assigns different waiting intervals (**Interframe Spaces**) so control replies beat new data frames automatically:

- **SIFS (Short IFS, ~10–16 µs):** Shortest gap, reserved for immediate replies (`ACK`, `CTS`, fragment continuations). Nobody else can interrupt an ongoing exchange.
- **PIFS (PCF IFS):** SIFS + 1 slot time (used by centralized AP control frames).
- **DIFS (DCF IFS):** SIFS + 2 slot times (required before any station starts contending for a new data frame).

To transmit a data frame under the **Distributed Coordination Function (DCF)**:
1. Listen to the channel. If it stays idle for **DIFS**, transmit immediately (if no backoff is pending).
2. If busy, pick a random backoff counter $r \in [0, CW - 1]$ (initial contention window $CW_{\min} = 15$ or $31$).
3. Decrement $r$ by 1 for each idle slot time (after the channel stays free for DIFS). **Freeze** the counter whenever the channel becomes busy again, and resume once free.
4. When $r = 0$, transmit the frame. The receiver checks CRC and sends an `ACK` after **SIFS**.
5. If no `ACK` arrives, double the contention window (`CW = min(2 * (CW + 1) - 1, CW_max)`) and retry.

### RTS/CTS and virtual carrier sensing

To mitigate hidden terminals before sending a large payload, a station can send a tiny **RTS (Request to Send)** control frame containing the duration of the upcoming data+ACK exchange. The AP responds after SIFS with **CTS (Clear to Send)** echoing that duration.

Every nearby station that hears *either* RTS *or* CTS sets its **NAV (Network Allocation Vector)** — a countdown timer representing **virtual carrier sensing**. Even stations hidden from the sender hear the AP's CTS and remain silent until the data and ACK finish.

> [!picture] Why RTS/CTS pays off only for large frames
> RTS and CTS add two control frames plus two SIFS gaps per packet. If a collision happens on a tiny 60-byte packet, retransmitting the packet directly is cheaper than reserving airtime. On large 1500-byte frames in congested deployments, colliding on a tiny RTS frame instead of a full data frame saves substantial airtime.

### 802.11 frame format: why four MAC addresses?

Unlike Ethernet's two MAC addresses, an 802.11 data header contains **up to four** 6-byte address fields (`Address 1`–`Address 4`), controlled by two flag bits (`To DS` and `From DS`, where DS is the Distribution System connecting APs to wired Ethernet):

| `To DS` | `From DS` | Addr 1 (Receiver) | Addr 2 (Transmitter) | Addr 3 | Addr 4 |
|---|---|---|---|---|---|
| 0 | 0 | Dst STA | Src STA | BSSID | (unused) |
| 1 | 0 | BSSID (AP) | Src STA | Final Dst | (unused) |
| 0 | 1 | Final Dst STA | BSSID (AP) | Original Src | (unused) |
| 1 | 1 | Next AP | Sending AP | Final Dst | Original Src |

Wireless bridging (`1, 1`, called WDS) requires all four addresses so both radio hops *and* the original wired endpoints stay visible.

### Evolution of Wi-Fi PHY and security

Wi-Fi generations boost spectral efficiency primarily at the physical layer while keeping CSMA/CA compatible:

| Generation | IEEE Standard | Key innovations |
|---|---|---|
| Wi-Fi 4 | 802.11n | 2.4/5 GHz, MIMO, 40 MHz channels, frame aggregation (A-MPDU) |
| Wi-Fi 5 | 802.11ac | 5 GHz only, 256-QAM, MU-MIMO downlink, up to 160 MHz |
| Wi-Fi 6 / 6E | 802.11ax | **OFDMA** (splits channels into sub-carriers), BSS coloring, 6 GHz |
| Wi-Fi 7 | 802.11be | 320 MHz channels, 4096-QAM, Multi-Link Operation (MLO) |

**WPA2/WPA3** secures frames at layer 2 using AES-based authenticated encryption (**CCMP** or **GCMP**). **WPA3** replaces WPA2's vulnerable 4-way PSK handshake with **SAE (Simultaneous Authentication of Equals)** to block offline dictionary attacks and mandates Protected Management Frames (PMF) against spoofed deauthentication floods.

> [!watch] Airtime fairness and legacy devices
> Because every station shares the radio channel, a single distant client transmitting at 6 Mbps takes $50\times$ longer to send a 1500-byte frame than a nearby client at 300 Mbps — dragging everyone's throughput down to a crawl. **Frame aggregation (A-MPDU)** amortizes fixed preamble/DIFS/ACK overhead across multiple packets sent back-to-back in one transmission opportunity (**TXOP**).

<details class="answer">
<summary>Check: Why does Wi-Fi assign SIFS to ACKs and DIFS to new data frames?</summary>

Because `SIFS < DIFS`, a receiver always replies with an `ACK` before any contending station finishes waiting `DIFS` to begin a new transmission. This prevents unrelated stations from colliding with and aborting an already-received frame.
</details>
