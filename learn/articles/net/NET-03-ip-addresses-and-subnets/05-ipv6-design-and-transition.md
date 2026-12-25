---
id: NET-03.05
title: "IPv6 design, addressing and transition"
level: L2
hard: false
prereqs: ["NET-03.01", "NET-03.02"]
cues: ["IPv6", "RFC 8200", "SLAAC", "NDP", "EUI-64", "privacy extensions", "dual stack", "NAT64", "address compression"]
---

IPv4's 32-bit address space ($4.3 \times 10^9$) was exhausted by regional registries in the 2010s. **IPv6 (RFC 8200)** increases address width to **128 bits** ($3.4 \times 10^{38}$ addresses — enough for billions of addresses per square millimetre of Earth) while streamlining packet processing for high-speed routers.

### Notation and compression rules

An IPv6 address consists of **eight 16-bit groups** written in lowercase hex separated by colons:

`2001:0db8:0000:0000:0000:ff00:0042:8329`

Two rules shorten it unambiguously (RFC 5952):
1. Drop **leading zeros** within each 16-bit group (`0db8` → `db8`, `0000` → `0`).
2. Replace **one** longest contiguous run of all-zero groups with `::` (**only once** per address, or expansion becomes ambiguous).

Result: `2001:db8::ff00:42:8329`.
Similarly, `0000:0000:0000:0000:0000:0000:0000:0001` compresses to `::1` (loopback).

### The simplified 40-byte IPv6 header

```text
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|Version| Traffic Class |           Flow Label                  |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|         Payload Length        |  Next Header  |   Hop Limit   |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                               |
+                   Source Address (128 bits)                   +
|                                                               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                               |
+                Destination Address (128 bits)                 +
|                                                               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

Compare what IPv6 **removed** from IPv4:
- **No IHL:** Header is always **40 bytes**. Rare features (fragmentation, routing, IPSec) chain off **Next Header** as extension headers.
- **No header checksum:** Eliminates recomputation at every router hop. L2 CRCs and L4 checksums (mandatory in UDP over IPv6!) catch bit errors.
- **No router fragmentation:** Only the **sender** may fragment (using a Fragment extension header). Minimum required link MTU is **1280 bytes** (vs 68 bytes in IPv4).
- **Renamed TTL → Hop Limit** and **Protocol → Next Header**, plus a 20-bit **Flow Label** allowing routers to hash encrypted flows for ECMP without peeking at L4 headers.

### Key address types and SLAAC

Every IPv6 interface automatically generates a **link-local address** in `fe80::/10` (used for neighbor discovery and routing next-hops on the local LAN). Standard subnets use a **`/64` prefix** (64 network bits + 64 Interface ID bits).

**NDP (Neighbor Discovery Protocol)** over **ICMPv6** replaces both ARP and DHCP basics — with **no broadcasts** anywhere:
1. **Duplicate Address Detection (DAD):** Host multicasts a Neighbor Solicitation (NS) for its tentative IP to verify nobody else owns it.
2. **Router Solicitation (RS) / Router Advertisement (RA):** Routers advertise the subnet `/64` prefix, gateway address (their `fe80::` link-local IP), and MTU.
3. **SLAAC (Stateless Address Autoconfiguration):** Hosts combine the advertised `/64` prefix with a 64-bit Interface ID without contacting a DHCP server!

Early SLAAC derived the Interface ID from the MAC address (**EUI-64**), leaking a permanent tracking ID across networks. Modern OSes default to **random stable/temporary privacy extensions (RFC 8981 / RFC 7217)** that rotate outbound addresses periodically.

### Transition mechanisms

IPv4 and IPv6 are not directly wire-compatible, so networks bridge them via three strategies:

| Strategy | How it works | Trade-off |
|---|---|---|
| **Dual stack** | Every host and router runs both IPv4 and IPv6 | Easiest for apps; does not save IPv4 addresses |
| **Tunneling** | Encapsulate IPv6 inside IPv4 (6in4, Teredo) or vice versa (DS-Lite) | Reduces MTU by header overhead |
| **NAT64 + DNS64** | Synthesize IPv6 addresses (`64:ff9b::/96`) for IPv4-only servers; gateway translates | Lets internal networks run IPv6-only |

<details class="answer">
<summary>Check: Why is `2001::db8::1` an invalid IPv6 address?</summary>

Using `::` twice leaves the expander with no way to know how many zero groups belong in the first gap versus the second (e.g., `2001:0:0:0:db8:0:0:1` vs `2001:0:db8:0:0:0:0:1`). Only one `::` is allowed per address.
</details>
