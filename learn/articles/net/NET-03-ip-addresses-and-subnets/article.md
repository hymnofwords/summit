## The 60-second version

The **Internet Protocol (IP)** gives every networked interface a logical address and delivers datagrams across multiple networks on a **best-effort** basis.

- **IPv4 headers** are normally 20 bytes long, carrying source/destination 32-bit addresses, a **TTL** hop counter, a protocol number (`6`=TCP, `17`=UDP, `1`=ICMP), fragmentation flags, and a header-only checksum ([[NET-03.01]]).
- **CIDR** writes networks as `prefix/length` (e.g. `192.0.2.0/24`), replacing obsolete Class A/B/C boundaries and letting engineers pack subnets tightly via **VLSM** ([[NET-03.02]]).
- **Routers forward using Longest Prefix Match (LPM):** when multiple routes match a destination IP, the most specific (longest `/n` mask) wins, implemented in software with radix tries or in hardware with TCAMs ([[NET-03.03]]).
- **Local plumbing:** **DHCP** hands out addresses (DORA), **ARP** maps IPv4 to MAC on one LAN, and **NAT/NAPT** multiplexes many private RFC 1918 addresses behind one public IPv4 address ([[NET-03.04]]).
- **IPv6** expands addresses to 128 bits, simplifies the header to a fixed 40 bytes with no router fragmentation and no checksum, and supports stateless autoconfiguration (**SLAAC**) via **NDP** ([[NET-03.05]]).

## Use this when

**Designing cloud VPCs or office networks.** Calculate non-overlapping CIDR blocks with growth headroom using VLSM ([[NET-03.02]]).

**Debugging why packets take the wrong gateway or VPN tunnel.** Check the routing table for a more-specific route winning under longest prefix match ([[NET-03.03]]).

**A machine gets a `169.254.x.x` address.** DHCP failed and the OS fell back to IPv4 link-local addressing ([[NET-03.04]]).

**A peer cannot reach your self-hosted server behind home Wi-Fi.** NAT drops unsolicited inbound flows without port forwarding, UPnP, or hole punching ([[NET-03.04]]).

**Large packets hang while small pings succeed.** Path MTU Discovery is likely blocked by an ICMP-filtering firewall or a tunnel's DF bit ([[NET-03.01]]).

**Not this topic:** how routers *exchange* routes (RIP, OSPF, BGP) is in [[NET-04]]; layer-2 switching and Ethernet headers are in [[NET-02]].

### Is the neighbour local?

Your laptop is 192.168.1.70 with a /26 prefix. Another machine is 192.168.1.130. The first three numbers match. Is that enough to send directly?

A /26 leaves six bits for host positions, giving blocks of 64 addresses. The laptop falls in the block from 64 through 127. The other machine falls in the next block, starting at 128. With ordinary subnet routing your laptop sends through a router. Try 126 instead and the destination is local.

## When you're stuck on a problem like this

Work through address, mask, gateway, and translation checks systematically.

1. **Verify IP and prefix length.** Do two hosts believe they share a subnet? A mismatched mask (e.g., `/24` vs `/25`) makes one side send directly via ARP while the other forwards to the gateway ([[NET-03.02]]).
2. **Trace longest prefix match.** Check `ip route get <dest>` (Linux) or `route print` (Windows) to see the exact route and interface selected ([[NET-03.03]]).
3. **Confirm ARP/NDP resolution.** Run `ip neigh` to ensure the gateway's IP resolves to a valid MAC (not `INCOMPLETE` or `FAILED`) ([[NET-03.04]]).
4. **Check for double NAT or CGNAT.** Compare your router's WAN IP against what external services see. A WAN IP in `100.64.0.0/10` indicates carrier-grade NAT ([[NET-03.04]]).
5. **Test fragmentation and PMTU.** Use `ping -M do -s 1472 <host>` (Linux) to locate the exact byte size where ICMP Fragmentation Needed drops begin ([[NET-03.01]]).

### Three small cases

**Adding a `/24` cloud subnet fails with "overlaps existing range".** Both CIDRs share prefix bits. Convert the starting octets to binary and align the subnet start to a multiple of the block size (e.g., a `/22` must start on a multiple of 4 in the 3rd octet).

**Packets vanish silently across an IPSec or WireGuard VPN.** The tunnel header reduces usable MTU (e.g. to 1420 bytes). TCP packets carrying `DF=1` trigger ICMP Type 3 Code 4 back from the tunnel gateway; if blocked, the TCP session stalls after the handshake.

**A dual-stack app connects instantly over IPv4 but waits 20 s on IPv6.** Broken IPv6 routing or RA configuration without fallback causes timeouts. Happy Eyeballs (RFC 8305) races IPv6 and IPv4 to mask this delay.

### IPv4 vs IPv6 quick comparison

| Feature | IPv4 | IPv6 |
|---|---|---|
| Address size | 32 bits (~4.3 billion) | 128 bits (~3.4 × 10³⁸) |
| Base header | 20–60 bytes (variable) | 40 bytes (fixed) |
| Header checksum | Yes (recomputed every hop) | No (delegated to L2/L4) |
| Fragmentation | Sender or routers | Sender only |
| Local IP -> MAC | ARP (broadcast) | NDP (ICMPv6 multicast) |
| Broadcast | Yes | No (uses multicast) |

## Cheat card

| CIDR | Subnet mask | Total IPs | Usable host IPs (IPv4) |
|---|---|---|---|
| `/32` | `255.255.255.255` | 1 | 1 (host route) |
| `/30` | `255.255.255.252` | 4 | 2 (point-to-point) |
| `/29` | `255.255.255.248` | 8 | 6 |
| `/28` | `255.255.255.240` | 16 | 14 |
| `/26` | `255.255.255.192` | 64 | 62 |
| `/25` | `255.255.255.128` | 128 | 126 |
| `/24` | `255.255.255.0` | 256 | 254 |
| `/22` | `255.255.252.0` | 1024 | 1022 |
| `/16` | `255.255.0.0` | 65,536 | 65,534 |

**Special IPv4 blocks.**

- `10.0.0.0/8`, `172.16.0.0/12`, `192.168.0.0/16` — RFC 1918 private networks
- `100.64.0.0/10` — Carrier-Grade NAT (RFC 6598)
- `127.0.0.0/8` — Loopback (`localhost`)
- `169.254.0.0/16` — Link-local (APIPA when DHCP fails)
- `224.0.0.0/4` — Multicast; `255.255.255.255/32` — Limited broadcast

**Special IPv6 blocks.**

- `::1/128` loopback, `fe80::/10` link-local, `fc00::/7` unique local (ULA), `2000::/3` global unicast, `ff00::/8` multicast.

**Useful commands.** `ip addr`, `ip route`, `ip route get <ip>`, `ip neigh`, `ping -M do -s 1472 <ip>`.
