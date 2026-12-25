---
id: NET-07.03
title: "DNS wire format, EDNS0 and encrypted transports"
level: L2
hard: false
prereqs: ["NET-07.01", "NET-05.01"]
cues: ["DNS header", "RFC 1035", "label compression", "EDNS0", "TC flag", "TCP fallback", "DoT", "DoH", "DoQ"]
---

To fit queries and responses inside tiny UDP packets, **RFC 1035** packs DNS messages into a compact binary format with clever pointer compression.

### The 12-byte DNS header

```text
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|              ID               |QR|   Opcode  |AA|TC|RD|RA| Z|RC|
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|           QDCOUNT             |           ANCOUNT             |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|           NSCOUNT             |           ARCOUNT             |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

- **ID (16 bits):** Client-chosen transaction ID echoed in the response so UDP replies match queries.
- **Flags:** `QR` (`0` query / `1` response), `AA` (Authoritative Answer), **`TC` (Truncated)**, `RD` (Recursion Desired), `RA` (Recursion Available), and 4-bit `RCODE` (`0` NOERROR, `2` SERVFAIL, `3` NXDOMAIN, `5` REFUSED).
- **Section counts:** Number of records in **Question** (`QD`), **Answer** (`AN`), **Authority** (`NS`), and **Additional** (`AR`) sections.

### Label encoding and compression pointers

Names are encoded as length-prefixed labels terminated by a zero byte — `www.example.com` becomes:
`[03] "www" [07] "example" [03] "com" [00]`

Because the same domain appears repeatedly inside answers and authority sections, RFC 1035 supports **compression pointers**: if the top two bits of a length byte are **`11`** (`>= 0xC0`), the remaining **14 bits** are a byte offset earlier in the DNS message! For example, `0xC0 0x0C` jumps straight back to offset `12` (the start of the Question name), saving ~17 bytes per repeat.

```python
import struct

def encode_dns_query(qname: str, qtype: int = 1, txid: int = 0x1234) -> bytes:
    # Header: ID, flags=0x0100 (RD=1), QDCOUNT=1, AN=0, NS=0, AR=0
    header = struct.pack("!HHHHHH", txid, 0x0100, 1, 0, 0, 0)
    labels = b"".join(bytes([len(p)]) + p.encode("ascii") for p in qname.strip(".").split("."))
    return header + labels + b"\x00" + struct.pack("!HH", qtype, 1)  # QCLASS=IN (1)

print(encode_dns_query("example.com").hex())
```

### The 512-byte limit, EDNS0 and TCP fallback

Classic UDP DNS caps payloads at **512 bytes** (historically the safe non-fragmented IPv4 minimum). If a response exceeds 512 bytes, the server truncates it and sets **`TC = 1`**, prompting the client to **retry over TCP port `53`**.

Modern DNSSEC keys, IPv6 records, and large TXT policies routinely exceed 512 bytes. **EDNS0 (RFC 6891)** attaches a pseudo-`OPT` record in the Additional section advertising a larger UDP buffer (commonly **1232 bytes** today to avoid IPv4/IPv6 fragmentation). TCP port `53` remains mandatory for zone transfers (`AXFR`) and oversized replies.

### Encrypted DNS: DoT, DoH and DoQ

Plain DNS exposes every hostname a user visits to ISPs, coffee-shop Wi-Fi operators, and on-path eavesdroppers. Three encrypted transports wrap standard DNS messages:

| Transport | Underlying protocol | Port | Key trade-off |
|---|---|---|---|
| **DoT** (RFC 7858) | DNS over TLS | TCP `853` | Dedicated port; easy for admins to monitor/block |
| **DoH** (RFC 8484) | DNS over HTTPS | TCP/UDP `443` | Blends into web traffic; hard for networks to filter |
| **DoQ** (RFC 9250) | DNS over QUIC | UDP `853` | 0/1-RTT setup, no TCP HoL blocking |

Note that encrypting DNS hides queries *in transit*, while the **recursive resolver itself** still sees every domain you look up — and websites still leak names in plaintext **TLS SNI** (unless Encrypted ClientHello, ECH, is enabled).

<details class="answer">
<summary>Check: Why is the recommended EDNS0 UDP payload size 1232 bytes instead of 4096 bytes?</summary>

IPv6 requires a minimum link MTU of 1280 bytes. Subtracting the 40-byte IPv6 header and 8-byte UDP header leaves **1232 bytes** — preventing IP fragmentation and avoiding firewalls that silently drop fragmented UDP replies.
</details>
