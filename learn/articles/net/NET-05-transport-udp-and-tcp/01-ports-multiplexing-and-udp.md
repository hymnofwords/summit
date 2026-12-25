---
id: NET-05.01
title: "Ports, multiplexing and UDP"
level: L1
hard: false
prereqs: ["NET-03.01"]
cues: ["UDP", "RFC 768", "port number", "multiplexing", "demultiplexing", "4-tuple", "pseudo-header", "ephemeral port"]
---

Multiple programs on a single host — a browser, a DNS resolver, an SSH terminal, a game — share one IP address simultaneously. The transport layer performs **multiplexing** (gathering data from many sockets onto IP) and **demultiplexing** (delivering each arriving packet to the exact right socket) using **16-bit port numbers** (`0`–`65535`).

![TCP 3-way handshake SYN, SYN-ACK, ACK and 4-way FIN teardown sequence diagram with connection states](img/overview.svg)

### Port ranges and demultiplexing tuples

IANA divides the 65,536 port numbers into three bands:
- **0–1023 (Well-known):** System services (`22` SSH, `53` DNS, `80` HTTP, `443` HTTPS, `123` NTP). On Unix, binding below 1024 normally requires elevated privileges.
- **1024–49151 (Registered):** Applications (`3306` MySQL, `5432` PostgreSQL, `6379` Redis).
- **49152–65535 (Dynamic / ephemeral):** Automatically assigned temporary client source ports (Linux defaults to `32768–60999`).

Crucially, **UDP and TCP identify sockets differently**:
- **UDP demultiplexes by 2-tuple** `(dst IP, dst port)`: two different clients sending packets to server port `53` both land in the *same* UDP server socket (the app inspects each packet's sender address to reply).
- **TCP demultiplexes by 4-tuple** `(src IP, src port, dst IP, dst port)`: every client connection gets its own dedicated socket even though all share server port `443`.

### UDP header format (RFC 768)

**UDP (User Datagram Protocol, IP Protocol `17`)** is the thinnest possible wrapper over IP — just **8 bytes**:

```text
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|          Source Port          |       Destination Port        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|            Length             |           Checksum            |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                     Payload (datagram bytes)                  |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

- **Length (16 bits):** Header + payload in bytes (minimum `8`, maximum `65,535`; practical IPv4 payload max `65,507` after 20-byte IP + 8-byte UDP).
- **Checksum (16 bits):** One's-complement sum computed over a **pseudo-header** (src IP, dst IP, zero, protocol `17`, UDP length) plus the UDP header and payload. Why include IP fields in a layer-4 checksum? To catch misrouted packets whose IP header was corrupted in transit! Optional (`0x0000`) in IPv4, **mandatory in IPv6**.

### Message boundaries and when to choose UDP

UDP preserves **datagram boundaries**: one `sendto(200 bytes)` yields either one `recvfrom()` of all 200 bytes, or nothing at all (dropped). It offers **no** handshake, **no** retransmission, **no** ordering, **no** flow control, and **no** congestion control.

Why do critical protocols still pick UDP?
1. **Low latency, short request-reply:** DNS queries and NTP time sync finish in 1 RTT with zero handshake overhead.
2. **Timeliness over completeness:** Real-time voice/video (RTP/WebRTC) and fast-paced games prefer dropping a stale frame rather than stalling behind a retransmission.
3. **Custom transport innovation:** **QUIC** ([[NET-05.05]]) builds a superior encrypted, multiplexed reliable transport *inside user space over UDP*, bypassing decades of ossified OS kernels and NAT middleboxes that drop unknown IP protocol numbers.
4. **Broadcast and multicast:** Only connectionless UDP supports one-to-many delivery (DHCP, mDNS, IPTV).

<details class="answer">
<summary>Check: Suppose a single-threaded DNS server listens on UDP port 53 and receives packets from two clients at `10.0.0.1:50000` and `10.0.0.2:50000`. How many server sockets handle them?</summary>

**One** socket. UDP demultiplexes strictly by `(dst IP, dst port)`, so both datagrams enter the single socket bound to port `53`. Each `recvfrom()` call returns the sender's `(ip, port)` so the server knows where to send each reply.
</details>
