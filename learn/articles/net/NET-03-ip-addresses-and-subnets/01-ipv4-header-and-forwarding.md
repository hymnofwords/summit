---
id: NET-03.01
title: "The IPv4 header, fragmentation and ICMP"
level: L1
hard: false
prereqs: ["NET-02.01"]
cues: ["IPv4 header", "RFC 791", "TTL", "IP fragmentation", "DF flag", "MF flag", "fragment offset", "PMTUD", "ICMP"]
---

Every packet crossing the IPv4 internet carries a header defined in **RFC 791** (1981). Despite its age, every field reflects a pragmatic trade-off between router speed, multi-link interoperability, and minimal state.

![IPv4 32-bit address split into network prefix, subnet bits, and host bits comparing CIDR /24 and /26](img/overview.svg)

### The 20-byte IPv4 header

```text
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|Version|  IHL  |   DSCP    |ECN|         Total Length          |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|         Identification        |Flags|     Fragment Offset     |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|  Time to Live |    Protocol   |        Header Checksum        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                       Source IP Address                       |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                    Destination IP Address                     |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                    Options (0..40 bytes, rare)                |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

| Field | Bits | Meaning |
|---|---|---|
| Version | 4 | Always `4` for IPv4 |
| IHL | 4 | Header length in 32-bit words (`5` = 20 bytes; max `15` = 60 bytes) |
| DSCP / ECN | 6 / 2 | QoS priority class / Explicit Congestion Notification ([[NET-06.04]]) |
| Total Length | 16 | Header + payload in bytes (max 65,535 bytes) |
| Identification | 16 | Groups fragments belonging to the same original datagram |
| Flags | 3 | Bit 0 reserved (`0`), **DF** (Don't Fragment), **MF** (More Fragments) |
| Fragment Offset | 13 | Position of this fragment's payload in **8-byte units** |
| Time to Live | 8 | Hop limit decremented by 1 per router; packet dropped at `0` |
| Protocol | 8 | Upper-layer protocol (`1`=ICMP, `6`=TCP, `17`=UDP, `47`=GRE, `89`=OSPF) |
| Header Checksum | 16 | One's-complement checksum covering **only the IP header** |

Because routers decrement TTL on every hop, they must also update the header checksum — efficiently done incrementally (RFC 1624) without re-summing the whole header. Notice IPv4 does **not** checksum the payload; TCP and UDP handle payload integrity end-to-end.

### IPv4 fragmentation worked example

Suppose a router receives a **4000-byte IPv4 datagram** (20-byte header + 3980-byte payload) destined for a link with **MTU = 1500 bytes** and `DF = 0`. Each fragment needs its own 20-byte header, leaving at most 1480 bytes of payload. Because **Fragment Offset counts in 8-byte blocks**, every non-final fragment's payload length must be a multiple of 8 ($1480 = 185 \times 8$, already divisible by 8!).

| Fragment | Total Len | Payload Bytes | Byte Range | `MF` | Offset (`bytes / 8`) |
|---|---|---|---|---|---|
| 1 | 1500 | 1480 | 0–1479 | `1` | `0` |
| 2 | 1500 | 1480 | 1480–2959 | `1` | `185` |
| 3 | 1040 | 1020 | 2960–3979 | `0` | `370` |

Verify: $1480 + 1480 + 1020 = 3980$ bytes. Note that **only the final destination reassembles fragments** — intermediate routers never reassemble, because fragments may take different paths.

> [!watch] Why modern networks avoid IP fragmentation
> If *any single* fragment is lost, the receiver must discard the *entire* datagram and retransmit it all (amplifying packet loss). Worse, fragments beyond the first lack the TCP/UDP port header, breaking stateless firewalls and ECMP hashing. Most TCP stacks therefore set **`DF = 1`** and use **Path MTU Discovery (PMTUD)**.

### ICMP and Path MTU Discovery

**ICMP (Internet Control Message Protocol, Protocol `1`, RFC 792)** rides inside IPv4 to report errors and run diagnostics. Key message types:

| Type | Code | Name & role |
|---|---|---|
| 0 | 0 | Echo Reply (`ping` response) |
| 3 | 0 / 1 | Destination Unreachable (network / host unreachable) |
| 3 | 3 | Port Unreachable (e.g., UDP packet sent to closed port) |
| 3 | 4 | **Fragmentation Needed and DF set** (carries next-hop MTU) |
| 8 | 0 | Echo Request (`ping`) |
| 11 | 0 | Time Exceeded (`TTL == 0`, powers `traceroute`) |

Under **PMTUD**, a sender transmits packets with `DF = 1`. When a router hits a narrower link (say MTU 1420), it drops the packet and returns **ICMP Type 3 Code 4** stating `next-hop MTU = 1420`. The sender caches 1420 and shrinks its TCP MSS accordingly (`1420 - 20 IP - 20 TCP = 1380`). If an overzealous firewall blocks ICMP Type 3 Code 4, the sender never learns why big packets vanish — a **PMTU black hole**.

<details class="answer">
<summary>Check: If a link has MTU 1000 bytes, what is the largest payload each non-final IPv4 fragment (20-byte header) can carry?</summary>

Subtracting the 20-byte IP header leaves 980 bytes. However, non-final fragment payloads must be multiples of 8 bytes because Fragment Offset is encoded in 8-byte units: $\lfloor 980 / 8 \rfloor \times 8 = 122 \times 8 = 976$ bytes (total fragment length 996 bytes).
</details>
