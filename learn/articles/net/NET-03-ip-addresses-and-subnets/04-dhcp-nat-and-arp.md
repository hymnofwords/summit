---
id: NET-03.04
title: "DHCP, ARP and NAT"
level: L1
hard: false
prereqs: ["NET-03.02"]
cues: ["DHCP", "DORA", "ARP", "ARP spoofing", "NAT", "NAPT", "PAT", "port forwarding", "CGNAT", "hairpinning"]
---

Before a laptop can send its first web request, three supporting protocols bridge the gap between bare Ethernet hardware, local IP subnets, and the scarce public IPv4 address space.

### DHCP: automatic IP configuration (DORA)

**DHCP (Dynamic Host Configuration Protocol, RFC 2131)** runs over UDP ports `67` (server) and `68` (client). Because the client starts with no IP address (`0.0.0.0`), the initial exchange uses broadcasts:

```text
Client (0.0.0.0)                      DHCP Server
   |--- 1. DISCOVER (broadcast) --------->|   "Who can give me an IP?"
   |<-- 2. OFFER    (IP, mask, lease) ----|   "How about 192.168.1.42?"
   |--- 3. REQUEST  (broadcast) --------->|   "I accept .42 from Server X."
   |<-- 4. ACK      (lease + options) ----|   "Yours for 24h; gw=.1, DNS=..."
```

Broadcast `REQUEST` lets *other* DHCP servers that also made offers withdraw theirs cleanly. A DHCP lease carries a **T1 timer** (default 50% of lease duration) when the client sends a unicast `REQUEST` to renew, and a **T2 timer** (87.5%) to broadcast for any server if the original fails. If no DHCP server responds, hosts self-assign a link-local address in `169.254.0.0/16` (APIPA).

### ARP: bridging IPv4 to MAC

When host `A` (`10.0.0.5`) wants to send an IP packet to `10.0.0.9`, it checks whether `.9` is on its own subnet (`(dst & mask) == (src & mask)`).
- If **yes**, it needs `.9`'s MAC address directly.
- If **no**, it needs the **default gateway's** MAC address instead.

**ARP (RFC 826)** resolves an IPv4 address to a MAC address on the local broadcast domain:
1. `A` checks its **ARP cache** (`ip neigh`). On a miss, `A` broadcasts an Ethernet frame (`dst = ff:ff:ff:ff:ff:ff`, EtherType `0x0806`): *"Who has `10.0.0.9`? Tell `10.0.0.5`."*
2. Only `10.0.0.9` sends a **unicast ARP Reply**: *"`10.0.0.9` is at `de:ad:be:ef:00:09`."*
3. `A` caches the mapping (typically for seconds to minutes) and forwards the queued IP packet.

> [!watch] ARP spoofing (cache poisoning)
> ARP is stateless and unauthenticated: hosts often accept unsolicited **gratuitous ARP** replies! An attacker on the same LAN can claim *"I am the default gateway"* to the victim and *"I am the victim"* to the gateway, intercepting all traffic (Man-in-the-Middle). Switches defend against this with **Dynamic ARP Inspection (DAI)** paired with DHCP snooping.

### NAT and NAPT (PAT)

To stretch IPv4 past 4.3 billion addresses, home routers and cloud gateways use **Network Address and Port Translation (NAPT, colloquially NAT)**. Inside devices use private RFC 1918 addresses (`192.168.1.x`). As packets exit to the public internet, the router **rewrites the source IP and source TCP/UDP port** and records the mapping in a translation table:

| Internal `(Src IP : Port)` | External `(NAT IP : Port)` | Remote `(Dst IP : Port)` |
|---|---|---|
| `192.168.1.10 : 54321` | `203.0.113.5 : 40001` | `93.184.216.34 : 443` |
| `192.168.1.22 : 54321` | `203.0.113.5 : 40002` | `93.184.216.34 : 443` |

When the reply returns to `203.0.113.5:40001`, the router reverses the rewrite to `192.168.1.10:54321` (and recomputes IP + TCP/UDP checksums). Even if two laptops pick the exact same ephemeral port `54321`, NAT assigns distinct external ports.

### What NAT breaks

- **Inbound connections:** An unsolicited packet arriving at `203.0.113.5` has no table entry and is dropped. Hosting requires **static port forwarding**, **UPnP/PCP**, or **NAT traversal** (STUN/TURN/ICE hole punching for WebRTC/calls).
- **End-to-end protocols:** Protocols embedding IP addresses inside payloads (FTP active mode, SIP) break unless aided by an ALG (Application Layer Gateway).
- **CGNAT (RFC 6598):** ISPs running out of public IPv4 place customers behind a *second* layer of NAT (`100.64.0.0/10`), preventing home port forwarding entirely.
- **Hairpinning:** Accessing your own public IP from *inside* your LAN fails unless the router supports NAT loopback.

<details class="answer">
<summary>Check: Roughly how many simultaneous TCP connections can a single public IPv4 address maintain through NAT to the same remote IP:port?</summary>

There are $2^{16} = 65{,}536$ ports (minus reserved/system ports, leaving ~64,000 usable external ports). Each distinct 5-tuple tracks one flow, so a single NAT IP can open roughly **64,000 concurrent connections to the exact same remote server IP:port** — though far more across *different* remote servers if the NAT is endpoint-independent.
</details>
